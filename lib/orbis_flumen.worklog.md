# orbis_flumen worklog

## 2026-12-28 Rivers as courses (orbis step 4e, first half)

Turns the flow field of `orbis_aquam_computare` into lines. Nothing in
the terrain or the walker reads it yet: Fran judges the map pictures
first.

- Nodes are the cells with `area >= fluminis_limen` that are not lake
  or sea, plus the lake/sea cells they touch. At a confluence the
  inflow with the largest area is the same river; the others are
  courses that END on the very same point (same x, z, level), because
  positions and levels are stored per node. Courses are written
  mouth first, so the level of the receiving river is known when a
  tributary is written.
- Curve: node positions are averaged with their neighbours along the
  river 4 times (this dissolves the 45 degree corners of the 8-way
  flow), then 4 points per cell on a Catmull-Rom curve with integer
  weights. Largest gap between points is about 10 units.
- Level: walked from the mouth UP. The water rises by at most
  `fluminis_clivus`; when the ground is far enough above it, it jumps
  to the ground: that is a fall. So the river is cut in below the
  ground just above the foot of each fall, never above ground.
- First version jumped at a random 1..4 units. On steep slopes every
  sample (4 units) exceeds that, which gave a perfectly even
  staircase. Now the needed drop is also scaled with the local slope
  (several samples' worth, capped by `lapsus_summus`), which gives
  falls of 5..12 units with short pools between.
- Width depends on the area ALONE (square root, thin until the area
  is almost doubled). A taper by distance from the source was tried
  and made some tributaries wider than the young river they join.
- Small filled basins (pools, deeper than ORBIS_STAGNI_ALTITUDO) keep
  their flat level where a river crosses them, because OrbisLibra
  draws them flat.
- Seed 7, whole island: 1075 courses, 0.06 s. (The water itself takes
  about 24 s.)
- Open for the second half: carving bed and banks in the fine terrain,
  drawing sloping water, the lake outlet, swimming in it.
- Planted faults: 19 of 20 caught without the golden numbers. The one
  that escapes only changes how a tributary turns into the larger
  river in its last cell; the golden sum catches it.
- A river leaves a lake flat up to the lip cell; the first fall is
  never inside the lake, where flat water is drawn.
