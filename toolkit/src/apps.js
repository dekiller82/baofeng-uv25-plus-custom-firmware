/* Loads extra apps into the empty part of the second flash chip, through the factory mode of a radio that is switched on normally.
   Packet: A5 cmd argH argL lenH lenL data crcH crcL, CRC-16/CCITT over cmd..data. An answer ending in 'Y' means accepted.
   Command 4 with any argument other than 2, 3 or 4 wipes the whole chip, so every byte goes through safe().
   Allowed: 0x18a000 to 0x1effff. Channels, settings, log, saved spots and routes are outside it. */
const LO = 0x18a000, HI = 0x1f0000, HEAD = 0x18b000, DATA0 = 0x194000, SIZE = 4096, C = { HELLO: 2, ADDR: 3, ERASE: 4, END: 6, DATA: 0x57 }, HAND = 'PROGRAMCOLORPROU';
const inside = a => a >= LO && a <= HI - SIZE && a % SIZE === 0;
const u32 = (d, o = 0) => (d[o] | d[o + 1] << 8 | d[o + 2] << 16 | d[o + 3] << 24) >>> 0;
function safe(cmd, arg = 0, data = []) {
  const n = data.length, ok =
    cmd === C.HELLO || cmd === C.END ? arg === 0 && n === 0 :
    cmd === C.ERASE ? arg === 2 && n === 6 && inside(u32(data)) && data[4] === 0 && data[5] === 1 :
    cmd === C.ADDR ? arg === 0 && n === 4 && inside(u32(data)) :
    cmd === C.DATA ? Number.isInteger(arg) && arg >= 0 && arg < SIZE / 1024 && n === 1024 : false;
  if (!ok) throw new FlashError('safe', 'Blocked: this page may only write the extra app area.');
  const p = new Uint8Array(n + 8); p.set([0xa5, cmd, arg >> 8, arg & 255, n >> 8, n & 255]); p.set(data, 6);
  const c = crc16(p, 1, 6 + n); p.set([c >> 8, c & 255], 6 + n); return p;
}
function answer(b) {
  for (let i = 0; i + 8 <= b.length; i++) {
    if (b[i] !== 0xa5) continue;
    const n = b[i + 4] << 8 | b[i + 5]; if (n < 1 || n > 16 || i + 8 + n > b.length) continue;
    const f = Uint8Array.from(b.slice(i, i + 8 + n));
    if (crc16(f, 1, 6 + n) === (f[6 + n] << 8 | f[7 + n])) return { cmd: f[1], ok: f[1] !== 0xee && f[5 + n] === 0x59, code: f[5 + n], used: i + 8 + n };
  }
  return null;
}
function crc32(d) { let c = ~0; for (const x of d) { c ^= x; for (let k = 8; k--;) c = c >>> 1 ^ (c & 1 ? 0xedb88320 : 0); } return ~c >>> 0; }
/* Lays out the chosen apps. Slots that are not used are written empty, so nothing older can open.
   files: name -> bytes. Directory: magic, ABI, slot mask | count << 16, spare, then 64 bytes per app. */
