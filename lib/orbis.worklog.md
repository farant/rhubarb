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
