# castella worklog

## 2026-12-24 - site layer (castle step 2)

`castella` decides WHERE the walls of one castle go; `muri` builds and
ruins each wall. Port of `makeGround`, `trace`, `dress`, `makePlans`
and `build` in `exemplaria/castella/fabrica/muri.js` (the JavaScript
is what Fran saw and approved; it wins over the spec's prose).

- Five site kinds plus a test kind: ring on a knoll, spur, crag,
  shore fort, lone watchtower, and "tower" (a straight wall with one
  tower, used by the test walls). `CASTELLA_QUODLIBET` picks one of
  the five from the seed.
- The ground here is the workbench's own stand-in hill, NOT the
  terrain. It exists so step 2 can be checked against the workbench.
  Step 4 and 6 replace it with the real ground under the same
  callback type.
- The ring's outline is found by casting 56 rays from the centre to
  where the knoll drops 2.2 below its top, then keeping only the
  corners that matter (tolerance 3.2) and merging corners closer than
  20. Builders build straight.
- Each work of a site gets seed + index x 7001; works after the first
  get a third of the collapses.
- Yard buildings (hall, well, chapel...) are not here: step 8.

Checked: the 13 main walls among the 50 test walls (two watchtowers,
four test walls, ring, the spur's three works, the crag's two, the
shore fort) rebuild from kind and seed to the same places, supports,
kinds, first states and resistances as the files, and then decay to
the same digest in all 17 rounds. Weather, robbing and brick come
from each file's header; the stone and the collapse setting are not in
the files and were inferred (tower-2: collapses 8; tower-4: sandstone
without bands; crag-8: limestone). The other 37 files are yard works.

Picture tool: `bin/castella pingere GENUS -o P.png -semen N -aetas T`
draws the site from above and each wall unrolled, one rectangle per
cell. It is a diagnostic, not the look.

Not checked: nothing here has been seen in 3D; the unrolled picture
cannot show wall thickness or lean. Arithmetic is `f64` and agrees
with the page on Windows (MSVC); Mac and Ubuntu results are in the
commit message.

## 2026-12-24 — step 3: a wall as a mesh, one tower in the preview world

New library `lib/castella_statua.c` turns a decayed wall (`Murus`) into
triangles through `statua_structor`: a port of `walls` and `heaps` in
`exemplaria/castella/fabrica/view.js`. Per standing cell it emits only
the faces whose neighbour is missing; cells are cut at segment ends and
at each half place on arcs (so a round tower is a 2n-gon, not an
n-gon); a broken top with nothing resting on it is lowered by up to
half a course. Rubble: `muri_rudera` (new, in muri) gives a heap height
per place outside and inside from the FALLEN cells (robbed cells leave
none), smoothed three times, capped at 8; the mesh is a strip of seven
points per place plus loose blocks.

Look: flat colours only. `statua_structor` has no vertex colours, so
the workbench's per-stone shade is four materials per stone kind
(wall foot/underside 0.72, then 0.92 / 1.0 / 1.08 picked by cell hash),
three for rubble, three for loose blocks, one brick: 27 materials.
Not drawn yet: lean (spec C11), moss, snow, textures (step 5).

Working memory comes from the caller's Piscina, not static buffers:
generators may run in opifices workers.

Generator `turris` (`lib/genitor_turris.c`, twelfth in the registry):
a lone round tower on flat ground, parameters aetas, radius, ordines,
aqua, rapina, ruinae, rudera, fasciae, lapis. Preview scene
`genitores/turris/mundi/turris.stml` stands it beside a `cautes`
outcrop. The generator is `gressibilis`, so the scene writes its
surface into the walk table and the `obstaculum` value is unused.

Walker: a preview scene opened from the command line (`-genitor X`)
used to start in the dithered view, which shows the character alone on
an empty sheet (the GPU renderer drew 0 frames; it took a debug print
to find). It now starts in the free view like the open world.
`obstaculum` in a scene sheet is limited to 8.

Tests `probatio_castella_statua.c`; 14 deliberate breakages, 13 caught
at first, the 14th (generator ignoring `rudera`) after a test was
added. Not tested: colours themselves, face winding, whether the mesh
is closed. Counts on a default tower (seed 6): 947 cells give faces at
age 0 (2358 quads); at age 10, 539 cells, 1607 quads, 120 rubble
quads, 85 loose blocks.

## 2026-12-24 — step 4: one castle on real terrain in the walker

New library `lib/castella_terra.c` (`castella_terra_ponere`): builds a
`Castellum`, ages every wall, and sets the site into a `TerrenumRegio`.
Three other libraries changed to carry it:

- `terrenum`: a region has an optional LANDFORM (`TerrenumForma`):
  a height callback in the site's own coordinates, a centre, a radius
  inside which the site's height replaces the terrain, and a margin
  over which it blends back. `terrenum_altitudo` is the one height
  function every caller uses, so the blend lives inside it;
  `terrenum_altitudo_nuda` is the old body. A second callback answers
  "how far to the nearest masonry"; `terrenum_res_cellae` (trees,
  boulders) keeps `spatium_rerum` away and out of `area_rerum` (the
  whole enclosure), `gramen_copia` keeps `spatium_graminis` away.
  `terrenum_moles` does not clad steep faces where the landform's
  weight is above 0 (spec C23) — found by picture: granite cladding
  grew over the ring castle's motte.
- `castella_statua`: a WALKING mode (`castella_statua_materias_gressus`)
  emits only the exposed tops of standing cells and the rubble heaps,
  no loose blocks; tops are skipped where the ground is clear for
  three courses (`_humus_patet`), so a gate is walked through, not
  over (spec C21).
- `terrenum_tesserae`: PLACED WORKS (`terrenum_tesserae_opera_ponere`,
  `..._opera_locatas`): host models at fixed world places. The picture
  model is drawn while the store lives; the walking model's triangles
  go into each chunk's walk table like a placed rock (highest wins,
  cell becomes climbable). Must be set before chunks are built.