function pack(abi, cat, files, sel) {
  const main = new Uint8Array(DATA0 - LO).fill(255), put = (a, b) => main.set(b, a - LO), parts = [], dir = []; let end = DATA0, mask = 1;
  put(LO, files['launch.app']);
  for (const c of cat) {
    if (!sel.includes(c.key)) continue;
    if (c.needs && !sel.includes(c.needs)) throw new FlashError('safe', c.name + ' needs another app.');
    if (c.app) { put(0x18a000 + (c.id - 32) * SIZE, files[c.app]); mask |= 1 << c.id - 32; }
    for (const [a, f] of c.more || []) put(a, files[f]);
    if (c.key === 'spots') mask |= 8;
    let at = 0, len = 0;
    if (c.data) { end = Math.ceil(end / 256) * 256; at = end; len = files[c.data].length; parts.push([at, files[c.data]]); end += len; }
    dir.push({ ...c, at, len });
  }
  const d = new Uint8Array(16 + 64 * dir.length), v = new DataView(d.buffer), t = (o, s) => d.set(new TextEncoder().encode(s), o);
  [0x41585655, abi, mask | dir.length << 16, 0xffffffff].forEach((x, i) => v.setUint32(4 * i, x, true));
  dir.forEach((c, i) => { const o = 16 + 64 * i; t(o, c.name); t(o + 20, c.sub); d[o + 52] = c.id; d[o + 53] = c.app ? 1 : 0; v.setUint32(o + 56, c.at, true); v.setUint32(o + 60, c.len, true); });
  put(HEAD, d);
  const size = Math.ceil((end - LO) / SIZE) * SIZE; if (LO + size > HI) throw new FlashError('full', 'These apps do not fit together.');
  const img = new Uint8Array(size).fill(255); img.set(main); for (const [a, b] of parts) img.set(b, a - LO); return img;
}
async function until(link, ms, f) {
  const end = performance.now() + ms;
  for (;;) {
    const r = f(link.rx); if (r) return r;
    if (link.lost) throw new FlashError('lost', 'The cable was disconnected.');
    if (performance.now() >= end) return null;
    await sleep(5);
  }
}
async function cmd(link, c, arg, data, ms = 3000) {
  const p = safe(c, arg, data); link.rx.length = 0; await link.write(p);
  const a = await until(link, ms, answer); link.log(`cmd ${c} arg ${arg}: ${a ? (a.ok ? 'ok' : 'refused, code ' + a.code) : 'no answer'}`);
  return !!a && a.ok && a.cmd === c;
}
async function enter(link) {
  if (await cmd(link, C.HELLO, 0, [], 500)) return true;      /* still in the write mode from an earlier try */
  for (let t = 0; t < 3; t++) {
    link.rx.length = 0; await link.write(new TextEncoder().encode(HAND));
    const a = await until(link, 1500, b => b.includes(6)); link.log('handshake: ' + (a ? 'ok' : 'no answer'));
    if (!a) continue;
    await sleep(100); await link.write(new TextEncoder().encode('D')); await sleep(400);
    for (let k = 0; k < 3; k++) if (await cmd(link, C.HELLO, 0, [], 1000)) return true;
  }
  return false;
}
async function writeApps(port, img, { on = () => {}, log = () => {} } = {}) {
  if (!img.length || img.length % SIZE || LO + img.length > HI) throw new FlashError('safe', 'Wrong size.');
  const link = new Link(port, log), at = a => [a & 255, a >> 8 & 255, a >> 16 & 255, a >>> 24];
  const erase = a => cmd(link, C.ERASE, 2, [...at(a), 0, 1]);
  const sector = async a => {
    if (!await erase(a) || !await cmd(link, C.ADDR, 0, at(a))) return false;
    for (let i = 0; i < SIZE / 1024; i++) if (!await cmd(link, C.DATA, i, img.subarray(a - LO + i * 1024, a - LO + i * 1024 + 1024))) return false;
    return true;
  };
  const thrice = async f => { for (let t = 0; t < 3; t++) { if (t) await sleep(300); if (await f()) return; } throw new FlashError('mute', 'The radio did not accept a block.'); };
  await link.open();
  try {
    on('find', 0);
    if (!await enter(link)) throw new FlashError('silent', 'The radio did not answer.');
    /* the directory goes first and comes back last: a half-loaded set never opens */
    const all = []; for (let a = LO; a < LO + img.length; a += SIZE) if (a !== HEAD) all.push(a);
    if (LO + img.length > HEAD) { all.push(HEAD); on('write', 0); await thrice(() => erase(HEAD)); }
    try { for (let i = 0; i < all.length; i++) { await thrice(() => sector(all[i])); on('write', (i + 1) / all.length); } }
    finally { if (!link.lost) { await link.write(safe(C.END)); await sleep(200); } }      /* the radio restarts without answering */
    log('done');
  } finally { await link.close(); }
}
