// zombies wading through each tier of wire; the patrol opening the coils; the Command menu
const L = require('./lib.js');
(async () => {
  const f = process.argv[2] || L.PAGE, w0 = +(process.argv[3] || 5);
  const p = await L.open(f, { dpr: 3 }); await L.mid(p, { wave: w0, bld: { workshop: 3, tower: 3, shelter: 3, bike: 3 }, cmd: { wire: 5, look: 3 } });
  for (const [k, lv] of [['0', 5], ['1', 12], ['2', 24]]){
    await p.evaluate(lv => { S.cmd.wire = lv; G.bike = null; S.yard.veh.auto = false; G.zombies = []; const ks = ['walker','runner','brute','helmet','walker','walker','riot','walker']; for (let r = 0; r < 26; r++){ const z = spawnZombie(ks[r % ks.length], { d: PATH_LEN - 300 + r * 9, off: (r * 7 % 21) - 10 }); z.hp = z.max = 1e9; } G.baseHp = 1e12; for (const t of TW) t.cd = 1e9; }, lv);
    await p.waitForTimeout(1100);
    await p.screenshot({ path: `shots/w1_${k}.png`, clip: { x: 85, y: 190, width: 180, height: 190 } });
  }
  await p.evaluate(() => { G.zombies = []; S.yard.veh.fuel = 5; S.yard.veh.plate = 1; sendBike('patrol'); }); await p.waitForTimeout(100);
  for (let i = 0; i < 4; i++){ await p.evaluate(i => { const B = G.bike; B.hp = B.max; B.dir = -1; B.th = undefined; B.d = PATH_LEN - 44 - 58 * i + 6; }, i); await p.waitForTimeout(130); await p.screenshot({ path: `shots/w1_b${i}.png`, clip: { x: 85, y: 190, width: 180, height: 190 } }); }
  // the U-turn, frame by frame
  await p.evaluate(() => { const B = G.bike; B.dir = -1; B.th = undefined; B.uT = 0; B.d = 60; });
  for (let i = 0; i < 6; i++){ await p.waitForTimeout(170); const c = await p.evaluate(() => { const r = cv.getBoundingClientRect(), B = G.bike, u = r.width / W; return B && { x: r.x + ((B.x - CAM.fx) * CAM.z + CAM.ax) * u, y: r.y + ((B.y - CAM.fy) * CAM.z + CAM.ay) * u, u: u * CAM.z, uT: B.uT, d: B.d }; }); if (c) await p.screenshot({ path: `shots/w1_u${i}.png`, clip: { x: Math.max(0, Math.min(400 - 70, c.x - 35)), y: c.y - 35, width: 70, height: 62 } }); }
  await p.evaluate(() => { S.cmd.wire = 17; S.cmd.repair = 21; UI.showCommand(); }); await p.waitForTimeout(600); await p.screenshot({ path: 'shots/w1_cmd.png' });
  console.log(p.errs.slice(0, 4)); await p.done();
})();
