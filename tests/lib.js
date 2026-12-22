const { chromium } = require('playwright');
exports.PAGE = require('path').join(__dirname, '..', 'index.html');
exports.open = async (file, o = {}) => {
  const b = await chromium.launch(); const p = await b.newPage({ viewport: { width: o.w || 400, height: o.h || 720 }, deviceScaleFactor: o.dpr || 2, hasTouch: !!o.touch, reducedMotion: o.rm ? 'reduce' : 'no-preference' });
  const errs = []; p.on('pageerror', e => errs.push('PAGEERR ' + e.message + ' ' + (e.stack || '').split('\n')[1])); p.on('console', m => { if (m.type() === 'error' && !/ERR_|Failed to load/.test(m.text())) errs.push('CONSOLE ' + m.text()); });
  await p.route(/fonts\.g/, r => r.abort());
  await p.goto('file://' + file, { waitUntil: 'domcontentloaded' });
  await p.waitForFunction(() => { const l = document.getElementById('loading'); return typeof staticTheme !== 'undefined' && staticTheme && (!l || l.hidden || getComputedStyle(l).visibility === 'hidden' || getComputedStyle(l).display === 'none'); }, null, { timeout: 60000 }).catch(() => errs.push('no ready'));
  if (o.start !== false){ await p.keyboard.press('n'); await p.waitForTimeout(250); await p.keyboard.press('Enter'); await p.waitForTimeout(500); }
  p.errs = errs; p.done = () => b.close(); return p;
};
// a mid-game position: wave, towers, base stages
exports.mid = (p, o = {}) => p.evaluate(o => {
  S.tips = Object.fromEntries(TIPS.map(t => [t.id, 1])); S.best = Math.max(o.wave || 45, o.best || 60); S.coins = o.coins || 5e7; S.wave = o.wave || 45; S.runBest = S.wave; S.medals = 60;
  Object.assign(S.cmd, { look: 3, wire: 4, fortify: 6 }, o.cmd || {});
  if (stageOf(S.wave) !== LAYOUT) setLayout(stageOf(S.wave));
  S.towers = []; syncTowers();
  const order = ['rifle','gunner','medic','grenadier','sniper','flamer','tank','cryo','rifle','gunner'];
  for (const ty of order){ let best = null, bv = -1; for (let r = 0; r < GROWS; r++) for (let c = 0; c < GCOLS; c++) if (canBuild(c, r)){ const v = roadCover(cellX(c), cellY(r), UNITS[ty].range); if (v > bv){ bv = v; best = { c, r }; } } if (best) build(best.c, best.r, ty); }
  S.towers.forEach((t, i) => t.lvl = (o.lvl || 60) + i * 7); syncTowers();
  const B = o.bld || { workshop: 2, tower: 3, shelter: 1, bike: 2 };
  for (const k in B) S.yard.bld[k].lvl = B[k];
  Object.assign(S.yard, { scrap: 340, plates: 22, fast: 31, seen: 1 });
  resetRuntime && resetRuntime();
}, o);
