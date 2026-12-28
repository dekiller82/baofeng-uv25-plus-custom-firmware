/* Channels over the programming cable, with the radio switched on normally. Same protocol as CHIRP uses.
   The radio wipes a 4 KB block when its first 64 bytes arrive and only adds to it after that, so a block is always written whole,
   then read back and compared. Allowed: channels (0x0000 to 0x7fff) and the block with the zone names (0xa000). */
const CH = { BLK: 64, SEC: 4096, NAMES: 0xa000, ZONE: 0xa200, N: 1000 };
const CHSEC = [0, 0x1000, 0x2000, 0x3000, 0x4000, 0x5000, 0x6000, 0x7000, CH.NAMES];
const SEND = [0x53, 0x45, 0x4e, 0x44, 0x21, 5, 13, 1, 1, 1, 4, 17, 8, 5, 13, 13, 1, 17, 15, 9, 18, 9, 16, 4, 0];
const mix = d => { const k = [67, 79, 32, 55]; return Uint8Array.from(d, (x, i) => { const s = k[i % 4]; return s !== 32 && x !== 0 && x !== 255 && x !== s && x !== (s ^ 255) ? x ^ s : x; }); };
const same = (a, b) => a.length === b.length && a.every((x, i) => x === b[i]);

/* image: {mem: 0x8000 bytes, names: 0x1000 bytes} */
const part = (img, sec) => sec === CH.NAMES ? img.names : img.mem.subarray(sec, sec + CH.SEC);
async function chOpen(link) {
  const ask = async (b, n, ms) => { link.rx.length = 0; await link.write(Uint8Array.from(b)); return until(link, ms, r => r.length >= n ? r.slice(0, n) : null); };
  let ok = null;
  for (let t = 0; t < 3 && !ok; t++) { ok = (await ask(new TextEncoder().encode(HAND), 1, 1500))?.includes(6); link.log('handshake: ' + (ok ? 'ok' : 'no answer')); }
  if (!ok) throw new FlashError('silent', 'The radio did not answer.');
  await sleep(50); await ask([0x46], 16, 1500);
  const m = await ask([0x4d], 7, 1500), name = m ? String.fromCharCode(...m) : ''; link.log('model: ' + name.replace(/[^ -~]/g, '?'));
  if (!name.startsWith('UV25PRO')) throw new FlashError('model', 'This radio is not a UV-25 Plus, so nothing was written.');
  if ((await ask(SEND, 1, 1500))?.[0] !== 6) throw new FlashError('mute', 'The radio stopped answering.');
  return ask;
}
async function chRead(link, ask, sec) {
  const out = new Uint8Array(CH.SEC);
  for (let i = 0; i < CH.SEC; i += CH.BLK) {
    const a = sec + i; let r = null;
    for (let t = 0; t < 3 && !r; t++) { if (t) await sleep(300); r = await ask([0x52, a >> 8, a & 255, CH.BLK], 4 + CH.BLK, 1500); if (r && !(r[0] === 0x52 && r[1] === a >> 8 && r[2] === (a & 255) && r[3] === CH.BLK)) r = null; }
    if (!r) throw new FlashError('mute', 'The radio stopped answering.');
    out.set(mix(r.slice(4)), i);
  }
  return out;
}
async function chWrite(link, ask, sec, data) {
  if (!CHSEC.includes(sec) || data.length !== CH.SEC) throw new FlashError('safe', 'Blocked: outside the channel memory.');
  for (let i = 0; i < CH.SEC; i += CH.BLK) {
    const a = sec + i, r = await ask([0x57, a >> 8, a & 255, CH.BLK, ...mix(data.subarray(i, i + CH.BLK))], 1, 3000);
    if (r?.[0] !== 6) { link.log(`write ${a.toString(16)}: ${r ? r[0].toString(16) : 'no answer'}`); await sleep(400); return false; }
  }
  return true;
}
async function chSession(port, log, f) {
  const link = new Link(port, log); await link.open();
  try { const ask = await chOpen(link); const r = await f(link, ask); return r; }
  finally { if (!link.lost) try { link.rx.length = 0; await link.write(Uint8Array.of(0x45)); await sleep(200); } catch {} await link.close(); }
}
const chAll = async (link, ask, on, w = 1) => { const img = { mem: new Uint8Array(0x8000), names: null }; let k = 0; for (const s of CHSEC) { const d = await chRead(link, ask, s); if (s === CH.NAMES) img.names = d; else img.mem.set(d, s); on('read', ++k / CHSEC.length * w); } return img; };
const readRadio = (port, { on = () => {}, log = () => {} } = {}) => chSession(port, log, (l, a) => chAll(l, a, on));
/* Reads first, hands that to keep(), then writes what differs. want: image from the table, base: what the table started from (or null).
   Channels that were not changed here keep what the radio has now. */
