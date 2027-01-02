# terrenum_umor worklog

## 2026-12-30 - first version

- The sheets drop toward the horizontal part of their normal. A face
  that looks that way lets water out; the opposite face stays drier.
  Everything (moss, streaks, springs) hangs on that one number.
- Moss follows the real joints between bundles (joint order II of
  terrenum_petrae_iuncturae), so the green lines tilt with the rock.
- A seep is a column along the strike plus a joint index, chosen by a
  hash. It depends only on world position and seed, so neighbouring
  tiles draw the same streak. The pool at the foot can be drawn twice
  where a column lies on a tile border; both copies are identical in
  place.
- The rock's own triangles are clipped and laid slightly in front. The
  rock mesh and the walking table do not change.
- `casus` is a macro (case). The field is called `descensus`.

## 2026-12-30 ivy genera

The struct now also carries ivy leaves (HEDERA_*), written by
terrenum_hedera.c on tuff walls. One struct, so the cliff job and
_umorem_vestire did not need a second path.

## 2026-12-31 - patches on slab tops

- A wet streak was cut to the stretch between its seam and the end of
  its run, measured along the sheet normal. A slab's top lies exactly IN
  such a seam, so the cut ran parallel to the face it was cutting, and
  the mesh's tiny unevenness (about 0.02) decided triangle by triangle
  what stayed. The result was rows of small dark diamonds.
- Now a face parallel to the sheets and lying in a seam is taken whole
  or not at all. The top of the slab the water comes out under stays
  dry. All other faces are cut as before.
- The suite's `tremor` section shakes a slab top by 0.02 and expects the
  same wet area. The old code fails it.

## 2026-12-31 - spring water no longer light blue

- The light-blue strips on schist cliffs were the springs: one opaque
  bright colour on the thread and on the pool. Thin water has no colour
  of its own, it makes the rock dark and shiny. The thread now repeats
  the rock's own material, darker and glossier than the wet streak
  around it (FILUM_LAMINAE, FILUM_FRACTURAE).
- The pool lay 0.05 above the ground at every corner, so on a slope the
  water sloped too, with a hard edge. Now it is level, 0.10 above the
  lowest point of its rim: rising ground cuts it and makes the bank. It
  is dark, smaller, and sits in a ring of wet earth (LIMUS) that
  follows the ground.
- All of this only with `petrae.fontes_obscuri`, which only the new
  island sets (orbis_terrenum_saxa_dare). The test worlds with schist
  keep the old springs triangle for triangle until Fran has seen both.
- Grass still grows through the pool: grass is built by another job
  that does not know the pools.
- Seen in the walker the same day: on steep ground the level water
  disappears into the slope and only a brown patch of mud stays. A pool
  whose rim rises more than 0.7 is now built at half size, and left out
  if that is still too steep. The mud is greyer (it lies in
  pale scree) and the thread less glossy (0.95 made it a white line).
- With a camera that finally shows pools: water at the lowest rim point
  was a sliver in a mud patch, because even gentle ground rises 0.3
  across it. The water now stands 65 % up the rim and a low mud bank
  holds it on the downhill side. Limit for the rise is 0.55.

## 2027-01-01 - springs: thread, grass, sheen, edge

- The thread (FILUM_*) was the wet rock again, only darker, and could
  not be seen: a spring without a source. It is now a plain blue-grey
  material, darker than the old light blue, lit and shaded as the rock.
- Grass: the pool is known only once the tile's rock is built, and the
  grass is another job. Every dark pool now writes down its outline
  (TerrenumLacuna), the rock job hands it over, and the grass job asks
  GramenMores.pars for each tuft: none in the water, few on the mud,
  more towards its edge. All other tufts keep their place, size and
  order. If the grass was built first, it is built once more and the
  old grass stays until the new one is ready (gramen_renovandum).
- Water: seen from above, glass reflects 4 % of the sky, so the pool was
  black. It now has a coloured reflection (metal 0.85), its own body
  stays as dark as before.
- Edge: a second, uneven ring (MADIDUM) lies outside the mud. Its colour
  is the ground's own colour at that place, darkened, with some mud.
- Slopes: where no pool can stand, an uneven damp patch of the same
  material follows the ground below the thread.
- Second look the same day: without grass the mud rim stood there as a
  bare cone. The mud is now a narrow ring around the water and the rest
  of the bank has the colour of the grass ground (asked with slope 0,
  because right beside the cliff the ground itself is rock-coloured).
  Pools stand only where the ground rises at most 0.22 below them; half
  size pools on steeper ground needed a bank larger than the pool.
- The thread is left out on faces that look along the strike: the cut
  has a fixed width along the strike and covered such faces whole, which
  gave blue stars on rough cliffs. It is 0.11 of the wet streak wide.

## 2027-01-01 - no pool beside a drop; the grass test found it

- Rebuilding grass near a pool was only seen in pictures. The new section
  `gramen_lacunae` of probatio_terrenum_tesserae builds the same tiles
  twice, cliffs first and grass first, and wants the same grass in the
  end, every touched tile rebuilt once, and the old grass kept until the
  new one is ready.
- It failed: 7 of 9 tiles were rebuilt because one pool had a mud rim of
  47 units. The rim grows with the drop of the ground beside the pool
  (LIMI_CLIVUS), and there the ground fell off a ledge. Such a place is no
  level ground: damp patch instead of a pool (LIMI_SUMMUS).
- Two pools of neighbouring tiles can touch the same tile (1213, -70).
  Its grass now waits until the cliffs of all living neighbours are there
  and is rebuilt once (_vicinae_paratae in terrenum_tesserae.c).
