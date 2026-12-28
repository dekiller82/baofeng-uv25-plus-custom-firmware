/* The live spectrum in the navigation. The peak sits on the part of the page you are in, or on the one you point at. */
const scope = (() => {
  const c = document.querySelector('#scope'), g = c.getContext('2d'), calm = matchMedia('(prefers-reduced-motion:reduce)'), N = 420, old = new Float32Array(N), sig = Array.from({ length: 9 }, () => ({ x: Math.random(), h: .1 + Math.random() * .3, w: .003 + Math.random() * .006, p: Math.random() * 9, s: .3 + Math.random() }));
  let x = .125, to = .125, held = false, t = 0, W = 0, H = 0, last = 0;
  const size = () => { const d = Math.min(devicePixelRatio || 1, 2), r = c.getBoundingClientRect(); W = r.width; H = r.height; c.width = W * d; c.height = H * d; g.setTransform(d, 0, 0, d, 0, 0); };
  function draw(dt) {
    t += dt; x += (to - x) * (calm.matches ? 1 : Math.min(1, dt * 7)); g.clearRect(0, 0, W, H); if (!W || !H) return;
    for (let i = 0; i < N; i++) { const u = i / (N - 1); let v = .05 + Math.random() * .055 + .02 * Math.sin(u * 23 + t * .6); for (const s of sig) v += Math.max(0, Math.sin(t * s.s + s.p)) * s.h * Math.exp(-(((u - s.x) / s.w) ** 2)); const q = Math.abs(u - x) / (H > 160 ? .011 : .008); v += (.8 + .05 * Math.sin(t * 9)) / (1 + q ** 2.2); old[i] += (v - old[i]) * (calm.matches ? 1 : v > old[i] ? .5 : .12); }
    const low = H * .985, top = H * .92, line = () => { g.beginPath(); for (let i = 0; i < N; i++) { const X = i / (N - 1) * W, Y = low - old[i] * top; i ? g.lineTo(X, Y) : g.moveTo(X, Y); } };
    const k = g.createLinearGradient(0, 0, W, 0), a = Math.max(0, Math.min(1, x)), st = (p, col) => k.addColorStop(Math.max(0, Math.min(1, p)), col); st(0, '#7db4ff'); st(a - .035, '#7db4ff'); st(a, '#ffe14a'); st(a + .035, '#7db4ff'); st(1, '#7db4ff');
    line(); g.lineTo(W, H); g.lineTo(0, H); g.closePath(); g.globalAlpha = .2; g.fillStyle = k; g.fill(); g.globalAlpha = 1; line(); g.strokeStyle = k; g.lineWidth = 2; g.lineJoin = 'round'; g.stroke();
  }
  new ResizeObserver(() => { size(); draw(0); }).observe(c);
  const loop = n => { requestAnimationFrame(loop); if (document.hidden || calm.matches || n - last < (scope.slow ? 120 : 30)) return; const dt = Math.min(.1, (n - last) / 1000); last = n; if (!held && scope.roam) to = .125 + .25 * (Math.floor(n / 2600) % 4); draw(dt); };
  requestAnimationFrame(loop);
  return { roam: false, slow: false, tune(p, h = false) { to = p; held = h; if (calm.matches) { for (let i = 0; i < 3; i++) draw(.1); } } };
})();
