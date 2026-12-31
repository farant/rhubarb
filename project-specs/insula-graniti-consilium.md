# Granite landforms on the new island: plan

Only with `-insula 1`. Generators: GitHub `claude/project-thread-m6yd8h`
8bbbaf04c (domes, half domes, spires, tors, bowls; sizes in feet, 1 unit
= 2 ft). Places: `orbis_insulae_loca_graniti`, already in the island
branch. Seed 1 without bowls has 57 places:

| shape | places | long x wide (units) | height from the lowest ground |
|---|---|---|---|
| spires | 7 | 100-130 x 70-95 | 101-171 |
| half domes | 7 | 150-180 x 120-145 | 108-145 |
| domes | 10 | 145-185 x 115-147 | 75-129 |
| tors | 33 | 24-50 x 10-19 | 16-34 |

(The ranges of long and wide are over the suite's seeds.) Bowls: at most
4 per island, 192 x 192.

## Order

1. Domes and half domes, 2. spires, 3. tors, 4. bowls. One commit each,
pictures before the next one. Steps 1 to 3 only put rock on the ground.
Step 4 changes the ground and the lakes, so it goes alone.

## Same way in as the fins

`ambulator_schisti` already chooses, builds on worker threads, hands
over and drops shapes, keeps things from growing through them and makes
far figures. Granite gets its own module `ambulator_graniti` with the
same calls. Shared parts move out of `ambulator_schisti` only where both
really do the same, and the fins' output must stay the same byte for
byte.

- **Threads from the start.** A big shape takes one to a few seconds. It
  is never built in the game's own thread, also not at the start: if the
  player starts next to one, the far figure stands until the near one is
  ready.
- **Load early.** The near window is about 176 units. Shapes are up to
  180 long, so distance counts from the EDGE of the footprint, and
  loading begins at least 128 units before the window.
- **Slots.** 64 are shared by castles, camps, caves, fins (12 at most)
  and town. Granite: at most 4 big shapes and 6 tors at once, nearest
  first, what is left out is counted in the log.
- **Tors share models.** 6 variants by seed, scaled a little and turned,
  instead of 33 models. Every big shape has its own model, because its
  height follows the ground.

## On the ground

- Foot at the lowest ground (`imum`) minus a margin; height counted from
  there. No gap on the low side, the high side is buried.
- The half dome's flat face looks along (cursus_x, cursus_z), towards the
  valley. The generator's cut side has to be checked in a picture first.
- **Collision.** The model is its own walking surface, one height per
  cell, like the fins. Smooth sides can be walked, steep ones climbed as
  cliffs are. Known from the test valley: the broken shell edges of a
  dome stop a walker. Check it by walking up one, before step 2.
- **Camps, castles, caves.** They choose their places first; a granite
  place that meets one is left out, as with the fins. No existing place
  moves. To be listed for seed 1: how many are lost.
- **Saves.** A character saved where a dome now stands must come up on
  top of it or beside it, never inside. Same test as for the waterfalls.
- **Plants.** Nothing grows through the footprint, by the same callback
  as the fins. A footprint of 180 units would leave a wide bare ring, so
  it follows the shape's outline and not a box. Trees on ledges: later.
- **Cliffs.** Dressed granite cliffs under the footprint are left out.

## Far view

These are landmarks, so popping in is not acceptable. Every big shape has
a coarse figure of the same shape (generator `cella` 0, no fallen
blocks), on the same foot, in the distant ground, with the existing
dithered change to the near model. 24 figures: measure triangles and
memory, and simplify further if needed. Tors are small: a figure only
within the inner distant ground. The colour is matched to the distant
granite, as was done for the fins.

## Bowls (step 4)

Order: water, places, `orbis_insulae_circos_fodere`, water again, then
schist and granite places. The second water run costs start-up time
(measure it). The ground changes there, so a few trees, camps or places
of other kinds can move: list every one before it goes in. The lake
is the island's own; the generator's painted water stays out, and a
bowl without a lake gets none.

## Checks

- Without `-insula 1` nothing changes (`mundi_vestigia`).
- Same bytes with 0, 1 and 3 workers, on Windows and the Mac.
- No gap at the foot, height kept, slots never exceeded.
- Walks past a dome, spires and tors, with and without: slow frames at
  60 Hz, longest frame, peak memory, loading time.
- Pictures: a dome from below, from its top and from far; a half dome
  above its valley; spires on a ridge; a tor in a meadow.

## Open question

A dome 180 units long is a hill of its own (360 ft). If the first picture
looks too big beside the island's mountains, the places get smaller; the
generators can go down to 80 ft.

## Added after review (2026-12-31)

- The town's ground (x 120 to 340, z 1260 to 1612) stays free: no shape
  there, and no tree or camp moved there because of a shape.
- Collision before looks: the gentle side of a dome must be walkable to
  the top. Shell edges that stop a walker are solved in step 1.
- Changing from the far figure to the near shape must not jump: same way
  as the fins, checked with a series of pictures while approaching.
- Big shapes get their own workers, one job at a time, so they never
  hold up near ground.
- Domes keep their size until the first picture has been judged.

## Domes, second pass (2026-12-31)

- Whole domes are built IN the slope: `genitor_tholum_in_solo` gets a
  table of ground heights. The rock joins the ground smoothly, slabs lie
  on the slope, scars are measured from the ground (measured from the
  buried foot most of them were underground: the "egg").
- The walker shades every triangle from its own three corners and ignores
  vertex normals. An attempt to blend normals (`statua_lenitas`) therefore
  never had any effect and is gone. Teeth along a break line are cured in
  the geometry: vertices near a break move to the middle of their
  neighbours, a folding triangle pulls back together with its neighbours,
  and each square is cut along the diagonal that follows the surface.
- The table is read on the worker, long after start-up, so
  AmbulatorGraniti keeps its own copy of the region. The first version
  kept a pointer to a local of the walker and crashed for every dome not
  built at once; the suite now destroys the caller's region first.
- Half domes keep their shape (shading smoother only).

## Domes, third pass

- Three breaks per whole dome, planned instead of drawn: all open at the
  foot, never two of one height side by side, low ones beside the way up
  (two high ones there looked like eye sockets). Shells are thin near
  the top (a third of the thickness at the foot).
- The mesh uses averaged corners (`lenitas`), so break lines are not
  cut into teeth.
- The dome at (2184, -1528) does not stand in the game: a castle is too
  close and castles come first. Six whole domes are left on seed 1.

## Spires, first version (2026-12-31)

- Same way in as the domes: ground table, worker, far figure, collision
  from the near shape. Six groups with seed 1, 93 to 170 units high.
- The tip of a column stays inside its own sides (lean and side slope are
  shares of the column's width). Fixed slopes per height had cut off up
  to a third of the tall ones; the suite compares the wanted and the
  built top.
- The highest column is thicker, or its tip falls between grid points.
- Not climbable by design; the test asks only for a closed foot.
