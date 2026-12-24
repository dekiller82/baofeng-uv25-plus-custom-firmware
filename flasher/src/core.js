/* KDH bootloader protocol, as used by Baofeng Bootloader Pro.
   Packet: AA cmd arg lenH lenL data crcH crcL EF, CRC-16/CCITT (0x1021, start 0) over cmd..data. 115200 8N1, DTR+RTS on. */
const CMD = { HELLO: 0x01, DATA: 0x03, COUNT: 0x04, END: 0x45 }, ACK = 0x06, BLOCK = 1024;
const RADIO_ERR = {
  0xe1: 'The radio refused the connection.',
  0xe2: 'The data arrived damaged.',
  0xe3: 'The radio reported a wrong address.',
  0xe4: 'The radio could not write its memory.',
  0xe5: 'The radio did not expect this command.',
};
class FlashError extends Error { constructor(kind, msg) { super(msg); this.kind = kind; } }
const sleep = ms => new Promise(r => setTimeout(r, ms));

function crc16(d, a = 0, b = d.length) {
  let c = 0;
  for (let i = a; i < b; i++) { c ^= d[i] << 8; for (let k = 0; k < 8; k++) c = (c & 0x8000 ? c << 1 ^ 0x1021 : c << 1) & 0xffff; }
  return c;
}
function packet(cmd, arg, data = []) {
  const n = data.length, p = new Uint8Array(n + 8);
  p.set([0xaa, cmd, arg, n >> 8, n & 255]); p.set(data, 5);
  const c = crc16(p, 1, 5 + n); p.set([c >> 8, c & 255, 0xef], 5 + n);
  return p;
}
/* First valid reply in the buffer, skipping noise. Returns {cmd,arg,used} or null. */
function parseReply(b) {
  for (let i = 0; i < b.length; i++) {
    if (b[i] !== 0xaa || i + 8 > b.length) continue;
    const n = b[i + 3] << 8 | b[i + 4], e = i + 5 + n;
    if (n > 64 || e + 3 > b.length || b[e + 2] !== 0xef) continue;
    const f = Uint8Array.from(b.slice(i, e + 3));
    if (crc16(f, 1, 5 + n) === (f[5 + n] << 8 | f[6 + n])) return { cmd: f[1], arg: f[2], used: e + 3 };
  }
  return null;
}

class Link {
  constructor(port, log = () => {}) { this.port = port; this.log = log; this.rx = []; this.wake = null; this.lost = false; }
  async open() {
    try { await this.port.open({ baudRate: 115200, dataBits: 8, stopBits: 1, parity: 'none', flowControl: 'none', bufferSize: 4096 }); }
    catch (e) { throw new FlashError('open', e.message); }
    this.running = true; this.pump = this.readLoop();
    try { await this.port.setSignals({ dataTerminalReady: true, requestToSend: true }); } catch (e) { this.log('setSignals: ' + e.message); }
    this.writer = this.port.writable.getWriter();
    await sleep(100);
  }
  async readLoop() {
    /* noise while the cable is being plugged in ends a reader; the port then offers a new one */
    while (this.running && this.port.readable) {
      const r = this.reader = this.port.readable.getReader();
      try { for (;;) { const { value, done } = await r.read(); if (done) break; for (const x of value) this.rx.push(x); this.wake?.(); } }
      catch (e) { this.log('line: ' + e.name); if (e.name === 'NetworkError') this.lost = true; }
      finally { r.releaseLock(); }
      if (this.lost) break;
      await sleep(1);
    }
    if (this.running) this.lost = true;
    this.wake?.();
  }
  async reply(ms) {
    const end = performance.now() + ms;
    for (;;) {
      const p = parseReply(this.rx);
      if (p) { this.rx.splice(0, p.used); return p; }
      if (this.lost) throw new FlashError('lost', 'The cable was disconnected.');
      const left = end - performance.now();
      if (left <= 0) return null;
      await new Promise(r => { const t = setTimeout(r, left); this.wake = () => { clearTimeout(t); r(); }; });
      this.wake = null;
    }
  }
  async write(p) { try { await this.writer.write(p); } catch (e) { throw new FlashError('lost', 'The cable was disconnected.'); } }
  /* One command. Same rules as Baofeng's tool: 2 s to answer, 5 repeats. */
  async command(cmd, arg, data, tries = 6, ms = 2000) {
    const p = packet(cmd, arg, data);
    for (let t = 0; t < tries; t++) {
      this.rx.length = 0;
      await this.write(p);
      const end = performance.now() + ms; let a;
      do a = await this.reply(Math.max(0, end - performance.now())); /* skip late answers to an earlier command */
      while (a && a.cmd !== cmd && !RADIO_ERR[a.cmd] && !RADIO_ERR[a.arg]);
      if (a && a.cmd === cmd && a.arg === ACK) {
        if (t) { await sleep(150); this.rx.length = 0; } /* a late second answer must not count for the next block */
        return true;
      }
      const err = a && (RADIO_ERR[a.cmd] ? a.cmd : RADIO_ERR[a.arg] ? a.arg : 0);
      this.log(`cmd ${cmd} arg ${arg}: ${a ? `answer ${a.cmd.toString(16)}/${a.arg.toString(16)}` : 'no answer'}, try ${t + 1}`);
      if (err && err !== 0xe2) throw new FlashError('radio', RADIO_ERR[err]);
    }
    return false;
  }
  async close() {
    this.running = false;
    try { await this.reader?.cancel(); } catch {}
    try { await this.pump; } catch {}
    try { this.writer?.releaseLock(); } catch {}
    try { await this.port.close(); } catch {}
  }
}