Decisions of mine (not in the spec):
- the site's plane (`basis`) is the BARE terrain height at the centre,
  lifted to water + 1 if lower; the site's own hill rises from there.
- landform radius = farthest wall + 30, margin 30.
- trees and boulders: 10 from masonry (rubble lies at the foot) and
  none inside the enclosure (radius = farthest wall). With only the
  3-unit band the ring's yard was a dense birch stand that hid the
  walls. The castle's own plants are step 7.
- models sit at (centre, basis): the walls were built on the site's
  hill heights, so one translation places them.
- steep ground on the site keeps the terrain's rock colour (the
  workbench also bares steep ground); only the cladding is off.

Walker: `-castellum SEED` with `-castelli-genus 0..4`, `-castelli-aetas
0..16`, `-castelli-lapis 0..2`, `-castelli-distantia N`. By default the
player starts 16 units outside the gate (the castle is built once in a
scratch arena to learn where the gate is) and the camera faces the
castle. Start-up time is unchanged within noise (about 11.6 s with or
without, ring castle 35,646 triangles in one draw model per wall).
No jobs: everything is built before the first frame.

Checked by scripted input: pushing the stick forward for 9 seconds
from the gate start ends 24 units from the centre of the ring castle
(the gate is at 44), standing in the yard.

Not handled: the shore kind wants water at its foot and gets none
unless the place happens to have it; the yard's works (step 8); a
second site in one region (the region carries one landform); the CPU
picture tool and `tools/terrenum` do not place castles. The walking
model is built at full detail (no savings, step 9). Before step 6:
the region copy handed to workers shares the castle by pointer, so the
castle must outlive the chunk store.

Tests `probatio_castella_terra.c` (forma, res, ponere, gressus, rupes,
tesserae) and a `gressus` section in `probatio_castella_statua.c`; 26
deliberate breakages, 23 caught at first, three after tests were added
(base under water, loose blocks in the walking model, side faces in
the walking model). A lesson from the tests: a sample point at the
middle of the wall can lie exactly on the seam between two top quads,
and a tower's path centre lies in its hollow.

## 2026-12-24 — step 5: masonry materials from the local granite; cracks

New library `lib/castella_materia.c` (`castella_materia_generare`):
three repeating tiles built on `superficies` (colour, normal map,
roughness/occlusion each):

- STRATA, 512 px = 8 wall units: eight courses of laid stones with
  mortar joints, so one tile row is one wall course. Port of the
  workbench's `laid` picture, with relief.
- RUDIS, 512 px: rubble in mortar (230 ellipses) for the core, broken
  tops, sides, undersides and heaps. Port of `rough`.
- LAPIS, 256 px: plain stone, for loose fallen blocks (mine; the
  workbench leaves blocks untextured).

LOCAL STONE (Fran: "integrate/adapt the castle ... with the pine
forest / granite terrain"): if the walker's granite tile (the one the
terrain cliffs wear) is passed in, every stone is filled from it at
its own random offset, so grain does not run across joints. The
granite is normalised by its mean so the tile stays near white, and
the mean colour is returned (`medius`); a granite castle's material
colour is that mean times the workbench's ratios between face, core,
corner and band. Sandstone and limestone keep the workbench colours.

