const { chromium } = require('playwright'); const fs = require('fs');
const L = require('./lib.js'), PAGE = process.argv[2] || L.PAGE;
const XF = require('os').tmpdir() + '/x.txt'; let bad = 0; const ok = (n, v, x = '') => { if (!v) bad++; console.log(v ? 'ok  ' : 'FAIL', n, x); };
const ready = p => p.waitForFunction(() => $('loading').hidden && Menu.open, null, { timeout: 60000 });
const sum = p => p.evaluate(() => { const d = JSON.parse(JSON.stringify(S)); delete d.lastSeen; delete d.daily; d.towers.forEach(t => delete t.at); return JSON.stringify(d); });
const diff = (a, b) => { a = JSON.parse(a); b = JSON.parse(b); return [...new Set([...Object.keys(a), ...Object.keys(b)])].filter(k => JSON.stringify(a[k]) !== JSON.stringify(b[k])); };
(async () => {
  const br = await chromium.launch(), mk = async (o = {}) => { const c = await br.newContext({ viewport: { width: o.w || 390, height: o.h || 844 }, deviceScaleFactor: 2, hasTouch: true, isMobile: true, acceptDownloads: true, permissions: o.clip === false ? [] : ['clipboard-read', 'clipboard-write'] });
    const p = await c.newPage(); p.errs = []; p.on('pageerror', e => p.errs.push(e.message + (e.stack || '').split('\n')[1])); await p.route(/fonts\.g/, r => r.abort()); if (o.init) await p.addInitScript(o.init); await p.goto('file://' + PAGE); await ready(p); return p; };
  // ---- A: a played game
  const A = await mk(); await A.screenshot({ path: 'shots/sv_menu0.png' });
  await A.tap('#miSave'); await A.waitForTimeout(400); await A.screenshot({ path: 'shots/sv_empty.png' });
  ok('nothing to save on an empty device', await A.evaluate(() => $('svCopy').disabled && $('svFile').disabled && $('svLoad').disabled && $('svBakG').hidden));
  await A.tap('#pgSave [data-done]'); await A.tap('#miNew'); await A.waitForTimeout(500);
  await L.mid(A, { wave: 47 }); await A.evaluate(() => { Settings.vol = 35; Settings.crt = 10; S.rec.kills = 12345; S.tours = 3; UI.applySettings(); Store.save(); }); await A.waitForTimeout(600);
  await A.keyboard.press('Escape'); await A.waitForTimeout(400); await A.tap('#miSave'); await A.waitForTimeout(400);
  await A.tap('#svCopy'); await A.waitForTimeout(300); await A.screenshot({ path: 'shots/sv_copy.png' });
  const code = await A.evaluate(() => navigator.clipboard.readText()), a = await sum(A); ok('code copied', /^ZDSAVE1-[0-9a-f]{8}-.*-END$/.test(code), code.length + ' characters');
  const [dl] = await Promise.all([A.waitForEvent('download'), A.tap('#svFile')]); const fp = require('os').tmpdir() + '/' + dl.suggestedFilename(); await dl.saveAs(fp); console.log('     file:', dl.suggestedFilename()); console.log(fs.readFileSync(fp, 'utf8').slice(0, 170));
  // ---- B: an empty device, by code broken over lines with chat text around it
  const B = await mk(); await B.tap('#miSave'); await B.waitForTimeout(300);
  await B.fill('#svTxt', 'here you go:\n' + code.replace(/(.{76})/g, '$1\r\n') + '\nsee you'); await B.waitForTimeout(200); await B.screenshot({ path: 'shots/sv_found.png' });
  ok('finds the game in the text', /wave 47/.test(await B.textContent('#svLMsg')), await B.textContent('#svLMsg'));
  await B.tap('#svLoad'); await B.waitForTimeout(350); await B.screenshot({ path: 'shots/sv_ask.png' }); console.log('     ', await B.textContent('#dlgMsg'));
  await B.tap('#dlgCancel'); ok('cancel changes nothing', await B.evaluate(() => S.wave === 1 && !localStorage['zd.idle.v1']));
  await B.tap('#svLoad'); await B.waitForTimeout(200); await B.tap('#dlgOk'); await B.waitForTimeout(700); await B.screenshot({ path: 'shots/sv_done.png' });
  const b = await sum(B); ok('same game after loading', !diff(a, b).length, diff(a, b).join());
  ok('settings came along', await B.evaluate(() => Settings.vol === 35 && $('setVol').value === '35'));
  await B.tap('#dlgOk'); await B.tap('#miResume'); await B.waitForTimeout(1500); await B.evaluate(() => $('modal').classList.remove('open')); await B.waitForTimeout(800); await B.screenshot({ path: 'shots/sv_play.png' });
  ok('plays on', await B.evaluate(() => G.phase === 'play' && G.wave === 47 && TW.length === S.towers.length && LAYOUT === stageOf(47)));
  await B.reload(); await ready(B); ok('still there after a restart', await B.evaluate(() => S.wave >= 47 && S.towers.length === 10 && Menu.canResume()));
  // ---- C: another game, by file, then taken back
  const C = await mk(); await C.tap('#miNew'); await C.waitForTimeout(400); await C.evaluate(() => { S.wave = 5; S.coins = 777; S.medals = 1; Store.save(); }); const c0 = await sum(C);
  await C.keyboard.press('Escape'); await C.waitForTimeout(300); await C.tap('#miSave'); await C.setInputFiles('#svPick', fp); await C.waitForTimeout(400); console.log('     ', await C.textContent('#dlgMsg'));
  await C.tap('#dlgOk'); await C.waitForTimeout(500); await C.tap('#dlgOk'); ok('same game from the file', !diff(a, await sum(C)).length, diff(a, await sum(C)).join());
  await C.waitForTimeout(200); await C.tap('#miSave'); await C.waitForTimeout(400); await C.screenshot({ path: 'shots/sv_undo.png' });
  await C.evaluate(() => $('svBack').scrollIntoView()); await C.tap('#svBack'); await C.waitForTimeout(250); await C.tap('#dlgOk'); await C.waitForTimeout(500);
  ok('the earlier game comes back', await C.evaluate(() => S.wave === 5 && S.medals === 1 && S.towers.length === 0 && LAYOUT === 1), await C.evaluate(() => S.coins)); await C.tap('#dlgOk');
  // ---- bad codes
  await C.tap('#miSave'); await C.waitForTimeout(300); const before = await C.evaluate(() => localStorage['zd.idle.v1']);
  const forge = await C.evaluate(() => ({ html: SaveKit.pack(Object.assign(SaveKit.now(), { tours: '<img src=x onerror=alert(1)>' })), key: SaveKit.pack(Object.assign(SaveKit.now(), { cards: { '<b>': 1 } })), arr: SaveKit.pack([1]), nowave: SaveKit.pack({ towers: [] }) }));
  for (const [n, t] of [['random text', 'hello'], ['cut off', code.slice(0, 900)], ['one letter changed', code.slice(0, 500) + (code[500] === 'A' ? 'B' : 'A') + code.slice(501)], ['markup in it', forge.html], ['markup in a key', forge.key], ['a list', forge.arr], ['no wave', forge.nowave]]){
    await C.fill('#svTxt', t); ok('refused: ' + n, await C.evaluate(() => $('svLoad').disabled), await C.textContent('#svLMsg')); }
  await C.fill('#svTxt', code.slice(0, 900)); await C.screenshot({ path: 'shots/sv_bad.png' });
  fs.writeFileSync(XF, 'shopping list'); await C.setInputFiles('#svPick', XF); await C.waitForTimeout(200); ok('refused: other file', /no saved game/.test(await C.textContent('#svLMsg')));
  ok('nothing touched', before === await C.evaluate(() => localStorage['zd.idle.v1']));
  // typing in the box must not trigger menu keys
  await C.fill('#svTxt', ''); await C.focus('#svTxt'); await C.keyboard.type('nrfq'); await C.keyboard.press('Backspace'); ok('typing stays in the box', await C.evaluate(() => $('svTxt').value === 'nrf' && Menu.page === 'pgSave' && !Menu.dlg));
  // odd but valid saves are put right
  const odd = await C.evaluate(() => { const d = SaveKit.now(); d.wave = 1e9; d.towers = [{ type: 'nope', c: 1, r: 1 }]; d.medals = -5; d.cards = { nope: 4 }; return SaveKit.pack(d); }); await C.fill('#svTxt', odd); ok('odd save readable', !(await C.evaluate(() => $('svLoad').disabled)));
  await C.evaluate(() => SaveKit.put(SaveKit.look())); await C.waitForTimeout(500); ok('odd save tidied', await C.evaluate(() => S.medals === 0 && !S.towers.length && !Object.keys(S.cards).length));
  // ---- D: debug sandbox exports the real game; away time is owed after a load
  const D = await mk(); await D.evaluate(t => SaveKit.put(SaveKit.read(t).d), code); await D.evaluate(() => { dbgEnter(); S.wave = 90; });
  ok('sandbox: the real game is saved', await D.evaluate(() => SaveKit.now().wave === 47 && SaveKit.now().coins < 1e9)); await D.evaluate(t => SaveKit.put(SaveKit.read(t).d), code); ok('sandbox closed by a load', await D.evaluate(() => !DBG.on && S.wave === 47 && $('dbg').hidden && !Store.hold));
  const old = await D.evaluate(() => { const d = SaveKit.now(); d.lastSeen = Date.now() - 7200e3; return SaveKit.pack(d); }); await D.evaluate(t => SaveKit.put(SaveKit.read(t).d), old);
  ok('two hours away are owed', await D.evaluate(() => Math.abs(Menu.away - 7200) < 5 && Math.abs(Date.now() - JSON.parse(localStorage['zd.idle.v1']).lastSeen - 7200e3) < 5000)); await D.reload(); await ready(D); ok('and still owed after closing without resuming', await D.evaluate(() => Math.abs(Menu.away - 7200) < 30), await D.evaluate(() => Menu.away));
  await D.evaluate(() => Menu.show()); await D.tap('#miResume'); await D.waitForTimeout(500); await D.screenshot({ path: 'shots/sv_away.png' }); ok('and paid once', await D.evaluate(() => Menu.away === 0 && $('modal').classList.contains('open')));
  // ---- E: inside Claude, with and without permission to save files
  const E = await mk({ init: () => { window.__saved = []; window.claude = { use: async n => n === 'downloads' ? { save: async r => { window.__saved.push(r); return { status: 'saved' }; } } : null }; } });
  await E.evaluate(t => SaveKit.put(SaveKit.read(t).d), code); await E.evaluate(() => { Menu.show(); }); await E.tap('#miSave'); await E.waitForTimeout(300); await E.tap('#svFile'); await E.waitForTimeout(200);
  ok('Claude: file handed over', await E.evaluate(() => __saved.length === 1 && /^zombie defense wave 47 .*\.txt$/.test(__saved[0].filename) && !!SaveKit.read(__saved[0].data).d), await E.textContent('#svMsg'));
  const F = await mk({ clip: false, init: () => { window.claude = { use: async () => null }; Object.defineProperty(navigator, 'clipboard', { value: { writeText: () => Promise.reject(new Error('no')) } }); document.execCommand = () => false; } });
  await F.evaluate(t => SaveKit.put(SaveKit.read(t).d), code); await F.tap('#miSave'); await F.waitForTimeout(300); ok('Claude without files: button hidden', await F.evaluate(() => $('svFile').hidden)); await F.tap('#svCopy'); await F.waitForTimeout(300); await F.screenshot({ path: 'shots/sv_nocopy.png' });
  ok('copying refused: code shown and selected', await F.evaluate(() => { const t = $('svTxt'); return !!SaveKit.read(t.value).d && t.selectionStart === 0 && t.selectionEnd === t.value.length; }));
  // ---- small phone
  const H = await mk({ w: 360, h: 640 }); await H.evaluate(t => SaveKit.put(SaveKit.read(t).d), code); await H.screenshot({ path: 'shots/sv_small_menu.png' }); await H.tap('#miSave'); await H.waitForTimeout(300); await H.screenshot({ path: 'shots/sv_small.png' });
  for (const [n, p] of Object.entries({ A, B, C, D, E, F, H })) if (p.errs.length) ok('page errors ' + n, false, p.errs.slice(0, 3).join(' | '));
  console.log(bad ? bad + ' FAILED' : 'ALL OK'); process.exitCode = bad ? 1 : 0; await br.close();
})();
