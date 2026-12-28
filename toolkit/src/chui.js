/* channel editor */
const chan = (() => {
  const $ = (s, r = document) => r.querySelector(s), $$ = (s, r = document) => [...r.querySelectorAll(s)], esc = s => String(s).replace(/[&<>"]/g, c => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' })[c]);
  let img = null, base = null, zone = 0, undo = [], sel = new Set(), clip = [], dirty = false, busy = false, last = -1, all = null, fresh = new Set();
  const blank = () => ({ mem: new Uint8Array(0x8000).fill(255), names: new Uint8Array(0x1000).fill(255) }), copy = x => ({ mem: x.mem.slice(), names: x.names.slice() });
  const say = (t, k = '') => { const m = $('#cmsg'); m.textContent = t; m.className = 'cmsg ' + k; };
  const change = f => { undo.push({ img: copy(img), dirty }); if (undo.length > 40) undo.shift(); f(); dirty = true; setTimeout(draw); };      /* later, so the next field has the focus by then */
  const count = z => { let n = 0; for (let i = 0; i < 100; i++) if (img.mem[(z * 100 + i) * 32] !== 255) n++; return n; };
  const changed = () => { if (!img) return 0; let n = 0; for (let i = 0; i < 1000; i++) if (!base || !same(img.mem.subarray(i * 32, i * 32 + 32), base.mem.subarray(i * 32, i * 32 + 32))) n += base ? 1 : +(img.mem[i * 32] !== 255); for (let z = 0; z < 10; z++) if (base && zoneName(img.names, z) !== zoneName(base.names, z)) n++; return n; };
  const save = (name, data, type) => { const a = document.createElement('a'); a.href = URL.createObjectURL(new Blob([data], { type })); a.download = name; document.body.append(a); a.click(); a.remove(); setTimeout(() => URL.revokeObjectURL(a.href), 9e3); };
  const stamp = () => { const d = new Date(), p = x => String(x).padStart(2, '0'); return `${d.getFullYear()}-${p(d.getMonth() + 1)}-${p(d.getDate())}_${p(d.getHours())}${p(d.getMinutes())}${p(d.getSeconds())}`; };
  const b64 = u => { let s = ''; for (let i = 0; i < u.length; i += 4096) s += String.fromCharCode(...u.subarray(i, i + 4096)); return btoa(s); }, ub = s => Uint8Array.from(atob(s), c => c.charCodeAt(0));
  const backup = (x, tag = '') => save(`UV-25-Plus_backup${tag}_${stamp()}.json`, JSON.stringify({ format: 'uv25plus-channels', version: 1, saved: new Date().toISOString(), channels: b64(x.mem), names: b64(x.names) }), 'application/json');
  const F = [['name', 'Name'], ['rx', 'Receive'], ['tx', 'Transmit'], ['tt', 'Tone sent'], ['rt', 'Tone needed'], ['power', 'Power'], ['wide', 'Width'], ['scan', 'Scan']];

  function row(n) {
    const c = getCh(img.mem, n), v = c && { name: c.name, rx: mhz(c.rx), tx: txTxt(c), tt: toneTxt(c.tt), rt: toneTxt(c.rt) }, t = (k, w, x = '') => `<td><input data-k="${k}" value="${esc(v ? v[k] : '')}" aria-label="${F.find(f => f[0] === k)[1]} ${n + 1}" ${x}></td>`, s = (k, o) => `<td>${c ? `<select data-k="${k}" aria-label="${k} ${n + 1}">${o.map(([q, l]) => `<option value="${q}"${c[k] === q || k === 'power' && c[k] === 3 && !q ? ' selected' : ''}>${l}</option>`).join('')}</select>` : ''}</td>`;
    return `<tr data-n="${n}" class="${c ? '' : 'empty'}${sel.has(n) ? ' sel' : ''}${fresh.has(n) ? ' new' : ''}"><td class="no"><label><input type="checkbox" ${sel.has(n) ? 'checked' : ''} aria-label="Select ${n + 1}"><span>${n % 100 + 1}</span></label></td>${t('name', 0, 'maxlength="12"')}${t('rx', 0, `inputmode="decimal" placeholder="${c ? '' : 'MHz'}"`)}${t('tx', 0, 'list="l-tx"')}${t('tt', 0, 'list="l-tone"')}${t('rt', 0, 'list="l-tone"')}${s('power', [[0, 'High'], [2, 'Medium'], [1, 'Low']])}${s('wide', [[1, 'Wide'], [0, 'Narrow']])}<td>${c ? `<input type="checkbox" data-k="scan" ${c.scan ? 'checked' : ''} aria-label="Scan ${n + 1}">` : ''}</td></tr>`;
  }
  function draw() {
    $('#c-empty').hidden = !!img; $('#c-edit').hidden = !img; for (const id of ['write', 'backup', 'csv']) $('#c-' + id).disabled = busy || !img; $('#c-read').disabled = $('#c-open').disabled = busy; $('#c-undo').disabled = busy || !undo.length; $('#c-edit').inert = busy;
    if (!img) return;
    $('#zones').innerHTML = Array.from({ length: 10 }, (_, z) => `<button role="tab" data-z="${z}" aria-selected="${z === zone}"><b>${esc(zoneName(img.names, z) || 'Zone ' + (z + 1))}</b><small>${count(z)} of 100</small></button>`).join('');
    const zn = $('#zname'); if (document.activeElement !== zn) zn.value = zoneName(img.names, zone);
    const box = $('#rows'), f = document.activeElement?.closest?.('#rows tr'), k = document.activeElement?.dataset?.k, y = $('#c-tbl').scrollTop;
    box.innerHTML = Array.from({ length: 100 }, (_, i) => row(zone * 100 + i)).join(''); if (f && k) $(`tr[data-n="${f.dataset.n}"] [data-k="${k}"]`, box)?.focus({ preventScroll: true }); if (k && document.activeElement.type === 'text') document.activeElement.select(); $('#c-tbl').scrollTop = y; fresh.clear(); bar();
    const n = changed(); $('#c-n').textContent = n ? (base ? `${n} ${n === 1 ? 'change' : 'changes'} not on the radio` : `${n} channels, not read from a radio`) : base ? 'Same as on the radio' : 'Empty table';
  }
  const bar = () => { const n = sel.size; $('#c-sel').textContent = n ? `${n} selected` : 'Tick channels to edit them together'; for (const id of ['copy', 'del', 'up', 'down']) $('#c-' + id).disabled = !n; $('#c-paste').disabled = !clip.length || !n; $('#c-paste').textContent = clip.length ? `Paste ${clip.length}` : 'Paste'; };
  function edit(e) {
    const tr = e.target.closest('tr'), k = e.target.dataset.k; if (!tr || !k) return; const n = +tr.dataset.n, v = e.target.value; let c = getCh(img.mem, n);
    const no = t => { say(`Channel ${n % 100 + 1}: ${t}`, 'bad'); e.target.setAttribute('aria-invalid', 'true'); };
    if (!c && k !== 'rx') { if (!v.trim()) return; e.target.value = ''; return say(`Channel ${n % 100 + 1} is empty. Type a receive frequency first.`, 'bad'); }
    if (k === 'rx') {
      if (!v.trim()) { if (c) change(() => setCh(img.mem, n, null)); return; } const f = parseMhz(v); if (!f) return no('that is not a frequency between 18 and 1000 MHz.');
      if (c) { const d = c.tx == null ? null : c.tx - c.rx; c.tx = d == null ? null : f + d; c.rx = f; } else c = { rx: f, tx: null, rt: 0, tt: 0, power: 0, wide: f >= 44600000 && f < 44620000 ? 0 : 1, scan: 1, name: '' };
    } else if (k === 'tx') { const f = parseTx(v, c.rx); if (f === undefined) return no('use Off, Same, a shift like -0.6, or a frequency.'); c.tx = f; }
    else if (k === 'tt' || k === 'rt') { const t = parseTone(v); if (t == null) return no('the radio has no such tone. Use for example 88.5 or D023N.'); c[k] = t; }
    else if (k === 'name') c.name = plain(v); else if (k === 'scan') c.scan = +e.target.checked; else c[k] = +v;
    say(''); change(() => setCh(img.mem, n, c));
  }
  /* pasted tables */
  const place = n => `zone ${Math.floor(n / 100) + 1}, channel ${n % 100 + 1}`;
  function fill(R, map, start) {
    const t = img.mem.slice(), over = R.filter((r, i) => start + i < 1000 && r.some(Boolean) && t[(start + i) * 32] !== 255).length, { done, bad } = applyTable(t, R, map, start);
    if (!done.length) { say('Nothing could be used. ' + bad.slice(0, 2).join('. ') + '.', 'bad'); return false; }
    change(() => { img.mem = t; fresh = new Set(done); }); zone = Math.floor(done[0] / 100);
    const off = done.filter(n => getCh(img.mem, n).tx == null).length;
    say(`${done.length} ${done.length === 1 ? 'channel' : 'channels'} filled, from ${place(done[0])}${done.at(-1) - done[0] ? ' to ' + place(done.at(-1)) : ''}.${over ? ` ${over} already existed. Undo brings them back.` : ''}${off && map.includes('rx') ? ` Transmit is off on ${off}.` : ''}${bad.length ? ` ${bad.length} remarks: ${bad.slice(0, 3).join('. ')}${bad.length > 3 ? ' and more' : ''}.` : ''}`, bad.length ? 'bad' : 'good'); return true;
  }
  let raw_ = null, pmap = [];
  function importer(text = '', start = null) {
    if (!img) { img = blank(); draw(); } const d = $('#c-paste-d'); let n = start; if (n == null) { n = sel.size ? slots()[0] : -1; if (n < 0) { n = zone * 100; while (n < zone * 100 + 99 && img.mem[n * 32] !== 255) n++; } }
    $('#p-zone').value = Math.floor(n / 100) + 1; $('#p-ch').value = n % 100 + 1; $('#p-text').value = text; $('#p-in').hidden = false; $('#p-map').hidden = true; if (!d.open) d.showModal(); if (text.trim()) mapping(); else $('#p-text').focus();
  }
  function mapping() {
    raw_ = splitTable($('#p-text').value); if (!raw_.some(r => r.some(Boolean))) return; const q = guess(raw_); pmap = q.map; $('#p-head').checked = q.head; $('#p-in').hidden = true; $('#p-map').hidden = false; preview();
  }
  const body = () => $('#p-head').checked ? raw_.slice(1) : raw_, first = () => (Math.min(10, Math.max(1, +$('#p-zone').value || 1)) - 1) * 100 + Math.min(100, Math.max(1, +$('#p-ch').value || 1)) - 1;
  function preview() {
    $('#p-tab').innerHTML = `<thead><tr>${pmap.map((k, i) => `<th><select data-i="${i}" aria-label="Column ${i + 1}">${FIELDS.map(([v, l]) => `<option value="${v}"${v === k ? ' selected' : ''}>${l}</option>`).join('')}</select></th>`).join('')}</tr></thead><tbody>${raw_.slice(0, 9).map((r, j) => `<tr class="${!j && $('#p-head').checked ? 'out' : ''}">${pmap.map((k, i) => `<td class="${k ? '' : 'out'}">${esc(r[i] ?? '')}</td>`).join('')}</tr>`).join('')}</tbody>`;
    const n = first(), t = img.mem.slice(), { done, bad } = applyTable(t, body(), pmap, n), over = done.filter(i => img.mem[i * 32] !== 255).length;
    $('#p-sum').textContent = done.length ? `${done.length} of ${body().filter(r => r.some(Boolean)).length} rows can be used.${over ? ` ${over} existing channels change.` : ''}${bad.length ? ' ' + bad[0] + '.' : ''}` : bad[0] ? bad[0] + '.' : 'Choose which column has the receive frequency.'; $('#p-go').disabled = !done.length;
  }
  function onPaste(e) {
    if ($('#v-chan').hidden || busy || document.querySelector('dialog[open]')) return; const text = e.clipboardData?.getData('text/plain') ?? '', x = e.target.closest?.('#rows [data-k]'); if (!text.trim() || !x && /^(INPUT|TEXTAREA)$/.test(e.target.tagName) && e.target.type !== 'checkbox') return;
    const R = splitTable(text); if (x && R.length === 1 && R[0].length === 1) return; e.preventDefault();
    const n = x ? +x.closest('tr').dataset.n : null, head = R[0].map(headOf).filter(Boolean).length > 1 && !R[0].some(c => /\d[.,]\d/.test(c)), o = x ? ORDER.indexOf(x.dataset.k) : 0;
    if (!x || head || R[0].length > ORDER.length - o) return importer(text, n);
    x.blur(); fill(R, ORDER.slice(o, o + Math.max(...R.map(r => r.length))), n);
  }
  function onCopy(e) { if ($('#v-chan').hidden || !sel.size || String(getSelection()) || document.activeElement?.selectionStart !== document.activeElement?.selectionEnd) return; e.preventDefault(); clip = slots().map(raw); e.clipboardData.setData('text/plain', toText(img.mem, slots())); say(`${sel.size} copied, also for Excel.`); bar(); }
  const slots = () => [...sel].sort((a, b) => a - b), raw = n => img.mem.slice(n * 32, n * 32 + 32);
  function move(d) {
    const s = slots(); if (d < 0) { if (s[0] % 100 === 0) return; } else if (s.at(-1) % 100 === 99) return;
    change(() => { for (const n of d < 0 ? s : s.reverse()) { const a = raw(n), b = raw(n + d); img.mem.set(b, n * 32); img.mem.set(a, (n + d) * 32); } sel = new Set(s.map(n => n + d)); });
  }
  const put = list => { /* into empty places of this zone */ const free = []; for (let i = zone * 100; i < zone * 100 + 100; i++) if (img.mem[i * 32] === 255) free.push(i); if (list.length > free.length) { say(`Only ${free.length} empty places in this zone. Pick fewer, or another zone.`, 'bad'); return false; } change(() => list.forEach((c, i) => setCh(img.mem, free[i], c))); say(`${list.length} added to ${zoneName(img.names, zone) || 'zone ' + (zone + 1)}.`, 'good'); return true; };

  function openList() {
    all ??= lists(window.appFile('book.bin'), window.appFile('rep.bin')); const d = $('#c-list'), g = $('#l-group'); if (!g.options.length) g.innerHTML = all.map((x, i) => `<option value="${i}">${esc(x.name)}</option>`).join('');
    const show = () => { const L = all[g.value], q = $('#l-q').value.trim().toLowerCase(); $('#l-items').innerHTML = L.items.map((x, i) => (x.name + ' ' + (x.place || '')).toLowerCase().includes(q) ? `<label><input type="checkbox" value="${i}"><span><b>${esc(x.place || x.name)}</b> ${x.place ? esc(x.name) : ''}</span><span class="f">${mhz(x.rx)}${x.shift ? ' ' + (x.shift > 0 ? '+' : '-') + Math.abs(x.shift) / 1e5 : ''}${x.tt ? ' · ' + toneTxt(x.tt) : ''}</span></label>` : '').join('') || '<p>Nothing found.</p>'; $('#l-tx').checked = false; };
    g.onchange = show; $('#l-q').oninput = show; show(); $('#l-all').onclick = () => { const b = $$('#l-items input'), on = b.some(x => !x.checked); b.forEach(x => x.checked = on); };
    $('#l-add').onclick = () => { const L = all[g.value], tx = $('#l-tx').checked, p = $$('#l-items input:checked').map(x => L.items[x.value]); if (p.length && put(p.map(x => ({ rx: x.rx, tx: tx && !AIR(x.rx) ? x.rx + x.shift : null, rt: 0, tt: x.tt, power: 0, wide: x.rx >= 44600000 && x.rx < 44620000 ? 0 : 1, scan: 1, name: plain(x.name) })))) d.close(); else if (p.length) d.close(); }; d.showModal();
  }
  async function openFile(f) {
    if (!f) return; try {
      const t = await f.text(); let nw, msg;
      if (/^\s*\{/.test(t)) { const j = JSON.parse(t); if (j.format !== 'uv25plus-channels') throw new Error('This is not a backup from this page.'); nw = { mem: ub(j.channels), names: ub(j.names) }; if (nw.mem.length !== 0x8000 || nw.names.length !== 0x1000) throw new Error('This backup is damaged.'); msg = 'Backup opened.'; }
      else if (!/^\ufeff?"?location"?[,]/i.test(t) || !/frequency/i.test(t.split('\n')[0])) return importer(t);
      else { const { list, bad } = fromCsv(t); if (!list.length) throw new Error('There are no usable channels in this file.'); nw = img ? copy(img) : blank(); for (const [i, c] of list) setCh(nw.mem, i, c); msg = `${list.length} channels from the CSV.` + (bad.length ? ` ${bad.length} remarks: ${bad.slice(0, 3).join('. ')}${bad.length > 3 ? ' and more' : ''}.` : ''); }
      if (img) change(() => { img = nw; }); else { img = nw; dirty = true; draw(); } sel.clear(); draw(); say(msg + ' Nothing is on the radio yet.', 'good');
    } catch (e) { say(e instanceof SyntaxError ? 'This file is damaged.' : e.message, 'bad'); }
  }
  const HELP = { silent: 'The radio didn\'t answer. Switch it off and on, push the plug in firmly, wait for the main screen and try again.', open: 'The cable is in use. Close CHIRP or other radio software and try again.', lost: 'The cable was disconnected. Switch the radio off and on, then try again.', mute: 'The radio stopped answering. Switch it off and on, then try again.', half: 'A block could not be written correctly. Switch the radio off and on and write again. Your backup is in your downloads.' };
  async function talk(f) {
    const port = await window.getPort(say); if (!port) return; busy = true; draw(); const p = $('#c-prog'); p.hidden = false; p.value = 0; let wrote = false;
    try { return await f(port, { log: window.addLog, on: (s, v) => { p.value = v; if (s === 'write') wrote = true; say(s === 'read' ? 'Reading the radio. Keep the cable in.' : 'Writing and checking. Keep the cable in.'); } }); }
    catch (e) { window.addLog(`${e.kind || e.name}: ${e.message}`); say((HELP[e.kind] || e.message) + (wrote && e.kind !== 'half' ? ' Part of the channels was already written, so write again.' : ''), 'bad'); }
    finally { busy = false; p.hidden = true; draw(); }
  }
  async function read() {
    if (dirty && img && !confirm('Reading replaces the channels in this table. Changes that are not on the radio are lost. Continue?')) return;
    const r = await talk(readRadio); if (!r) return; img = r; base = copy(r); undo = []; dirty = false; sel.clear(); draw(); say('Read. The radio restarts. Save a backup before you change anything.', 'good');
  }
  async function write() {
    if (base && !changed()) return say('Nothing to write. The table is the same as the radio.');
    if (!confirm(base ? 'Write your changes to the radio? It is read first, and a backup is downloaded.' : 'This table did not come from this radio. Writing replaces ALL its channels. The radio is read first, and a backup is downloaded. Continue?')) return;
    const r = await talk((p, o) => writeRadio(p, img, base, { ...o, keep: x => backup(x, '_before-writing') })); if (!r) return;
    img = copy(r.img); base = copy(r.img); undo = []; dirty = false; draw(); say(r.n ? 'Written and checked. The radio restarts. Unplug the cable to use it.' : 'The radio already had these channels.', 'good');
  }
  const start = () => {
    $('#l-tone').innerHTML = [...CTCSS.filter(t => t >= 600).map(t => (t / 10).toFixed(1)), ...DCS.map(d => `D${String(d).padStart(3, '0')}N`)].map(x => `<option value="${x}">`).join('');
    $('#c-read').onclick = read; $('#c-read2').onclick = read; $('#c-write').onclick = write; $('#c-open').onclick = $('#c-open2').onclick = () => $('#c-file').click(); $('#c-file').onchange = e => { openFile(e.target.files[0]); e.target.value = ''; };
    $('#c-backup').onclick = () => backup(img); $('#c-csv').onclick = () => save(`UV-25-Plus_CHIRP_${stamp()}.csv`, toCsv(img.mem), 'text/csv'); $('#c-undo').onclick = () => { const u = undo.pop(); if (u) { img = u.img; dirty = u.dirty; draw(); say('Undone.'); } };
    $('#c-import').onclick = $('#c-import2').onclick = () => importer(); $('#p-next').onclick = mapping; $('#p-back').onclick = () => { $('#p-in').hidden = false; $('#p-map').hidden = true; }; $('#p-file').onclick = () => { $('#c-paste-d').close(); $('#c-file').click(); };
    $('#p-text').onpaste = () => setTimeout(mapping); $('#p-head').onchange = $('#p-zone').oninput = $('#p-ch').oninput = preview; $('#p-tab').onchange = e => { const i = +e.target.dataset.i, v = e.target.value; if (v) pmap = pmap.map(k => k === v ? '' : k); pmap[i] = v; preview(); }; $('#p-go').onclick = () => { if (fill(body(), pmap, first())) $('#c-paste-d').close(); };
    document.addEventListener('paste', onPaste); document.addEventListener('copy', onCopy);
    $('#c-new').onclick = () => { img = blank(); draw(); };
    $('#zones').onclick = e => { const b = e.target.closest('button'); if (b) { zone = +b.dataset.z; sel.clear(); last = -1; draw(); $('#c-tbl').scrollTop = 0; } };
    $('#zname').onchange = e => change(() => setZone(img.names, zone, plain(e.target.value)));
    $('#rows').onchange = e => { if (e.target.dataset.k) edit(e); };
    $('#rows').onclick = e => { const x = e.target; if (x.type !== 'checkbox' || x.dataset.k) return; const n = +x.closest('tr').dataset.n; if (e.shiftKey && last >= 0) for (let i = Math.min(n, last); i <= Math.max(n, last); i++) x.checked ? sel.add(i) : sel.delete(i); else x.checked ? sel.add(n) : sel.delete(n); last = n; $$('#rows tr').forEach(t => { const q = sel.has(+t.dataset.n); t.classList.toggle('sel', q); $('.no input', t).checked = q; }); bar(); };
    $('#rows').onkeydown = e => { if (e.key !== 'Enter' && e.key !== 'ArrowDown' && e.key !== 'ArrowUp' || !e.target.dataset.k || e.target.tagName === 'SELECT' || e.target.list && e.key !== 'Enter') return; e.preventDefault(); const k = e.target.dataset.k, n = +e.target.closest('tr').dataset.n + (e.key === 'ArrowUp' ? -1 : 1); e.target.blur(); $(`#rows tr[data-n="${n}"] [data-k="${k}"]`)?.focus(); };
    $('#c-copy').onclick = () => { clip = slots().map(raw); navigator.clipboard?.writeText(toText(img.mem, slots())).catch(() => {}); say(`${clip.length} copied, also for Excel. Tick the first place to paste, also in another zone.`); bar(); };
    $('#c-paste').onclick = () => { const a = slots()[0]; if (a + clip.length > 1000) return say('That runs past the last channel.', 'bad'); const over = clip.filter((_, i) => img.mem[(a + i) * 32] !== 255).length; if (over && !confirm(`This replaces ${over} channels. Continue?`)) return; change(() => clip.forEach((r, i) => img.mem.set(r, (a + i) * 32))); };
    $('#c-del').onclick = () => { const s = slots(); change(() => { s.forEach(n => setCh(img.mem, n, null)); sel.clear(); }); say(`${s.length} deleted. Undo brings them back.`); };
    $('#c-up').onclick = () => move(-1); $('#c-down').onclick = () => move(1); $('#c-add').onclick = openList; $$('dialog [data-close]').forEach(b => b.onclick = () => b.closest('dialog').close());
    addEventListener('beforeunload', e => { if (busy || dirty && changed()) e.preventDefault(); }); draw();
  };
  return { start, busy: () => busy, state: () => ({ img, base, dirty, zone }) };
})();