`castella_statua`: `castella_statua_materias_parare` takes the tiles
(NIHIL = flat colours as before). Texture coordinates follow the
workbench: u = distance along the path / 8, v = height / 8 on front
and back faces; brick bands at 2.5 times; depth through the wall on
tops and sides. Only the outer face of layer 0 and the inner face of
layer 2 wear STRATA; everything else wears RUDIS. Heaps: the workbench
stretches one tile over four places (cobbles a unit wide, looked like
a cartoon pavement); here the heap tile is 3.2 units in true measure.

Shared textures (spec C20): two additions to `statua_structor` —
`statua_structor_texturas_alienas` (images are referenced, not
copied; the caller keeps them alive) and
`statua_structor_materia_similis` (same texture, another colour). A
wall model has 3 base materials and about 47 tinted copies but only 9
images, and every wall of every castle points at the same 9.

Walker: tiles generated once at start from the terrain's granite tile
(`_rupis_tegulam_generare` now shared by cliffs and castle);
`-castelli-textura 0` gives the flat colours back. The generator
`turris` (preview world, picture tool) still draws flat colours.

CRACKS at broken tops (Fran: "kind of cracks in the model because
single polygons/quads are oriented at different angles"). Three
causes, the first two inherited from the workbench:
1. A cell cut into pieces (every half place on an arc) gave EACH piece
   the cell's two end heights: a sawtooth in the middle of every
   broken stone on a round tower, with no face closing it. Now a
   piece takes its height from its position along the cell.
2. A cell half under a standing stone sloped from its held corner, so
   a wedge opened under the stone above. Now the held half stays flat
   and only the free half slopes (`_summum_ad`); such a cell is cut at
   its middle on straight walls too.
3. Neighbouring stones lower their corners independently; the side
   face between two standing stones was never drawn. Now it is, when
   either has a lowered top (`_demissa`).
Seen with `bin/genitor pingere turris -par ordines=8 -par radius=9
-par aetas=9 -latitudo 2800 -altitudo 1800` and a crop; the picture
tool refuses sizes above about 2800 wide.

Not done: steep ground under the walls is still the terrain's flat
rock colour (large pale triangles under a ring castle); moss and
weathering (C26); lean (C11); textures in the `turris` generator;
tile seams are not hidden where a closed path's length is not a
multiple of 8.

Tests: `probatio_castella_materia.c` (new), sections `texturae` and
`rimae` in `probatio_castella_statua.c`, a straight-walled square on flat ground in the same file (a ring
count on real terrain differed between Windows and Mac: 32,492 vs
32,448, terrain heights are floats). 18 deliberate breakages, 14 caught at
first, 4 after tests were added. The crack tests are counts measured
from the state seen in pictures (faces 2200, steps 62, lowered rim
vertices 332 for tower seed 6 age 10; ring seed 3 age 10: 32,492
triangles): they detect change, they do not prove closedness.

## 2026-12-24 — step 6 part 1: site cells and terrain-fitted siting

Fran: "i think the terrain fitted siting sounds great" (to: per cell,
look at the bare ground and pick the spot and castle kind that suits
it, then lay a smaller landform on top).

New library `lib/castella_situs.c`. Cells of 512 units; one site or
none per cell, wholly inside it.

THE FIT. A 33 x 33 grid of bare heights is taken per cell (1,089
height calls, the only ones). For each of the five kinds, six seeds
and 64 spots, 25 sample points compare the bare ground with the
kind's landform set at its best level. The measure ("discrepantia")
is the mean absolute difference divided by the landform's own mean
deviation from flat: 1.0 on a flat plain for every kind, 0 where a
natural hill already has the shape. First try divided by the
landform's height, which let the tallest kind (crag) win nearly
everywhere. The castle SEED is part of the search because the seed
sets the landform's gentle side and outline: the fit in effect turns
the castle to face the way the land does. Water: no sample point may
be under water, except the shore fort, which needs 3 to 14 of 25
under and sets its base so the landform's water level is the
region's.

Numbers (seed 7, 100 cells): about 1.4 ms per cell to search;
threshold 0.58 gives 33 sites in the pine country (roughly 6 ring, 6
spur, 8 crag, 13 watch, the odd shore fort) and about 18 shore forts
in the marsh, where nothing else fits. Kind weights: shore 0.56, spur
1.1, times 0.85 to 1.15 by cell. `pars` (share of cells tried) is
1.0: the land alone decides.

The landform is narrower than step 4's single castle: 12 units past
the furthest wall (was 30), then a 40-unit margin back to bare
ground. Narrowing changed which sites win and needed the threshold
retuned (0.72 gave 28 of 100 at 30 units, 89 of 100 at 12).

SEVERAL LANDFORMS. `TerrenumRegio.forma` became `formae[8]`; an empty
slot is skipped; they must not overlap, the first with weight wins
(`terrenum_forma_loci`). Eight because the loaded window (about 350
units) touches at most four cells, and the cannon view loads chunks
round a second point.

WHO SEES THEM (spec C16, "the change most likely to go wrong").
Every height asker reads some copy of the region: the chunk store's
(`terrenum_tesserae_formas_ponere`, new), the walker's copies for
sheep and for sound, and the snapshot each worker job takes. The
walker's `_situs_curare` rewrites the first three whenever the set
of nearby cells changes (0 to 2 ms). Chunks already built are not
rebuilt: a site never leaves its cell and the window is smaller than
a cell, so a site is always present before any chunk it touches is
built. Sites that drop out are kept alive until the chunk store
reports no jobs pending (jobs hold pointers into the castle plan),
then freed.

`castella_situs_struere` builds the plan and walls (no decay, no
models) on the main thread when a cell comes into range. Not yet
timed on its own; the whole site change measured 0 to 2 ms.

Tools: `bin/terrenum ... -castella` marks sites on the map (wall
lines in red; the first eight also shape the ground);
`ambulator -castella 1` turns sites on (off by default until walls
exist), `-ad-castellum` starts at the edge of the nearest site.

Not done / known: no walls, models or jobs yet (part 2); the laid
landform still replaces the ground inside its radius (a spur's low
surround can cut a visible disc into high rock); cliff cladding is
still off inside a site (part 3); the "site wholly inside its cell"
rejection never fires with today's sizes (centre margin 130, largest
reach about 117), so it is untested; `castella_situs_quaerere`
clears the region's landforms before measuring although
`terrenum_altitudo_nuda` ignores them anyway (breakage 3 below
changes nothing). Site choice uses floats: a cell near the threshold
may differ between machines, so tests assert properties, not places.

