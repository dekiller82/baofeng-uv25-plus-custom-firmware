// Clicks through the built page in a real Chrome/Edge (headless). Usage: node test/ui.mjs <chrome> <scenario> <outdir> [file.kdhx]
import { spawn } from 'child_process'; import fs from 'fs'; import os from 'os'; import path from 'path'; import { pathToFileURL, fileURLToPath } from 'url'; import assert from 'assert';
const [,, exe, what, out, extra] = process.argv, dir = fs.mkdtempSync(path.join(os.tmpdir(), 'fl-')), page = pathToFileURL(fileURLToPath(new URL('../UV-25-Plus-flasher.html', import.meta.url))).href;
const ch = spawn(exe, ['--headless=new', '--remote-debugging-port=0', '--user-data-dir=' + dir, '--no-first-run', '--hide-scrollbars', 'about:blank'], { stdio: ['ignore', 'ignore', 'pipe'] });
const ws0 = await new Promise(r => { let s = ''; ch.stderr.on('data', d => { s += d; const m = s.match(/ws:\/\/\S+/); m && r(m[0]); }); });
const list = await (await fetch(`http://${new URL(ws0).host}/json`)).json(), ws = new WebSocket(list.find(t => t.type === 'page').webSocketDebuggerUrl);
await new Promise(r => ws.onopen = r); let id = 0; const pend = {}, errs = [];
ws.onmessage = m => { m = JSON.parse(m.data); if (m.id) { pend[m.id](m.result ?? m); delete pend[m.id]; } else if (m.method === 'Runtime.exceptionThrown') errs.push(m.params.exceptionDetails.exception?.description); else if (m.method === 'Log.entryAdded' && m.params.entry.level === 'error') errs.push(m.params.entry.text); };
const S = (method, params = {}) => new Promise(r => { pend[++id] = r; ws.send(JSON.stringify({ id, method, params })); });
const J = async e => { const r = await S('Runtime.evaluate', { expression: e, awaitPromise: true, returnByValue: true, userGesture: true }); if (r.exceptionDetails) throw Error(e + ' -> ' + r.exceptionDetails.exception?.description); return r.result.value; };
const click = s => J(`document.querySelector(${JSON.stringify(s)}).click()`), h1 = () => J(`document.querySelector('#view h1').textContent`);
const until = async (t, ms = 25000) => { const e = Date.now() + ms; while (!(await h1()).includes(t)) { if (Date.now() > e) throw Error(`waited for "${t}", got "${await h1()}"`); await new Promise(r => setTimeout(r, 60)); } };
const size = (w, h, dark) => Promise.all([S('Emulation.setDeviceMetricsOverride', { width: w, height: h, deviceScaleFactor: 1, mobile: false }), S('Emulation.setEmulatedMedia', { features: [{ name: 'prefers-color-scheme', value: dark ? 'dark' : 'light' }] })]);
const shot = async n => { await new Promise(r => setTimeout(r, 700)); assert(await J('document.documentElement.scrollWidth<=innerWidth'), 'sideways scroll ' + n); fs.writeFileSync(path.join(out, n + '.png'), Buffer.from((await S('Page.captureScreenshot')).data, 'base64')); };
await S('Runtime.enable'); await S('Log.enable'); await S('Page.enable'); await size(1280, 800);
await S('Page.navigate', { url: page }); await until('Which firmware');
/* a fake cable in navigator.serial: the page's normal (not practice) route */
const fake = o => J(`window.ports=[];window.asked=[];window.opt=${JSON.stringify(o)};Object.defineProperty(navigator,'serial',{configurable:true,value:{requestPort:async q=>{asked.push(q);if(opt.none)throw new DOMException('x','NotFoundError');const mk=()=>new PracticePort({delay:0,bootAfter:300,...opt});const h={getInfo:()=>({usbVendorId:0x067b,usbProductId:0x2303}),open:async a=>{if(opt.inuse)throw new DOMException('Failed to open serial port.','NetworkError');if(a.baudRate!==115200)throw 1;const p=mk();ports.push(p);await p.open();h.readable=p.readable;h.writable=p.writable},setSignals:async()=>{},close:async()=>{}};return h}}})`);
const got = k => J(`(async()=>{const p=ports[${k}],n=p.got.length,u=new Uint8Array(n*1024);p.got.forEach((b,i)=>u.set(b,i*1024));const f=JSON.parse(document.querySelector('#fw').textContent);const F=x=>Uint8Array.from(atob(f[x].b64),c=>c.charCodeAt(0));for(const x in f){const w=F(x);if(Math.ceil(w.length/1024)===n&&w.every((b,i)=>u[i]===b))return x+':'+p.state}return 'other '+n+':'+p.state})()`);
const pickFile = async f => { const { root } = await S('DOM.getDocument'), { nodeId } = await S('DOM.querySelector', { nodeId: root.nodeId, selector: '#file' }); await S('DOM.setFileInputFiles', { nodeId, files: [path.resolve(f)] }); await new Promise(r => setTimeout(r, 700)); };
const T = {
  async v10() { await shot('1-firmware'); await click('[value=v10]'); await fake({ delay: 12 }); await click('#next'); await shot('2-cable'); await click('#pick'); await until('flash mode'); assert.deepEqual(await J('asked[0].filters.length'), 4); await shot('3-mode'); await click('#go'); await until('Looking'); await until('Flashing'); await new Promise(r => setTimeout(r, 500)); await shot('4-flash'); await until('is flashed'); assert.equal(await got(0), 'v10:3'); await shot('5-done'); },
  async v11() { await size(1280, 800, 1); await click('[value=v11]'); await shot('d1-firmware'); await fake({}); await click('#next'); await click('#pick'); await click('#go'); await until('install the apps'); assert.equal(await got(0), 'v11a:3'); await shot('d2-installer'); await click('#no'); await shot('d3-help'); await click('#ok'); await until('flash mode'); await shot('d4-mode'); await click('#go'); await until('is flashed'); assert.equal(await got(1), 'v11b:3'); },
  async part2() { await click('[value=v11]'); await fake({}); await click('#next'); await click('#pick'); await click('#skip'); assert(await J(`document.querySelector('.lead').textContent.includes('Part 2')`)); assert(!await J(`!!document.querySelector('#skip')`)); await click('#go'); await until('is flashed'); assert.equal(await got(0), 'v11b:3'); },
  async phone() { await size(390, 844); await shot('m1'); await click('[value=v10]'); await click('#practice'); await shot('m2'); await click('#pick'); await shot('m3'); await J('window.practice={delay:0,bootAfter:200}'); await click('#go'); await until('practice run'); await shot('m4'); await click('#more'); assert(await J(`document.querySelector('#demo').hidden`)); await size(720, 900); await shot('t1'); },
  async faults() { await click('[value=v10]');
    await fake({ inuse: 1 }); await click('#next'); await click('#pick'); await click('#go'); await until('in use'); await shot('f1-inuse');
    await fake({ fault: { dead: 30 } }); await click('#other'); await click('#pick'); await click('#go'); await until('Flashing stopped'); await shot('f2-stopped');
    await J('opt={}'); await click('#again'); await click('#go'); await until('is flashed'); assert.equal(await got(1), 'v10:3');
    await click('#more'); await fake({ fault: { fatal: 5 } }); await click('#next'); await click('#go'); await until('Flashing stopped');
    await fake({ bootAfter: 1e9 }); await click('#other'); await click('#pick'); await click('#go'); await until('Looking'); await shot('f3-looking'); await click('#stop'); await until('flash mode');
    await J(`document.querySelector('#cn button').click()`); await J('opt.none=1'); await click('#pick'); assert(await J(`document.querySelector('#msg').textContent.includes('No cable chosen')`));
    await J(`Object.defineProperty(navigator,'serial',{configurable:true,value:undefined});delete Navigator.prototype.serial;delete navigator.serial`); await click('#back'); await click('#next'); await until('Chrome or Edge'); await shot('f4-browser');
  },
  async files() {
    const fs_ = extra.split(';'); const st = () => J(`[document.querySelector('#fname').textContent,document.querySelector('#fmsg').textContent,document.querySelector('#next').disabled]`);
    for (const f of fs_) { await pickFile(f); console.log(path.basename(f), JSON.stringify(await st())); }
    await pickFile(fs_[0]); await shot('g1-file'); await fake({}); await click('#next'); await click('#pick'); await click('#go'); await until('is flashed'); assert.equal(await got(0), 'other 103:3');
  },
};
let bad = 0; try { await T[what](); assert.deepEqual(errs, []); console.log('ok   ' + what); } catch (e) { bad = 1; console.log('FAIL ' + what, e.message, errs); await shot('fail-' + what).catch(() => {}); }
ch.kill(); await new Promise(r => setTimeout(r, 400)); try { fs.rmSync(dir, { recursive: true, force: true }); } catch {} process.exit(bad);
