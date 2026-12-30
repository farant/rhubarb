# Schist landforms on the new island: plan

Only with `-insula 1`. Places: `orbis_insulae_loca_schisti` (seed 1: 6
waterfalls, 46 groups of fins, 32 ridges). 2 ft per unit. Written from
reading the code; items marked CHECK are not yet confirmed.

## 1. Fins and ridges

- **Standing on slopes.** Sample the ground under the whole footprint.
  Put the model's y = 0 at the LOWEST point minus a margin, and add the
  ground's fall across the footprint to the asked height, so that the
  crest still stands as high as the place says. No gap on the low side,
  the high side is buried. The generators stop at 60 ft: where fall plus
  height is more, shorten the footprint first, then skip the place. The
  model is never tilted (all layers of the island dip the same way).
- **Dip.** Ridges take the island's own dip (generator range 15 to 50
  degrees). Fins need 50 or more: they take the island's dip if it is
  steeper, else 75. CHECK beside a real cliff.
- **Direction.** The generator's `directio` stays 0 (along -z); the
  placing matrix turns the model to the place's direction. CHECK which
  side the layers fall to, against the neighbouring cliffs.
- **Walking.** The model is its own walking surface, through the same
  path as walls and cave gates (one height per cell). Under a leaning
  fin there is no walking; the gaps between fins stay open.
- **Streaming.** They join the works that caves and camps hand over
  (`ambulator_castella_aliena_ponere`), not a second list. 64 slots are
  shared; take at most 12, nearest first, and count what is left out in
  the log. A model must be ready BEFORE the tiles it touches are built
  (built tiles do not rewrite their walking table), so load well beyond
  the tile window and drop later than load.
- **Building.** On worker threads, one job per place, compact copy into
  an arena that belongs to the place (as grass and now cliffs do). Each
  place has its own model, since height follows the ground; textures are
  shared. Shared models by seed only if measured memory asks for it.
- **Nothing sticking through.** Trees, boulders, dressed cliffs and
  grass keep off the footprint. The existing placed forms could do it,
  but a region has only 8 and castles need them. So: one new optional
  callback in `TerrenumRegio`, "nothing grows here", NULL everywhere
  else. Shared file `terrenum.h/.c`; the present island's recorded
  fingerprints (`mundi_vestigia`) must stay the same.
- **Far away.** First version: near only. Second step: section 3.
- **Beside flatter cliffs.** Real schist steepens in tight folds near the
  granite, so 75 degrees is fine. If a fin group right next to a cliff
  with flatter layers looks wrong in the pictures: report it, and the
  choice of places will prefer the granite side.
- **New module** `ambulator_schisti` (choose, build, hand over, drop),
  tested without a window: no gap at the foot, crest height kept, same
  bytes with 0, 1 and 3 workers, slots never exceeded.

## 2. Waterfalls, after 1

- Main river's fall first (x 248, z -872, drop about 21 units = 42 ft):
  fits one generator (up to 60 ft). Taller ones: two stages with a pool.
- The river already gathers its drop into `lapsus` between two points,
  with water, spray and sound. The generator also makes its own still
  water: that must be off (`aqua` 0), so that the river's water is the
  only one. The bed under the fall must then follow the steps. That
  needs a change in shared river code (`orbis_alveus`, `orbis_taenia`):
  write the proposal and stop there.
- Hard condition for that proposal: no change in any world without
  `-insula 1`, and the recorded fingerprints (`mundi_vestigia`) stay the
  same.

## 3. Seen from far away (second step, needed before this is finished)

Fins (up to 44 ft) and ridges (up to 38 ft) are landmarks: popping in is
not a finished state.

- A coarse model of the SAME shape: same settings and seed, generator
  setting `cella` 0 (0.5 unit cells), without leaves and fallen slabs.
  CHECK its triangle count; if still too many, a simpler hull.
- It belongs to the distant ground, like the simple models of distant
  castles: material flag `longinqua`, not drawn inside the near window,
  casts no shadow. The near model takes over through the transition
  that already exists (dithered). CHECK that both stand on the same
  foot height, or the crest will jump.
- Base height from the same sampling as the near model, computed once
  per place and kept, never from the coarser distant ground.
- All 78 places can be candidates at once: build on worker threads, a
  few per frame, share textures or use a plain colour. Measure memory
  and triangles before and after.
- New models only, for the new island only. Existing distant models are
  not touched.
