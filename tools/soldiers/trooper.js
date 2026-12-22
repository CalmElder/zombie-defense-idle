/* ==== TROOPERS: the rest of the squad on the same skeleton as Bertha ====
   A trooper = armless torso + two arms (upper arm, forearm) + a gun that both hands really hold.
   Units are the 64x64 body grid (anchor 32,40; feet at 56.5), facing right. The gun is placed
   first (its butt in the shoulder, or its grip at the hip), then both arms reach for it with the
   same two-bone solver as the medic; if an arm is too short, the gun gives way, never the arm. */
const TROOP = {
  // hip: where a gun without a stock is held, from the gun shoulder; lean: how far the body follows the aim
  rifleman: { glove: 'skin', hip: [5.2, 6.4] }, gunner: { glove: 'skin', hip: [5.4, 6.4] }, grenadier: { glove: 'skin', hip: [5.4, 6.2] },
  flamer: { glove: 'flamer', hip: [5.2, 6.6] }, cryo: { glove: 'cryo', hip: [5.2, 6.4] }, sniper: { glove: 'sniper', hip: [5.2, 6.4] }
};
const troopRot = (v, a) => { const c = Math.cos(a), s = Math.sin(a); return [c * v[0] - s * v[1], s * v[0] + c * v[1]]; };
// la: the aim in the body's own frame (0 = ahead, negative = up); back: how far recoil has pushed the gun
function troopSolve(M, U, H, la, back){
  const L1 = M.upper.P.len, L2 = M.fore.P.len, L = L1 + L2 - 0.15, Sf = M.shF, Sb = M.shB, lean = rclamp(la, -1.2, 1.2) * 0.13;
  // the body leans with the aim, so the gun turns that much less against it
  let a = rclamp(la, -1.5, 1.5) - lean; if (U.P.mode === 'side' && a > 0.7) a = 0.7 + (a - 0.7) * 0.45;
  const up = rclamp(-a / 1.3, 0, 1), dn = rclamp(a / 1.3, 0, 1);
  const off = p => troopRot([p[0] - U.P.palm[0], p[1] - U.P.palm[1]], a);
  let G;
  if (U.P.mode === 'pistol') G = [Sf[0] + Math.cos(a) * 15.4, Sf[1] + 1.8 + Math.sin(a) * 14];
  else if (U.P.butt){ const b = off(U.P.butt); G = [Sf[0] + 0.4 + dn * 2 + up * up * 9 - b[0], Sf[1] + 0.9 - dn * 1.5 + up * up * 3 - b[1]]; }
  else G = [Sf[0] + M.hip[0] + up * up * 6 + dn * 1.6, Sf[1] + M.hip[1] - up * 1.2 - dn * 2];
  G = [G[0] - Math.cos(a) * back, G[1] - Math.sin(a) * back];
  // the far hand slides back along the fore-end when the gun points steeply
  let f = U.P.fore; if (U.P.mode === 'up'){ const k = Math.max(up, dn) * 0.28; f = [f[0] + (U.P.palm[0] - f[0]) * k, f[1]]; }
  const hf = H.grip.P, hb = H.back.P, hw = [hf.j[0] - hf.c[0], hf.j[1] - hf.c[1]], bw = [hb.j[0] - hb.c[0], hb.j[1] - hb.c[1]];
  const ba = U.P.mode === 'pistol' ? a - 0.25 : a * 0.75 - (U.P.mode === 'side' ? 0.55 : 0.95), W0 = troopRot(hw, a), F0 = U.P.mode === 'pistol' ? troopRot([-0.6, 1.5], a) : off(f), B0 = troopRot(U.P.mode === 'side' ? [bw[0] * 1.2, bw[1]] : bw, ba);
  let Wf, Wb;
  for (let i = 0; i < 6; i++){
    Wf = [G[0] + W0[0], G[1] + W0[1]]; Wb = [G[0] + F0[0] + B0[0], G[1] + F0[1] + B0[1]];
    const db = Math.hypot(Wb[0] - Sb[0], Wb[1] - Sb[1]), df = Math.hypot(Wf[0] - Sf[0], Wf[1] - Sf[1]);
    if (db > L){ const k = (db - L) / db; G[0] += (Sb[0] - Wb[0]) * k; G[1] += (Sb[1] - Wb[1]) * k; }
    else if (df > L){ const k = (df - L) / df; G[0] += (Sf[0] - Wf[0]) * k; G[1] += (Sf[1] - Wf[1]) * k; }
    else break;
  }
  const [Ef] = rigIK(Sf, Wf, L1, L2), [Eb] = rigIK(Sb, Wb, L1, L2);
  return { G, a, lean, Wf, Wb, Ef, Eb, ba, F: [G[0] + F0[0], G[1] + F0[1]] };
}
function troopImg(x, Q, at, ang, p, dark){ x.save(); x.translate(at[0], at[1]); x.rotate(ang); x.drawImage(dark ? Q.dark : Q.cv, -p[0], -p[1], Q.P.w, Q.P.h); x.restore(); }
// draws him in body units; returns the muzzle point and the gun's angle. part: 0 = all, 1 = behind the sandbags, 2 = in front
function troopDraw(x, M, U, H, J, part){
  x.save(); x.translate(32, 56.5); x.rotate(J.lean); x.translate(-32, -56.5);
  if (part !== 2){
    troopImg(x, H.back, J.Wb, J.ba, H.back.P.j, true);
    rigSeg(x, M.fore, J.Eb, J.Wb, true); rigSeg(x, M.upper, M.shB, J.Eb, true);
    x.drawImage(M.torso.cv, 0, 0, 64, 64);
  }
  if (part !== 1){
    troopImg(x, U, J.G, J.a, U.P.palm);
    if (U.P.mode === 'up') troopImg(x, H.fing, J.F, J.a + 1.45, H.fing.P.c); else if (U.P.mode === 'side') troopImg(x, H.fing, J.F, J.a - 0.2, H.fing.P.c);
    troopImg(x, H.grip, J.G, J.a, H.grip.P.c);
    rigSeg(x, M.upper, M.shF, J.Ef);
    if (M.cape) x.drawImage(M.cape.cv, 0, 0, 64, 64);
    rigSeg(x, M.fore, J.Ef, J.Wf);
  }
  x.restore();
  const m = troopRot([U.P.m[0] - U.P.palm[0], U.P.m[1] - U.P.palm[1]], J.a);
  return { M: rigBodyPt({ body: [0, 0, J.lean] }, [J.G[0] + m[0], J.G[1] + m[1]]), ang: J.a + J.lean };
}
async function troopBuild(D, k){
  const one = async (P, dark) => { const img = await rigLoadImg(P.src), c = document.createElement('canvas'); c.width = Math.max(1, Math.ceil(P.w * k)); c.height = Math.max(1, Math.ceil(P.h * k));
    const x = c.getContext('2d'); x.imageSmoothingQuality = 'high'; x.drawImage(img, 0, 0, c.width, c.height); const o = { cv: c, P, ang: P.len ? Math.atan2(P.b[1] - P.a[1], P.b[0] - P.a[0]) : 0 };
    if (dark){ const d = o.dark = document.createElement('canvas'); d.width = c.width; d.height = c.height; const y = d.getContext('2d'); y.drawImage(c, 0, 0); y.globalCompositeOperation = 'source-atop'; y.fillStyle = 'rgba(20,16,10,.34)'; y.fillRect(0, 0, d.width, d.height); } return o; };
  const out = { men: {}, guns: {}, hands: {} }, jobs = [];
  for (const n in D.men){ const s = D.men[n], M = out.men[n] = { shF: s.shF, shB: s.shB, ...TROOP[n] }; for (const q of ['torso', 'upper', 'fore', 'cape']) if (s[q]) jobs.push(one(s[q], q === 'upper' || q === 'fore').then(o => { M[q] = o; })); }
  for (const n in D.guns) jobs.push(one(D.guns[n]).then(o => { out.guns[n] = o; }));
  for (const n in D.hands){ out.hands[n] = {}; for (const q in D.hands[n]) jobs.push(one(D.hands[n][q], q === 'back').then(o => { out.hands[n][q] = o; })); }
  await Promise.all(jobs); return out;
}
/* ==== end TROOPERS ==== */