async function writeRadio(port, want, base, { on = () => {}, log = () => {}, keep = () => {} } = {}) {
  return chSession(port, log, async (link, ask) => {
    const now = await chAll(link, ask, on); await keep(now);
    const img = { mem: now.mem.slice(), names: now.names.slice() }; let n = 0;
    for (let i = 0; i < CH.N; i++) { const o = i * 32, w = want.mem.subarray(o, o + 32); if (base && same(w, base.mem.subarray(o, o + 32))) continue; if (!same(w, now.mem.subarray(o, o + 32))) { img.mem.set(w, o); n++; } }
    for (let z = 0; z < 10; z++) { const o = CH.ZONE - CH.NAMES + 16 * z, w = want.names?.subarray(o, o + 16); if (w && !(base && same(w, base.names.subarray(o, o + 16))) && !same(w, now.names.subarray(o, o + 16))) { img.names.set(w, o); n++; } }
    const todo = CHSEC.filter(s => !same(part(img, s), part(now, s))); log(`${n} changes, blocks ${todo.map(s => s.toString(16)).join(' ') || 'none'}`);
    let k = 0;
    for (const s of todo) {
      let ok = false;
      for (let t = 0; t < 3 && !ok; t++) { ok = await chWrite(link, ask, s, part(img, s)) && same(await chRead(link, ask, s), part(img, s)); log(`block ${s.toString(16)}: ${ok ? 'written and checked' : 'not right, again'}`); }
      if (!ok) throw new FlashError('half', 'A block could not be written correctly.');
      on('write', ++k / todo.length);
    }
    return { img, n };
  });
}

