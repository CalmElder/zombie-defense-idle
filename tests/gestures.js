const L = require('./lib.js');
const ok = (n, c, x) => console.log((c ? 'ok   ' : 'FAIL ') + n + (x !== undefined ? '  ' + JSON.stringify(x) : ''));
(async () => {
  let p = await L.open(L.PAGE, { dpr: 1 }); await L.mid(p, { wave: 45 }); await p.waitForTimeout(400);
  const st = () => p.evaluate(() => ({ x: Math.round(YV.x), on: YV.on, drag: YV.drag, sheet: UI.sheetKind, screen: UI.screen, cls: $('app').className }));
  // interrupt: open, reverse halfway
  await p.click('#yardBtn'); await p.waitForTimeout(120); const a = await st(); await p.evaluate(() => UI.toggleBase()); const xs = []; for (let i = 0; i < 6; i++){ xs.push((await st()).x); await p.waitForTimeout(30); } await p.waitForTimeout(700); const b = await st();
  ok('reverse mid-slide', a.x > 0 && b.x === 0 && !b.on, { a: a.x, xs });
  // drag 1:1
  await p.click('#yardBtn'); await p.waitForTimeout(900);
  await p.mouse.move(200, 330); await p.mouse.down(); await p.mouse.move(180, 331); await p.mouse.move(150, 331); await p.waitForTimeout(40); const d1 = await st(); await p.mouse.move(100, 331); await p.waitForTimeout(40); const d2 = await st();
  ok('drag follows 1:1', d1.drag && d1.x - d2.x === 50, [d1.x, d2.x]);
  await p.mouse.move(100, 331); await p.waitForTimeout(200); await p.mouse.move(101, 331); await p.waitForTimeout(100); await p.mouse.up(); await p.waitForTimeout(800); const d3 = await st(); ok('small slow drag snaps back to the base', d3.on && d3.x === 300, d3);
  // flick
  await p.mouse.move(250, 330); await p.mouse.down(); for (let i = 1; i < 6; i++){ await p.mouse.move(250 - i * 12, 330); } await p.mouse.up(); await p.waitForTimeout(800); const f = await st(); ok('short flick returns to the front', !f.on && f.x === 0, f);
  // edge swipe
  await p.mouse.move(4, 480); await p.mouse.down(); for (let i = 1; i < 12; i++) await p.mouse.move(4 + i * 18, 480); await p.mouse.up(); await p.waitForTimeout(900); const e = await st(); ok('swipe in from the left edge opens it', e.on && e.x === 300, e);
  // rubber band past the end
  await p.mouse.move(60, 330); await p.mouse.down(); await p.mouse.move(80, 330); await p.mouse.move(360, 330); await p.waitForTimeout(40); const r = await st(); await p.mouse.up(); await p.waitForTimeout(900); const r2 = await st(); ok('edge gives, then settles', r.x > 300 && r.x <= 330 && r2.x === 300, [r.x, r2.x]);
  // drag starting on a tag must not open it
  const bb = await p.locator('#ydTags .yt').nth(3).boundingBox(); await p.mouse.move(bb.x + 20, bb.y + 10); await p.mouse.down(); for (let i = 1; i < 6; i++) await p.mouse.move(bb.x + 20 - i * 4, bb.y + 10); await p.waitForTimeout(150); await p.mouse.move(bb.x, bb.y + 10); await p.waitForTimeout(120); await p.mouse.up(); await p.waitForTimeout(700); const g = await st(); ok('drag from a tag pans, does not open', !g.sheet && g.on, g);
  await p.locator('#ydTags .yt').nth(3).click(); await p.waitForTimeout(500); const g2 = await st(); ok('tap on a tag opens its panel', g2.sheet === 'bld', g2);
  // sheet drag-to-close
  const h = await p.locator('#sheet .sh-head').boundingBox(); await p.mouse.move(h.x + 60, h.y + 15); await p.mouse.down(); await p.mouse.move(h.x + 60, h.y + 25); await p.mouse.move(h.x + 60, h.y + 45); await p.waitForTimeout(130); await p.mouse.move(h.x + 60, h.y + 46); await p.waitForTimeout(120); await p.mouse.up(); await p.waitForTimeout(400); ok('small pull springs back', (await st()).sheet === 'bld');
  await p.mouse.move(h.x + 60, h.y + 15); await p.mouse.down(); for (let i = 1; i < 6; i++) await p.mouse.move(h.x + 60, h.y + 15 + i * 14); await p.mouse.up(); await p.waitForTimeout(600); const s2 = await p.evaluate(() => ({ k: UI.sheetKind, tr: $('sheet').style.transform, cls: $('sheet').className, op: getComputedStyle($('sheet')).opacity })); ok('flick down closes the panel', !s2.k && s2.tr === '' && !/thrown|dragging/.test(s2.cls), s2);
  // tapping buildings on the canvas
  { const q = await p.evaluate(() => [YARD_POS.workshop.cx + PAN, YARD_POS.workshop.cy]); await p.mouse.click(q[0], q[1]); } await p.waitForTimeout(600); ok('tap the workshop itself', (await p.evaluate(() => G.sel && G.sel.b)) === 'workshop'); await p.keyboard.press('Escape'); await p.waitForTimeout(100);
  // keyboard is instant
  await p.keyboard.press('e'); await p.waitForTimeout(40); const k1 = await st(); await p.keyboard.press('e'); await p.waitForTimeout(40); const k2 = await st(); ok('E is instant both ways', k1.x === 0 && k2.x === 300, [k1.x, k2.x]);
  // front actions bring you home
  await p.keyboard.press('b'); await p.waitForTimeout(700); const bld = await p.evaluate(() => ({ x: YV.x, b: !!UI.build, op: getComputedStyle($('buildBar')).opacity })); ok('BUILD brings you to the front', bld.x < 1 && bld.b, bld); await p.keyboard.press('Escape');
  await p.evaluate(() => UI.setBase(true, true)); await p.evaluate(() => UI.openTower(TW[0])); await p.waitForTimeout(800); const tw = await st(); ok('inspecting a soldier returns to the front', tw.x === 0 && tw.sheet === 'tower', tw); await p.keyboard.press('Escape');
  await p.evaluate(() => { UI.setBase(true, true); enterPlan(G.wave); }); await p.waitForTimeout(100); const pl = await st(); ok('planning returns to the front', pl.x === 0 && !pl.on, pl); await p.evaluate(() => startPlanned());
  await p.waitForTimeout(100); await p.evaluate(() => UI.setBase(true, true)); await p.click('#ydLedger'); await p.waitForTimeout(300); ok('ledger opens', (await st()).screen === 'yard'); await p.click('#ydBack'); await p.waitForTimeout(300); const lg = await st(); ok('and closes back to the base', lg.on && lg.x === 300 && !lg.screen, lg);
  await p.evaluate(() => UI.setBase(false, true)); await p.waitForTimeout(350); const btns = await p.evaluate(() => ['strikeBtn', 'rallyBtn', 'trainBtn', 'buildBtn', 'hud2'].map(i => { const c = getComputedStyle($(i)); return [i, c.opacity, c.transform, c.pointerEvents, $(i).getAttribute('style')]; })); ok('front buttons fully back', btns.every(b => b[1] === '1' && b[3] === 'auto'), btns.map(b => b[4]));
  // guns still fire on the field
  const n0 = await p.evaluate(() => MG.n); await p.mouse.click(250, 300); await p.waitForTimeout(60); ok('field tap still shoots', (await p.evaluate(() => MG.n)) > n0);
  console.log(p.errs.slice(0, 5).join('\n') || 'no errors'); await p.done();
  // reduced motion + small phones
  for (const [w, hh] of [[320, 568], [390, 844], [430, 932], [820, 1180], [1280, 800]]){
    p = await L.open(L.PAGE, { dpr: 2, w, h: hh, rm: w === 390 }); await L.mid(p, { wave: 45 }); await p.waitForTimeout(700);
    await p.evaluate(() => { UI.setBase(true); G.waveKills = 16; }); await p.waitForTimeout(w === 390 ? 80 : 900); await p.screenshot({ path: `shots/sz_${w}.png` });
    const m = await p.evaluate(() => { const A = $('app').getBoundingClientRect(); return { x: YV.x, off: [...document.querySelectorAll('#ydTags .yt')].filter(e => { const r = e.getBoundingClientRect(); return r.left < A.left - 1 || r.right > A.right + 1; }).map(e => e.innerText.split('\n')[0]) }; });
    ok(`size ${w}x${hh}`, m.x === 300 && !m.off.length && !p.errs.length, [m, p.errs[0]]); await p.done();
  }
})();
