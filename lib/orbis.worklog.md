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