/* one channel = 32 bytes; tones: 0 none, 600 and up = CTCSS x 10, 1..105 DCS normal, 106..210 DCS inverted */
const bcd = (d, o) => { let v = 0; for (let i = 3; i >= 0; i--) { const x = d[o + i]; if ((x & 15) > 9 || x >> 4 > 9) return null; v = v * 100 + (x >> 4) * 10 + (x & 15); } return v; };
const toBcd = (d, o, v) => { for (let i = 0; i < 4; i++) { d[o + i] = v % 10 | Math.floor(v / 10) % 10 << 4; v = Math.floor(v / 100); } };
const AIR = f => f >= 10800000 && f < 13700000;
function getCh(mem, i) {
  const d = mem.subarray(i * 32, i * 32 + 32); if (d[0] === 255) return null;
  const rx = bcd(d, 0), tn = o => { const t = d[o] | d[o + 1] << 8; return t === 0xffff ? 0 : t; }; if (!rx) return null;
  let name = ''; for (let k = 20; k < 32 && d[k] && d[k] !== 255; k++) name += d[k] >= 32 && d[k] < 127 ? String.fromCharCode(d[k]) : ' ';
  return { rx, tx: d[4] === 255 ? null : bcd(d, 4), rt: tn(8), tt: tn(10), power: d[14] & 3, wide: d[15] >> 6 & 1, scan: d[15] >> 2 & 1, name: name.trimEnd() };
}
function setCh(mem, i, c) {
  const d = mem.subarray(i * 32, i * 32 + 32); if (!c) { d.fill(255); return; }
  if (d[0] === 255) { d.fill(0, 0, 16); d.fill(255, 16); }
  toBcd(d, 0, c.rx); if (c.tx == null) d.fill(255, 4, 8); else toBcd(d, 4, c.tx);
  d[8] = c.rt; d[9] = c.rt >> 8; d[10] = c.tt; d[11] = c.tt >> 8; d[14] = d[14] & 0xfc | c.power; d[15] = d[15] & 0xbb | (c.wide ? 64 : 0) | (c.scan ? 4 : 0);
  d.fill(255, 20); [...c.name.slice(0, 12)].forEach((x, k) => d[20 + k] = x.charCodeAt(0));
}
const zoneName = (names, z) => { let s = ''; for (let k = 0; k < 16; k++) { const c = names?.[CH.ZONE - CH.NAMES + 16 * z + k]; if (!c || c < 32 || c > 126) break; s += String.fromCharCode(c); } return s.trim(); };
const setZone = (names, z, s) => { const o = CH.ZONE - CH.NAMES + 16 * z; names.fill(255, o, o + 16); [...s.slice(0, 12)].forEach((x, k) => names[o + k] = x.charCodeAt(0)); };
const plain = (s, n = 12) => s.normalize('NFKD').replace(/[^ -~]/g, '').trim().slice(0, n);
const mhz = f => { const s = (f / 1e5).toFixed(5); return s.replace(/0{1,2}$/, ''); };
const parseMhz = s => { const v = +String(s).trim().replace(',', '.'); if (!v) return null; const f = Math.round(v * 1e5); return f >= 1800000 && f < 100000000 ? f : null; };
const toneTxt = t => !t ? '' : t >= 600 ? (t / 10).toFixed(1) : 'D' + String(DCS[(t - 1) % 105]).padStart(3, '0') + (t > 105 ? 'I' : 'N');
function parseTone(s) {
  s = String(s).trim().toUpperCase().replace(',', '.'); if (!s || s === 'NONE' || s === 'OFF' || s === '0') return 0;
  const m = s.match(/^D(?:CS)? ?(\d{1,3})([NIR]?)$/); if (m) { const k = DCS.indexOf(+m[1]); return k < 0 ? null : k + 1 + (m[2] && m[2] !== 'N' ? 105 : 0); }
  const t = Math.round(+s * 10); return CTCSS.includes(t) ? t : null;
}
const txTxt = c => c.tx == null ? 'Off' : c.tx === c.rx ? 'Same' : Math.abs(c.tx - c.rx) <= 1000000 ? (c.tx > c.rx ? '+' : '-') + String(+(Math.abs(c.tx - c.rx) / 1e5).toFixed(5)) : mhz(c.tx);
/* undefined = not understood */
function parseTx(s, rx) {
  s = String(s).trim().toLowerCase().replace(',', '.'); if (!s || s === 'off') return null; if (s === 'same' || s === '=') return rx;
  if (/^[+-]\d*\.?\d+$/.test(s)) { const f = rx + Math.round(+s * 1e5); return f > 1800000 && f < 100000000 ? f : undefined; }
  return parseMhz(s) ?? undefined;
}

