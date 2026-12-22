const L = require('./lib.js');
(async () => {
  const p = await L.open(process.argv[2] || L.PAGE, { dpr: 3, w: 390, h: 844 }); await L.mid(p, { wave: +(process.argv[3] || 65), lvl: 20 });
  const r = await p.evaluate(async () => {
    window.__raf = window.requestAnimationFrame; let stop = false;
    const realRAF = window.requestAnimationFrame; window.requestAnimationFrame = () => 0; await new Promise(r => setTimeout(r, 200));
    G.baseHp = 1e12; const bm = baseMax;
    // crowd
    for (let i = 0; i < 110; i++){ const ks = ['walker','runner','brute','helmet','spitter','bloater','mender','screamer','riot','leaper']; const z = spawnZombie(ks[i % ks.length], { d: 40 + i * 9, off: 0 }); z.hp = z.max = 1e30; }
    const M = {}, wrap = n => { const f = window[n]; };
    const T = (fn, n) => { const t = performance.now(); for (let i = 0; i < n; i++) fn(); return +((performance.now() - t) / n).toFixed(3); };
    M.update = T(() => { G.baseHp = 1e12; update(16); }, 200);
    const cv2 = document.getElementById('cv'), flush = () => cv2.getContext('2d').getImageData(0, 0, 1, 1);
    M.render = T(() => { render(); flush(); }, 60);
    M.syncHud = T(() => UI.syncHud(), 200);
    M.z = G.zombies.length; M.fx = G.fx.length; M.theme = G.theme; M.cv = cv2.width + 'x' + cv2.height;
    for (const n of ['drawBases','drawShots','drawFx','drawPops','drawWeather','drawNight','drawLights','drawPlayer','drawGarrison','drawBaseHp']) { const f = eval(n); M[n] = T(() => { f(); }, 40); }
    M.zombies = T(() => { for (const z of G.zombies) drawZombie(z); }, 40); M.zhp = T(() => { for (const z of G.zombies) drawZombieHp(z); }, 40);
    M.soldiers = T(() => { for (const t of TW) t.T.big ? drawTank(t) : drawSoldier(t); }, 40); M.badges = T(() => { for (const t of TW) drawBadge(t, t.x, t.y + 13); }, 40);
    M.towers = T(() => { for (const t of TW) updateTower(t, 16, 1); }, 100); M.zup = T(() => { for (const z of G.zombies) updateZombie(z, 0.0001); }, 100);
    const t0 = performance.now(); buildStatic(G.theme); staticCv.getContext('2d').getImageData(0,0,1,1); M.buildStatic = +(performance.now() - t0).toFixed(1);
    return M;
  });
  console.log(JSON.stringify(r)); if (p.errs.length) console.log(p.errs.slice(0,3)); await p.done();
})();
