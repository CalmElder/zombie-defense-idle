const L = require('./lib.js');
(async () => {
  const p = await L.open(L.PAGE, { dpr: 2, touch: false }); await L.mid(p, { wave: 40, bld: { workshop: 3, tower: 3, shelter: 3, bike: 3 }, cmd: { fortify: 31, look: 6, wire: 6 } });
  const shot = n => p.screenshot({ path: 'shots/a_' + n + '.png' });
  await p.evaluate(() => { S.yard.veh.fuel = 5; S.yard.veh.plate = 1; sendBike('patrol'); G.bike.d = PATH_LEN - 200; for (let i = 0; i < 26; i++){ const z = spawnZombie(['walker','helmet','riot','hulk','leaper','screamer','mender','bloater'][i % 8]); z.d = 40 + i * 22; z.hp = z.max = z.max * 1e6; } const b = spawnZombie('gravedigger'); b.d = 420; b.hp = b.max *= 1e6; const c = spawnZombie('juggernaut'); c.d = 150; c.hp = c.max *= 1e6; for (const z of G.zombies) if (Math.random() < .3) z.slowT = 9e5, z.slowMul = .5; });
  await p.waitForTimeout(5200); await shot('fight');
  await p.evaluate(() => { G.em.phase = 'idle'; G.em.t = 0; }); await p.waitForTimeout(300); await p.evaluate(() => { G.em.t = 10; }); await p.waitForTimeout(2200); await shot('storm');
  await p.evaluate(() => UI.setBase(true, true)); await p.waitForTimeout(1500); await shot('stormbase'); await p.evaluate(() => { emCalm(); UI.setBase(false, true); });
  await p.evaluate(() => UI.showSquad()); await p.waitForTimeout(500); await shot('squad'); await p.evaluate(() => { const b = $('shBody'); b.scrollTop = 1e5; }); await p.waitForTimeout(200); await shot('squad2');
  await p.evaluate(() => { UI.closeSheet(); UI.showCommand(); }); await p.waitForTimeout(500); await shot('cmd'); await p.evaluate(() => UI.closeSheet());
  for (const s of ['showArmory', 'showArsenal', 'showTraining', 'showYard']){ await p.evaluate(s => UI[s](), s); await p.waitForTimeout(400); await shot(s); await p.evaluate(() => UI.closeScreen()); }
  await p.evaluate(() => { G.baseHp = baseMax() * .2; S.yard.bld.workshop.lvl = 1; S.yard.bld.tower.lvl = 1; S.yard.plates = 400; S.yard.fast = 400; startStage('workshop'); startStage('tower'); UI.setBase(true, true); }); await p.waitForTimeout(2500); await shot('build');
  await p.evaluate(() => { Menu.show(); }); await p.waitForTimeout(300); await p.click('#miManual'); await p.waitForTimeout(300); await p.evaluate(() => { const b = document.querySelector('#pgMan .won-body'); b.scrollTop = [...b.querySelectorAll('h3')].find(h => h.textContent === 'Supply lines').closest('.won-group').offsetTop - 60; }); await p.waitForTimeout(200); await shot('man');
  console.log(p.errs.slice(0, 6).join('\n') || 'no errors'); await p.done();
})();