Tests: `probatio_castella_situs.c` (new, six sections). 17 deliberate
breakages, 16 caught, 1 without effect (above).

## 2026-12-24 — step 6 part 2: walls on the sites, built by worker jobs

Fran: "excellent, yes start on part 2".

One job per site (spec C17). `castella_situs_statuas_struere` is the
job body: a pure function of the site record (kind, seed, age,
centre, base) and three settings (stone, rubble, shared textures). It
REBUILDS the castle plan from kind and seed in its own arena rather
than sharing the index's plan, because decay writes into the wall
cells while the main thread's landform callbacks read the same
plan's path. Cost: the plan is built twice. It also prepares each
picture model's pose matrices and bounding spheres so the main
thread allocates nothing at hand-over.

`castella_terra_struere` is `castella_terra_ponere` without the
region (base given); `ponere` now calls it.

The index owns a small queue (`opifices`, one worker in the walker).
A cell with a site submits its job when loaded;
`castella_situs_index_metere` collects finished jobs;
`castella_situs_index_exspectare` SLEEPS until the models of sites
near a point exist. Purge and destroy call a release callback per
picture model (the walker frees its GPU copies) before the job's
arena is freed, and cancel a job still pending.

WALLS BEFORE CHUNKS. A chunk writes walls into its walk table only
when it is built. So each frame, before chunks are requested, the
walker waits for any site whose centre is within 200 units plus its
landform radius of the player or the focus point. In ordinary travel
the wait is zero: a cell loads 200 units out and the site sits at
least its radius plus 40 inside the cell, so the job has seconds.
Measured on a 45-second fast traverse past four sites: every
hand-over 0 ms, mean frame 14.67 ms with castles against 14.57
without. A jump (cannon aim landing on an unbuilt site) would stall
for the length of the job; job length itself is not measured.

Chunk store: `terrenum_tesserae_opera_mutare` replaces the placed
models without waiting for chunk jobs and without allocating (the
old `opera_ponere` does both, and would leak and stall if called as
sites come and go). Limit raised 16 -> 64 (eight sites of eight wall
models). Pending chunk jobs keep the previous list, so removed
models must stay alive until the store reports nothing pending; the
walker purges only then.

Walker: castles are ON by default now (`-castella 0` turns them
off). Memory over a 100-second traverse: 650-790 MB with castles,
660-770 MB without, no trend.

Not done / known: cliff cladding still off inside a site (part 3);
laid ground still pale; the single worker also means a second site
waits for the first; if the queue refuses a job it is retried each
frame with no back-off; a failed job marks the site and it stays
wall-less (no message).