/* CHIRP CSV */
const COLS = 'Location,Name,Frequency,Duplex,Offset,Tone,rToneFreq,cToneFreq,DtcsCode,DtcsPolarity,RxDtcsCode,CrossMode,Mode,TStep,Skip,Power,Comment,URCALL,RPT1CALL,RPT2CALL,DVCODE'.split(',');
const WATT = ['10.0W', '1.0W', '4.0W', '10.0W'], kind = t => !t ? '' : t >= 600 ? 'Tone' : 'DTCS', code = t => String(DCS[(t - 1) % 105]).padStart(3, '0');
function toCsv(mem) {
  const L = [COLS.join(',')];
  for (let i = 0; i < CH.N; i++) {
    const c = getCh(mem, i); if (!c) continue; const d = c.tx == null ? 0 : c.tx - c.rx, a = kind(c.tt), b = kind(c.rt), split = Math.abs(d) > 7000000;
    let tone = '', cross = 'Tone->Tone'; if (a && !b && a === 'Tone') tone = 'Tone'; else if (a && c.tt === c.rt) tone = a === 'Tone' ? 'TSQL' : 'DTCS'; else if (a || b) { tone = 'Cross'; cross = a + '->' + b; }
    L.push([i + 1, /[",]/.test(c.name) ? '"' + c.name.replace(/"/g, '""') + '"' : c.name, (c.rx / 1e5).toFixed(6), c.tx == null ? 'off' : !d ? '' : split ? 'split' : d > 0 ? '+' : '-', (c.tx == null ? 0 : (split ? c.tx : Math.abs(d)) / 1e5).toFixed(6), tone,
      a === 'Tone' ? toneTxt(c.tt) : '88.5', b === 'Tone' ? toneTxt(c.rt) : '88.5', a === 'DTCS' ? code(c.tt) : '023', (a === 'DTCS' && c.tt > 105 ? 'R' : 'N') + (b === 'DTCS' && c.rt > 105 ? 'R' : 'N'), b === 'DTCS' ? code(c.rt) : '023', cross,
      AIR(c.rx) ? 'AM' : c.wide ? 'FM' : 'NFM', '5.00', c.scan ? '' : 'S', WATT[c.power], '', '', '', '', ''].join(','));
  }
  return L.join('\r\n') + '\r\n';
}
function csvRows(t) {
  const R = [[]]; let q = false, s = '';
  for (let i = 0; i < t.length; i++) { const c = t[i];
    if (q) { if (c === '"') { if (t[i + 1] === '"') { s += c; i++; } else q = false; } else s += c; }
    else if (c === '"') q = true; else if (c === ',') { R.at(-1).push(s); s = ''; } else if (c === '\n') { R.at(-1).push(s); s = ''; R.push([]); } else if (c !== '\r') s += c; }
  R.at(-1).push(s); return R.filter(r => r.length > 1);
}
/* returns {list: [[index, channel]], bad: [text]} */
function fromCsv(text) {
  const [h, ...R] = csvRows(text.replace(/^\ufeff/, '')); const at = n => h.indexOf(n); if (!h || at('Location') < 0 || at('Frequency') < 0) throw new Error('This is not a CHIRP CSV file.');
  const list = [], bad = [];
  for (const r of R) {
    const g = n => at(n) < 0 ? '' : (r[at(n)] ?? '').trim(), i = +g('Location') - 1, rx = parseMhz(g('Frequency')), dup = g('Duplex'), off = Math.round((+g('Offset') || 0) * 1e5);
    if (!Number.isInteger(i) || i < 0 || i >= CH.N) { bad.push(`Location ${g('Location')}: only 1 to 1000 fit`); continue; } if (!rx) { bad.push(`Location ${i + 1}: frequency not usable`); continue; }
    const tx = dup === 'off' ? null : dup === 'split' ? off : dup === '+' ? rx + off : dup === '-' ? rx - off : rx, pol = (g('DtcsPolarity') || 'NN').replace(/I/g, 'R');
    const ct = n => parseTone(g(n)), dt = (n, p) => parseTone('D' + (g(n) || '023') + (p === 'R' ? 'I' : 'N')), T = g('Tone'); let tt = 0, rt = 0;
    if (T === 'Tone') tt = ct('rToneFreq'); else if (T === 'TSQL') tt = rt = ct('cToneFreq'); else if (T === 'DTCS') { tt = dt('DtcsCode', pol[0]); rt = dt('DtcsCode', pol[1]); }
    else if (T === 'Cross') { const [a, b] = (g('CrossMode') || '->').split('->'); tt = a === 'Tone' ? ct('rToneFreq') : a === 'DTCS' ? dt('DtcsCode', pol[0]) : 0; rt = b === 'Tone' ? ct('cToneFreq') : b === 'DTCS' ? dt(at('RxDtcsCode') < 0 ? 'DtcsCode' : 'RxDtcsCode', pol[1]) : 0; }
    if (tt == null || rt == null) { bad.push(`Location ${i + 1}: this radio doesn't have that tone, left out`); tt ??= 0; rt ??= 0; }
    const w = parseFloat(g('Power')); list.push([i, { rx, tx, rt, tt, power: !(w > 0) || w >= 5 ? 0 : w >= 2 ? 2 : 1, wide: g('Mode') === 'NFM' ? 0 : 1, scan: g('Skip') === 'S' ? 0 : 1, name: plain(g('Name')) }]);
  }
  return { list, bad };
}

/* the frequency book and repeater list that also go on the radio */
function lists(book, rep) {
  const B = book.subarray(16), v = new DataView(B.buffer, B.byteOffset, B.length), S = (d, o, n) => { let s = ''; for (let k = 0; k < n && d[o + k]; k++) s += String.fromCharCode(d[o + k]); return s; }, out = [];
  const ng = v.getUint16(0, true), eo = v.getUint32(4, true);
  for (let g = 0; g < ng; g++) { const o = 12 + 32 * g, a = v.getUint16(o + 28, true), n = v.getUint16(o + 30, true); out.push({ name: S(B, o, 28), items: Array.from({ length: n }, (_, k) => { const p = eo + 24 * (a + k); return { name: S(B, p + 4, 18), rx: v.getUint32(p, true), shift: 0, tt: 0 }; }) }); }
  const Q = rep.subarray(16), w = new DataView(Q.buffer, Q.byteOffset, Q.length), n = w.getUint32(0, true), NAT = { PI: 'Netherlands', ON: 'Belgium', LX: 'Luxembourg' }, G = {};
  for (let k = 0; k < n; k++) { const o = 4 + 36 * k, call = S(Q, o + 28, 8), c = NAT[call.slice(0, 2)] || 'Germany'; (G[c] ??= []).push({ name: call, place: S(Q, o + 12, 16), rx: w.getUint32(o, true), shift: w.getInt16(o + 4, true) * 250, tt: w.getUint16(o + 6, true) }); }
  for (const c of ['Netherlands', 'Belgium', 'Luxembourg', 'Germany']) if (G[c]) out.push({ name: 'Repeaters: ' + c, rep: 1, items: G[c] });
  return out;
}

/* pretend radio for the practice run; behaves like the real one, including the wipe at the start of a 4 KB block */
class PracticeRadio {
  constructor({ fl, delay = 0, drop = -1, flip = -1, model = 'UV25PRO' } = {}) { Object.assign(this, { delay, drop, flip, model }); this.fl = fl || PracticeRadio.sample(); this.log = []; this.nw = 0; }
  static sample() {
    const f = new Uint8Array(0xb000).fill(255), n = f.subarray(CH.NAMES, 0xb000);
    [['PMR446', [['PMR 1', 44600625, 0], ['PMR 2', 44601875, 0], ['PMR 3', 44603125, 0], ['PMR 8', 44609375, 0]]], ['Ham', [['2m calling', 14550000, 0], ['PI3UTR', 14557500, -60000, 770], ['70cm calling', 43350000, 0]]], ['Aircraft', [['Emergency', 12150000, null]]]].forEach(([z, L], k) => { setZone(n, k, z); L.forEach(([name, rx, s, tt = 0], i) => setCh(f, k * 100 + i, { rx, tx: s == null ? null : rx + s, rt: 0, tt, power: 0, wide: k ? 1 : 0, scan: 1, name })); });
    return f;
  }
  getInfo() { return {}; }
  async open() { this.buf = []; this.st = 0; this.readable = new ReadableStream({ start: c => { this.out = c; } }); this.writable = new WritableStream({ write: async b => { this.buf.push(...b); if (this.delay) await sleep(this.delay); this.eat(); } }); }
  async setSignals() {}
  async close() { this.readable = this.writable = null; }
  say(b) { try { this.out.enqueue(Uint8Array.from(b)); } catch {} }
  eat() {
    const b = this.buf, t = new TextEncoder();
    if (!this.st) { if (b.length >= 16) { this.st = String.fromCharCode(...b.splice(0)) === HAND ? 1 : 0; if (this.st) this.say([6]); } return; }
    if (b[0] === 0x46) { b.length = 0; this.say(new Uint8Array(16)); }
    else if (b[0] === 0x4d) { b.length = 0; this.say(t.encode(this.model)); }
    else if (b[0] === 0x53) { if (b.length >= 25) { b.length = 0; this.say([6]); } }
    else if (b[0] === 0x52 && b.length >= 4) { const a = b[1] << 8 | b[2]; b.length = 0; this.say([0x52, a >> 8, a & 255, 64, ...mix(this.fl.subarray(a, a + 64))]); }
    else if (b[0] === 0x57 && b.length >= 68) {
      const a = b[1] << 8 | b[2], d = mix(b.slice(4, 68)); b.length = 0; const k = this.nw++; this.log.push(a); if (k === this.flip) d[5] ^= 4;
      if (a % 4096 === 0) this.fl.fill(255, a, a + 4096); d.forEach((x, i) => this.fl[a + i] &= x); if (k !== this.drop) this.say([6]);
    } else if (b[0] === 0x45) { b.length = 0; this.st = 0; }
  }
}

/* Tables from anywhere: Excel, Google Sheets, another program's CSV. */
function splitTable(text) {
  const t = text.replace(/^\ufeff/, '').replace(/\r\n?/g, '\n').replace(/\n+$/, ''), L = t.split('\n');
  const one = L.every(l => /^\s*[+-]?\d{1,3},\d+\s*$/.test(l) || !l.trim());      /* one column with decimal commas */
  const has = c => L.filter(l => l.includes(c)).length >= Math.max(1, L.length * .6), sep = has('\t') ? '\t' : one ? null : has(';') ? ';' : has(',') ? ',' : null;
  if (!sep) return L.map(l => [l.trim()]);
  const R = []; let r = [], s = '', q = false;
  for (let i = 0; i <= t.length; i++) { const c = t[i];
    if (q && c !== undefined) { if (c === '"') { if (t[i + 1] === '"') { s += c; i++; } else q = false; } else s += c; }
    else if (c === '"' && !s) q = true; else if (c === sep || c === '\n' || c === undefined) { r.push(s.trim()); s = ''; if (c !== sep) { R.push(r); r = []; } } else s += c; }
  return R;
}
const FIELDS = [['', 'Leave out'], ['name', 'Name'], ['rx', 'Receive'], ['tx', 'Transmit'], ['dup', 'Shift direction'], ['off', 'Shift'], ['tt', 'Tone sent'], ['rt', 'Tone needed'], ['power', 'Power'], ['wide', 'Width'], ['scan', 'Scan']], ORDER = ['name', 'rx', 'tx', 'tt', 'rt', 'power', 'wide', 'scan'];
const HEADS = [['rx', /^(rx|receive|(rx|receive) ?(freq.*|mhz)|freq(uency|uentie)?( ?\(?mhz\)?| ?output)?|output( ?freq.*)?|downlink|ontvangst?.*)$/], ['tx', /^(tx|transmit|(tx|transmit) ?(freq.*|mhz)|input( ?freq.*)?|uplink|zend(en|freq.*)?)$/], ['dup', /^(duplex|shift ?dir.*|direction|offset ?dir.*)$/], ['off', /^(offset|shift)( ?(freq.*|\(?mhz\)?))?$/],
  ['rt', /^(tone needed|(rx|receive) ?(tone|ctcss.*|pl|dcs|sub.*)|(downlink|output) tone|(ctcss|tone).*dec.*|decode|tsql|tone squelch)$/], ['tt', /^(tone sent|(tx|transmit) ?(tone|ctcss.*|pl|dcs|sub.*)|(uplink|input|access) tone|(ctcss|tone).*enc.*|encode|ctcss|pl|pl tone|tone|toon|ctcss.*dcs.*|rtonefreq)$/],
  ['power', /^(power|tx ?power|vermogen)$/], ['wide', /^(width|band ?width.*|mode|wide.*narrow)$/], ['scan', /^(scan|scan ?add|add ?to ?scan)$/], ['name', /^(name|channel ?name|alpha ?tag|label|naam|call ?sign|call|tag|description|location ?name|plaats|city)$/]];
const headOf = s => { s = String(s).toLowerCase().replace(/[_\-./]+/g, ' ').replace(/\s+/g, ' ').trim(); return HEADS.find(h => h[1].test(s))?.[0] ?? ''; };
/* 145.350, 145,350, 145.350.000, "145.35 MHz", 145350 kHz, 145350000 Hz */
function anyFreq(s) {
  s = String(s).trim().toLowerCase().replace(/\s*[mk]?hz$/, '').replace(/\s/g, ''); if (/^\d{1,3}\.\d{3}\.\d{2,3}$/.test(s)) s = s.replace(/\.(\d+)$/, '$1');
  if (!/^\d+([.,]\d+)?$/.test(s)) return null; let v = +s.replace(',', '.'); if (v >= 1.8e7) v /= 1e6; else if (v >= 1.8e4) v /= 1e3; return parseMhz(v.toFixed(6));
}
function anyTone(s) {
  s = String(s).trim().toUpperCase().replace(/\s*HZ$/, '').replace(/^(CTCSS|PL|TONE)[: ]*/, ''); if (/^(|-+|N\/A|NONE|NO|OFF|CSQ|0+(\.0+)?)$/.test(s)) return 0;
  const m = s.match(/^(?:DCS|DTCS|DPL|D)?[: ]*(\d{3}) ?([NIR]?)$/), t = parseTone(s); return t != null ? t : m ? parseTone('D' + m[1] + (m[2] || 'N')) : null;
}
function anyPower(s) { s = String(s).trim().toLowerCase(); if (/^(h|high|hoog|max)/.test(s)) return 0; if (/^(m|mid|med)/.test(s)) return 2; if (/^(l|low|laag|min)/.test(s)) return 1; const w = parseFloat(s.replace(',', '.')); return w > 0 ? w >= 5 ? 0 : w >= 2 ? 2 : 1 : null; }
function anyWide(s) { s = String(s).trim().toLowerCase(); if (/^(w|wide|breed|fm|wfm|am|25)/.test(s)) return 1; if (/^(n|narrow|smal|nfm|12\.?5?|12,5)/.test(s)) return 0; return null; }
const anyScan = s => /^(|0|no|n|nee|off|false|skip|s|-)$/i.test(String(s).trim()) ? 0 : 1;
/* {head, map}: which column is what. A header row decides; without one the values do. */
function guess(R) {
  const w = Math.max(...R.map(r => r.length)), first = R[0] || [], hm = first.map(headOf), head = hm.some(Boolean) && !first.some(c => /\d[.,]\d/.test(c)), map = Array(w).fill(''), used = new Set();
  if (head) { hm.forEach((k, i) => { if (k && !used.has(k)) { map[i] = k; used.add(k); } }); if (!used.has('rx') && used.has('tx')) map[map.indexOf('tx')] = 'rx'; return { head, map }; }
  const V = R.slice(0, 40); let dir = false;
  for (let i = 0; i < w; i++) {
    const c = V.map(r => r[i] ?? '').filter(Boolean), all = f => c.length > 0 && c.every(f), put = k => { if (!used.has(k)) { map[i] = k; used.add(k); return true; } return false; };
    if (!c.length) continue; if (all(x => /^[+-]$|^(off|split)$/i.test(x)) && put('dup')) { dir = true; continue; } if (all(x => /^[+-]\d*[.,]?\d+$/.test(x)) && put(used.has('rx') ? 'tx' : 'off')) continue;
    if (dir && all(x => parseFloat(x.replace(',', '.')) <= 10) && put('off')) continue;
    if (used.has('rx') && all(x => anyTone(x) != null) && (put('tt') || put('rt'))) continue; if (all(x => anyFreq(x) && /[.,]|\d{5}/.test(x)) && (put('rx') || put('tx'))) continue;
    if (all(x => /^\d+$/.test(x))) continue; if (all(x => /^(high|low|med\w*|mid|h|l|m|\d+([.,]\d+)?\s?w)$/i.test(x)) && put('power')) continue; if (all(x => /^(wide|narrow|n?fm|am|w|n)$/i.test(x)) && put('wide')) continue; put('name');
  }
  return { head: false, map };
}
/* fills channels from start on. Returns the changed channels and what could not be used. */
function applyTable(mem, R, map, start) {
  const done = [], bad = [];
  R.forEach((r, i) => {
    const n = start + i, no = t => bad.push(`Row ${i + 1}: ${t}`), g = k => { const c = map.indexOf(k); return c < 0 || r[c] === undefined ? null : r[c]; }; if (!r.some(x => x !== '')) return; if (n >= CH.N) return no('past channel 1000');
    let c = getCh(mem, n), v = g('rx'), used = false; const old = c && { ...c };
    if (v !== null && v !== '') { const f = anyFreq(v); if (!f) return no(`"${v}" is not a frequency between 18 and 1000 MHz`); if (c) { c.tx = c.tx == null ? null : f + c.tx - c.rx; c.rx = f; } else c = { rx: f, tx: null, rt: 0, tt: 0, power: 0, wide: f >= 44600000 && f < 44620000 ? 0 : 1, scan: 1, name: '' }; used = true; }
    if (!c) return no('there is no frequency for this channel');
    v = g('tx'); if (v !== null) { let t = parseTx(v, c.rx); if (t === undefined || t > 0 && !/^[+-]/.test(v)) t = v === '' || /^off$/i.test(v) ? null : /^(same|=|simplex)$/i.test(v) ? c.rx : anyFreq(v) ?? undefined; if (t === undefined) { no(`transmit "${v}" not understood, set to off`); t = null; } c.tx = t; used = true; }
    const o = g('off'), d = (g('dup') ?? '').toLowerCase(); if (o !== null || map.includes('dup') && d) {
      const x = Math.round((parseFloat(String(o ?? '').replace(',', '.')) || 0) * 1e5), s = /^(-|minus|neg)/.test(d) ? -1 : /^(\+|plus|pos)/.test(d) ? 1 : 0; used = true;
      if (d === 'off') c.tx = null; else if (d === 'split') c.tx = parseMhz(o); else if (!x) c.tx = map.includes('tx') ? c.tx : c.rx; else if (s) c.tx = c.rx + s * Math.abs(x); else if (/^[+-]/.test(o)) c.tx = c.rx + x; else { c.tx = null; no(`shift "${o}" has no + or -, transmit set to off`); }
    }
    for (const [k, f, w] of [['tt', anyTone, 'tone'], ['rt', anyTone, 'tone'], ['power', anyPower, 'power'], ['wide', anyWide, 'width']]) { v = g(k); if (v === null || v === '' && k[1] !== 't') continue; const t = f(v); if (t == null) no(`${w} "${v}" doesn't exist on this radio, left out`); else { c[k] = t; used = true; } }
    if ((v = g('scan')) !== null) { c.scan = anyScan(v); used = true; } if ((v = g('name')) !== null) { c.name = plain(v); used = true; }
    if (used) { setCh(mem, n, c); done.push(n); }
  });
  return { done, bad };
}
const POW = ['High', 'Low', 'Medium', 'High'];
/* channels as text that pastes into Excel and back into the table */
const toText = (mem, L) => L.map(n => { const c = getCh(mem, n); return c ? [c.name, mhz(c.rx), txTxt(c), toneTxt(c.tt), toneTxt(c.rt), POW[c.power], c.wide ? 'Wide' : 'Narrow', c.scan ? 'Yes' : 'No'].join('\t') : '\t'.repeat(7); }).join('\n');
