// close-ups of every soldier type at rest and firing, plus raw sprites
const L = require('./lib.js'), fs = require('fs');
(async () => {
  const [,, f, out] = process.argv;
  const p = await L.open(f, { dpr: 4 }); await L.mid(p, { wave: 15 });
  const info = await p.evaluate(() => Object.entries(SPR).filter(([k, s]) => s && s.cv && !ZED_ART[k]).map(([k, s]) => [k, +s.w.toFixed(1), +s.h.toFixed(1), +s.ax.toFixed(1), +s.ay.toFixed(1), s.cv.width, s.cv.height, !!s.rig]));
  console.log(JSON.stringify(info));
  const sp = await p.evaluate(() => Object.fromEntries(['rifleman','gunner','medic','sniper','grenadier','flamer','cryo','rifle','srifle','lmg','launcher','flamegun','cryogun','pistol','shotgun','smg'].filter(k => SPR[k]).map(k => [k, SPR[k].cv.toDataURL('image/png')])));
  fs.mkdirSync('shots/spr', { recursive: true }); for (const k in sp) fs.writeFileSync('shots/spr/' + k + '.png', Buffer.from(sp[k].split(',')[1], 'base64'));
  const types = ['rifle','gunner','medic','sniper','grenadier','flamer','tank','cryo'];
  for (const t of types){
    await p.evaluate(t => { let x = TW.find(o => o.type === t); G.zombies = []; UI.openTower(x); }, t); await p.waitForTimeout(1100);
    const b = await p.evaluate(() => { const r = cv.getBoundingClientRect(), t = G.sel.t, u = r.width / W; return { x: r.x + ((t.x - CAM.fx) * CAM.z + CAM.ax) * u, y: r.y + ((t.y - CAM.fy) * CAM.z + CAM.ay) * u, u: u * CAM.z }; });
    await p.screenshot({ path: `shots/${out}_${t}.png`, clip: { x: b.x - 32 * b.u, y: b.y - 32 * b.u, width: 64 * b.u, height: 56 * b.u } });
  }
  console.log(p.errs.slice(0, 4)); await p.done();
})();
