// node balw.js file label minutes runs : waves reached, wire level the bot ends with, share of kills in the wire
const L = require('./lib.js');
(async () => {
  const [,, file, label, mins = '40', runs = '2'] = process.argv;
  for (let r = 0; r < +runs; r++){
    const p = await L.open(file, { dpr: 1 }), rows = []; const t0 = Date.now();
    await p.evaluate(() => { window.requestAnimationFrame = () => 0; S.tips = Object.fromEntries(TIPS.map(t => [t.id, 1])); SFX.setMuted && SFX.setMuted(true); window._k = { all: 0, wire: 0 }; const k0 = killZombie; killZombie = (z, own, n) => { if (!n){ _k.all++; if (own && own.type === 'wire') _k.wire++; } k0(z, own, n); }; });
    for (let m = 0; m < +mins; m += 10) rows.push(await p.evaluate(() => { const r = ZDI.sim(600000, { duty: 0.4 }); const o = [r.runBest, r.falls, S.cmd.wire, S.cmd.repair, _k.all ? Math.round(_k.wire / _k.all * 100) + '%' : '-']; _k = { all: 0, wire: 0 }; return o.join('/'); }));
    console.log(label, 'run', r, 'wave/falls/wire/repair/wirekills', rows.join('  '), Math.round((Date.now() - t0) / 1000) + 's', p.errs.slice(0, 2).join(' ')); await p.done();
  }
})();
