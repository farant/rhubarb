/* muri.js - the logic of a ruined castle wall. Knows nothing of three.js.
 *
 *   muri.build(cfg) -> place   the ground and its WORKS. A work is one wall
 *                              path (a ring, a wall across a neck, a lone round
 *                              tower) with every cell and its whole history:
 *                              work.states[t] is that wall after t rounds
 *
 * One unit is two feet. A cell is a patch of masonry: a PLACE along the path,
 * a COURSE upward, a LAYER through the wall (0 outer face, 1 core, 2 inner face).
 * Odd courses are shifted by half a cell (running bond).
 *
 * Decay is integers only. The random functions are rhubarb's fixus.c.
 * The plan and the ground use floating point.
 */
(function (root) {
'use strict';
const ONE = 65536;
const VOID = 0, STAND = 1, FALLEN = 2, TAKEN = 3, BURIED = 4;
const FACE = 0, CORE = 1, CORNER = 2, BAND = 3, LINTEL = 4;
const ROUNDS = 16;
const PARAPET = 2;           /* top courses that only the outer face has */

/* ---- fixus ---- */
function scatter(x, y, s) {
  let h = Math.imul(x, 0x9E3779B1) ^ Math.imul(y, 0x85EBCA77) ^ Math.imul(s, 0xC2B2AE3D);
  h ^= h >>> 15; h = Math.imul(h, 0x2C1B3C6D);
  h ^= h >>> 12; h = Math.imul(h, 0x297A2D39);
  h ^= h >>> 15;
  return h >>> 0;
}
const chance = (x, y, s) => scatter(x, y, s) >>> 16;               /* [0, 65536) */
const mul = (a, b) => Math.trunc(a * b / ONE);
const ease = t => mul(mul(t, t), 3 * ONE - 2 * t);
const unit = (x, y, s) => chance(x, y, s) / ONE;                   /* float, for plan and looks */

/* streams: each roll draws from its own, so a new one never disturbs the old */
const S = { GROUND: 11, KNOLL: 12, RESIST: 21, WATER: 22, ROB: 23, FALL: 24, LEAN: 25, JAG: 26 };
const stream = (seed, k) => scatter(seed, k, 77);

/* ---- records ---- */
/* the stone: everything that depends on it. Only granite has been thought about;
 * the other two are guesses to try the idea */
const STONES = {
  granite:   { name: 'Granite',   cell: 2.2, face: 2200, core: 1000, corner: 2900 },
  sandstone: { name: 'Sandstone', cell: 1.8, face: 1450, core: 900,  corner: 1900 },
  limestone: { name: 'Limestone', cell: 2.0, face: 1800, core: 1050, corner: 2500 }
};

/* ---- ground ---- */
function lattice(x, z, step, s) {
  const gx = x / step, gz = z / step, ix = Math.floor(gx), iz = Math.floor(gz);
  let u = gx - ix, v = gz - iz;
  u = u * u * (3 - 2 * u); v = v * v * (3 - 2 * v);
  const a = unit(ix, iz, s), b = unit(ix + 1, iz, s), c = unit(ix, iz + 1, s), d = unit(ix + 1, iz + 1, s);
  return (a + (b - a) * u) * (1 - v) + (c + (d - c) * u) * v;
}
const SITES = ['ring', 'spur', 'crag', 'shore', 'watch'];
const siteOf = cfg => cfg.plan === 'any' ? SITES[scatter(cfg.seed, 3, 505) % SITES.length] : cfg.plan;
const step01 = t => { t = t < 0 ? 0 : t > 1 ? 1 : t; return t * t * (3 - 2 * t); };

/* the lie of the land for each kind of site. 'easy' is the direction of the
 * gentlest way up; u runs along it and v across it */
function makeGround(cfg, kind) {
  const s = stream(cfg.seed, S.GROUND), k = stream(cfg.seed, S.KNOLL), size = cfg.size;
  const rough = (x, z) => (lattice(x, z, 34, s) - 0.5) * 5 + (lattice(x, z, 11, s + 1) - 0.5) * 1.3;
  const a = unit(1, 0, k) * 6.283, b = unit(2, 0, k) * 6.283, easy = unit(3, 0, k) * 6.283;
  const e2 = 0.08 + 0.34 * unit(4, 0, k), e3 = 0.04 + 0.18 * unit(5, 0, k), lift = unit(6, 0, k);
  const ce = Math.cos(easy), se = Math.sin(easy);
  const g = { easy, top: 0, water: null, uv: (u, v) => ({ x: u * ce - v * se, z: u * se + v * ce }) };
  const inner = f => (x, z) => f(x * ce + z * se, z * ce - x * se, x, z);
  if (kind === 'tower') { g.easy = -Math.PI / 2; g.at = (x, z) => rough(x, z) * 0.55; }
  else if (kind === 'ring') {
    g.top = 9 + 8 * lift;
    g.at = (x, z) => {
      const d = Math.hypot(x, z), th = Math.atan2(z, x);
      const edge = size * (1 + e2 * Math.cos(2 * th + a) + e3 * Math.cos(3 * th + b));
      const near = 0.5 + 0.5 * Math.cos(th - easy), t = step01((d - edge) / (size * (0.28 + 0.75 * near * near)));
      return g.top * (1 - t) + rough(x, z) * (0.25 + 0.6 * t);
    };
  } else if (kind === 'spur') {
    /* a tongue of high ground, cliffs on three sides, joined to the hill by a neck */
    g.top = 14 + 9 * lift;
    g.half = u => size * (0.62 + 0.10 * Math.sin(u * 0.09 + a) + (u > 0 ? Math.pow(u / size, 2) * 0.9 : 0)) * (u < 0 ? Math.sqrt(Math.max(0.02, 1 - Math.pow(-u / g.tip, 2.6))) : 1);
    g.tip = size * (1.25 + 0.55 * unit(7, 0, k));
    g.at = inner((u, v, x, z) => {
      const over = u < -g.tip ? Math.hypot(u + g.tip, v) : Math.abs(v) - g.half(u) + (lattice(x, z, 7, s + 2) - 0.5) * 2.4;
      let y = g.top * (1 - step01(over / 7)) + rough(x, z) * 0.4;
      /* the ditch, with a causeway left at the gate */
      if (over < 1) { const d = Math.abs(u - 11.5); if (d < 4.5 && Math.abs(v) > 3.2) y -= 5 * (1 - step01((d - 1.5) / 3)) * step01((Math.abs(v) - 3.2) / 2.5); }
      return y;
    });
  } else if (kind === 'crag') {
    /* a knob of bare rock with one shelf below it on the easy side */
    g.top = 19 + 8 * lift; g.shelf = g.top * 0.45; g.r0 = 11; g.r1 = size * 0.95;
    g.at = (x, z) => {
      const d = Math.hypot(x, z), th = Math.atan2(z, x), near = Math.cos(th - easy);
      const jag = (lattice(x, z, 6, s + 2) - 0.5) * 4, knob = g.top * (1 - step01((d - g.r0 + jag * step01((d - 8) / 4)) / 9));
      const ledge = g.shelf * step01((near + 0.35) / 0.5) * (1 - step01((d - g.r1) / 15));
      return Math.max(knob, ledge) + rough(x, z) * 0.35;
    };
  } else if (kind === 'shore') {
    g.a = size * (0.8 + 0.3 * unit(8, 0, k)); g.b = size * (0.75 + 0.3 * unit(9, 0, k)); g.water = -1.6; g.top = 1;
    g.at = inner((u, v, x, z) => 1 + rough(x, z) * 0.3 - 6.5 * step01((-u - g.a - 5 + (lattice(x, z, 16, s + 2) - 0.5) * 7) / 14));
  } else {
    g.top = 7 + 5 * lift;
    g.at = (x, z) => g.top * (1 - step01((Math.hypot(x, z * (1 + e2)) - 8) / 34)) + rough(x, z) * 0.7;
  }
  return g;
}

/* ---- plan: a polygon of straight runs with towers at its corners ---- */
const sub = (a, b) => ({ x: a.x - b.x, z: a.z - b.z });
const add = (a, b, k) => ({ x: a.x + b.x * k, z: a.z + b.z * k });
const dot = (a, b) => a.x * b.x + a.z * b.z;
const norm = a => { const l = Math.hypot(a.x, a.z) || 1; return { x: a.x / l, z: a.z / l }; };
const out = d => ({ x: d.z, z: -d.x });
const dist = (a, b) => Math.hypot(a.x - b.x, a.z - b.z);

function trace(ground, cfg) {
  /* where the hill has dropped a little below its top, seen from the middle */
  const n = 56, pts = [], level = ground.top - 2.2;
  for (let i = 0; i < n; i++) {
    const th = i / n * 2 * Math.PI, c = Math.cos(th), s = Math.sin(th);
    let r = 14;
    while (r < cfg.size * 1.7 && ground.at(c * r, s * r) > level) r += 0.5;
    pts.push({ x: c * r, z: s * r });
  }
  /* masons build straight: keep only the corners that matter */
  function keep(a, b, tol) {
    let best = 0, at = -1;
    const A = pts[a % n], B = pts[b % n], d = norm(sub(B, A));
    for (let i = a + 1; i < b; i++) {
      const p = sub(pts[i % n], A), off = Math.abs(p.x * d.z - p.z * d.x);
      if (off > best) { best = off; at = i; }
    }
    return best > tol ? keep(a, at, tol).concat([at], keep(at, b, tol)) : [];
  }
  let far = 0;
  for (let i = 0; i < n; i++) if (Math.hypot(pts[i].x, pts[i].z) > Math.hypot(pts[far].x, pts[far].z)) far = i;
  const half = far + n / 2;
  let poly = [far].concat(keep(far, half, 3.2), [half], keep(half, far + n, 3.2)).map(i => pts[i % n]);
  for (let again = true; again && poly.length > 4;) {
    again = false;
    for (let i = 0; i < poly.length; i++) {
      const j = (i + 1) % poly.length;
      if (dist(poly[i], poly[j]) < 20) {
        poly[i] = { x: (poly[i].x + poly[j].x) / 2, z: (poly[i].z + poly[j].z) / 2 };
        poly.splice(j, 1); again = true; break;
      }
    }
  }
  return poly;
}

/* towers and a gate on a line of corners. o: closed, gate (put one), far (longest
 * run without a tower), R */
function dress(poly, ground, o) {
  const n = poly.length, runs = o.closed ? n : n - 1, v = [];
  let gate = -1, best = 1e9, mid = null;
  if (o.gate) for (let i = 0; i < runs; i++) {
    /* the gate goes in the run with the gentlest way up */
    const a = poly[i], b = poly[(i + 1) % n], m = { x: (a.x + b.x) / 2, z: (a.z + b.z) / 2 };
    const q = add(m, out(norm(sub(b, a))), 16);
    const fall = Math.abs(ground.at(m.x, m.z) - ground.at(q.x, q.z)) + (dist(a, b) < 2 * o.R + 14 ? 6 : 0) + (o.gateAt === undefined || o.gateAt === i ? 0 : 99);
    if (fall < best) { best = fall; gate = i; }
  }
  for (let i = 0; i < runs; i++) {
    const a = poly[i], b = poly[(i + 1) % n], len = dist(a, b), d = norm(sub(b, a));
    v.push({ x: a.x, z: a.z, R: o.closed || i > 0 ? o.R : 0 });
    if (i === gate) {
      mid = add(a, d, len / 2);
      const r = o.R * 0.75, off = r + 2.9;
      if (len / 2 > off + r + o.R + 1.5) for (const s of [-1, 1]) { const p = add(mid, d, s * off); v.push({ x: p.x, z: p.z, R: r }); }
    } else {
      const m = Math.ceil(len / o.far);
      for (let j = 1; j < m; j++) { const p = add(a, d, len * j / m); v.push({ x: p.x, z: p.z, R: o.R * 0.9 }); }
    }
  }
  if (!o.closed) v.push({ x: poly[n - 1].x, z: poly[n - 1].z, R: 0 });
  return { closed: !!o.closed, gate: mid, v };
}

/* every wall path of a site: { name, plan, and what differs from the settings } */
function makePlans(cfg, kind, g) {
  const R = cfg.tower, k = stream(cfg.seed, S.KNOLL), P = g.uv, list = [];
  const keep = (x, z, r, more) => list.push(Object.assign({ name: 'keep', plan: { closed: true, gate: null, round: { x, z, R: r } }, thick: Math.min(4, r * 0.5), courses: cfg.courses + 7 }, more));
  if (kind === 'tower') list.push({ name: 'wall', plan: { closed: false, gate: null, v: [{ x: -19, z: 0, R: 0 }, { x: 0, z: 0, R }, { x: 19, z: 0, R: 0 }] } });
  if (kind === 'ring') list.push({ name: 'ring', plan: dress(trace(g, cfg), g, { closed: true, gate: true, far: 46, R }) });
  if (kind === 'watch') keep(0, 0, R * 1.2, { courses: cfg.courses + 9, name: 'watchtower' });
  if (kind === 'shore') {
    const w = (unit(10, 0, k) - 0.5) * 0.24 * g.b;                   /* surveyed, but never quite square */
    list.push({ name: 'fort', plan: dress([P(-g.a, -g.b), P(g.a, -g.b + w), P(g.a, g.b), P(-g.a, g.b - w)], g, { closed: true, gate: true, gateAt: 1, far: 31, R }) });
  }
  if (kind === 'spur') {
    const h0 = g.half(0), bow = 2 + 5 * unit(11, 0, k);
    list.push({ name: 'neck', plan: dress([P(-1, -h0 - 1), P(bow, -h0 * 0.5), P(bow, h0 * 0.5), P(-1, h0 + 1)], g, { gate: true, gateAt: 1, far: 40, R }), thick: cfg.thick + 1 });
    if (unit(12, 0, k) < 0.7) {
      /* the cliff does most of the work: a thin low wall along the brow */
      const pts = [];
      for (let i = 0; i <= 8; i++) { const c = Math.cos(i / 8 * Math.PI), u = -4 - (g.tip * 0.9 - 4) * Math.sin(i / 8 * Math.PI); pts.push(P(u, Math.sign(c) * Math.max(0, Math.min(g.half(u) - 2.5, Math.abs(c) * 99)))); }
      list.push({ name: 'brow', plan: { closed: false, gate: null, v: pts.map(p => ({ x: p.x, z: p.z, R: 0 })) }, thick: 3, courses: Math.max(5, Math.round(cfg.courses * 0.55)) });
    }
    if (unit(13, 0, k) < 0.75) { const q = P(-g.tip * 0.52, 0); keep(q.x, q.z, R * 1.15); }
  }
  if (kind === 'crag') {
    keep(0, 0, Math.min(8, R * 1.15));
    const pts = []; for (const a of [-1.5, -0.95, -0.32, 0.32, 0.95, 1.5]) { const d = Math.abs(a) > 1.2 ? g.r0 + 6 : g.r1 * (0.86 + 0.16 * unit(a * 100 | 0, 5, k)); pts.push(P(Math.cos(a) * d, Math.sin(a) * d)); }
    list.push({ name: 'shelf', plan: dress(pts, g, { gate: true, gateAt: 2, far: 46, R: R * 0.85 }) });
  }
  return list;
}

/* the path: one line along the outer face, out around every tower and back */
function makePath(cfg, plan) {
  if (plan.round) {   /* a tower standing alone: once around, thick, its door above a man's reach */
    const o = plan.round, len = 2 * Math.PI * o.R, e = cfg.easy, b = { x: Math.cos(e), z: Math.sin(e) };
    const holes = [{ s: len / 4, lo: 5, hi: 8, w: 0.9, door: 1 }];
    if (plan.part) holes.length = 0; else for (const [f, lo] of [[0.5, 4], [0.75, 7], [0.02, 10], [0.55, 12], [0.8, 14]]) holes.push({ s: len * f, lo, hi: lo + 2, w: 0.5 });
    return { segs: [{ c: { x: o.x, z: o.z }, q: { x: -b.z, z: b.x }, b, R: o.R, len, t: cfg.thick, kind: 'tower', group: 0, s0: 0, s1: len, holes }], total: len, groups: 1 };
  }
  const segs = [], v = plan.v, n = v.length, runs = plan.closed ? n : n - 1;
  const dirs = []; for (let i = 0; i < runs; i++) dirs.push(norm(sub(v[(i + 1) % n], v[i])));
  const tt = Math.min(cfg.thick * 0.55, cfg.tower * 0.5), jut = 1.6;
  const frame = i => {
    const d1 = dirs[(i - 1 + runs) % runs], d2 = dirs[i % runs];
    const b = norm(add(out(d1), out(d2), 1)), q = { x: -b.z, z: b.x };
    return { d1, d2, b, q };
  };
  let group = 0;
  const line = (p, d, len, t, kind) => { if (len > 0.05) segs.push({ p, d, len, t, kind, group: plan.part ? 0 : group }); };
  for (let i = 0; i < runs; i++) {
    const a = v[i], b = v[(i + 1) % n], d = dirs[i], len = dist(a, b);
    const s0 = a.R ? (a.R - tt) / dot(d, frame(i).q) : 0;
    const s1 = b.R ? (b.R - tt) / dot(d, frame((i + 1) % n).q) : 0;
    line(add(a, d, s0), d, len - s0 - s1, cfg.thick, 'wall');
    if (plan.part) { const g = segs[segs.length - 1]; g.gable = plan.gables && plan.gables[i]; g.holes = (plan.open || []).filter(q => q.run === i).map(q => ({ s: g.len * q.f, lo: q.lo, hi: q.hi, w: q.w })); }
    group++;
    if (b.R) {
      const f = frame((i + 1) % n), R = b.R;
      const p1 = add(b, f.d1, -R / dot(f.d1, f.q)), p2 = add(b, f.d2, R / dot(f.d2, f.q));
      const e1 = add(add(b, f.q, -R), f.b, jut), e2 = add(add(b, f.q, R), f.b, jut);
      line(p1, f.b, dot(sub(e1, p1), f.b), tt, 'tower');
      segs.push({ c: add(b, f.b, jut), q: f.q, b: f.b, R, len: Math.PI * R, t: tt, kind: 'tower', group: plan.part ? 0 : group, holes: plan.part ? null : [{ s: Math.PI * R / 2, lo: 5, hi: 7, w: 0.5 }] });
      line(e2, { x: -f.b.x, z: -f.b.z }, dot(sub(e2, p2), f.b), tt, 'tower');
      group++;
    }
  }
  let s = 0; for (const g of segs) { g.s0 = s; s += g.len; g.s1 = s; }
  return { segs, total: s, groups: Math.max(1, group) };
}
/* point on the outer face at s within a segment, and the way inward */
function onPath(g, s) {
  if (!g.c) return { x: g.p.x + g.d.x * s, z: g.p.z + g.d.z * s, nx: -g.d.z, nz: g.d.x };
  const a = s / g.R, co = -Math.cos(a), si = Math.sin(a);
  const ox = g.q.x * co + g.b.x * si, oz = g.q.z * co + g.b.z * si;
  return { x: g.c.x + ox * g.R, z: g.c.z + oz * g.R, nx: -ox, nz: -oz };
}

/* ---- the masonry ---- */
function build(cfg) {
  const kind = siteOf(cfg), ground = makeGround(cfg, kind);
  const works = makePlans(cfg, kind, ground).map((w, i) => raise(Object.assign({}, cfg, { easy: ground.easy, thick: w.thick || cfg.thick, courses: w.courses || cfg.courses, seed: cfg.seed + i * 7001, name: w.name, falls: i ? Math.ceil(cfg.falls / 3) : cfg.falls }), ground, w.plan));
  const place = { cfg, kind, ground, works, built: 0, gate: null, events: [], parts: [], reach0: cfg.size * 1.7 };
  for (const w of works) { place.gate = place.gate || w.plan.gate; place.events.push(...w.events); }
  if (root.yard) root.yard.fill(place);
  for (const w of works) place.built += w.built;
  place.events.sort((a, b) => a.t - b.t);
  const seen = {}; place.events = place.events.filter(e => { if (!e.once) return true; if (seen[e.once]) return false; return seen[e.once] = true; });
  return place;
}
function raise(cfg, ground, plan) {
  const stone = STONES[cfg.stone], path = makePath(cfg, plan), pa = cfg.pa === undefined ? PARAPET : cfg.pa;
  const N = Math.max(8, Math.round(path.total / (cfg.cell || stone.cell))), ds = path.total / N, closed = plan.closed;
  const segAt = s => { s = Math.min(Math.max(s, 0), path.total - 1e-6); for (const g of path.segs) if (s < g.s1) return g; return path.segs[path.segs.length - 1]; };
  /* two rows of places: even courses, and odd ones shifted half a cell */
  const place = [0, 1].map(odd => { const a = []; for (let k = 0; k < N; k++) {
    let s = (k + 0.5 + odd * 0.5) * ds; if (closed) s %= path.total;
    const g = segAt(s), p = onPath(g, s - g.s0);
    a.push({ g, s, x: p.x, z: p.z, nx: p.nx, nz: p.nz, y: ground.at(p.x + p.nx * g.t / 2, p.z + p.nz * g.t / 2) });
  } return a; });
  let low = 1e9; for (const r of place) for (const p of r) low = Math.min(low, p.y);
  const base = Math.floor(low) - 1;
  /* every run and tower is level along its top; the tops step from one to the next */
  const mean = new Array(path.groups).fill(0), cnt = mean.slice();
  for (const p of place[0]) { mean[p.g.group] += p.y; cnt[p.g.group]++; }
  let H = 0;
  for (const r of place) for (const p of r) {
    const m = cnt[p.g.group] ? mean[p.g.group] / cnt[p.g.group] : p.y;
    p.ground = Math.max(0, Math.floor(p.y - base));
    p.top = Math.max(p.ground + (plan.part ? 1 : 4), Math.round(m - base) + cfg.courses + (p.g.kind === 'tower' && !plan.round && !plan.part ? 3 : 0)) + pa;
    if (p.g.gable) p.top += Math.round(p.g.gable * (1 - Math.abs(p.s - (p.g.s0 + p.g.s1) / 2) / (p.g.len / 2)));
    p.rel0 = Math.round(m - base);
    H = Math.max(H, p.top);
    p.gate = plan.gate ? Math.hypot(p.x - plan.gate.x, p.z - plan.gate.z) : 1e9;
  }
  const M = H * N * 3, id = (h, k, d) => (h * N + k) * 3 + d;
  const at = k => closed ? (k + N) % N : (k < 0 || k >= N ? -1 : k);
  const kind = new Uint8Array(M), first = new Uint8Array(M), resist = new Int32Array(M);
  const sr = stream(cfg.seed, S.RESIST);
  const levels = cfg.bands === 'none' ? 0 : 5;
  const gateH = Math.min(6, cfg.courses - 3);
  for (let h = 0; h < H; h++) for (let k = 0; k < N; k++) {
    const p = place[h & 1][k], rel = h - p.rel0, seg = p.g;
    for (let d = 0; d < 3; d++) {
      const i = id(h, k, d);
      let st = STAND, kd = d === 1 ? CORE : FACE;
      if (h >= p.top) st = VOID;
      else if (h >= p.top - pa && d !== 0) st = VOID;
      else if (pa && h === p.top - 1 && k % 3 === 0) st = VOID;      /* crenels */
      else if (h < p.ground) st = BURIED;
      if (levels && h % levels === 3 && h < p.top - pa - 1) kd = BAND;
      if (!closed && d !== 1 && (k === 0 || k === N - 1)) kd = CORNER;
      if (p.gate < 9 && seg.kind === 'wall') {
        if (p.gate < 2.9 && rel < gateH) { if (st === STAND) st = VOID; }
        else if (p.gate < 5.2 && rel === gateH) kd = LINTEL;
        else if (p.gate < 5.2 && rel < gateH && d !== 1) kd = CORNER;
      }
      /* loops in the front of every tower, and the door of a keep */
      if (seg.holes) for (const o of seg.holes) {
        const off = Math.abs(p.s - seg.s0 - o.s);
        if (off < ds * o.w && rel >= o.lo && rel <= o.hi && h < p.top - pa - (plan.part ? 0 : 1)) st = st === STAND ? VOID : st;
        else if (off < ds * (o.w + 0.8) && rel === o.hi + 1) kd = LINTEL;
      }
      kind[i] = kd; first[i] = st;
      let r = kd === CORE ? stone.core : kd === FACE ? stone.face : kd === CORNER ? stone.corner : kd === BAND ? 3300 : 3000;
      if (h >= p.top - pa) r = r * 6 / 10 | 0;
      resist[i] = mul(r, 39322 + mul(52429, chance(i, 1, sr)));       /* x 0.6 .. 1.4 */
    }
  }
  const site = { pa, cfg, stone, ground, plan, path, N, H, M, ds, base, closed, place, kind, first, resist, id, at, states: [], events: [], falls: [], side: new Uint8Array(M), leans: [] };
  decay(site);
  return site;
}

/* a slow random line along the wall, 0 .. ONE, meeting itself on a ring */
function slow(N, step, s) {
  const P = Math.max(2, Math.round(N / step)), a = new Int32Array(N);
  for (let k = 0; k < N; k++) {
    const pos = Math.trunc(k * P * ONE / N), i = pos >> 16, t = ease(pos & 65535);
    const u = chance(i % P, 0, s), v = chance((i + 1) % P, 0, s);
    a[k] = u + mul(v - u, t);
  }
  return a;
}

/* ---- decay ---- */
function decay(site) {
  const { cfg, N, H, M, place, kind, resist, id, at, closed, pa } = site;
  const st = site.first.slice(), dmg = new Int32Array(M), side = site.side;
  const sw = stream(cfg.seed, S.WATER), sb = stream(cfg.seed, S.ROB), sf = stream(cfg.seed, S.FALL), sl = stream(cfg.seed, S.LEAN), sj = stream(cfg.seed, S.JAG);
  const wet = slow(N, 6, sw), rob = slow(N, 8, sb);
  const alive = i => st[i] === STAND || st[i] === BURIED;
  /* the two places a cell rests on. Where wall meets tower the path jumps sideways:
   * a neighbor along the path that is not really beneath it holds nothing up */
  const rests = [0, 1].map(o => place[o].map((p, k) => (o ? [k, at(k + 1)] : [at(k - 1), k]).map(q => {
    if (q < 0) return -1; const b = place[1 - o][q];
    return Math.hypot(p.x - b.x, p.z - b.z) < site.ds * 0.75 ? q : -1; })));
  site.rests = rests;
  const under = (h, k) => rests[h & 1][k];

  const lap = new Uint8Array(M);   /* how many courses running a cell has only half a bed */
  function support() {
    for (let changed = true; changed;) {
      changed = false; lap.fill(0);
      for (let h = 1; h < H; h++) for (let k = 0; k < N; k++) for (let d = 0; d < 3; d++) {
        const i = id(h, k, d);
        if (st[i] !== STAND) continue;
        const [a, b] = under(h, k);
        const A = a >= 0 && alive(id(h - 1, a, d)), B = b >= 0 && alive(id(h - 1, b, d));
        let ok = A || B;
        if (ok && !(A && B)) { lap[i] = lap[id(h - 1, A ? a : b, d)] + 1; if (lap[i] > 3) ok = false; }   /* steps out no further than three */
        if (!ok && kind[i] === LINTEL) {
          ok = true;
          for (const step of [-1, 1]) {
            let q = k;
            for (;;) {
              if (q < 0 || !alive(id(h, q, d))) { ok = false; break; }
              const [u, v] = under(h, q);
              if ((u >= 0 && alive(id(h - 1, u, d))) || (v >= 0 && alive(id(h - 1, v, d)))) break;
              q = at(q + step); if (q === k) { ok = false; break; }
            }
          }
        }
        if (!ok && d !== 1 && alive(id(h, k, 1))) {
          let gap = 0; while (h - 1 - gap >= 0 && !alive(id(h - 1 - gap, k, d))) gap++;
          ok = gap <= 2;                       /* the face hangs on its core */
        }
        if (!ok) { st[i] = FALLEN; changed = true; }
      }
    }
  }
  const compass = p => ['east', 'southeast', 'south', 'southwest', 'west', 'northwest', 'north', 'northeast'][Math.round(((Math.atan2(-p.nz, -p.nx) + 6.2832) % 6.2832) / 0.7854) % 8];

  function fall(t, n) {
    /* a whole stretch comes down where the wall is weakest already */
    let best = -1, k0 = 0;
    for (let k = closed ? 0 : 1; k < (closed ? N : N - 1); k++) {
      let w = 300, core = 0;
      for (let o = -2; o <= 2; o++) {
        const q = at(k + o); if (q < 0) continue;
        const p = place[0][q];
        for (let h = p.ground; h < p.top; h++) for (let d = 0; d < 3; d++) {
          const x = st[id(h, q, d)];
          if (x === TAKEN) w += h - p.ground <= 3 ? 300 : 200;
          else if (x === FALLEN) w += 40;
          else if (x === VOID && h < p.top - pa) w += 45;
          if (d === 1 && o === 0 && x === STAND && h - p.ground > 4) core++;
        }
      }
      if (core < 2) w = w / 8 | 0;                                     /* already down here */
      if (place[0][k].g.kind === 'tower') w = w * 6 / 10 | 0;          /* round walls hold longer */
      w = mul(w, 26214 + chance(k, n, sf));                            /* x 0.4 .. 1.4 */
      if (w > best) { best = w; k0 = k; }
    }
    const half = ONE + mul(3 * ONE, chance(n, 1, sf)), foot = 1 + (scatter(n, 2, sf) % 4), outward = chance(n, 3, sf) < 45000;
    let gone = 0;
    for (let h = 0; h < H; h++) for (let k = 0; k < N; k++) {
      let o = Math.abs(k - k0); if (closed) o = Math.min(o, N - o);
      const p = place[h & 1][k], up = h - p.ground;
      if (up < foot) continue;
      const reach = half + mul(27525, (up - foot) * ONE) + chance(h, k, sj + n) - 32768;
      if (o * ONE + (h & 1 ? 32768 : 0) > reach) continue;
      for (let d = 0; d < 3; d++) {
        const i = id(h, k, d);
        if (st[i] !== STAND || up < foot + (d === (outward ? 2 : 0) ? 1 : 0)) continue;
        st[i] = FALLEN; side[i] = outward ? 1 : 2; gone++;
      }
    }
    if (!gone) return;
    const p = place[0][k0];
    const where = site.plan.round ? 'of the ' + cfg.name : cfg.name === 'brow' ? 'along the brow' : p.gate < 12 ? 'at the gate' : p.g.kind === 'tower' ? (closed || site.plan.gate ? 'in the ' + compass(p) + ' tower' : 'in the tower') : closed || site.plan.gate ? 'on the ' + compass(p) + ' side' : 'in the wall';
    site.falls.push({ t, k: k0 });
    site.events.push({ t, text: 'A stretch came down ' + where + ', falling ' + (outward ? 'outward' : 'into the yard') });
  }

  /* which rounds see a fall. One tower is a small target: fewer of them reach it */
  const when = {}, falls = N > 60 ? cfg.falls : Math.ceil(cfg.falls / 3);
  for (let n = 0; n < falls; n++) {
    const span = Math.trunc(11 * ONE / falls), t = 3 + ((n * span + mul(span, chance(n, 9, sf))) >> 16);
    (when[t] = when[t] || []).push(n);
  }
  /* one stretch of plain wall leans, more every round */
  if (cfg.lean > 0 && !site.plan.round) {
    const many = closed ? 2 : 1;
    for (let n = 0; n < many; n++) {
      let k = scatter(n, 1, sl) % N, tries = 0;
      while (place[0][k].g.kind !== 'wall' && tries++ < N) k = (k + 1) % N;
      const g = place[0][k].g;
      site.leans.push({ a: g.s0 + g.len * 0.12 * n, b: g.s1 - g.len * 0.3 * unit(n, 3, sl), start: 4 + scatter(n, 2, sl) % 5, way: chance(n, 4, sl) < 49152 ? 1 : -1, group: g.group });
    }
  }

  support();
  for (let i = 0; i < M; i++) if (st[i] === FALLEN) st[i] = site.first[i] = VOID;   /* what could never have stood was never built */
  site.states.push(st.slice());
  const said = {};
  const say = (key, t, text) => { if (!said[key]) { said[key] = 1; site.events.push({ t, text, once: key }); } };
  for (let t = 1; t <= ROUNDS; t++) {
    for (let h = 0; h < H; h++) for (let k = 0; k < N; k++) {
      const p = place[h & 1][k]; if (h < p.ground || h >= p.top) continue;
      const rate = Math.trunc(cfg.water * 6 * (16384 + wet[k] * 1.25) / ONE);
      const [a, b] = h & 1 ? [k, at(k + 1)] : [at(k - 1), k];
      for (let d = 0; d < 3; d++) {
        const i = id(h, k, d); if (st[i] !== STAND) continue;
        let open = 0;
        if (h + 1 >= H || a < 0 || !alive(id(h + 1, a, d))) open += 4;
        if (h + 1 >= H || b < 0 || !alive(id(h + 1, b, d))) open += 4;
        if (d === 1 && (!alive(id(h, k, 0)) || !alive(id(h, k, 2)))) open += 1;
        dmg[i] += rate * open >> 3;
      }
    }
    for (let h = 0; h < H; h++) for (let k = 0; k < N; k++) {
      const p = place[h & 1][k], up = h - p.ground;
      if (up < 0 || up > 5) continue;
      let r = Math.max(0, rob[k] - 17000);
      if (site.plan.gate) r = mul(r, p.gate < 45 ? 104857 : 45875);           /* carts come from the gate side */
      for (let d = 0; d < 3; d += 2) {
        const i = id(h, k, d); if (st[i] !== STAND) continue;
        let x = Math.trunc(cfg.rob * 13 * r / ONE);
        if (kind[i] === CORNER) x = x * 16 / 10 | 0;
        if (kind[i] === BAND && cfg.bands === 'brick') x = x * 6 / 10 | 0;
        if (up === 0 || up > 3) x = x * 6 / 10 | 0;
        dmg[i] += x;
        if (x > 0 && dmg[i] >= resist[i]) { st[i] = TAKEN; say('rob', t, 'Neighbors begin carting off the cut stone'); }
      }
    }
    for (let i = 0; i < M; i++) if (st[i] === STAND && dmg[i] >= resist[i]) st[i] = FALLEN;
    for (const n of when[t] || []) fall(t, n);
    support();
    if (!said.para && pa) {
      let had = 0, has = 0;
      for (let h = 0; h < H; h++) for (let k = 0; k < N; k++) if (h >= place[h & 1][k].top - pa) { const i = id(h, k, 0); had += site.first[i] === STAND; has += st[i] === STAND; }
      if (has * 2 < had) say('para', t, 'Half the battlements are gone');
    }
    if (site.plan.gate && !said.gate) for (let i = 0; i < M; i++) if (kind[i] === LINTEL && site.first[i] === STAND && st[i] !== STAND && place[(i / 3 / N | 0) & 1][(i / 3 | 0) % N].gate < 2.9) { say('gate', t, 'The gate arch is lost'); break; }
    for (const l of site.leans) if (l.start === t && cfg.lean > 0) site.events.push({ t, text: 'A length of wall starts to lean ' + (l.way > 0 ? 'outward' : 'inward') });
    site.states.push(st.slice());
  }
  site.events.sort((a, b) => a.t - b.t);
  site.built = count(site.first);
}
function count(st) { let n = 0; for (let i = 0; i < st.length; i++) if (st[i] === STAND || st[i] === FALLEN || st[i] === TAKEN) n++; return n; }
function tally(st) { const r = { stand: 0, fallen: 0, taken: 0 }; for (let i = 0; i < st.length; i++) { if (st[i] === STAND) r.stand++; else if (st[i] === FALLEN) r.fallen++; else if (st[i] === TAKEN) r.taken++; } return r; }

/* how high the rubble lies against each face, by place */
function rubble(site, t) {
  const { N, H, place, id, side, cfg, closed, at } = site, st = site.states[t], r = [new Float64Array(N), new Float64Array(N)];
  for (let h = 0; h < H; h++) for (let k = 0; k < N; k++) for (let d = 0; d < 3; d++) {
    const i = id(h, k, d); if (st[i] !== FALLEN) continue;
    const g = place[0][k].g, w = d === 1 ? g.t * 0.6 : g.t * 0.2;
    const o = side[i] === 1 ? 0.75 : side[i] === 2 ? 0.25 : d === 0 ? 1 : d === 2 ? 0 : 0.5;
    r[0][k] += w * o; r[1][k] += w * (1 - o);
  }
  return r.map(v => {
    for (let n = 0; n < 3; n++) { const c = v.slice(); for (let k = 0; k < N; k++) { const a = at(k - 1), b = at(k + 1); v[k] = ((a < 0 ? c[k] : c[a]) + 2 * c[k] + (b < 0 ? c[k] : c[b])) / 4; } }
    return Array.from(v, x => Math.min(8, Math.sqrt(2 * x * 1.35 * cfg.rubble / 100 * 0.7)));   /* 35 degrees */
  });
}

root.muri = { build, raise, siteOf, SITES, onPath, rubble, tally, scatter, chance, unit, stream, STONES, ROUNDS, PARAPET, VOID, STAND, FALLEN, TAKEN, BURIED, FACE, CORE, CORNER, BAND, LINTEL };
})(typeof window === 'undefined' ? module.exports : window);