Tests: three new sections in `probatio_castella_situs.c`. 17
deliberate breakages: 15 caught (one after raising the walk-table
floor from 10 cells to 2000). Not caught: "job not submitted on
load" has no effect, because the second-point pass of the same call
submits it; "pending job not cancelled on purge" only leaves a
finished job unclaimed in the queue until the index is destroyed,
which no test observes.

## 2026-12-24 — step 6 part 3: granite under the walls, ground colour, job time

Fran: "yes, that sounds great".

CLADDING. Step 4 switched cliff cladding off everywhere inside a
site (spec C23) so blocks would not poke through masonry. Now a laid
landform carries `spatium_rupis` (castles: 5 units) and cladding is
left out only closer than that to a wall; inside a wall the distance
is negative, so never there. A crag tower's knob is now a granite
outcrop with the tower on top. `TerrenumForma` without the field (0)
gets cladding right up to the wall line.

GROUND COLOUR. The "pale patch" was not a castle rule: ground colour
is banded by height above water, and a raised mound landed in a
higher (drier) band than the land round it. Inside a landform the
band now follows the BARE terrain's height at that point (blended
across the margin), so a mound carries the grass of its
neighbourhood. Slope still decides rock colour, so steep sides stay
stone. Cost: one extra bare-height call per ground vertex inside a
site only. Grass takes its colour from the ground texture and
follows.

JOB TIME (Windows, 38 sites of seed 7, timed in the test process):
watchtower 1-3 ms (4-7 thousand triangles), spur and crag 8-12 ms
(20-27 thousand), ring and shore fort 19-24 ms (42-54 thousand). So
the worst stall when a jump lands on an unbuilt site is about one
and a half frames.

Tests: `rupes` section of `probatio_castella_terra.c` rewritten (it
asserted the old rule). 5 breakages: 4 caught; the fifth (bare-height
lookup also outside a landform) gives the same colour, since the
weight there is zero, and only costs time.

## 2026-12-24 — step 7 part 1 (first half): yard trees, lush strip

Fran: "yes, that sounds great lets start on part 1".

YARD TREES. `TerrenumForma` gained `aetas_areae`, `spatium_areae`,
`via_x/z/radius`. Inside `area_rerum` nothing grew before; now, when
`aetas_areae` > 0, each terrain cell has a "year it sprouted" (3..16)
and carries a tree only if the ruin is older (`_arbor_areae` in
`lib/terrenum.c`). Sprouted before 8: birch or pine; later: maple,
spruce, some birch. Young ones are smaller and use the generators'
young shapes (tree age at most 0.45). Not within `spatium_areae`
(castles 4.5) of masonry nor `via_radius` (7) of the gate. Rocks and
flowers do not return to a yard. Density constant `AREAE_COPIA`
0.045 per 2.5-unit cell: about 20 trees in a ring castle at age 16.
`castella_terra_formam_parare` sets everything except the age; the
two callers set `aetas_areae` themselves.

LUSH STRIP. `TerrenumForma.luxuria` (castles 3 units):
`terrenum_formae_luxuria` is 1 at the wall foot falling to 0. Ground
colour is pulled toward a darker, greener grass colour; the chunk
grass is denser and up to 1.9 times taller there. No new model, so
wind and season tint apply. Where rubble heaps lie at the foot (most
of a watchtower) the strip is under them and does not show.

COST (Windows, test process, 16 chunks round a ring castle): grass
build 122 ms without the strip, 274 ms asking the wall distance per
tuft, 133 ms after moving the lookup to the 1-unit grid corners.
Ground colour over the same area: 576 -> 720 ms per 262,144 points
(the wall-distance call per point); not reduced.

SEEN in the walker: yard trees (a young pine, two broadleaf saplings)
in the ring castle at 750,-202; the strip at one wall foot, summer
and autumn. Yard ground in part of that castle is pale grey: that is
the natural colour band of that hill, not a castle rule.

Mistake to avoid: I rebuilt and ran the walker while Fran's was open
(the check printed a running process and I did not stop).

Tests: section `area` in `probatio_castella_terra.c`. 11 breakages,
10 caught (2 after tightening); "age 0 check dropped" is equivalent
(no tree is ever older than a ruin of age 0).

Not done in this half: wall-top turf and ferns (a blade model per
site), cost of ground colour, pictures of spur/crag yards.

## 2026-12-24 — step 7 part 1 (second half): wall-top turf and ferns

