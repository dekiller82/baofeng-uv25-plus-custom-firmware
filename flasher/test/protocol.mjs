// Runs the browser code against an independent bootloader simulator (Python, over stdin/stdout) and the built-in practice radio.
import fs from 'fs'; import { spawn } from 'child_process'; import { fileURLToPath } from 'url'; import assert from 'assert';
const here = f => fileURLToPath(new URL(f, import.meta.url));
const C = new Function(fs.readFileSync(here('../src/core.js'), 'utf8') + ';return{flash,packet,parseReply,crc16,inspect,PracticePort,FlashError}')();
const [,, fwPath, mockDir] = process.argv, fw = new Uint8Array(fs.readFileSync(fwPath)), N = Math.ceil(fw.length / 1024);
const want = new Uint8Array(N * 1024); want.set(fw);
class PyPort {
  constructor(opt = {}) { this.opt = opt; }
  async open() {
    this.p = spawn('python', [here('bridge.py'), mockDir, JSON.stringify(this.opt)], { stdio: ['pipe', 'pipe', 'inherit'] });
    const p = this.p; this.readable = new ReadableStream({ start(c) { p.stdout.on('data', d => { for (const b of d) c.enqueue(Uint8Array.of(b)); }); } }); // one byte at a time
    this.writable = new WritableStream({ write: b => new Promise(r => p.stdin.write(b, r)) });
  }
  async setSignals(s) { assert(s.dataTerminalReady && s.requestToSend); }
  async close() { this.p.stdin.end(); await new Promise(r => this.p.on('close', r)); this.readable = this.writable = null; }
}
const run = async (name, port, f) => { let e = null, pct = 0; try { await C.flash(port, fw, { on: (s, x) => { assert(x >= pct || s === 'wait'); pct = x; }, wait: 3000 }); } catch (x) { e = x; } f(e, pct); console.log('ok  ', name, e ? '-> ' + e.kind + ': ' + e.message : ''); };
const same = p => { const g = new Uint8Array(N * 1024); p.got.forEach((b, i) => g.set(b, i * 1024)); assert.deepStrictEqual(Buffer.compare(g, want), 0); };
const out = here('received.bin');
await Promise.all([
  (async () => {
    await run('independent simulator, clean', new PyPort({ out }), e => assert(!e)); assert.equal(Buffer.compare(fs.readFileSync(out), Buffer.from(want)), 0);
    await run('independent simulator, 3 damaged blocks', new PyPort({ out, nak: [0, 51, N - 1] }), e => assert(!e)); assert.equal(Buffer.compare(fs.readFileSync(out), Buffer.from(want)), 0);
    await run('independent simulator, write error', new PyPort({ fatal: 9 }), e => assert.equal(e.kind, 'radio')); fs.unlinkSync(out);
  })(),
  (async () => { const p = new C.PracticePort({ delay: 0, bootAfter: 1500 }); await run('radio enters flash mode later', p, e => assert(!e)); same(p); })(),
  (async () => { const p = new C.PracticePort({ delay: 0, bootAfter: 0, fault: { drop: 7 } }); await run('answer lost once', p, e => assert(!e)); same(p); })(),
  run('radio stops halfway', new C.PracticePort({ delay: 0, bootAfter: 0, fault: { dead: 40 } }), (e, x) => { assert.equal(e.kind, 'mute'); assert(x > .3 && x < .5); }),
  run('error on the last command', new C.PracticePort({ delay: 0, bootAfter: 0, fault: { endError: 1 } }), e => assert.equal(e.kind, 'radio')),
  run('no radio', new C.PracticePort({ bootAfter: 1e9 }), e => assert.equal(e.kind, 'silent')),
]);
{ // noise, split frames, bad CRC
  const a = C.packet(3, 6), bad = Uint8Array.from(a); bad[5] ^= 1;
  assert.equal(C.parseReply([...bad, 0xaa, 0, 0xff, ...a]).cmd, 3); assert.equal(C.parseReply([...bad]), null); assert.equal(C.parseReply([...a].slice(0, 7)), null);
  assert.equal(C.crc16(new TextEncoder().encode('123456789')), 0x31c3); console.log('ok   noise, partial and damaged answers');
  assert.equal(C.inspect(fw), ''); const x = Uint8Array.from(fw); x[3] = 0; assert(C.inspect(x)); assert(C.inspect(new Uint8Array(105400))); assert(C.inspect(fw.subarray(0, 999))); console.log('ok   wrong files refused');
}
process.exit(0);
