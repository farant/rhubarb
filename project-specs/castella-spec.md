# CASTELLA — castle ruins in the walker

*Born 2026-12-23 from a talk about granite castles; worked out in a
three.js page, the "Castle ruin workbench"
(https://claude.ai/artifact/Wrq6yetSMR4EKWjiunJY3a). Fran, 2026-12-24:
"i think this is already at a great state and would be a big
improvement if we can land it in the walker so maybe a writeup would be
a good step now".*

**Status: PLAN 2026-12-24. The rules exist in JavaScript and Fran likes
the result. Only the decay has been written in C, as a reference that
matches the workbench. Nothing here is in rhubarb. This replaces the
draft of 12-23. (F) marks what Fran decided; other numbers and choices
are Claude's. All new names are working names until the word check has
seen them.**

General method: `aedificia-spec.md`. What comes with this file, under
`exemplaria/castella/`:

| | |
|---|---|
| `fabrica/` | the workbench: `muri.js` (plan, walls, decay), `yard.js` (buildings and their solver), `growth.js` (plants), `view.js` (drawing) |
| `aurea/` | 50 test walls: inputs, resistances, and all sixteen rounds |
| `decay.c.txt` | the decay in plain C89; agrees with all 50 (named `.txt` here so the house word check leaves it alone) |
| `imagines/` | pictures of what it should look like |

When this text and the JavaScript disagree, the JavaScript is what Fran
saw and liked.

## I. Intent

Ruined castles standing in the endless ground of `$world`: seen from
far off, walked into, climbed. No two alike, and different for reasons:
where they stand, who held them, what happened after.

**Land it early.** One castle in the walker, plainly colored, comes
before materials, plants and yard. The workbench cannot answer how a
ruin looks beside our own granite, in our light and with the shallow
focus. That is the largest risk left, so it is tested first.

Settled (F): local stone sets the wall, as one axis of variety; brick
and other accents may appear anywhere; 24 ft is a good wall to start;
the amount of rubble varies between ruins; one age only for now, the
"medieval" / Garoway era.

Not in this work: rooms one can walk under a roof in, people, other
peoples' castles, repairs and later uses (a good next piece), farms.

## II. What the workbench changed

1. **No volume mesh.** The draft built walls in a `Solidum`. The
   workbench draws the outer faces of the cells directly, and that is
   the look Fran approved. It keeps masonry crisp, where the volume
   would soften it. `solidum` stays the tool for natural rock.
2. **Decay needs falls.** Weather and robbing alone leave a tidy wall
   with a nibbled top. It reads as a ruin once whole stretches come
   down (IV, step 3).
3. **Site shape gives more variety than any slider.** Five kinds of
   site (V) do what no setting on the ring did.
4. **Plants carry the age.** Order and place of growth matter more than
   amount (VII).
5. **Buried walls make grass paler, filled ditches greener.** An
   earlier note had this backward.

## III. The masonry

**C1. A wall is a path with a thickness**, straight pieces and arcs,
measured along its outer face. A tower is part of the path: out along
its side, around, and back. It stands open to the yard. A lone tower is
a path that is one full circle.

**C2. Cells**: a *place* along the path, a *course* upward, a *layer*
through the wall (outer face, core, inner face). One unit is two feet.

| | Value |
|---|---|
| place length | granite 2.2; yard buildings 1.5 |
| course | 1 |
| curtain wall | 5 thick, 12 courses |
| layers | 20%, 60%, 20% of the thickness |
| tower on a wall | radius 6, 3 courses above the wall, wall about 2.75 thick |
| lone tower | radius about 7, 19 to 21 courses |
| battlements | 2 more courses, outer face only, every third place open on top |
| level bands | every fifth course |

**C3. Running bond.** Odd courses are shifted by half a place. Each cell
rests on two below. Where a wall meets a tower the path jumps sideways;
a neighbor along the path that is not really beneath a cell carries
nothing (`rests` in `muri.js`).

**C4. A cell has** a kind (face, core, corner, band, lintel), a
resistance, and a state (none, standing, fallen, taken, buried).
Resistance is a number for the kind times 0.6 to 1.4 by the seed.

| | face | core | corner | band | lintel |
|---|---|---|---|---|---|
| granite | 2200 | 1000 | 2900 | 3300 | 3000 |

**C5. Stone is a record.** Everything that depends on it is read from
there: place length, resistances, colors and tiles. Granite is the only
one thought through. Sandstone and limestone in the workbench are
guesses at color and strength.

**C6. Accents are separate**: the bands are brick, slabs of local stone,
or none. Brick is robbed more slowly than cut stone.

**C7. Tops are level** along each run and each tower, and step from one
to the next with the ground.

## IV. Decay

**C8. History is sixteen rounds**, each about a generation. The degree
of ruin is the number of rounds. Round n + 1 is round n with more gone,
so a ruin can be shown at any age.

Each round, in this order, in integers:

1. **Weather.** Damage to each standing cell by how much of its top is
   open, plus a little for core with a face missing. The rate varies
   slowly along the wall.
2. **Robbing.** Damage to faces in the lowest six courses, corners
   more, brick less, and more on the side near the gate. A cell that
   gives way here is *taken* and leaves no rubble. Then every cell whose
   damage has reached its resistance *falls*.
3. **A fall**, in some rounds. The weakest place is found: cells taken
   or missing nearby count for it, a round wall or an old gap against.
   A wedge comes down there, wider toward the top, outward or into the
   yard.
4. **Support**, repeated until nothing changes. A cell stays up if it
   rests on a standing cell (but masonry with only half a bed may step
   out no more than three courses), or is a lintel held at both ends of
   its run, or is a face hanging on standing core over at most two lost
   courses.

**C9. Nothing disappears.** Built = standing + fallen + taken.

**C10. What could never have stood was never built.** Support runs once
before round 1, and what drops is removed from the plan.

**C11. Leaning is drawn, not decided.** One stretch tips a little more
each round. It changes no cell's state.

**C12. Rubble** comes from the fallen count at each place, inner and
outer side apart, piled at about 35 degrees, times the *rubble left*
setting. Loose blocks of nearly one size lie on it.

`decay.c` is these rules and nothing else. The multiplications need
`s64` or `fixus_duc`; the random function is `fixus_dispersio` itself,
checked against `lib/fixus.c`.

## V. Sites

**C13. The site brings its own landform.** Two ways are open: search the
ground for a knoll that suits, or lay a landform into it. The plan is to
lay it in. All five kinds then work anywhere, as in the workbench, and
nothing has to be found. Searching can come later for some of them.

| Site | Landform | Walls |
|---|---|---|
| *ring* | a knoll, irregular, gentle on one side | the brow traced, made straight runs, a tower at each corner, a gate between two smaller towers on the gentle side |
| *spur* | a tongue with cliffs on three sides | heavy wall and ditch across the neck; often a thin wall on the brow and a lone tower |
| *crag* | a rock knob with one shelf | lone tower on top, walled shelf below |
| *shore* | flat, by water | a nearly square fort with regular towers |
| *watch* | a small rise | one tall round tower |

**C14. Two heights.** The *bare* height is what `terrenum_altitudo`
gives today. A site is chosen from the seed, its cell and the bare
height at its center, never from the final height. The *final* height
is the bare one, blended into the landform inside the site's radius and
back out over a margin. The landform is raised or lowered to sit at the
bare height of its center.

**C15. Site cells** of 512 units, a site wholly inside its cell. The
castles measured reach up to 65 units from their center, and the
landform reaches further, so 256 would crowd them. Share of cells with
a site: a number in the biome recipe.

**C16. A chunk knows its sites before it starts.** Working out a site
costs a few height calls, and `terrenum_altitudo` is called constantly.
So the sites near a chunk (at most four cells) are worked out once and
stored in the `TerrenumRegio` the chunk is given. The region is already
copied whole to a worker, so nothing is shared. Every other caller of
the height (the cannon's landing, trees, grass) must go through the same
prepared region. **This is the change most likely to go wrong**: one
caller with an unprepared region puts trees and grass at another height
than the ground.

The shore fort needs the region's water level. In a region without
water nearby, that kind is not drawn.

## VI. Into the walker

**C17. Three pieces of code.**

- `lib/muri.c`: plan, path, cells, decay, rubble counts. Knows no
  graphics and no terrain; it is given a height function.
- `lib/castella.c`: which site is where, its landform, its walls, its
  yard. Uses the first.
- `lib/castella_statua.c`: cells to models and to walking data.

**C18. Meshing.** For each standing cell, emit the faces whose neighbor
is missing. Cells that turn a corner are cut there; arcs are cut at
every half place, so all courses share the same facets and no gaps
show. On a broken top, only corners with nothing resting on them are
lowered, by up to half a unit, so edges look broken and nothing floats.

**C19. Models belong to the site, one per wall path**, not to chunks.
A large castle has about 15. They live while any chunk they touch does.

**C20. Textures are shared.** Making a model copies its images, and the
renderer counts textures by address. This already filled all 512 slots
once, with the cliff cladding. All castles must point at one set.

**C21. Walking data comes from the cells, not the triangles.** One
height per walk cell stays the rule. Written from triangles, a gate arch
would become a wall. So, for each walk cell under a wall:

- if the ground is clear for at least three courses, the ground wins:
  one walks through the gate, and the arch above is only drawn;
- otherwise the height is the top of the standing masonry, climbable.

The cost: over a gate that still has its arch, the wall walk has a gap.
Rubble heaps are written as today's rocks are, from their triangles.
Roofs are never written.

**C22. Off the frame.** A site is one job in `opifices` (it fits rule
R8: same input, same bytes). Chunks that touch it wait for it. The
start window builds it at once, as it does for ground.

**C23. Trees, boulders and grass keep out** of walls and buildings. The
site answers "how far to the nearest masonry" for `terrenum_res_cellae`
and `gramen_copia`. Cliff bands are off inside a site.

### Cost, measured in the workbench at round 10

| Site | cells | triangles, masonry and rubble | largest radius |
|---|---|---|---|
| ring | 12,000 to 14,000 | 46,000 to 57,000 | 65 |
| shore | 13,000 | 50,000 to 53,000 | 54 |
| spur | 5,500 to 5,800 | 21,000 to 23,000 | 44 |
| crag | 4,500 to 5,400 | 15,000 to 20,000 | 38 |
| watch | 1,500 | 3,500 to 4,300 | 29 |

Two sites of each kind, yard included. For comparison, a clad cliff
chunk averages 9,500 triangles, and a ring covers a dozen chunks or
more. Plants added 130,000 to 420,000 triangles, which is too many to
copy as it is (VII).

Working out a site with its yard took about 95 ms on average in
JavaScript, 14 ms without the yard. The C decay ran all 50 test walls,
file reading included, in 25 ms.

## VII. Plants

**C24. Growth has a time and a place.**

| From round | What | Where |
|---|---|---|
| 2 | moss, pale lichen | feet of walls and north faces; dry faces |
| 2 | turf, ferns | broken tops, after dust has gathered |
| 2 | climbers | start at the foot, spread up and sideways, only on stretches that suit them; go with the stone when it falls |
| 3 | nettles, ferns in the well | see VIII |
| 5 | brambles | rubble heaps |
| 4 | birch, pine, cherry | open yard |
| 5 | yellow birch on a wall | thick broken tops, roots down both faces |
| 8 | yellow birch on rubble | heaps |
| 8 | maple, spruce | open yard |

A strip along every wall is lusher: old mortar puts lime into sour
granite soil.

**C25. Use what the walker has.** Trees are the existing generators,
picked by age. The new stilt roots (`grallae`, `genitor_betula`) are
made for the birch on a heap. Tufts and ferns are blades in one model
per chunk, as `gramen` does. Climbers are flat leaf cards of two
triangles each, merged per wall; the workbench uses lumps of twenty.

**C26. Moss is a material question.** The workbench tints each cell.
The model builder has a color per material, not per corner, so moss
needs either the weathering weights or a second, mossy face material.
Not settled.

Seasons follow the walker's own. Climbers were drawn as Virginia
creeper: crimson in autumn, bare in winter.

## VIII. The yard

**C27. Who held it decides what was built**: a lord, a garrison, or
horsemen, each a list of about nine parts.

**C28. The solver.** Parts are placed in a fixed order, the well first.
Each looks at up to 80 free spots and at spots along the walls, refuses
those that are steep, blocked, or in the way from the gate, scores the
rest, and takes one of the best three. If nothing fits it tries a
smaller size. Five whole plans are made and the best is kept. Every
part keeps its reason. All of this is in `yard.js`.

Placed on average, of nine: ring and shore 8.6, spur 6.2, crag 3.2.

**C29. A building is a wall path** with thinner walls, no battlements,
gables, doors and windows, under the same decay. Roof, posts and boards
are nearly all gone by round 6 and all by round 7. If the walker shows
no ruin younger than round 6 (XI), so **roofs and timbers can be left out at first**.

**C30. What is left tells what it was**: hearth and gables for a hall, a
round east end for a chapel, a tall chimney and nettles for a kitchen, a
drain, a trough and nettles for stables, black slag for a smithy, apple
trees half in rows, herbs in a square patch.

## IX. Sequence

Each step ends with something Fran can look at.

1. **Decay in rhubarb.** `muri.c` with the rules of IV. *Done when* all
   50 files in `aurea/` pass on Windows and Mac.
2. **Plan and walls.** Paths, openings, cells; a flat picture from a
   command-line tool. *Done when* a watchtower and a ring look like the
   workbench's.
3. **One tower in the preview world**, flat colors, next to a `cautes`
   outcrop. **Stop and look.** *Done when* Fran says it reads as built.
4. **One castle in the walker.** An option such as `-castellum N` lays
   one site near the start: landform, walls, rubble, trees kept out,
   walking and climbing. No jobs yet; it may be slow to load. *Done
   when* Fran has walked in through the gate and climbed out over the
   rubble.
5. **Masonry materials**: a laid-stone tile with coordinates along the
   path, brick, core and rubble; shared textures.
6. **Castles in the endless ground**: site cells, prepared regions, jobs.
7. **Plants.**
8. **The yard**, without roofs.
9. **Savings**, from measurement: far-away versions, hidden faces.

Steps 5, 7 and 8 do not depend on each other. If the walker is wanted
sooner, step 4 can use the watchtower alone: one path, about 1,300 cells,
no gate, no yard.

## X. Tests

- All 50 walls in `aurea/`, every round, byte for byte.
- Round n + 1 stands inside round n; built = standing + fallen + taken.
- No water, no robbing, no falls: nothing is lost in sixteen rounds.
- The support rule is met by every standing cell after every round.
- A site built by a worker equals one built on the main thread.
- Outside every site's margin, the final height equals the bare height.
- Two chunks that share a site give the same height on their shared edge.
- The walk table has a way from outside the gate into the yard.

Breakages to plant: bond shift dropped; support run once only; taken
counted as rubble; the three-course limit dropped; one height call with an
unprepared region.

The plan and the path use floating point, so they are **not** covered by
`aurea/`. Its files begin where the decay begins: with finished cells.

## XI. Open questions for Fran

1. **How often?** With 512-unit cells, a site in every third cell would
   mean a castle roughly every 900 units. Rarer, or more?
2. **How old?** Proposed: round 6 to 16, most near 10. Should some be
   nearly whole?
3. **Which first in the walker**, the watchtower (quick) or a spur (the
   one that shows the most)?

## XII. Not verified

- Nothing has been seen in rhubarb's renderer. That a castle reads well
  under the shallow focus is a hope.
- Laying a landform into the ground has not been tried, nor how it
  meets lakes, cliff bands and terraces at its margin.
- The cost of a prepared region in every height call is not measured.
- Every caller of the height function has not been listed.
- Which plants come when, lime and nettles, pale grass over walls: from
  general knowledge, not checked against sources.
- That wall towers of this age stood open at the back is likewise
  unchecked.
- The workbench has small faults that need not be copied: a sawtooth at
  the foot of cliffs, rubble that can bury a small tower, crowded crags.