New library `castella_herbae`: one model per site with tufts and
ferns on "beds" (highest standing middle cell of a column, at least
three rows below the column's original top, above ground), as the
workbench's `growth.beds`. Up to two plants per bed, chance 0.7 times
an age factor (0 before age 3, full from 8). Ferns where the outer
face is turned from the sun and only for the second plant of a bed.
Five triangles a plant; both materials tremble in the wind
(`tremula` 1, not `ventosa`: that bends by height above the model's
zero and would throw wall-top plants about) and take snow.

DEPARTURE from the workbench: it knows how long each bed has lain
open (it keeps every round's state); ours keeps only the present
state, so the age factor is the ruin's age, the same for every bed.

The site job (`castella_situs_statuas_struere`) appends the model as
one more picture after the walls: `CastellaSitusStatuae.muri` is the
wall count, `numerus` includes the herbs, arrays are
`CASTELLA_SITUS_STATUAE_MAXIMAE`. No walk surface for it. The walker
needed no change (it already passes every picture on).

An intact ring wall still has a few beds (4 at seed 5): columns that
end below the original top at openings. Same in the workbench.

Season colour is NOT followed: the turf stays green in autumn while
the ground grass yellows. Site models have no season hook yet.

Tests: `probatio_castella_herbae.c` (3 sections) and the site suite.
10 breakages, 9 caught; "first-age check dropped" is equivalent (the
age factor is already 0 below age 3).

## 2026-12-24 — wall-top turf: denser after the first pictures

First walker pictures (ring castle, standing on the wall): two thin
tufts on a whole stretch of wall top, hardly visible. Changed: up to
SIX plants per bed (`CASTELLA_HERBAE_SORTES`), blades about twice as
wide and a third taller. Ferns are still every second plant on shaded
walls. Ring castle at seed 5, age 14: 192 beds, 635 tufts, 160 ferns,
3,975 triangles (budget for all castle plants: about 15,000 a site).
Second pictures: reads as rough grass along the broken top, summer
and autumn. Not seen: ferns close up, winter, other castle kinds.

## 2026-12-24 — step 7 part 2: climbers and season colours

`castella_herbae_scandentes_struere`: a second plant model per site,
flat leaf cards (2 triangles) on both faces. Growth is the
workbench's `creep`: start at the wall foot (chance 0.028 a round
times wetness), spread from the two cells below (0.6 each) and the
two beside (0.17 each); wetness = shade of the face times a slow line
along the wall, one per face, that is zero on about half the wall.
Three cards per covered cell face. Ring castle, seed 5, age 14: 656
covered faces of 11,774, 3,936 triangles.

DEPARTURE: the workbench grows through every round's wall state, so a
stone that fell later carried its creeper with it. We only keep the
final state and grow on that, so creeper never crossed stone that is
gone now. Coverage is a little lower for it.

SEASONS: `castella_herbae_tempus` (turf, ferns) and
`castella_herbae_scandentium_tempus` (climbers) set material colours
in place, linear values from the workbench's table. Climbers: crimson
in autumn, FALSUM in winter = do not draw. Winter ferns: the
workbench drops them, we colour them dead brown (same model as the
turf). `CastellaSitusStatuae.genera` marks each model; the walker
applies season in `_situs_opera_dare`, which now also runs on season
change and once after the start-up season is read.

BUG found by picture: the first `_situs_opera_dare` ran before
`-tempus-anni` was copied into the walker state, so plants of the
first castle got spring colours whatever the season. The painter
reads material colour at draw time, so changing it in place works.

Seen: summer (dark green patches), autumn (crimson), winter (gone),
ring castle only. NOT seen: season change by X in play, other castle
kinds, close up. Leaves read as loose squares from near; no stems.

14 breakages, 13 caught ("age 2 not required" is equivalent: growth
starts at round 2); "every stretch suits" was missed at first, test
bound tightened to a tenth of the faces.

## 2026-12-24 — step 7 part 3, first half: brambles on the heaps

`castella_statua_acervi` (new, public): the heap cross-sections of a
wall, seven points per column, computed by the same code that draws
the heaps (`_rudera_addere` now takes a NIHIL builder and then only
fills the rows). Wall models are unchanged (castella_statua suite
green).

`castella_herbae_dumi_struere`: third plant model per site, one
`statua_structor_gleba` (20 triangles) per bramble at the side points
of a cross-section (1, 2, 4, 5), where a heap lies. Chance 0.12 times
(age - 4) / 9. DEPARTURE: the workbench uses 0.34 and smaller bushes;
ours are fewer and 1.5 times larger to save triangles. Ring castle,
seed 5, age 14: 82 brambles, 1,640 triangles. Takes a non-const
`Castellum*` because the castle's ground callback wants its `solum`.
Season colour through `castella_herbae_dumorum_tempus`; winter keeps
them (dark stems colour).

NOT DONE from the workbench's heap planting: tufts and ferns on the
heaps (0.8 chance a point: several thousand triangles), yellow birch
on walls and heaps (next: the walker places existing stilt-root
shapes at spots the site reports).

Seen: ring castle, summer (green lumps on the heaps) and autumn
(orange-brown lumps; they read a little like boulders).

8 breakages, 8 caught ("rubble amount ignored" missed at first; test
added).

## 2026-12-24 — step 7 part 3, second half: yellow birch on walls and heaps

`castella_herbae_arbores` returns SPOTS, not models: wall-top beds
from age 5 (chance 0.012 a bed, half on thin walls), heap side points
from age 8 (chance 0.006), at most 8 per castle. DEPARTURE: the
workbench has 0.035 and 0.02; at those rates every castle hit the cap
(12 seeds: 96 of 96), now 46 of 96. Size 0.9..3.6 by age as in the
workbench.

The site job stores the spots (`CastellaSitusStatuae.arbores`). The
walker (`_situs_opera_dare`) places its existing stilt-root yellow
birch shapes of the current season there (shapes 2 and 5 of
`_betulas_parare`), scaled so size 1 is about 1.5 units tall, turned
by the spot's random number. Seasons come free. DEPARTURE (Fran
agreed): the roots are the generic stilt roots, not six roots fitted
down this wall's two faces. No walk obstacle for these trees.
`_situs_opera_dare` now also runs once after the tree shapes are
built at start-up, or the first castle would have no birches.

