/* view.js - draws what muri.js decided. Decides nothing about what stands. */
(function () {
'use strict';
const T = THREE, U = muri.unit;
const LOOK = {
  granite:   { face: [.60, .60, .64], core: [.45, .42, .40], corner: [.69, .69, .72], slab: [.40, .41, .46] },
  sandstone: { face: [.74, .54, .37], core: [.58, .42, .30], corner: [.81, .62, .44], slab: [.50, .31, .23] },
  limestone: { face: [.80, .77, .67], core: [.62, .57, .47], corner: [.88, .85, .76], slab: [.55, .53, .49] }
};
const BRICK = [.55, .33, .26];
/* linear colors. leaf: maple; birch; vine: the climber; null = bare */
const YEAR = {
  spring: { grass: [.12, .20, .045], tuft: [.13, .22, .05], leaf: [.24, .33, .08], birch: [.28, .38, .10], vine: [.12, .22, .05], bush: [.12, .22, .05], fern: [.18, .32, .06], flower: [.75, .72, .80], sky: ['#7f9fc4', '#d9dcd8', '#dfe3cf'], fog: 0xdcdfd2 },
  summer: { grass: [.105, .145, .05], tuft: [.115, .165, .05], leaf: [.12, .18, .04], birch: [.17, .25, .06], vine: [.06, .13, .03], bush: [.07, .13, .03], fern: [.10, .20, .04], flower: [.70, .55, .10], sky: ['#8d7ba6', '#e9b9a4', '#d9a893'], fog: 0xe3b5a4 },
  autumn: { grass: [.15, .125, .05], tuft: [.24, .18, .07], leaf: [.42, .10, .03], birch: [.50, .31, .04], vine: [.30, .03, .025], bush: [.24, .10, .04], fern: [.36, .20, .06], flower: [.45, .20, .45], sky: ['#6f86a6', '#e5cfae', '#e2c496'], fog: 0xe2cba6 },
  winter: { grass: [.62, .66, .74], tuft: [.36, .28, .17], leaf: null, birch: null, bush: [.13, .09, .08], fern: null, flower: null, snow: 1, sky: ['#8f9cb4', '#d5d8e0', '#e4e3e6'], fog: 0xdcdee5 }
};
const SNOW = [.72, .76, .84], mix = (a, b, k) => a.map((q, i) => q * (1 - k) + b[i] * k);

/* two small pictures: laid stones, and rubble in mortar */
function picture(draw) {
  const c = document.createElement('canvas'); c.width = c.height = 256;
  draw(c.getContext('2d'));
  const t = new T.CanvasTexture(c); t.wrapS = t.wrapT = T.RepeatWrapping; t.anisotropy = 4; t.encoding = T.sRGBEncoding; return t;
}
const laid = picture(g => {
  g.fillStyle = '#8d8780'; g.fillRect(0, 0, 256, 256);
  for (let r = 0; r < 8; r++) { let x = r % 2 * -17 - 6, i = 0;
    while (x < 256) { const w = 30 + U(r, i, 3) * 26, v = 215 + U(r, i, 4) * 40 | 0; g.fillStyle = `rgb(${v},${v},${v})`;
      for (const o of [0, 256]) { g.beginPath(); g.roundRect ? g.roundRect(x + o + 1.5, r * 32 + 1.5, Math.min(w, 262 - x) - 3, 29, 4) : g.rect(x + o + 1.5, r * 32 + 1.5, w - 3, 29); g.fill(); } x += w; i++; } }
});
const rough = picture(g => {
  g.fillStyle = '#a39a90'; g.fillRect(0, 0, 256, 256);
  for (let i = 0; i < 230; i++) { const x = U(i, 1, 9) * 256, y = U(i, 2, 9) * 256, r = 7 + U(i, 3, 9) * 11, v = 185 + U(i, 4, 9) * 70 | 0;
    g.fillStyle = `rgb(${v},${v},${v})`;
    for (const a of [-256, 0, 256]) for (const b of [-256, 0, 256]) { g.beginPath(); g.ellipse(x + a, y + b, r, r * .7, U(i, 5, 9) * 3, 0, 7); g.fill(); } }
});
const M = {
  laid: new T.MeshStandardMaterial({ map: laid, vertexColors: true, roughness: .95 }),
  rough: new T.MeshStandardMaterial({ map: rough, vertexColors: true, roughness: 1 }),
  land: new T.MeshStandardMaterial({ vertexColors: true, roughness: 1, flatShading: true }),
  heap: new T.MeshStandardMaterial({ map: rough, vertexColors: true, roughness: 1, flatShading: true }),
  block: new T.MeshStandardMaterial({ roughness: 1, flatShading: true }),
  man: new T.MeshStandardMaterial({ color: 0xc8321f, roughness: .7 })
};

function Bag() { this.p = []; this.c = []; this.u = []; this.i = []; }
Bag.prototype.quad = function (a, b, c, d, col, uv, k) {
  const n = this.p.length / 3; this.p.push(...a, ...b, ...c, ...d); this.u.push(...uv);
  for (let i = 0; i < 4; i++) { const m = k ? k[i] : 1; this.c.push(col[0] * m, col[1] * m, col[2] * m); }
  this.i.push(n, n + 1, n + 2, n, n + 2, n + 3);
};
Bag.prototype.mesh = function (mat) {
  const g = new T.BufferGeometry();
  g.setAttribute('position', new T.Float32BufferAttribute(this.p, 3));
  g.setAttribute('color', new T.Float32BufferAttribute(this.c, 3));
  if (this.u.length) g.setAttribute('uv', new T.Float32BufferAttribute(this.u, 2));
  g.setIndex(this.i); g.computeVertexNormals();
  const m = new T.Mesh(g, mat); m.castShadow = m.receiveShadow = true; return m;
};

const lin = c => c.map(v => Math.pow(v, 2.2));

/* the standing wall at round t */
function walls(site, t) {
  const { N, H, place, kind, first, id, at, cfg, path, ds, base, closed, pa } = site, st = site.states[t];
  const look = LOOK[cfg.stone], col = { 0: lin(look.face), 1: lin(look.core), 2: lin(look.corner), 3: lin(cfg.bands === 'brick' ? BRICK : look.slab), 4: lin(look.corner) };
  const year = YEAR[cfg.season], grass = [.10, .15, .04], old = Math.max(0, t - 1) / 15 * cfg.growth / 60;
  const L = new Bag(), R = new Bag();
  const solid = i => st[i] === 1 || st[i] === 4;
  const lean = (s, up) => { let o = 0; for (const l of site.leans) if (t >= l.start && s > l.a && s < l.b) o += l.way * (t - l.start + 1) / 12 * cfg.lean / 100 * .34 * Math.max(0, up) * Math.min(1, (s - l.a) / 2, (l.b - s) / 5); return o; };
  const depth = (g, d) => d === 0 ? 0 : d === 3 ? g.t : d === 1 ? g.t * .2 : g.t * .8;
  for (let h = 0; h < H; h++) for (let k = 0; k < N; k++) {
    const p = place[h & 1][k], odd = h & 1;
    if (h >= p.top || h < p.ground - 2) continue;
    const s0 = (k + odd / 2) * ds, s1 = s0 + ds;
    for (let d = 0; d < 3; d++) {
      const i = id(h, k, d); if (!solid(i)) continue;
      const above = odd ? [k, at(k + 1)] : [at(k - 1), k];
      const topOpen = h + 1 >= H || above[0] < 0 || above[1] < 0 || !solid(id(h + 1, above[0], d)) || !solid(id(h + 1, above[1], d));
      const lowOpen = h > 0 && (() => { const a = above; return a[0] < 0 || a[1] < 0 || !solid(id(h - 1, a[0], d)) || !solid(id(h - 1, a[1], d)); })();
      const same = place[odd], kl = at(k - 1), kr = at(k + 1);
      const L0 = kl < 0 || !solid(id(h, kl, d)) || same[kl].g.group !== p.g.group, R0 = kr < 0 || !solid(id(h, kr, d)) || same[kr].g.group !== p.g.group;
      const F = d === 0 || !solid(id(h, k, d - 1)), B = d === 2 || !solid(id(h, k, d + 1));
      if (!(topOpen || lowOpen || L0 || R0 || F || B)) continue;
      const broke = topOpen && !(h === p.top - 1 || (pa && d !== 0 && h === p.top - 3) || (h + 1 < H && first[id(h + 1, k, d)] === 0));
      const shade = .88 + .24 * U(i, 1, 5), wet = growth.dampOf(p, d === 2), foot0 = Math.max(0, 1 - (h - p.ground) / 6);
      /* moss at the foot and on faces turned from the sun; pale lichen where it is dry */
      const moss = Math.min(.6, old * (wet * .5 + foot0 * .7) * (U(i, 8, 5) + .2)), lichen = U(i, 9, 5) < .3 * old * (1.2 - wet) ? .3 : 0;
      const c = mix(mix(col[kind[i]].map(v => v * shade), grass, moss), [.42, .39, .18], lichen);
      const y0 = base + h, held = a => a >= 0 && h + 1 < H && solid(id(h + 1, a, d)), tops = [0, 1, 2, 3].map(q => broke && !held(above[q & 1]) ? y0 + 1 - .5 * U(i, 10 + q, 5) : y0 + 1);
      const mossy = broke && cfg.growth > 0 ? Math.min(.85, Math.max(0, (t - 3) / 9) * cfg.growth / 70) * (U(i, 7, 5) > .25 ? 1 : .25) : 0;
      const tc = year.snow ? mix(c, SNOW, .9) : mix(c, year.grass, mossy);
      /* a cell that turns a corner is drawn in pieces, one for each straight part or arc */
      let a = s0;
      while (a < s1 - 1e-4) {
        const w = closed ? a % path.total : a; if (w >= path.total - 1e-6) break;
        let g = path.segs[path.segs.length - 1]; for (const q of path.segs) if (w < q.s1 - 1e-6) { g = q; break; }
        let b = Math.min(s1, a + (g.s1 - w));
        if (g.c) b = Math.min(b, (Math.floor(a / ds * 2 + 1e-6) + 1) * ds / 2);   /* same facets in every course */
        const A = muri.onPath(g, w - g.s0), Z = muri.onPath(g, w - g.s0 + b - a), up = h - p.ground;
        const pt = (P, s, e, y) => { const q = depth(g, e) - lean(s, y - base - p.ground); return [P.x + P.nx * q, y, P.z + P.nz * q]; };
        const o0 = pt(A, w, d, y0), o1 = pt(Z, w + b - a, d, y0), i0 = pt(A, w, d + 1, y0), i1 = pt(Z, w + b - a, d + 1, y0);
        const O0 = pt(A, w, d, tops[0]), O1 = pt(Z, w + b - a, d, tops[1]), I0 = pt(A, w, d + 1, tops[2]), I1 = pt(Z, w + b - a, d + 1, tops[3]);
        const br = kind[i] === 3 && cfg.bands === 'brick' ? 2.5 : 1, u0 = w / 8 * br, u1 = (w + b - a) / 8 * br, v0 = y0 / 8 * br, v1 = (y0 + 1) / 8 * br;
        const e0 = depth(g, d) / 8, e1 = depth(g, d + 1) / 8;
        const foot = up < 2 ? [.72, .72, .9, .9] : null;
        if (F) (d === 0 ? L : R).quad(o1, o0, O0, O1, c, [u1, v0, u0, v0, u0, v1, u1, v1], foot);
        if (B) (d === 2 ? L : R).quad(i0, i1, I1, I0, c, [u0, v0, u1, v0, u1, v1, u0, v1], foot);
        if (topOpen) R.quad(O0, I0, I1, O1, tc, [u0, e0, u0, e1, u1, e1, u1, e0]);
        if (lowOpen) R.quad(o0, o1, i1, i0, c, [u0, e0, u1, e0, u1, e1, u0, e1], [.6, .6, .6, .6]);
        if (L0 && a === s0) R.quad(o0, i0, I0, O0, c, [e0, v0, e1, v0, e1, v1, e0, v1]);
        if (R0 && b === s1 || (g.s1 - w) <= b - a + 1e-6 && !g.c) R.quad(i1, o1, O1, I1, c, [e1, v0, e0, v0, e0, v1, e1, v1]);
        a = b;
      }
    }
  }
  return [L.mesh(M.laid), R.mesh(M.rough)];
}

/* the rubble at round t: heaps along both feet, and loose blocks on them */
function heaps(site, t) {
  const { N, place, cfg, ds, closed, ground } = site, r = muri.rubble(site, t);
  const look = LOOK[cfg.stone], dirt = lin(look.core), year = YEAR[cfg.season], green = year.snow ? SNOW : year.grass, grown = year.snow ? .85 : Math.min(.8, Math.max(0, (t - 2) / 11) * cfg.growth / 75);
  const bag = new Bag(), spots = [];
  const rows = [];
  for (let k = 0; k < N; k++) {
    const p = place[0][k], g = p.g, wob = n => .75 + .5 * U(k, n, 31);
    const ho = r[0][k] * wob(1), room = site.part ? (site.part.key === 'well' ? .2 : site.part.P.d * .42) : g.kind === 'tower' ? Math.max(.6, (g.R || cfg.tower) - g.t - .3) : 99, hi = Math.min(r[1][k] * wob(2), 7);
    const P = (dep, y) => { const x = p.x + p.nx * dep, z = p.z + p.nz * dep; const gy = ground.at(x, z); return [x, y === null ? gy - .35 : gy + y, z]; };
    const wo = ho * 1.43 * wob(3) + .1, wi = Math.min(room, hi * 1.43 * wob(4) + .1);
    rows.push({ pts: [P(-wo, null), P(-wo * .5, ho * .56 * wob(5) - .1), P(.05, ho - .1), P(g.t * .5, Math.max(ho, hi) * .95 - .1), P(g.t - .05, hi - .1), P(g.t + wi * .5, hi * .56 * wob(6) - .1), P(g.t + wi, null)], some: ho + hi > .35, grp: g.group });
    if (cfg.rubble > 4) for (let n = 0; n < (site.part ? 2 : 5); n++) {
      const outer = n % 2 === 0, hh = outer ? ho : hi, wd = outer ? wo : wi; if (hh < .4 || U(k, n, 41) > .35 + hh * .16) continue;
      const f = Math.pow(U(k, n, 42), .7) * (outer ? 1.5 : g.kind === 'tower' ? .8 : 1.4), dep = outer ? -wd * f - .3 : g.t + wd * f + .3;
      const q = P(dep, Math.max(0, hh * (1 - f)) - .12); const along = (U(k, n, 43) - .5) * ds;
      spots.push({ x: q[0] - p.nz * along, y: q[1], z: q[2] + p.nx * along, s: .7 + .5 * U(k, n, 44), r: n * 91 + k });
    }
  }
  for (let k = 0; k < (closed ? N : N - 1); k++) {
    const a = rows[k], b = rows[(k + 1) % N]; if (!a.some && !b.some) continue;
    for (let j = 0; j < 6; j++) {
      const m = grown * (U(k, j, 51) > .3 ? 1 : .35), sh = .8 + .35 * U(k, j, 52), c = dirt.map((v, q) => (v * (1 - m) + green[q] * m) * sh);
      bag.quad(a.pts[j], a.pts[j + 1], b.pts[j + 1], b.pts[j], c, [k / 4, j / 3, k / 4, (j + 1) / 3, (k + 1) / 4, (j + 1) / 3, (k + 1) / 4, j / 3]);
    }
  }
  site.rows = rows;
  const all = []; if (bag.i.length) all.push(bag.mesh(M.heap));
  if (spots.length) {
    const g = new T.BoxGeometry(1.5, .95, 1), m = new T.InstancedMesh(g, M.block, spots.length), o = new T.Object3D(), c = new T.Color(), f = lin(look.face), br = lin(BRICK);
    spots.forEach((s, i) => { o.position.set(s.x, s.y + .2, s.z); o.rotation.set((U(s.r, 1, 61) - .5) * .9, U(s.r, 2, 61) * 6, (U(s.r, 3, 61) - .5) * .9); o.scale.setScalar(s.s); o.updateMatrix(); m.setMatrixAt(i, o.matrix);
      const q = cfg.bands === 'brick' && U(s.r, 4, 61) < .14 ? br : f, v = .75 + .4 * U(s.r, 5, 61); c.setRGB(q[0] * v, q[1] * v, q[2] * v); m.setColorAt(i, c); });
    m.castShadow = m.receiveShadow = true; all.push(m);
  }
  return all;
}

const conePine = new T.ConeGeometry(1, 1, 7), ball = new T.IcosahedronGeometry(1, 1), stick = new T.CylinderGeometry(.5, .7, 1, 6), lump = new T.DodecahedronGeometry(1, 0);
function many(geo, list, colour, mat) {
  if (!list.length) return null;
  const m = new T.InstancedMesh(geo, mat || M.block, list.length), o = new T.Object3D(), c = new T.Color();
  list.forEach((s, i) => { o.position.set(s.x, s.y, s.z); o.rotation.set(s.a || 0, s.b || 0, s.c || 0, s.yx ? 'YXZ' : 'XYZ'); o.scale.set(s.sx, s.sy, s.sz || s.sx); o.updateMatrix(); m.setMatrixAt(i, o.matrix); const v = colour(s); c.setRGB(v[0], v[1], v[2]); m.setColorAt(i, c); });
  m.castShadow = !mat; m.receiveShadow = true; return m;
}
/* a fan of blades, and a fern: flat leaves seen from both sides */
function leaves(n, tall, wide, droop) {
  const p = [], ix = [];
  for (let i = 0; i < n; i++) { const a = i / n * 6.283 + i, c = Math.cos(a), s = Math.sin(a), k = p.length / 3;
    p.push(-s * wide, 0, c * wide, s * wide, 0, -c * wide, c * .5 - s * wide * .8, tall, s * .5 + c * wide * .8, c * .5 + s * wide * .8, tall, s * .5 - c * wide * .8, c, tall * droop, s);
    ix.push(k, k + 1, k + 3, k, k + 3, k + 2, k + 2, k + 3, k + 4); }
  for (let i = 0, m = ix.length; i < m; i += 3) ix.push(ix[i], ix[i + 2], ix[i + 1]);   /* both sides, both lit from above */
  const g = new T.BufferGeometry(); g.setAttribute('position', new T.Float32BufferAttribute(p, 3)); g.setIndex(ix); g.computeVertexNormals();
  const q = g.attributes.normal; for (let i = 0; i < q.count; i++) q.setXYZ(i, 0, 1, 0); return g;
}
const tuftGeo = leaves(8, .8, .09, 1.15), fernGeo = leaves(6, .7, .15, .35), nettleGeo = leaves(7, 1.5, .16, .9), box = new T.BoxGeometry(1, 1, 1), clump = new T.IcosahedronGeometry(1, 0), twig = new T.CylinderGeometry(.7, 1, 1, 5);
M.leaf = new T.MeshStandardMaterial({ roughness: 1 });
/* branches, roots and trunks: a list of { a, b, r } */
function limbs(list) {
  if (!list.length) return null;
  const m = new T.InstancedMesh(twig, M.block, list.length), o = new T.Object3D(), c = new T.Color(), up = new T.Vector3(0, 1, 0), d = new T.Vector3();
  list.forEach((s, i) => { d.set(s.b[0] - s.a[0], s.b[1] - s.a[1], s.b[2] - s.a[2]); const l = d.length(); o.position.set((s.a[0] + s.b[0]) / 2, (s.a[1] + s.b[1]) / 2, (s.a[2] + s.b[2]) / 2); o.quaternion.setFromUnitVectors(up, d.normalize()); o.scale.set(s.r, l, s.r); o.updateMatrix(); m.setMatrixAt(i, o.matrix); c.setRGB(...s.c); m.setColorAt(i, c); });
  m.castShadow = m.receiveShadow = true; return m;
}
const BARK = { birch: [.68, .66, .62], golden: [.42, .27, .11], pine: [.10, .065, .05], maple: [.16, .13, .11], cherry: [.13, .06, .05] };

/* how near a point is to the nearest wall */
function nearWall(place, x, z) { let b = 1e9; for (const w of place.works) for (let k = 0; k < w.N; k += 2) { const p = w.place[0][k], q = Math.hypot(p.x + p.nx * 2 - x, p.z + p.nz * 2 - z); if (q < b) b = q; } return b; }

/* roofs, timbers, floors, paths: everything in the yard that is not masonry */
function court(place, t) {
  const { cfg, ground, parts } = place; if (!parts.length) return [];
  const year = YEAR[cfg.season], bag = new Bag(), flatBag = new Bag(), blocks = [], look = LOOK[cfg.stone], stone = lin(look.face), old = Math.min(1, t / 9);
  flatBag.quad = function (a, b, c, d, col, uv) { const up = (b[2] - a[2]) * (c[0] - a[0]) - (b[0] - a[0]) * (c[2] - a[2]) > 0; Bag.prototype.quad.call(this, ...(up ? [a, b, c, d] : [d, c, b, a]), col, uv); };
  const wood = [.20, .14, .10], shingle = [.23, .17, .14], pt = (o, a, b, y) => { const q = o.at(a, b); return [q.x, y, q.z]; };
  const put = (o, a, b, y, sx, sy, sz, col, tip) => { const q = o.at(a, b); blocks.push({ i: blocks.length, x: q.x, y, z: q.z, sx, sy, sz, b: -Math.atan2(o.az, o.ax), c: tip || 0, col: year.snow && sy > .3 ? mix(col, SNOW, .25) : col }); };
  const gy = (o, a, b) => { const q = o.at(a, b); return ground.at(q.x, q.z); };

  /* trodden ways from the gate, slowly lost under grass */
  if (place.gate && t < 11 && !year.snow) for (const o of parts) { if (!['hall', 'well', 'stables', 'kitchen'].includes(o.key)) continue;
    const g = place.gate, e = o.at(0, o.key === 'well' ? 0 : o.P.d / 2 + .5), dx = e.x - g.x, dz = e.z - g.z, l = Math.hypot(dx, dz), n = Math.max(2, Math.round(l / 1.6)), nx = -dz / l, nz = dx / l; let last = null;
    for (let i = 0; i <= n; i++) { const f = i / n, bend = Math.sin(f * Math.PI) * (U(o.i, 1, 211) - .5) * l * .22, w = .8 + .3 * U(i, o.i, 212), x = g.x + dx * f + nx * bend, z = g.z + dz * f + nz * bend, A = [x - nx * w, 0, z - nz * w], B = [x + nx * w, 0, z + nz * w]; A[1] = ground.at(A[0], A[2]) + .07; B[1] = ground.at(B[0], B[2]) + .07;
      if (last) flatBag.quad(last[1], last[0], A, B, mix([.24, .18, .11], year.grass, t / 11), []); last = [A, B]; } }

  /* dry summers show buried footings: thin soil over stone, so the grass burns pale */
  if (cfg.season === 'summer' && t > 4) for (const w of place.works) { if (!w.part || w.part.key === 'well') continue; const st = w.states[t]; for (let k = 0; k < w.N; k++) { const p = w.place[0][k], q = w.at(k + 1); if (q < 0) continue; const r = w.place[0][q]; if (st[w.id(p.ground + 1, k, 1)] === 1 || Math.hypot(p.x - r.x, p.z - r.z) > w.ds * 1.6) continue; const f = (P, d) => { const x = P.x + P.nx * d, z = P.z + P.nz * d; return [x, ground.at(x, z) + .08, z]; }; flatBag.quad(f(p, -.3), f(p, p.g.t + .3), f(r, r.g.t + .3), f(r, -.3), [.25, .215, .10], []); } }

  for (const o of parts) {
    const P = o.P, W = P.w / 2, D = P.d / 2, y0 = gy(o, 0, 0);
    if (o.roofed) {
      const n = Math.max(3, Math.round(P.w / 2)), ew = P.gable ? W - .3 : W + .3, ed = D + .55, dip = .55 * o.rise / D, H = (b) => o.eave + o.rise * (1 - Math.abs(b) / D) + .12;
      for (let s = -1; s <= 1; s += 2) for (let i = 0; i < n; i++) {
        const a0 = -ew + i / n * 2 * ew, a1 = -ew + (i + 1) / n * 2 * ew;
        if (t < 2 + 5 * U(i, o.i * 2 + s, 221)) { const m = (a0 + a1) / 2, A = pt(o, m, 0, H(0) - .4), B = pt(o, m, s * D, H(D) - .4); o.beams = o.beams || []; blocks.push({ i: i + 40, x: (A[0] + B[0]) / 2, y: (A[1] + B[1]) / 2, z: (A[2] + B[2]) / 2, sx: .22, sy: .22, sz: Math.hypot(D, o.rise), b: -Math.atan2(o.az, o.ax), a: Math.atan2(o.rise, D) * s, yx: 1, col: wood }); }
        for (let j = 0; j < 3; j++) { if (t >= 1 + 3 * U(i * 3 + j, o.i * 2 + s, 222)) continue; const b0 = s * j / 3 * ed, b1 = s * (j + 1) / 3 * ed, v = .8 + .4 * U(i * 3 + j, o.i, 223), c = (year.snow ? mix(shingle, SNOW, .85) : t ? mix(shingle, year.grass, .25) : shingle).map(q => q * v), q4 = [pt(o, a0, b0, H(b0)), pt(o, a1, b0, H(b0)), pt(o, a1, b1, H(b1)), pt(o, a0, b1, H(b1))], uv = [i / 2, j / 2, (i + 1) / 2, j / 2, (i + 1) / 2, (j + 1) / 2, i / 2, (j + 1) / 2]; bag.quad(...q4, c, uv); bag.quad(q4[3], q4[2], q4[1], q4[0], wood, uv); }
      }
      if (P.timber) { const m = Math.round(P.w / 2.3), sill = o.eave - 3.3;
        for (let i = 0; i <= m; i++) for (const b of [-D + .3, D - .3]) { const a = (i / m * 2 - 1) * (W - .3), die = 2 + 5 * U(i, b > 0 ? 1 : 2, 231 + o.i); if (t < die) put(o, a, b, sill + 1.6, .32, 3.4, .32, wood, t > 1 ? (U(i, 3, 231) - .5) * .12 * t : 0);
          if (i < m && b < 0 && t < 1 + 3 * U(i, 4, 231 + o.i)) put(o, a + (W - .3) / m, b, sill + 1.6, (W - .3) / m * 2, 3.2, .14, mix(wood, [.3, .24, .18], .4)); }
        for (const a of [-W + .3, W - .3]) if (t < 1 + 3 * U(a > 0 ? 1 : 2, 5, 231 + o.i)) put(o, a, 0, sill + 1.6, .14, 3.2, P.d - .6, mix(wood, [.3, .24, .18], .4)); }
      if (t > 1 && t < 9) for (let i = 0; i < 5; i++) put(o, (U(i, 1, 241 + o.i) - .5) * P.w * .8, (U(i, 2, 241 + o.i) - .5) * P.d * .7, y0 + .3, .25, .25, 2 + 2.5 * U(i, 3, 241), wood.map(q => q * (1 - t * .05)), .1);
      /* a worn floor, going to turf */
      const fl = o.key === 'smithy' ? mix([.05, .045, .045], year.grass, old * .25) : mix(P.timber ? [.20, .15, .10] : [.30, .27, .23], year.grass, Math.min(.92, t / 9)); const nx = 5, nz = 3;
      for (let i = 0; i < nx; i++) for (let j = 0; j < nz; j++) { const c = (a, b) => { const A = (a / nx * 2 - 1) * (W - .5), B = (b / nz * 2 - 1) * (D - .5); return pt(o, A, B, gy(o, A, B) + .1); }; flatBag.quad(c(i, j), c(i, j + 1), c(i + 1, j + 1), c(i + 1, j), fl, []); }
    }
    if (o.key === 'hall') { put(o, 0, 0, gy(o, 0, 0) + .15, 3, .5, 2, stone.map(q => q * .8)); put(o, 0, 0, gy(o, 0, 0) + .3, 1.8, .3, 1.1, [.03, .03, .03]); }
    if (o.key === 'chapel') { put(o, W - .2, 0, gy(o, W - .2, 0) + .8, 1.1, .3, 2.2, stone); put(o, W - .2, 0, gy(o, W - .2, 0) + .35, .8, .9, 1.7, stone.map(q => q * .85)); }
    if (o.key === 'stables') { for (let i = 0; i < 8; i++) put(o, -W + 1.4 + i * (P.w - 2.8) / 7, .7, gy(o, 0, .7) + .16, 1.5, .16, .5, stone.map(q => q * .55)); const a = W - 2.2, b = D + 1.7, y = gy(o, a, b); put(o, a, b, y + .35, 3, .8, 1.2, stone.map(q => q * .85)); put(o, a, b, y + .72, 2.5, .1, .75, [.04, .07, .08]); }
    if (o.key === 'smithy') { put(o, 0, -D + 1.7, gy(o, 0, -D + 1.7) + .5, 2, 1.1, 1.4, stone.map(q => q * .5)); for (let i = 0; i < 16; i++) { const a = (U(i, 1, 251) - .5) * 7, b = D + (U(i, 2, 251) - .3) * 3.5; put(o, a, b, gy(o, a, b) + .1, .5, .35, .4, [.04, .035, .04], U(i, 3, 251)); } }
    if (o.key === 'well') { const c = new T.Mesh(new T.CircleGeometry(1.0, 12), new T.MeshStandardMaterial({ color: 0x05080a, roughness: .3 })); c.rotation.x = -Math.PI / 2; c.position.set(o.x, y0 + .16, o.z); o.dark = c; if (t < 3) { for (const s of [-1, 1]) put(o, s * 1.5, 0, y0 + 2.2, .25, 4, .25, wood); put(o, 0, 0, y0 + 4.2, 3.6, .28, .28, wood); } }
    if (o.key === 'garden' && t < 7) for (let i = 0; i < 4; i++) { const b = (i - 1.5) * 1.9; for (let j = 0; j < 3; j++) { const a = (j - 1) * 3; put(o, a, b, gy(o, a, b) + .08, 2.6, .3, 1, mix(year.snow ? SNOW : [.11, .075, .05], year.grass, t / 7)); } }
  }
  const out = []; if (bag.i.length) out.push(bag.mesh(M.rough)); if (flatBag.i.length) { const m = flatBag.mesh(M.land); m.castShadow = false; out.push(m); }
  const b = many(box, blocks, s => { const v = .85 + .3 * U(s.i, 9, 261); return s.col.map(q => q * v); }); if (b) out.push(b);
  for (const o of parts) if (o.dark) { out.push(o.dark); o.dark = null; }
  return out;
}

/* plants that remember: what people grew, spilled and dug lasts longer than their roofs */
function clues(place, t, fine, L) {
  const { cfg, ground, parts } = place, g = cfg.growth / 100, year = YEAR[cfg.season], few = fine ? 1 : .4; if (g <= 0 && t > 2) return;
  const at = (o, a, b) => { const q = o.at(a, b); return [q.x, ground.at(q.x, q.z), q.z]; };
  const apple = (i, x, y, z, big) => { const bark = [.14, .10, .08], top = [x + (U(i, 1, 301) - .5) * big * .4, y + big * .62, z + (U(i, 2, 301) - .5) * big * .4]; L.wood.push({ a: [x, y - .2, z], b: top, r: big * .06, c: bark });
    for (let k = 0; k < 5; k++) { const a = k * 1.26 + i; L.wood.push({ a: top, b: [top[0] + Math.cos(a) * big * .5, top[1] + big * .3, top[2] + Math.sin(a) * big * .5], r: big * .025, c: bark }); }
    if (!year.leaf) return; const col = cfg.season === 'spring' ? [.80, .52, .56] : cfg.season === 'autumn' ? [.24, .22, .05] : [.13, .21, .06];
    for (let k = 0; k < 5; k++) { const a = k * 1.26 + i, r = k ? big * .38 : 0; L.leaf.push({ i: i * 5 + k, x: top[0] + Math.cos(a) * r, y: top[1] + big * (.34 + .1 * U(i, k, 302)), z: top[2] + Math.sin(a) * r, sx: big * .36, sy: big * .25, b: k, col });
      if (cfg.season === 'autumn') for (let q = 0; q < 4 * few; q++) L.bloom.push({ i, x: top[0] + Math.cos(a + q * .5) * (r + big * .26), y: top[1] + big * (.18 + .1 * q), z: top[2] + Math.sin(a + q * .5) * (r + big * .26), sx: .15, sy: .15, col: [.55, .03, .02] }); } };
  parts.forEach((o, n) => {
    const W = o.P.w / 2, D = o.P.d / 2, late = Math.min(1, Math.max(0, (t - 2) / 5));
    /* nettles: old dung and kitchen scraps feed them for centuries */
    if (o.key === 'stables' || o.key === 'kitchen') for (let i = 0; i < 110 * few; i++) { if (U(i, 1, 311 + n) > g * 1.3 * late) continue; const a = (U(i, 2, 311 + n) - .5) * (o.P.w + 2), b = o.key === 'stables' ? (U(i, 3, 311 + n) - .4) * (o.P.d + 3) : D + .3 + U(i, 3, 311 + n) * 4, q = at(o, a, b); L.nettle.push({ i, x: q[0], y: q[1], z: q[2], sx: .4 + .25 * U(i, 4, 311), sy: .7 + .6 * U(i, 5, 311), b: i }); }
    if (o.key === 'orchard') {
      for (let i = 0; i < 12; i++) { const a = (i % 4 - 1.5) * 4, b = ((i / 4 | 0) - 1) * 4.2, q = at(o, a, b); if (t > 5 + 12 * U(i, 1, 321)) continue; apple(i, q[0], q[1], q[2], Math.min(4.2, 2.6 + t * .14)); }
      if (t > 4) for (let i = 0; i < 14; i++) { const born = 4 + 8 * U(i, 2, 321); if (t <= born || U(i, 3, 321) > g * 1.3) continue; const q = at(o, (U(i, 4, 321) - .5) * o.P.w * 1.35, (U(i, 5, 321) - .5) * o.P.d * 1.35); if (nearWall(place, q[0], q[2]) < 2.5) continue; apple(i + 50, q[0], q[1], q[2], Math.min(3.4, .9 + (t - born) * .35)); }
    }
    /* the garden keeps flowering, spreading a little each generation */
    if (o.key === 'garden' && year.fern) for (let i = 0; i < 150 * few; i++) { const wide = 1 + t * .03, neat = t < 5; const a = neat ? ((i % 15) / 14 - .5) * o.P.w * .85 : (U(i, 1, 331) - .5) * o.P.w * wide, b = neat ? ((i / 15 | 0) % 4 - 1.5) * 1.9 + (U(i, 2, 331) - .5) * .6 : (U(i, 2, 331) - .5) * o.P.d * wide; if (!neat && U(i, 3, 331) > .35 + g * .6) continue; const q = at(o, a, b), h = .5 + .5 * U(i, 4, 331); (i % 3 ? L.tuft : L.fern).push({ i, x: q[0], y: q[1], z: q[2], sx: .5, sy: h * 1.1, b: i }); if (year.flower && i % 2) L.bloom.push({ i, x: q[0], y: q[1] + h * .95, z: q[2], sx: .17, sy: .24, col: [[.36, .16, .55], [.62, .30, .50], [.75, .70, .62]][i % 3] }); }
    if (o.key === 'well' && t > 2) for (let i = 0; i < 26 * few; i++) { const a = i * 2.4, r = .5 + 2.2 * U(i, 1, 341), x = o.x + Math.cos(a) * r, z = o.z + Math.sin(a) * r; if (U(i, 2, 341) < g * 1.4) L.fern.push({ i, x, y: ground.at(x, z) + (r < 1.1 ? .15 : 0), z, sx: .75, sy: .9, b: i }); }
    /* elder and saplings move into the roofless rooms; the slag stays bare but for birch */
    if (o.roofed && t > 5) for (let i = 0; i < 5; i++) { if (U(i, 1, 351 + n) > g * .7 * Math.min(1, (t - 5) / 7)) continue; const q = at(o, (U(i, 2, 351 + n) - .5) * o.P.w * .7, (U(i, 3, 351 + n) - .5) * o.P.d * .55), s = .7 + Math.min(1.2, (t - 5) * .14); if (o.key === 'smithy') { if (i < 2 && t > 8) L.tree(i + 77, q[0], q[1], q[2], 1 + (t - 8) * .25, 'birch', false); continue; } L.bush.push({ i, x: q[0], y: q[1] + s * .5, z: q[2], sx: s, sy: s * .95, b: i, col: year.bush }); }
  });
}

/* everything alive at round t */
function plants(place, t, fine) {
  const { cfg, ground, reach, works } = place, year = YEAR[cfg.season], g = cfg.growth / 100, S = cfg.seed + 700;
  const wood = [], pine = [], leaf = [], pale = [], vine = [], tuft = [], fern = [], bush = [], bloom = [], nettle = [];
  const shadeOf = (i, c, a, b) => { const v = a + (b - a) * U(i, 8, 71); return c.map(q => q * v); };

  function tree(i, x, y, z, big, sort, golden) {
    const bark = golden ? BARK.golden : BARK[sort] || BARK.pine, tilt = golden ? .22 : .07, tx = (U(i, 11, 71) - .5) * big * tilt, tz = (U(i, 12, 71) - .5) * big * tilt;
    if (sort === 'pine' || sort === 'spruce') {
      wood.push({ a: [x, y - .2, z], b: [x + tx, y + big * 1.5, z + tz], r: big * .05, c: BARK.pine });
      const n = sort === 'spruce' ? 4 : 3, wide = sort === 'spruce' ? .36 : .5, dark = sort === 'spruce' ? [.035, .085, .06] : [.05, .11, .10];
      for (let k = 0; k < n; k++) pine.push({ i: i + k, x: x + tx * k / n, y: y + big * (.62 + k * (sort === 'spruce' ? .4 : .48)), z: z + tz * k / n, sx: big * wide * (1 - k / (n + .6)), sy: big * .7, b: i + k, col: year.snow ? mix(dark, SNOW, .35) : dark });
      return;
    }
    const top = [x + tx, y + big * 1.25, z + tz], stems = sort === 'birch' && !golden && big > 2.5 ? 2 : 1;
    for (let q = 0; q < stems; q++) {
      const ox = q * big * .18, t2 = [top[0] + ox * 1.8, top[1] * 1 - q * big * .15, top[2] + ox];
      wood.push({ a: [x + ox * .3, y - .2, z], b: t2, r: big * (sort === 'maple' ? .055 : .035), c: bark });
      for (let k = 0; k < 4; k++) { const a = k * 1.9 + i, f = .55 + k * .12, p0 = [x + (t2[0] - x) * f, y + (t2[1] - y) * f, z + (t2[2] - z) * f]; wood.push({ a: p0, b: [p0[0] + Math.cos(a) * big * .34, p0[1] + big * .38, p0[2] + Math.sin(a) * big * .34], r: big * .016, c: bark }); }
      const col = sort === 'birch' ? year.birch : year.leaf; if (!col) continue;
      for (let k = 0; k < 4; k++) (sort === 'birch' ? pale : leaf).push({ i: i * 5 + k + q, x: t2[0] + (U(i, 20 + k, 71) - .5) * big * .62, y: t2[1] + big * (-.18 + k * .13), z: t2[2] + (U(i, 30 + k, 71) - .5) * big * .62, sx: big * (sort === 'birch' ? .30 : .44) * (1 - k * .08), sy: big * (sort === 'birch' ? .30 : .34), b: i + k, col });
    }
  }

  /* woods around, always; saplings on open ground, by their time */
  const n = Math.round(reach * reach / 17);
  for (let i = 0; i < n; i++) {
    const a = U(i, 1, S) * 6.283, d = Math.sqrt(U(i, 2, S)) * reach * 1.3, x = Math.cos(a) * d, z = Math.sin(a) * d, y = ground.at(x, z);
    const old = d > reach * .86, born = old ? -9 : 3 + U(i, 3, S) * 13, life = t - born;
    if (life <= 0 || U(i, 4, S) > (old ? .75 : g * .85) || (ground.water !== null && y < ground.water + .5)) continue;
    if (place.kind === 'tower' && z < -4) continue;
    if (Math.abs(ground.at(x + 1.5, z) - y) + Math.abs(ground.at(x, z + 1.5) - y) > 2.6) continue;
    if (!old && (nearWall(place, x, z) < 4.2 || (t < 12 && place.parts.some(o => Math.hypot(o.x - x, o.z - z) < o.P.w * .5)))) continue;
    if (old && place.gate && Math.hypot(x - place.gate.x * 1.6, z - place.gate.z * 1.6) < reach * .3) continue;
    tree(i, x, y, z, (old ? 4.6 : Math.min(5, 1 + life * .5)) * (.75 + .5 * U(i, 5, 71)), growth.species(i, S, old ? U(i, 3, S) * 16 : born));
  }

  clues(place, t, fine, { tree, tuft, fern, bush, bloom, nettle, wood, leaf });
  works.forEach((w, wi) => {
    const { N, H, place: pl, id, path, ds, base } = w, st = w.states[t], solid = i => st[i] === 1 || st[i] === 4;
    const cov = growth.creep(w)[t];
    if (!year.snow && g > 0) for (let h = 0; h < H; h++) for (let k = 0; k < N; k++) { const p = pl[h & 1][k]; for (let f = 0; f < 2; f++) {
      const j = (h * N + k) * 2 + f; if (!cov[j]) continue;
      const order = f ? [2, 1, 0] : [0, 1, 2], d = order.find(e => st[id(h, k, e)] === 1); if (d === undefined) continue;
      const dep = f ? [.2, .8, 1][d] * p.g.t + .08 : [0, .2, .8][d] * p.g.t - .08, m = fine ? 3 : 1;
      for (let q = 0; q < m; q++) { const al = (U(j, q, 101) - .5) * ds * 1.1, s = (.5 + .4 * U(j, q, 102)) * (fine ? 1 : 1.5);
        vine.push({ i: j * 3 + q, x: p.x + p.nx * dep - p.nz * al, y: base + h + U(j, q, 103), z: p.z + p.nz * dep + p.nx * al, sx: s, sy: s * .8, sz: .2, b: Math.atan2(p.nx, p.nz), c: (U(j, q, 104) - .5) * 1.5, col: year.vine }); }
    } }
    /* turf, ferns, and now and then a tree on the broken tops */
    for (const b of growth.beds(w, t)) {
      const { p, h, k, age } = b, y = base + h + .75, i = wi * 9000 + h * 300 + k; if (g <= 0 || age < 2) continue;
      for (let q = 0; q < (fine ? 4 : 2); q++) { if (U(i, q, 111) > g * Math.min(1, age / 6)) continue; const dep = p.g.t * (.25 + .5 * U(i, q, 112)), al = (U(i, q, 113) - .5) * ds, o = { i: i + q, x: p.x + p.nx * dep - p.nz * al, y, z: p.z + p.nz * dep + p.nx * al, sx: .6 + .5 * U(i, q, 114), sy: .7 + .6 * U(i, q, 115), b: q + i }; (growth.dampOf(p, 0) > .6 && q % 2 ? fern : tuft).push(o); }
      if (age > 4 && !w.part && U(i, 1, 121) < .035 * g * (p.g.t > 3 ? 1 : .5)) {
        /* yellow birch: it sprouts on the mossy wall and sends its roots down both faces */
        const big = Math.min(3.6, .9 + (age - 4) * .32), x = p.x + p.nx * p.g.t / 2, z = p.z + p.nz * p.g.t / 2; tree(i, x, y + .25, z, big, 'birch', true);
        for (let q = 0; q < 6; q++) { const f = q % 2, dep = f ? p.g.t + .15 : -.15, al = (q - 2.5) * .55, down = Math.min(h - p.ground + .5, big * (.8 + .9 * U(i, q, 122))), e = [p.x + p.nx * dep - p.nz * al, y + .05, p.z + p.nz * dep + p.nx * al]; wood.push({ a: [x, y + .4, z], b: e, r: .1 * big * .5, c: BARK.golden }, { a: e, b: [e[0] - p.nz * (U(i, q, 123) - .5), y - down, e[2] + p.nx * (U(i, q, 123) - .5)], r: .07 * big * .5, c: BARK.golden }); }
      }
    }
    /* brambles, elder and nettles love old mortar and disturbed ground: the heaps */
    if (w.rows && g > 0) w.rows.forEach((R, k) => { if (!R.some) return;
      for (let q = 1; q < 6; q++) { const P = R.pts[q], i = wi * 7000 + k * 7 + q, late = (t - 4) / 9; if (q === 3) continue;
        if (U(i, 1, 131) < .34 * g * Math.min(1, late)) { const s = .55 + 1.0 * U(i, 2, 131) * Math.min(1, late); bush.push({ i, x: P[0], y: P[1] + s * .35, z: P[2], sx: s * (year.snow ? .7 : 1), sy: s * .75, b: i, col: year.bush }); }
        else if (U(i, 3, 131) < .8 * g * Math.min(1, t / 7)) (U(i, 4, 131) < .4 ? fern : tuft).push({ i, x: P[0] + U(i, 5, 131) - .5, y: P[1] - .05, z: P[2] + U(i, 6, 131) - .5, sx: .8, sy: .9 + .5 * U(i, 7, 131), b: i });
        if (q !== 2 && q !== 4 && t > 7 && U(i, 8, 131) < .02 * g) tree(i, P[0], P[1], P[2], 1 + (t - 7) * .3, 'birch', true); } });
    /* the lush line: lime washed out of the mortar sweetens the soil at the foot */
    if (g > 0) for (let k = 0; k < N; k++) for (let q = 0; q < (fine ? 6 : 2); q++) { const p = pl[0][k], i = wi * 5000 + k * 9 + q; if (U(i, 1, 141) > g * Math.min(1, t / 8)) continue;
      const f = q % 2, dep = f ? p.g.t + .3 + 2.6 * U(i, 2, 141) : -.3 - 2.6 * U(i, 2, 141), al = (U(i, 3, 141) - .5) * ds, x = p.x + p.nx * dep - p.nz * al, z = p.z + p.nz * dep + p.nx * al, y = ground.at(x, z); if (ground.water !== null && y < ground.water) continue;
      const o = { i, x, y: y - .05, z, sx: .7 + .5 * U(i, 4, 141), sy: .8 + .9 * U(i, 5, 141), b: i }; (growth.dampOf(p, f) > .55 && U(i, 6, 141) < .5 ? fern : tuft).push(o);
      if (year.flower && U(i, 7, 141) < .16) bloom.push({ i, x, y: y + o.sy * .75, z, sx: .16, sy: .16 }); }
  });
  /* the yard and the fields go to long grass */
  if (g > 0) for (let i = 0; i < (fine ? 2600 : 350); i++) { if (U(i, 1, 151) > g * Math.min(1, t / 6)) continue; const a = U(i, 2, S + 1) * 6.283, d = Math.sqrt(U(i, 3, S + 1)) * reach * .95, x = Math.cos(a) * d, z = Math.sin(a) * d, y = ground.at(x, z); if (ground.water !== null && y < ground.water + .1) continue; tuft.push({ i, x, y: y - .05, z, sx: .4 + .35 * U(i, 4, 151), sy: .45 + .5 * U(i, 5, 151), b: i }); if (year.flower && U(i, 6, 151) < .1) bloom.push({ i, x, y: y + .5, z, sx: .13, sy: .15 }); }

  const own = (a, b) => s => shadeOf(s.i, s.col, a, b), flat = (c, a, b) => s => shadeOf(s.i, c, a, b);
  return [many(conePine, pine, own(.8, 1.2)), many(ball, leaf, own(.7, 1.25)), many(ball, pale, own(.75, 1.2)), limbs(wood), many(clump, vine, own(.6, 1.4)), many(clump, bush, own(.65, 1.25)),
    year.tuft && many(tuftGeo, tuft, flat(year.tuft, .7, 1.3), M.leaf), year.fern && many(nettleGeo, nettle, flat(mix(year.fern, [.03, .10, .03], .55), .8, 1.2), M.leaf), year.fern && many(fernGeo, fern, flat(year.fern, .75, 1.25), M.leaf), year.flower && many(clump, bloom, s => shadeOf(s.i, s.col || year.flower, .8, 1.1))].filter(Boolean);
}

function land(place) {
  const { cfg, ground, reach } = place, n = 104, size = reach * 2.7, b = new Bag(), y = [], year = YEAR[cfg.season];
  const pt = (i, j) => { const x = (i / n - .5) * size, z = (j / n - .5) * size; return [x, ground.at(x, z), z]; };
  for (let j = 0; j <= n; j++) for (let i = 0; i <= n; i++) y.push(pt(i, j));
  const rock = lin(LOOK[cfg.stone].face), bare = place.kind === 'crag' ? .35 : .62;
  for (let j = 0; j < n; j++) for (let i = 0; i < n; i++) {
    const a = y[j * (n + 1) + i], c = y[(j + 1) * (n + 1) + i], d = y[(j + 1) * (n + 1) + i + 1], e = y[j * (n + 1) + i + 1];
    if (Math.hypot(a[0], a[2]) > size * .5) continue;
    const slope = Math.max(Math.abs(a[1] - e[1]), Math.abs(a[1] - c[1]), Math.abs(d[1] - e[1]), Math.abs(d[1] - c[1])) / (size / n), v = .88 + .24 * U(i, j, 81);
    const k = Math.min(1, Math.max(0, (slope - bare) * 2.2)), wet = ground.water !== null && a[1] < ground.water + .7;
    b.quad(a, c, d, e, mix(wet ? [.22, .18, .12] : place.kind === 'spur' && !year.snow && Math.abs(a[0] * Math.cos(ground.easy) + a[2] * Math.sin(ground.easy) - 11.5) < 3.4 ? mix(year.grass, [.06, .15, .03], .55) : year.grass, rock.map(q => q * .5), k).map(q => q * v), []);
  }
  const m = b.mesh(M.land); m.castShadow = place.kind === 'crag' || place.kind === 'spur';
  /* natural rock of the same stone, to judge the walls against */
  const rocks = [], out = [m];
  const lots = place.kind === 'crag' ? 16 : 7;
  for (let q = 0; q < lots; q++) { const a = U(q, 1, cfg.seed + 900) * 6.283, d = place.kind === 'crag' && q > 6 ? 14 + 8 * U(q, 2, cfg.seed + 900) : reach * (.45 + .4 * U(q, 2, cfg.seed + 900)), cx = Math.cos(a) * d, cz = Math.sin(a) * d; if (nearWall(place, cx, cz) < 7 || (place.kind === 'tower' && cz < 0)) continue;
    for (let i = 0; i < 12; i++) { const s = 1 + 2.4 * U(q, i, 91) * U(q, i, 92), x = cx + (U(q, i, 93) - .5) * 9, z = cz + (U(q, i, 94) - .5) * 9; rocks.push({ i: q * 20 + i, x, y: ground.at(x, z) + s * .25, z, sx: s * 1.3, sy: s * .8, sz: s, a: U(q, i, 95) * .5, b: U(q, i, 96) * 6, c: U(q, i, 97) * .4 }); } }
  out.push(many(lump, rocks, s => { const v = .5 + .25 * U(s.i, 9, 91), c = rock.map(q => q * v); return year.snow ? mix(c, SNOW, .5) : c; }));
  if (ground.water !== null) { const w = new T.Mesh(new T.CircleGeometry(size * .5, 48), new T.MeshStandardMaterial({ color: year.snow ? 0x9fb0c0 : 0x24485c, roughness: .8, transparent: true, opacity: .9, fog: false })); w.rotation.x = -Math.PI / 2; w.position.y = ground.water; w.receiveShadow = true; out.push(w); }
  return out.filter(Boolean);
}

function free(o) { o.traverse(m => { if (m.isMesh && ![conePine, ball, stick, lump, tuftGeo, fernGeo, nettleGeo, box, clump, twig].includes(m.geometry)) m.geometry.dispose(); if (m.isInstancedMesh) m.dispose(); }); }

/* a whole place in a scene of its own */
function Place(cfg, quality) {
  const site = this.site = muri.build(cfg), sc = this.scene = new T.Scene(), year = YEAR[cfg.season]; this.fine = quality > 1500;
  let r = 0; for (const w of site.works) for (const p of w.place[0]) r = Math.max(r, Math.hypot(p.x, p.z));
  this.r = r = Math.max(19, r); site.reach = Math.max(34, r * 1.35 + 8);
  sc.fog = new T.Fog(year.fog, site.reach * 2.3, site.reach * 5.5);
  sc.add(new T.HemisphereLight(0xcfc4ea, year.snow ? 0x9a9aa8 : 0x6b5a45, .75));
  /* sun in the south-west: north faces are the damp ones */
  const sun = new T.DirectionalLight(year.snow ? 0xffe6cc : 0xffdcb0, year.snow ? 1.7 : 2.1); sun.position.set(-1.0 * site.reach, 1.05 * site.reach, .75 * site.reach);
  sun.castShadow = true; sun.shadow.mapSize.setScalar(quality); const c = sun.shadow.camera, e = site.reach * 1.15; c.left = c.bottom = -e; c.right = c.top = e; c.near = 1; c.far = site.reach * 4; sun.shadow.bias = -.0006; sun.shadow.normalBias = .12;
  sc.add(sun);
  land(site).forEach(m => sc.add(m));
  const man = new T.Group(), body = new T.Mesh(new T.CylinderGeometry(.28, .5, 1.45, 8), M.man), head = new T.Mesh(new T.SphereGeometry(.32, 10, 8), M.man);
  body.position.y = .72; head.position.y = 1.7; man.add(body, head); body.castShadow = head.castShadow = true;
  const g = site.gate, ea = site.ground.easy, q = g ? { x: g.x + Math.cos(ea) * 9, z: g.z + Math.sin(ea) * 9 } : { x: Math.cos(ea) * 15, z: Math.sin(ea) * 15 }; man.position.set(q.x, site.ground.at(q.x, q.z), q.z); sc.add(man);
  this.part = new T.Group(); sc.add(this.part); this.t = -1;
}
Place.prototype.show = function (t) {
  if (t === this.t) return; this.t = t; free(this.part); this.part.clear();
  for (const w of this.site.works) [...walls(w, t), ...heaps(w, t)].forEach(m => this.part.add(m));
  court(this.site, t).forEach(m => this.part.add(m));
  plants(this.site, t, this.fine).forEach(m => this.part.add(m));
};
Place.prototype.drop = function () { free(this.scene); this.scene.clear(); };
/* over the wall and down into the yard */
Place.prototype.peek = function (cam) {
  const P = this.site.parts; if (!P.length) return this.view(cam);
  let x = 0, z = 0, y = 0; for (const o of P) { x += o.x / P.length; z += o.z / P.length; y += o.y / P.length; }
  let far = this.site.kind === 'crag' || this.site.kind === 'watch' ? 20 : 13; for (const o of P) far = Math.max(far, Math.hypot(o.x - x, o.z - z) + o.P.w * .4);
  const a = this.site.ground.easy + .5, d = far * 1.25 * Math.max(1, Math.min(2, 1.3 / cam.aspect)); cam.position.set(x + Math.cos(a) * d, y + d * (this.site.kind === 'crag' ? 1.9 : 1.35), z + Math.sin(a) * d); return new T.Vector3(x, y, z);
};
const EYE = { ring: [.55, 2.5, 1.15], spur: [1.0, 2.5, 1.2], crag: [.6, 2.7, 1.15], shore: [.6, 2.4, 1.1], watch: [.5, 3.0, 1.0], tower: [.5, 3.4, 1.0] };
Place.prototype.view = function (cam) {   /* where to stand to see it well: off the gate side */
  const r = this.r, [turn, far, high] = EYE[this.site.kind], a = this.site.ground.easy + turn, y = this.site.ground.top, wide = Math.max(1, Math.min(2, 1.15 / cam.aspect));
  cam.position.set(Math.cos(a) * r * far * wide, y * .8 + r * high * wide, Math.sin(a) * r * far * wide); return new T.Vector3(0, y * .75 + 3, 0);
};
window.ruin = { Place, YEAR };
})();
