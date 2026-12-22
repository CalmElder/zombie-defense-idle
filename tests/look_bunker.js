const L = require('./lib.js');
(async () => {
  const p = await L.open(L.PAGE, { dpr: 4 }); let k = 0;
  const cases = [[5, 0, 2], [15, 5, 4], [45, 15, 6], [35, 30, 6], [55, 30, 6, 1], [65, 30, 6, 0, 1], [25, 5, 6], [5, 30, 6, 1]];
  for (const [w, t, n, full, fire] of cases){
    await L.mid(p, { wave: w, bld: full ? { workshop: 3, tower: 3, shelter: 3, bike: 3 } : undefined });
    await p.evaluate(([w, t, n, fire]) => { S.wave = G.wave = w; setTheme(themeFor(w)); S.cmd.fortify = t; S.cmd.look = n; G.baseHp = baseMax(); if (fire) S.cmd.drill = 40; }, [w, t, n, fire]); await p.waitForTimeout(1700);
    if (fire) await p.evaluate(() => { const o = G.zombies.filter(z => !z.dead).slice(0, 6); G.lookAim = [0,1,2,3,4,5].map(i => ({ x: 260, y: 200 + i * 60, t: G.time })); MG.last = G.time; });
    if (fire) await p.waitForTimeout(30);
    const b = await p.evaluate(() => { const r = cv.getBoundingClientRect(); return { x: r.x, y: r.y, u: r.width / W }; });
    await p.screenshot({ path: `shots/bk_${k++}.png`, clip: { x: b.x, y: b.y + 288 * b.u, width: 125 * b.u, height: 135 * b.u } });
  }
  console.log(p.errs.slice(0, 5).join('\n') || 'no errors'); await p.done();
})();