Seen: ring castle, one birch on the wall top, summer green and autumn
yellow. NOT seen: a birch on a heap; winter; roots close up.

8 breakages, 8 caught ("seed ignored" missed at first; test added).
Mac note: a declaration after a statement in a test block passes MSVC
and fails clang (-Wdeclaration-after-statement).

## 2026-12-24 — climbers redrawn as lumps (Fran: "so is this an example of how the prototype was doing ivy?" ... "yes, lets try them that way")

The leaf cards read as loose squares. The workbench draws three
squashed `clump` solids per covered face, each with its own shade.
Ours now: `_glebam_muralem_addere`, the FRONT HALF of such a lump
only (ring of six points on the face, three raised points, 10
triangles; the half against the wall is never seen). One per covered
face always, a second smaller one with chance 0.35. Shade: three
materials (0.62, 1.0, 1.5 times the season colour), picked per lump;
`castella_herbae_scandentium_tempus` now wants exactly
CASTELLA_HERBAE_GRADUS (3) materials. Not two-sided any more.

Ring castle, seed 5, age 14: 656 faces, 882 lumps, 8,820 triangles
(cards were 3,936). Castle plants there now: turf 3,975 + climbers
8,820 + brambles 1,640 = 14,435 of the 15,000 budget.

Seen: ring castle close up in summer (reads as a trailing cluster of
faceted leaves), yard view in autumn (red). Thinner than the
workbench's mass, which overlaps three full lumps a face.

## 2026-12-24 — step 7 part 4: moss and lichen (spec C26)

C26 offers "the weathering weights or a second, mossy face
material". The weathering weights need a PROJECTED material and use
the texture coordinates as weights; wall faces carry real
coordinates for the laid-stone tile, so they are not free. Took the
second route: 16 more materials after the old ones (their indices
stay): `muscus[genus][2]` (light, dense), `lichen[genus]`, `cacumen`
(mossy broken top, rough tile). Colours: the face colour mixed
towards moss green or pale lichen, same textures
(`statua_structor_materia_similis`).

