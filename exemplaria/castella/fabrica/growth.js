/* growth.js - where things grow on a ruin, and when. Logic only, like muri.js.
 *
 * What decides it: DAMP (faces turned from the sun, feet of walls), BEDS (level
 * broken masonry, where dust and leaves turn to soil), LIGHT, and TIME: moss, then
 * turf, then climbers and brambles, then birch and pine, then maple and spruce.
 */
(function (root) {
'use strict';
const { chance, unit, stream } = muri, ONE = 65536;

/* 0 sunny .. 1 shaded: north is -z */
const damp = p => 0.5 + 0.5 * p.nz;                 /* n points inward, so this is the outer face */
const dampOf = (p, inner) => inner ? 1 - damp(p) : damp(p);

/* creeper on both faces of a wall, round by round: it starts at the foot, climbs, and
 * spreads sideways; where stone falls it goes with it */
function creep(w) {
  if (w.creep) return w.creep;
  const { N, H, M, place, id, at, cfg } = w, s = stream(cfg.seed, 61), out = [new Uint8Array(N * H * 2)], g = cfg.growth;
  const live = (t, h, k) => { const i = id(h, k, 0), a = w.states[t]; return a[i] === 1 || a[i + 1] === 1 || a[i + 2] === 1; };
  /* some stretches suit it and some never do: a slow line along the wall, one for each face */
  const vig = [0, 1].map(f => Array.from({ length: N }, (_, k) => { const P = Math.max(2, Math.round(N / 5)), x = k * P / N, i = x | 0, u = x - i, e = u * u * (3 - 2 * u), v = unit(i % P, f, s + 1) * (1 - e) + unit((i + 1) % P, f, s + 1) * e; return v * v * 2.1; }));
  for (let t = 1; t < w.states.length; t++) {
    const was = out[t - 1], now = was.slice();
    for (let h = 0; h < H; h++) for (let k = 0; k < N; k++) {
      const p = place[h & 1][k], up = h - p.ground; if (up < 0 || h >= p.top) continue;
      for (let f = 0; f < 2; f++) {
        const i = (h * N + k) * 2 + f;
        if (!live(t, h, k)) { now[i] = 0; continue; }
        if (was[i] || t < 2) continue;
        const wet = (0.45 + 0.75 * dampOf(p, f)) * vig[f][k], roll = chance(i, t, s) / ONE;
        if (up === 0) { if (roll < 0.028 * g / 50 * wet) now[i] = 1; continue; }
        const lo = h & 1 ? [k, at(k + 1)] : [at(k - 1), k];
        let c = 0; for (const q of lo) if (q >= 0 && was[((h - 1) * N + q) * 2 + f]) c += 0.6;
        for (const q of [at(k - 1), at(k + 1)]) if (q >= 0 && was[(h * N + q) * 2 + f]) c += 0.17;
        if (roll < c * wet * (0.35 + g / 80)) now[i] = 1;
      }
    }
    out.push(now);
  }
  return w.creep = out;
}

/* level broken masonry: places where soil gathers. { h, k, age: how long it has lain open } */
function beds(w, t) {
  const { N, H, place, id, at } = w, st = w.states[t], out = [];
  for (let k = 0; k < N; k++) for (let h = H - 1; h >= 0; h--) {
    const p = place[h & 1][k], i = id(h, k, 1); if (h >= p.top) continue;
    if (st[i] === 1 || st[i] === 4) {
      if (h < p.top - 3 && h >= p.ground) { let a = 0; while (a < t && w.states[t - a - 1][id(h + 1, k, 1)] !== 1) a++; out.push({ h, k, p, age: a }); }
      break;
    }
  }
  return out;
}

/* what a tree is at a given age of the ruin: the first comers want light and bare soil */
function species(i, seed, born, shade) {
  const u = unit(i, 6, seed);
  if (born < 8) return u < 0.45 ? 'birch' : u < 0.85 ? 'pine' : 'cherry';
  return u < 0.45 ? 'maple' : u < 0.75 ? 'spruce' : 'birch';
}
root.growth = { creep, beds, species, dampOf };
})(typeof window === 'undefined' ? module.exports : window);
