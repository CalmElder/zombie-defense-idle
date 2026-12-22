// final look: patrol in day and night, plated or not, chibi style, and the wire at three tiers with real zombies
const L = require('./lib.js');
(async () => {
  let k = 0; for (const [wave, plate, style] of [[5, 0, 'gritty'], [15, 2, 'gritty'], [35, 1, 'gritty'], [15, 0, 'chibi']]){
    const p = await L.open(process.argv[2] || L.PAGE, { dpr: 3 }); await L.mid(p, { wave, bld: { workshop: 3, tower: 3, shelter: 3, bike: 3 }, cmd: { wire: 5 } }); if (style === 'chibi') await p.evaluate(() => { Settings.port = 'chibi'; UI.applySettings(); applyGrit && applyGrit(); });
    for (const [u, dir] of [[.12, 1], [.3, -1], [.55, 1]]){
      await p.evaluate(([plate, u, dir]) => { G.zombies = []; S.yard.veh.fuel = 5; S.yard.veh.plate = plate; if (!G.bike) sendBike('patrol'); const B = G.bike; B.hp = B.max = 1e12; B.dir = dir; B.th = undefined; B.uT = 0; B.d = PATH_LEN * u; for (let i = 0; i < 3; i++){ const z = spawnZombie('walker', { d: PATH_LEN * u - 62 + i * 9, off: i * 8 - 8 }); z.hp = z.max = 1e30; } G.baseHp = 1e12; for (const t of TW) t.cd = 1e9; }, [plate, u, dir]);
      await p.waitForTimeout(420);
      const c = await p.evaluate(() => { const r = cv.getBoundingClientRect(), B = G.bike, q = r.width / W; return { x: r.x + ((B.x - CAM.fx) * CAM.z + CAM.ax) * q, y: r.y + ((B.y - CAM.fy) * CAM.z + CAM.ay) * q, u: q * CAM.z }; });
      await p.screenshot({ path: `shots/fb_${k++}.png`, clip: { x: Math.max(0, Math.min(400 - 90, c.x - 45)), y: c.y - 42, width: 90, height: 72 } });
    }
    console.log(wave, style, p.errs.slice(0, 2)); await p.done();
  }
})();