/* Waits for a radio in flash mode, then writes the file. on(state, 0..1) reports 'wait', 'write' and 'end'. */
async function flash(port, fw, { on = () => {}, log = () => {}, stop = () => false, wait = 120000 } = {}) {
  const total = Math.ceil(fw.length / BLOCK), link = new Link(port, log);
  if (!total || total > 255) throw new FlashError('file', 'Wrong file size.');
  await link.open();
  try {
    const hello = new TextEncoder().encode('BOOTLOADER'), end = performance.now() + wait;
    on('wait', 0);
    while (!await link.command(CMD.HELLO, 0, hello, 1, 1000)) {
      if (stop()) throw new FlashError('stop', 'Stopped.');
      if (performance.now() > end) throw new FlashError('silent', 'The radio did not answer.');
    }
    log('radio found'); on('write', 0);
    if (!await link.command(CMD.COUNT, 0, [total])) throw new FlashError('mute', 'The radio stopped answering.');
    for (let i = 0; i < total; i++) {
      const b = new Uint8Array(BLOCK); b.set(fw.subarray(i * BLOCK, (i + 1) * BLOCK));
      if (!await link.command(CMD.DATA, i, b)) throw new FlashError('mute', `The radio stopped answering at block ${i + 1} of ${total}.`);
      on('write', (i + 1) / total);
    }
    on('end', 1);
    /* every block is confirmed by now. A UV-25 Plus restarts on this command without answering, so silence is fine; an error is not */
    link.rx.length = 0; await link.write(packet(CMD.END, 0));
    const a = await link.reply(2000), err = a && (RADIO_ERR[a.cmd] || RADIO_ERR[a.arg]);
    if (err) throw new FlashError('radio', err);
    log(a ? 'radio confirmed the end' : 'no answer to the end command: radio restarted');
    log('done');
  } finally { await link.close(); }
}

/* .kdhx blocks are lightly scrambled; needed only to recognise which radio a file is for */
function unscramble(d) {
  const o = Uint8Array.from(d), N = Math.ceil(d.length / BLOCK), K = { 1: 'KDHT', 2: 'RBGI' };
  for (let n = 2; n < N - 2; n++) {
    const k = K[n % 3]; if (!k) continue;
    for (let i = n * BLOCK; i < (n + 1) * BLOCK; i++) { const c = o[i], q = k.charCodeAt(i % 4); if (c && c !== 255 && c !== q && c !== (q ^ 255)) o[i] = c ^ q; }
  }
  return o;
}
function inspect(d) {
  if (d.length < 65536 || d.length > 126976) return 'This file has the wrong size for a UV-25 Plus.';
  const v = new DataView(d.buffer, d.byteOffset, 8), sp = v.getUint32(0, true), pc = v.getUint32(4, true);
  if (sp <= 0x20000000 || sp > 0x20008000 || pc < 0x08001000 || pc >= 0x08001000 + d.length) return 'This is not a radio firmware file.';
  let s = ''; const u = unscramble(d); for (let i = 0; i < u.length; i += 4096) s += String.fromCharCode(...u.subarray(i, i + 4096));
  return s.includes('UV25PRO') ? '' : 'This firmware is not made for the UV-25 Plus.';
}

/* A pretend radio for the practice run. fault: {nak, drop, fatal, dead} by block number */
class PracticePort {
  constructor({ delay = 60, bootAfter = 2500, fault = {} } = {}) { Object.assign(this, { delay, fault }); this.boot = performance.now() + bootAfter; this.got = []; this.state = 0; this.seen = {}; }
  getInfo() { return {}; }
  async open() {
    this.buf = [];
    this.readable = new ReadableStream({ start: c => { this.out = c; } });
    this.writable = new WritableStream({ write: async b => { this.buf.push(...b); await this.eat(); } });
  }
  async setSignals() {}
  async close() { this.readable = this.writable = null; }
  say(c, a) { try { this.out.enqueue(packet(c, a)); } catch {} }
  async eat() {
    while (this.buf.length >= 8) {
      const n = this.buf[3] << 8 | this.buf[4]; if (this.buf.length < n + 8) return;
      const p = Uint8Array.from(this.buf.splice(0, n + 8)), [, c, a] = p, d = p.subarray(5, 5 + n);
      if (performance.now() < this.boot) continue;
      await sleep(this.delay);
      const ok = crc16(p, 1, 5 + n) === (p[5 + n] << 8 | p[6 + n]), first = !this.seen[a];
      if (!ok) this.say(0xe2, 0);
      else if (c === CMD.HELLO) { this.state = 1; this.say(c, ACK); }
      else if (c === CMD.COUNT && this.state === 1) { this.total = d[0]; this.state = 2; this.say(c, ACK); }
      else if (c === CMD.DATA && this.state === 2) {
        this.seen[a] = 1;
        if (this.fault.dead <= a) continue;
        if (this.fault.fatal === a) { this.say(0xe4, 0); continue; }
        if (this.fault.nak === a && first) { this.say(0xe2, 0); continue; }
        this.got[a] = d.slice();
        if (this.fault.drop === a && first) continue;
        this.say(c, ACK);
      } else if (c === CMD.END && this.state === 2) { this.state = 3; if (this.fault.endError) this.say(0xe4, 0); this.boot = 1e12; /* restarts without answering, like the real radio */ }
      else this.say(0xe5, 0);
    }
  }
}
