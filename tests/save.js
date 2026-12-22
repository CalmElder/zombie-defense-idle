const { chromium } = require('playwright');
(async () => {
  const L = require('./lib.js');
  const a = await L.open((process.argv[2] || L.PAGE), { dpr: 1 });
  const sv = await a.evaluate(() => { window.requestAnimationFrame = () => 0; ZDI.sim(3600000, { duty: .4 }); S.tips.old = 1; Store.save(); const k = Object.keys(localStorage); return { k, v: localStorage['zd.idle.v1'], sum: { w: S.wave, best: S.best, c: S.coins, t: S.towers.map(t => [t.type, t.c, t.r, t.lvl]), yard: S.yard, cmd: S.cmd, medals: S.medals } }; });
  await a.done(); console.log('old keys', sv.k, 'bytes', sv.v.length);
  const b = await chromium.launch(), p = await b.newPage({ viewport: { width: 390, height: 844 }, deviceScaleFactor: 2, hasTouch: true, isMobile: true }); const errs = []; p.on('pageerror', e => errs.push(e.message));
  await p.route(/fonts\.g/, r => r.abort()); await p.addInitScript(v => { localStorage['zd.idle.v1'] = v; }, sv.v);
  await p.goto('file://' + L.PAGE); await p.waitForTimeout(3500); await p.screenshot({ path: 'shots/sv_menu.png' });
  await p.tap('#miResume'); await p.waitForTimeout(1200); await p.evaluate(() => $('modal') && $('modal').classList.remove('open'));
  await p.waitForTimeout(1500); await p.screenshot({ path: 'shots/sv_front.png' });
  const n = await p.evaluate(() => ({ w: S.wave, best: S.best, t: S.towers.map(t => [t.type, t.c, t.r, t.lvl]), yard: S.yard, cmd: S.cmd, medals: S.medals, blockedNow: S.towers.filter(t => blocked(t.c, t.r)).length }));
  const same = JSON.stringify(n.t) === JSON.stringify(sv.sum.t) && JSON.stringify(n.cmd) === JSON.stringify(sv.sum.cmd) && JSON.stringify(n.yard.bld) === JSON.stringify(sv.sum.yard.bld);
  console.log('same squad, command and base:', same, '| wave', sv.sum.w, '->', n.w, '| soldiers on blocked squares', n.blockedNow, '| medals', sv.sum.medals, n.medals);
  await p.tap('#yardBtn'); await p.waitForTimeout(1300); await p.screenshot({ path: 'shots/sv_base.png' });
  // real touch: swipe back with CDP
  const c = await p.context().newCDPSession(p), T = (type, x, y) => c.send('Input.dispatchTouchEvent', { type, touchPoints: type === 'touchEnd' ? [] : [{ x, y, id: 1 }] });
  await T('touchStart', 300, 420); for (let i = 1; i < 7; i++) await T('touchMove', 300 - i * 16, 420); await T('touchEnd'); await p.waitForTimeout(900);
  console.log('touch swipe back:', await p.evaluate(() => [YV.on, YV.x]));
  await T('touchStart', 5, 500); for (let i = 1; i < 10; i++) await T('touchMove', 5 + i * 20, 500); await T('touchEnd'); await p.waitForTimeout(900);
  console.log('touch swipe in:', await p.evaluate(() => [YV.on, YV.x])); await p.tap('#ydTags .yt:nth-child(1)'); await p.waitForTimeout(700); await p.screenshot({ path: 'shots/sv_ws.png' });
  console.log(errs.slice(0, 4), errs.length); await b.close();
})();
