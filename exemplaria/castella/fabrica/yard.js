/* yard.js - what stood inside the walls, and why there. Logic only.
 *
 *   household -> program (a list of parts) -> plan (each part placed by its needs)
 *
 * Every part is placed in order of how hard it is to please. A part keeps its
 * reason, and says what is left of it when the roofs are gone.
 */
(function (root) {
'use strict';
const { chance, unit, stream, scatter } = muri;

const HOUSEHOLDS = {
  lord:     { name: "A lord's household",  parts: ['well', 'hall', 'chapel', 'kitchen', 'stables', 'garden', 'orchard', 'smithy', 'store'] },
  garrison: { name: 'A frontier garrison', parts: ['well', 'hall', 'barracks', 'barracks', 'kitchen', 'smithy', 'store', 'stables', 'chapel'] },
  horse:    { name: 'A post for horsemen', parts: ['well', 'stables', 'stables', 'barracks', 'smithy', 'kitchen', 'store', 'hall'] }
};
/* w along the building, d through it, in units of two feet. lean: built against the wall */
const PARTS = {
  well:     { name: 'Well',      w: 3.4, d: 3.4, slope: 3,   left: 'a stone ring and a dark shaft full of ferns' },
  hall:     { name: 'Great hall', w: 18, d: 9.5, slope: 2.6, courses: 7, gable: 1, left: 'gable ends and a hearthstone' },
  chapel:   { name: 'Chapel',    w: 10,  d: 6.6, slope: 2.4, courses: 6, gable: 1, left: 'a round east end and an altar slab' },
  kitchen:  { name: 'Kitchen',   w: 8,   d: 6.5, slope: 2.4, courses: 5, gable: 1, left: 'a tall chimney, and nettles where the scraps went' },
  stables:  { name: 'Stables',   w: 14,  d: 6,   slope: 2.8, courses: 2, lean: 1, timber: 1, left: 'a drain, a trough, and a bed of nettles' },
  barracks: { name: 'Barracks',  w: 17,  d: 6,   slope: 2.8, courses: 4, lean: 1, left: 'a row of small rooms, knee high' },
  smithy:   { name: 'Smithy',    w: 7,   d: 5.5, slope: 2.6, courses: 2, lean: 1, timber: 1, left: 'black slag where little will grow' },
  store:    { name: 'Storehouse', w: 11, d: 6,   slope: 2.6, courses: 6, lean: 1, gable: 1, left: 'thick low walls with narrow slits' },
  garden:   { name: 'Garden',    w: 10,  d: 8,   slope: 3.5, area: 1, left: 'herbs still flowering in a square patch' },
  orchard:  { name: 'Orchard',   w: 15,  d: 12,  slope: 4.5, area: 1, left: 'apple trees gone wild, still half in rows' }
};

function fill(place) {
  const { cfg, kind, ground, works } = place; place.parts = []; place.household = null;
  if (kind === 'tower' || !cfg.yard) return;
  const s = stream(cfg.seed, 81), keys = Object.keys(HOUSEHOLDS), who = HOUSEHOLDS[cfg.owner] ? cfg.owner : keys[scatter(cfg.seed, 5, 505) % 3];
  place.household = HOUSEHOLDS[who].name;
  let list = kind === 'watch' ? ['well', 'stables', 'garden'] : HOUSEHOLDS[who].parts.slice(0, Math.max(1, Math.round(cfg.yard / 100 * 9)));

  /* the inside of the walls */
  const main = works[0], uv = (x, z) => { const c = Math.cos(ground.easy), n = Math.sin(ground.easy); return [x * c + z * n, z * c - x * n]; };
  const rim = []; if (main.closed && !main.plan.round) for (const p of main.place[0]) rim.push([p.x + p.nx * p.g.t, p.z + p.nz * p.g.t]);
  const inside = (x, z) => {
    if (kind === 'watch') { const r = Math.hypot(x, z), [u] = uv(x, z); return r > 11 && r < 30 && u > -8; }
    if (kind === 'spur') { const [u, v] = uv(x, z); return u < -4.5 && u > -ground.tip * 0.88 && Math.abs(v) < ground.half(u) - 5.5; }
    if (kind === 'crag') { const [u, v] = uv(x, z), r = Math.hypot(x, z); return r > ground.r0 + 8 && r < ground.r1 && u > 4 && Math.abs(Math.atan2(v, u)) < 1.25; }
    let q = false; for (let i = 0, j = rim.length - 1; i < rim.length; j = i++) if ((rim[i][1] > z) !== (rim[j][1] > z) && x < (rim[j][0] - rim[i][0]) * (z - rim[i][1]) / (rim[j][1] - rim[i][1]) + rim[i][0]) q = !q; return q;
  };
  const wallPts = []; for (const w of works) for (const p of w.place[0]) wallPts.push([p.x + p.nx * p.g.t, p.z + p.nz * p.g.t, w.plan.round ? 1 : 0]);
  const clear = (x, z) => { let b = 1e9; for (const p of wallPts) { const d = Math.hypot(p[0] - x, p[1] - z); if (d < b) b = d; } return b; };
  const gate = place.gate || { x: Math.cos(ground.easy) * 20, z: Math.sin(ground.easy) * 20 };
  let mx = 0, mz = 0, mn = 0, lo = 1e9, hi = -1e9;
  const free = []; for (let i = 0; i < 420 && free.length < 80; i++) { const R = place.reach0, x = (unit(i, 1, s) * 2 - 1) * R, z = (unit(i, 2, s) * 2 - 1) * R; if (!inside(x, z) || clear(x, z) < 2.5) continue; const y = ground.at(x, z); free.push({ x, z, y }); mx += x; mz += z; mn++; lo = Math.min(lo, y); hi = Math.max(hi, y); }
  if (!mn) return; mx /= mn; mz /= mn;
  const lane = (x, z) => { const dx = mx - gate.x, dz = mz - gate.z, l = Math.hypot(dx, dz) || 1, t = ((x - gate.x) * dx + (z - gate.z) * dz) / l; return t > -2 && t < Math.min(l, 20) ? Math.abs((x - gate.x) * dz - (z - gate.z) * dx) / l : 99; };
  const spots = [];   /* backs against the curtain wall */
  for (const w of works) for (const g of w.path.segs) if (!g.c && g.kind === 'wall' && g.len > 8) for (let q = 3.5; q < g.len - 3; q += 3) spots.push({ g, q, n: { x: -g.d.z, z: g.d.x } });

  const samples = (P, c, grow) => { const o = [], W = P.w / 2 + grow, D = P.d / 2 + grow, nx = Math.max(2, Math.ceil(W / 2)), nz = Math.max(2, Math.ceil(D / 2)); for (let i = 0; i <= nx; i++) for (let j = 0; j <= nz; j++) { const a = (i / nx * 2 - 1) * W, b = (j / nz * 2 - 1) * D; o.push([c.x + c.ax * a - c.az * b, c.z + c.az * a + c.ax * b]); } return o; };
  const within = (P, c, x, z, grow) => { const dx = x - c.x, dz = z - c.z; return Math.abs(dx * c.ax + dz * c.az) < P.w / 2 + grow && Math.abs(dz * c.ax - dx * c.az) < P.d / 2 + grow; };
  const get = (done, k) => done.find(p => p.key === k), far = (a, b) => Math.hypot(a.x - b.x, a.z - b.z);

  function attempt(n) {
    const done = [], st = stream(cfg.seed, 90 + n); let total = 0;
    list.forEach((key, no) => {
      /* where the full size will not fit, a smaller one is tried */
      let P, ok = [];
      for (const small of [1, 0.7]) {
      P = small === 1 ? PARTS[key] : Object.assign({}, PARTS[key], { w: PARTS[key].w * small, d: Math.max(Math.min(5, PARTS[key].d), PARTS[key].d * 0.85), slope: PARTS[key].slope + 0.6 }); const cand = [];
      if (P.lean) for (const o of spots) { const p = { x: o.g.p.x + o.g.d.x * o.q, z: o.g.p.z + o.g.d.z * o.q }, off = o.g.t + P.d / 2 + 0.15; if (o.q < P.w / 2 - 1 || o.q > o.g.len - P.w / 2 + 1) continue; cand.push({ x: p.x + o.n.x * off, z: p.z + o.n.z * off, ax: o.n.z, az: -o.n.x, y: 0, lean: 1 }); }
      if (!P.lean || cand.length < 3) free.forEach((f, i) => { const a = key === 'chapel' ? 0 : key === 'well' ? 0 : Math.atan2(mz - f.z, mx - f.x) - Math.PI / 2 + (unit(i, no, st) - 0.5) * 0.25; cand.push({ x: f.x, z: f.z, ax: Math.cos(a), az: Math.sin(a), y: f.y }); });
      for (const c of cand) {
        const S = samples(P, c, 0.3);
        if (!S.every(q => inside(q[0], q[1]) || (c.lean && clear(q[0], q[1]) < 1))) continue;
        if (!c.lean && S.some(q => clear(q[0], q[1]) < 1.6)) continue;
        if (c.lean && S.some(q => { for (const p of wallPts) if (p[2] && Math.hypot(p[0] - q[0], p[1] - q[1]) < 1.5) return true; return false; })) continue;
        if (S.some(q => lane(q[0], q[1]) < 2.4)) continue;
        if (done.some(o => S.some(q => within(o.P, o, q[0], q[1], 1.4)) || samples(o.P, o, 0).some(q => within(P, c, q[0], q[1], 1.4)))) continue;
        let a = 1e9, b = -1e9; for (const q of S) { const y = ground.at(q[0], q[1]); a = Math.min(a, y); b = Math.max(b, y); }
        if (b - a > P.slope) continue;
        c.y = (a + b) / 2;
        const flat = -(b - a) * 2, dg = far(c, gate), hall = get(done, 'hall'), well = get(done, 'well'), kit = get(done, 'kitchen'), cen = Math.hypot(c.x - mx, c.z - mz);
        let v = flat, why = 'on level ground';
        if (key === 'well') { v = -(c.y - lo) * 3 - cen * 0.15; why = kind === 'crag' ? 'cut into the shelf, in the lowest hollow' : 'dug at the low side of the yard, where water is nearest'; }
        if (key === 'hall') { v += dg * 0.35 - cen * 0.1; why = 'well back from the gate, on the most level ground'; }
        if (key === 'chapel') { v += hall ? -far(c, hall) * 0.12 : 0; why = 'turned to face east, whatever the walls do'; }
        if (key === 'kitchen') { v += (hall ? -far(c, hall) * 0.5 : 0) - (well ? far(c, well) * 0.25 : 0); why = 'a short walk from the hall and the well, and apart for fear of fire'; }
        if (key === 'stables') { v += -dg * 0.4 + (hall ? far(c, hall) * 0.12 : 0) - (well ? far(c, well) * 0.1 : 0); why = 'close to the gate, downwind of the hall'; }
        if (key === 'barracks') { v += -dg * 0.15; why = 'backed against the wall the men had to hold'; }
        if (key === 'smithy') { const hay = get(done, 'stables') || get(done, 'store'); v += -dg * 0.25 + (hay ? Math.min(14, far(c, hay)) * 0.3 : 0); why = 'near the gate, but clear of the hay'; }
        if (key === 'store') { v += (c.y - lo) * 1.5 + dg * 0.15; why = 'on dry ground, away from the gate'; }
        if (key === 'garden') { v += kit ? -far(c, kit) * 0.45 : 0; why = kit ? 'a few steps from the kitchen door' : 'in the sun'; }
        if (key === 'orchard') { v += dg * 0.15; why = 'on the ground nobody wanted to build on'; }
        ok.push({ v, c, why });
      }
      if (ok.length || key === 'well') break;
      }
      if (!ok.length) { total -= 9 - no * 0.6; return; }
      ok.sort((a, b) => b.v - a.v); const pick = ok[Math.min(ok.length - 1, chance(no, 7, st) * Math.min(3, ok.length) >> 16)];
      done.push(Object.assign({ key, P, name: key === 'well' && kind === 'crag' ? 'Cistern' : P.name, why: pick.why, left: P.left }, pick.c)); total += pick.v * 0.3 + 3;
    });
    return { done, total };
  }
  let best = null; for (let n = 0; n < 5; n++) { const a = attempt(n); if (!best || a.total > best.total) best = a; }
  place.parts = best.done;

  /* the stone parts of each become walls like any other */
  best.done.forEach((o, i) => {
    const P = o.P, at = (a, b) => ({ x: o.x + o.ax * a - o.az * b, z: o.z + o.az * a + o.ax * b, R: 0 }), W = P.w / 2, D = P.d / 2;
    o.at = at; o.i = i; o.roofed = !!P.courses;
    if (P.area) return;
    const base = { easy: ground.easy, seed: cfg.seed + 90001 + i * 7001, falls: 0, lean: 0, cell: 1.5, pa: 0, part: o.key, tower: 2.4, rob: Math.min(100, Math.round(cfg.rob * 1.25)), water: Math.round(cfg.water * 0.8) };
    const put = (more, plan) => { const w = muri.raise(Object.assign({}, cfg, base, more), ground, Object.assign({ closed: true, gate: null, part: 1 }, plan)); w.part = o; works.push(w); return w; };
    if (o.key === 'well') { o.wall = put({ thick: 0.8, courses: 1, cell: 1.2, bands: 'none' }, { round: { x: o.x, z: o.z, R: 1.7 } }); return; }
    const rise = P.gable ? Math.max(2, Math.round(D * 0.95)) : 0; o.rise = rise || D * 0.62;
    if (o.key === 'chapel') o.wall = put({ thick: 1.7, courses: P.courses }, { v: [at(-W, -D), at(W, -D), Object.assign(at(W, 0), { R: 2.4 }), at(W, D), at(-W, D)], gables: { 4: rise }, open: [{ run: 4, f: .5, lo: 0, hi: 3, w: .5 }, { run: 0, f: .35, lo: 3, hi: 4, w: .4 }, { run: 0, f: .7, lo: 3, hi: 4, w: .4 }, { run: 3, f: .35, lo: 3, hi: 4, w: .4 }, { run: 3, f: .7, lo: 3, hi: 4, w: .4 }] });
    else {
      const open = [{ run: 2, f: .5, lo: 0, hi: P.timber ? 1 : Math.min(3, P.courses - 2), w: o.key === 'stables' ? 1.6 : .5 }];
      if (o.key === 'hall') for (const f of [.16, .33, .67, .84]) open.push({ run: 2, f, lo: 3, hi: 5, w: .4 }, { run: 0, f, lo: 3, hi: 5, w: .4 });
      if (o.key === 'store') for (const f of [.2, .8]) open.push({ run: 2, f, lo: 3, hi: 3, w: .4 });
      if (o.key === 'barracks') open.push({ run: 2, f: .16, lo: 0, hi: 2, w: .5 }, { run: 2, f: .84, lo: 0, hi: 2, w: .5 });
      o.wall = put({ thick: P.timber ? 0.9 : o.key === 'store' ? 2 : 1.6, courses: P.courses, bands: P.timber ? 'none' : cfg.bands }, { v: [at(-W, -D), at(W, -D), at(W, D), at(-W, D)], gables: { 1: rise, 3: rise }, open });
      if (o.key === 'barracks') for (const f of [-1, 1]) { const x = f * W / 3; put({ thick: 1, courses: P.courses - 1, bands: 'none' }, { closed: false, v: [at(x, -D + 1.6), at(x, D - 1.6)] }); }
    }
    if (o.key === 'kitchen') { const c = o.chim = at(-W + 1.6, 0), r = 1.5, q = (a, b) => at(-W + 1.3 + a, b); put({ thick: 1.2, courses: 13, bands: cfg.bands, water: Math.round(cfg.water * 0.55), rob: Math.round(cfg.rob * 0.4) }, { v: [q(-r, -r), q(r, -r), q(r, r), q(-r, r)] }); }
    const p = o.wall.place[0][0]; o.eave = o.wall.base + p.rel0 + P.courses + (P.timber ? 3.2 : 0);
  });
  const roofs = best.done.find(o => o.key === 'hall'); if (roofs) place.events.push({ t: 3, text: 'The hall roof falls in' });
}
root.yard = { fill, HOUSEHOLDS, PARTS };
})(typeof window === 'undefined' ? module.exports : window);