Rule per cell, from the workbench (view.js line 89): moss =
age factor * (damp * 0.5 + foot * 0.7) * (random + 0.2); damp is the
face turned from the sun (north is -z; the inner layer uses the
inner face), foot fades over six courses. From 0.16 light, from 0.36
dense. Else pale lichen with chance 0.3 * age * (1.2 - damp). Only
the wall's front or back face of the cell is tinted (the workbench
tints the whole cell). Broken tops from age 8 (random > 0.25) take
the mossy top material. Static colour: moss stays green all year
(the workbench follows the season's grass colour). Nothing on the
walk surface. Geometry unchanged: face counts equal, and the tower
top-step count is the same with moss switched off.

Test note: `_gradus_summi` counted a place twice when its vertices
repeated, so the number moved with the vertex order (62 before, by
material order); it now counts each place once: 15.

KNOWN FLAW (seen in the walker close up): the tint follows wall
CELLS, the painted stones of the tile do not line up with cells, so
a tint edge often cuts a painted stone in two. Same is true of the
three shade levels, only fainter. A real fix needs either the tile
aligned to cells or a blend by vertex weights in the shader.

Seen: ring castle, summer close-up at a wall foot, yard in summer and
winter (moss stays, snow on heaps).


## 2026-12-25 — far shape of a castle (far view step 4)

`castella_statua_murum_longinquum_addere` draws a wall as boxes: for
each locus, each standing stretch of cells (any layer solid) becomes
one box through the whole thickness; equal neighbours on a straight
segment are joined, up to eight. First version took one box from the
lowest to the highest standing cell and FILLED THE GATE: buried
footing cells (MURI_SEPULTA) count as standing, so the lowest cell
was always under ground. Fix: stretches, with any stretch wholly
below the locus's first course above ground left out. A stretch that
does not start at the ground gets an underside (lintel).

Odd courses are indexed like even ones (no half-cell shift): the far
skyline can be up to three courses high over half a cell. The test
allows exactly that.

The site index grew for this: 64 slots (was 16), window up to 1,280
units (was under half a cell), `novae_maximae` (new cells per curare
call), `castella_situs_index_absentes`, `..._formas_omnes`, and
`CastellaSitusStatuaePraecepta.longinqua` (job builds the plain model
only: no walk surface, plants or birches). The near index is
unchanged in behaviour (window 200).

Not covered by a test: more than three standing stretches in one
column (windows one above another) being joined into the last.

## 2026-12-25 - see-through wedges at wall corners (castella_statua)

Fran saw missing faces "at the vertical interior side of the castle
walls". Cause: every straight path segment ended SQUARE (each
stratum offset along that segment's own normal), so where the path
turns away from the interior the two ends diverge and leave a wedge.
Only the END face of a segment was drawn there, never the START face
of the next one, so from the yard side one looked into the next
segment's cells from behind (back faces are culled) and through
the wall.

Two changes in `_cellulam_addere` / `_in_muro`:
- a piece that starts at the start of a straight segment draws its
  start face (mirror of the existing end-face rule);
- at a joint of two straight segments each stratum's end point is
  the INTERSECTION of the two segments' offset lines for that
  stratum (u with u.n1 = depth1 and u.n2 = depth2). Thicknesses may
  differ: the common case is a curtain (5) meeting a tower flank
  (thinner) at about a right angle. Skipped when the lines are
  nearly parallel or the intersection lies more than 2.5 depths
  away. Arc joints are tangent and untouched.

The first attempt joined only equal-thickness segments along the
bisector and changed nothing in the ring castle, whose corners all
have towers.

Not changed to match: the far wall shapes, the rubble heaps, plants
and walk obstacles still use the square-ended positions; at a
corner they can be off by up to a wall thickness.

Test: square wall, inner face corner must be at (a, a) and never at
the square-ended points; face count pinned (2598 -> 2667). Planted
faults: start face off, join off at segment start, join off at
segment end, one coefficient zeroed - all caught. No test covers the
unequal-thickness joint (seen in pictures only).

## 2026-12-25 (later) - the corner join was wrong; rewritten

The join committed in c3c47a646 assumed the two segments at a joint
share an end point. They do not at a tower: printing the ring
castle's path showed the tower FLANK starts on the curtain's path
line (its outer face) about 3 units BEFORE the curtain's end, and
runs outward; the curtain passes on behind it and ends inside the
tower's footprint (the gap to the next curtain is the tower's open
back). Applying a shared-point intersection there slid strata by
different amounts and stretched cells; Fran saw it at once ("things
could be a little bit stretched").

Rule now (`_sectio`, `_in_muro`):
- TRUE corner (end points coincide: curtain to curtain without a
  tower): each stratum ends where its line crosses the same stratum's
  line of the neighbour. The point only slides along the segment's
  own line, so thickness can never change.
- tower flank against a curtain: only the flank is trimmed, every
  stratum to the curtain's OUTER face line (limit: one flank
  thickness). The curtain is untouched.
- anything else: square end as before.
A joint is joined as a whole or not at all (both extreme strata must
have an intersection).
The start-face rule (each straight segment closes its start) stays;
it is what removes the see-through.

Lesson: print the path before reasoning about a joint. The walker
has no way to aim the camera at a wall from a script; pictures from
the yard centre cannot show the outer side where flanks meet
curtains, so the flank trim itself is unseen.

## 2026-12-26 - flank trim limit sat on a rounding edge

A new test (square wall with corner towers, flank at 45 degrees to
the curtain) found 5 of 8 flank joints still square-ended: at 45
degrees the deepest stratum slides exactly one flank thickness, and
the limit was `fabs(t) > crassitudo`, so floating equality decided
each joint. Limit is now twice the thickness. The test asserts every
flank joint is trimmed to the curtain's path line and that no vertex
remains at the square end. Planted faults (4) all caught, including
the flank branch that had escaped before the test existed.
