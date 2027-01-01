# orbis worklog

## 2026-12-26 - step 1: uplift, land and sea, coarse height (sketch)

Spec: project-specs/orbis-spec.md (Fran's file, untracked). Fran's
answers to its six open questions, 12-26: 16-unit cells and 128-cell
tiles; a north; open sea with the start near a coast (and a beach
biome); the coarse stack in fixed point so machines agree; rock,
grain and ice constant for now; real drainage, no fake rivers. What he
wants from the terrain: substantial mountains ("nothing really goes
above the approximate horizon" today), rivers, meadows/plains, swamps
inside the world, roads, beaches. On the first pictures: "i would tend
to say taller is better. doesn't necessarily have to be steeper".

What is here: pure point functions of (seed, coarse cell), all in
fixed point (fixus.h), no libm:
- `orbis_terra`: land/sea value from 4 octaves of slow value noise
  (640 cells); sea where it is under `maris_limen`.
- `orbis_elevatio`: uplift 0 .. 1 from RIDGES. The world is cut into
  regions (150 cells). Each region has one node, jittered inside the
  middle half. A node is "mountain" where a slow mask noise (over
  region numbers) passes `montium_limen`. Each mountain node sends ONE
  ridge to a neighbour in the local grain direction (one of E, SE, S,
  SW, from another slow noise). Uplift is a smooth fall-off of
  distance to the nearest ridge, times a crest noise (peaks and
  saddles), times how far inland the place is.
- `orbis_altitudo`: sea floor, or plain + hills + mountains (half
  linear, half squared uplift so feet are broad and tops steeper).

Dead ends and reasons:
- Joining every mountain node to its east AND south neighbour gave a
  visible GRID of ridges. One ridge per node along a slowly turning
  grain gives parallel ranges with valleys.
- A linear fall-off with a kink at the crest drew a knife-straight
  line along every ridge and a hard outline at the foot. Fix: smooth
  step both ends, and move the QUERY POINT by a slow noise (`FLEXUS`)
  so crests wander; a smaller noise added to the distance (`CALX`)
  gives spurs.
- The picture tool shaded from neighbouring pixels; with several
  pixels per cell that drew a hatch pattern. It shades from
  neighbouring cells now.

Numbers after Fran's "taller": peaks 420 units over the plain, foot to
crest 66 cells (1056 units), regions 150 cells. Seed 7, 32768-unit
window: 40% sea, 16% above 40 units, 8% above 120. Today's fine
terrain varies by about 24 units in all.

Known flaws: thin crease lines where two ridge fields meet (plain
maximum); coasts are smooth blobs; the search covers regions -2 .. +2
around the cell (25 nodes, each with a mask and a grain lookup), about
4 s for a 1024 x 1024 picture - fine for tiles, not for per-vertex use
(step 4 samples tiles, not the point functions).

Not built: tiles with margins, drainage, any use by terrenum or the
walker.

## 2026-12-26 — step 2: drainage (`orbis_aquam_computare`)

**What it does.** For a window of coarse cells: flood upward from the
exits (sea cells and the window edge) with a heap ordered by level
("priority flood"). The neighbour that first reaches a cell is where
that cell drains, so every cell has a path to an exit and basins fill
to their spill level. Drainage area is then one pass in reverse flood
order. All integers, so machines agree (seed 7 water map byte-identical
is pinned by five sums in the test).

**Three things the first pictures forced:**

1. *Whole valleys flooded.* Parallel ranges enclose basins 30 to 170
   units deep; pure filling turned 13% of a mountain window into
   lakes. Fix: `lacus_summum` (10 units). Standing water is never
   deeper than that above the ground; in reverse flood order each
   cell's level is capped and carried downstream, and ground on the
   way that stands above it is CUT (`OrbisAqua.altitudo` is the cut
   ground, not `orbis_altitudo`). Result: a lake only in the deepest
   part of a basin, the rest of the valley dry, and a gorge at the old
   spill point (deepest seen: 164 units, one cell wide - step 4 must
   widen these when it carves).
2. *Disorganised ponds on the plains.* The plain was level beyond the
   coast, so water had nowhere to go. Fix in step 1's height:
   `terrae_clivus` (100 units where land is fullest) - the land rises
   gently inland. This changed the pinned heights of step 1.
3. *Ruler-straight rivers.* Two causes. On filled flats the flood
   order was window order: now ties break by a hash of the WORLD cell
   (also needed so the result does not depend on the window). On
   smooth slopes the eight flow directions quantise: fixed with
   `asperitas`, +-2 units of cell-scale roughness in `orbis_altitudo`.

**Lakes** are standing water kept only if deep (`lacus_profundum` 5)
and large (`lacus_cellae` 12) enough; each has one level. Standing
water that is not kept stays in `aqua` above `altitudo`: that is the
wet ground step 3 can turn into swamp and wet meadow.

**Numbers** (Windows, one core): 1152-cell window 13 s, 2176-cell
window 35 s; nearly all of it is `orbis_altitudo` per cell, not the
flood. Seed 7, 1024 cells: 563 lakes on 4.8% of cells, 27,040 river
cells at threshold 500, largest river drains 403,660 cells.

**Open: the margin.** A river entering the window does not know its
area upstream of the edge. Measured on a 512-cell middle (seed 7):
margin 32 against 128 - 143 of 4508 river cells differ, 561 lake
cells; margin 128 against 512 - 17 and 19. So a result is nearly but
not exactly independent of the window, and river SIZE (area) of
through-flowing rivers is wrong by more. Step 4 needs tiles that agree
exactly: probably drainage computed once per large fixed block with a
wide margin, never per view. Not decided.

**Known flaws.** A few straight diagonal reaches remain. Lake shores
are ragged at cell scale. Coasts are value-noise blobs (seed 3 shows a
square bay). The shaded map does not show the gorges (it shades
`orbis_altitudo`).

## 2026-12-26 — step 3: ground fields and a biome per cell (`orbis_solum_computare`)

Computed from an `OrbisAqua` over the same window, all integers, no
randomness except the meadow patch noise.

- **calor** (warmth 0..1): `caloris_medium` at sea level at z = 0,
  colder to the north (z minus; full range over 16,384 cells = 262k
  units) and with height (full range over 700 units). Tree line at
  0.30 (about 224 units at z = 0), snow line at 0.12 (350 units).
- **expositio** (-1 hollow .. +1 ridge): height against the mean in a
  box of radius 8 cells, by a summed-area table.
- **clivus**: largest height step to the four neighbours.
- **litus / aquae_distantia**: breadth-first distance in cells to the
  sea (cap 32) and to any water (cap 16; the second also carries the
  level of the nearest water).
- **umor** (wetness 0..1): 0.3 base, drier on ridges, plus the larger
  of "much water passes here" (log2 of drainage area) and "close to
  and barely above water". Standing water of 1 unit or more is 1.
  Puddles under 1 unit are ignored: the +-2 unit roughness makes them
  everywhere, and counting them made swamp a speckle over the whole
  forest (18% of cells). No rainfall yet (spec layer 6).
- **plaga**, first match wins: sea, lake, snow (cold), bare rock (step
  over 12 units), alpine (below tree line warmth), beach (within 2
  cells of the sea, at most 6 units up, gentle), swamp (wetness 0.82
  up on near-level ground), subalpine (a 0.08 band above the tree
  line), meadow (gentle ground where a 640-unit patch noise says so),
  forest.

Shares, seed 7, 16k-unit mountain window: sea 12.5, lake 4.8, beach
0.4, swamp 10.1, meadow 11.2, forest 38.6, subalpine 5.3, alpine
10.5, rock 4.6, snow 2.0 (percent). Seed 3 lowland 32k window: swamp
16.8, meadow 19.2, forest 37.8.

**Not done / flaws.** Meadow patches are all one size and ignore the
other fields (O10 wants fit scores plus chance; this is chance only).
Swamp is mostly "shallow standing water", so it follows the step 2
lake thresholds. Beach is one rule; the spec's shore types (exposed
or sheltered, steep or gentle) need shore exposure, not built. No
rainfall, no soil depth, no surface type, no rock family. Fields near
the window edge are computed from a clipped neighbourhood (same
margin question as water). One planted fault (beach height limit
ignored) escaped at first: the test window's beaches were all low
anyway; the suite now changes the limit and expects fewer beaches.

## 2026-12-26 — step 4a: one landmass bounded by sea, valleys, smooth sampler

Fran agreed the island approach: the world is landmasses each ringed by
sea, so the drainage of one never depends on another and the whole
landmass is computed once.

- `insulae_latus` (cells, default 2048, 0 = endless as before):
  `orbis_terra` multiplies the land value by a fall-off of the distance
  from cell (0,0), full inside 75% of the radius, zero from 97%. The
  distance is bent by a noise field (wavelength 96 cells, up to a
  quarter of the radius) so the coast is not a circle. Seed 7 whole
  landmass: 70% of a 2304-cell window is sea, 587 lakes, largest river
  drains 408,309 cells. First try (60%..90%) left too little land.
- `vallis_clivus` (units per cell, default 12): after the outlet cuts,
  two sweeps (forward, backward) lower any cell that stands more than
  that above a neighbour (x1.4 on diagonals), so a cut becomes a valley
  about 14 cells wide per 164 units deep instead of a one-cell slot.
  The sweeps also lower lake rims, which left water up to 32+ units
  deep over the lowered ground; the cut pass (`_fauces_incidere`, now
  its own function) therefore runs a second time after the sweeps, and
  the depth histogram is back under `lacus_summum`.
- `orbis_aquae_solum_in(aqua, x, z)`: Catmull-Rom over cell centres, in
  floats, clamped at the window edge. It can overshoot a little between
  cells (the test allows 6 units); exact at centres.
- `rupis_clivus` 12 -> 10 because the valley sweep caps slopes at 12
  and bare rock had vanished from the biome map.
- Pinned values changed (land value now includes the fall-off): the two
  far sample points are sea floor now; water, flow and ground sums
  re-pinned. New test section "insula".
- Planted faults: 5 of 6 caught. The one that passes ("no early return
  beyond the radius") changes nothing: the fall-off is already zero
  there.
- Cost: 2304-cell window 21-34 s on Windows, one core. Not cached on
  disk yet; the walker computes it at start.
- NOT done: the outer window margin question is gone for a landmass
  (every exit is its own sea), but nothing checks that the window given
  to `orbis_aquam_computare` covers the whole landmass.

## 2026-12-26 Biome weights at a point (step 4c)

- `orbis_soli_pondera_in(solum, x, z, pondera)`: bilinear share of
  each biome among the four nearest cell centres; sums to 1; clamps
  to the window edge. The walker hands it to the terrain as the place
  weights (`TerrenumRegio.loca`), biome index = place index.
- The walker prints, per biome, the cell whose 7 x 7 neighbourhood
  holds the most cells of that biome ("orbis: plaga X latissima: x z
  (n ex 49)"), to go and look at it with `-initium-x X -initium-z Z`.

## 2026-12-26 Water levels by place (step 4d)

`orbis_libram_computare(piscina, aqua, solum)` gives TWO fields per
cell. They were one field at first and that was the mistake.

- First version: one smooth field (the body's level in and next to
  water, falling 3 units per cell over 4 cells, "ground minus 30"
  beyond), used for shaping the ground AND for drawing and swimming.
  Result: every dip in the falling band filled at a lower height than
  the lake, swamps (water table at each cell's own ground) were tilted
  sheets, and from lower water the higher water vanished (the shader
  draws nothing above the eye). Fran, 12-26: "it looks like water is
  multiple heights right now?".
- Now: `libra` (smooth, as above) only SHAPES the ground (smooth bed
  and shore). `aqua` (flat) says where water IS: a body's cells carry
  its one level; dry cells within 2 cells carry it too when their
  ground is no more than 0.25 below it (so the shoreline falls where
  the fine ground crosses the level, not on a cell edge); everything
  else is `ORBIS_AQUA_NULLA`. Different heights are always separated
  by land.
- A body is a counted lake, the sea, or a small filled basin deeper
  than 0.1 (`ORBIS_STAGNI_ALTITUDO`). The basins were measured before
  choosing: seed 7, 512 island: 8820 uncounted filled cells, 4360 of
  them in swamp (8274 swamp cells in all). They are flat and banked
  by construction (pit filling), so they are the swamp's pools.
  A "water table per swamp cell" and "terraces by flood fill" were
  both rejected: each gives steps between neighbouring cells.
- Swamp cells touching water take that level when their ground is
  within -0.25 .. +0.5 of it (spreads through the swamp at the same
  level).
- `stagnum` marks still water (small basins, swamp): no shore foam.
  The foam is a moving sine pattern wherever water is shallower than
  0.14; over wide shallow water it showed as moving stripes.
- Known gap: at a lake's outlet the lip cell carries the lake level
  and the next cell downhill carries none, so water can end in a
  vertical edge there until rivers (step 4e) take the outlet.
- Planted faults: 12 of 12 caught in the orbis suite (one more
  did not apply: the pattern matched twice).

## 2026-12-28 Water hanging in squares on slopes

Fran found it in the walker (seed 7, `-orbis 256`, -1033 645): flat
16 unit squares of water down a mountainside, up to 108 units over the
ground beside them. Counted over that island: 1674 of 7639 water cells
more than 4 units above a dry neighbour. Two causes:

1. *Ponds (966).* The flood ran once, then gorges were cut and their
   sides widened (`vallis_clivus`). The level was then rebuilt along the
   OLD flow tree, so water stayed behind a ridge although a new, lower
   valley lay beside it. Now `_inundare` runs a second time on the cut
   ground. After a priority flood a wet cell never has a neighbour below
   its level. The new level is never above the old one (the old path
   still exists), so `lacus_summum` still holds.
2. *Shore cells (708).* A dry cell within 2 cells of a body takes its
   level so that the shoreline falls where the fine ground crosses it.
   The rule looked at the cell's own centre only; past a narrow bank the
   far half of the cell slopes away. `_ora_tenetur` now also wants the
   ground at each common edge (mean of the two centres) not below the
   level. Same rule for swamp cells.

After: 0 cells more than 4 units, worst 3. The section "pendens" of
the test counts them. Rivers and lakes moved a little and the pinned
numbers changed: on the 1024 island 248 counted lakes became 130 (38503
cells to 32897), 368 rivers became 337. Coast, ranges and the main
rivers are as before.

## 2027-01-01 - the flood's heap carries its keys

`_inundare` runs four times at the start of the walker and was the largest single function of the start (570 of 2,600 samples). Each heap comparison read two island-wide arrays through the cell number. The key (water level above, 16-bit order number below) now lies in the heap itself. The heap's steps are unchanged on purpose: two cells can have equal keys, and then the shape of the heap decides which comes first. A 4-way heap or a different tie-break would move rivers.

Together with `fixus_radix` (two divisions instead of 32 steps, corrected with the squares, no floating point) the start to the first frame on the mini goes from 5.90 to 5.24 s (three pairs, run in turn). 18 pictures byte-identical.
