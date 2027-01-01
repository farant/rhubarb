# terrenum worklog

## 2026-12-19 - round 1 (first sketch)

Spec: project-specs/terrenum-spec.md. Sketch of step 1, uncommitted.

Height = broad shape (3 octaves, wavelength 150) + hills (4 octaves,
wavelength 44, weaker in lowland) + ridges in highland + terraces
(step 3 units) where a mask noise wants them. Water at -2. Forest
mask from noise, slope, height above water, tree line. One thing per
2.5-unit cell at most.

Pictures: `bin/terrenum -semen N -imago build/terrenum/r1_semenN.png`
for seeds 1 to 4 (256 units, 1024 pixels, so 4 pixels per unit; grid
lines are 32-unit chunks, contour lines every 2 units).
Numbers printed: seed 1 heights -5.9 .. 17.4, water 32%, 1568 trees,
148 rocks; seed 2 -6.9 .. 22.2, 23%, 1534, 288; seed 3 water 40%;
seed 4 water 24%.

My own read before Fran's: too much water; land is smooth blobs with
no places; terraces show as dark bands on hills only.

Trap hit: a struct member named `magnitudo` (macro for sizeof).

No tests yet. Not run on the Mac (word check, formatter, examen).

## 2026-12-19 - three-quarter views

Fran: "that looks good! can you also give me three quarterr kind of
birds eye views with a character for scale". Added `-obliquus` to
the tool: an orthographic oblique picture-maker (own triangle fill
with a depth table, flat faces, 1-unit ground faces by default).
Pictures, seed 2: build/terrenum/r1_obl_lata.png (-cx 128 -cz 128
-spatium 300), r1_obl_media.png (-cx 175 -cz 95 -spatium 110),
r1_obl_prope.png (-cx 112 -cz 122 -spatium 44), all -pixela 1600.

Seen in them: terrace risers are about 2 to 3 units, taller than the
figure, and run as long parallel bands; trees are 3.5 to 6 units;
forest floor is closed (no room to walk between many trees).

Fran also proposed biomes as a switch, with micro-biomes inside a
region: spec T8 and sequence step 2.

## 2026-12-19 - round 2: recipes, a second biome, micro-biomes

Fran: "lets set up recipes and try a second biome".

`TerrenumFormula` (recipe) now holds every layer's numbers, the tree
kind, reed and rock amounts and the seven ground and water colours.
`TerrenumRegio` = seed + biome (`plaga`) + water level + main recipe
+ one micro-biome (`minor`: its own recipe, a noise mask with a
wavelength and a threshold). `terrenum_regio(semen, plaga)` is the
switch. Heights and colours are mixed by the mask weight; things
come from whichever recipe is stronger (weight > 0.5).

Biomes: `pinetum` (round 1's terrain, unchanged numbers) with micro
`pratum` (meadow: gentle, no terraces, almost no trees, lighter
grass); `palus` (marsh: nearly flat, water at -0.3, broadleaf trees
sparse, reeds on shores and in shallows, mud and olive colours) with
micro `tumulus` (dry island raised 2.4 units, dense trees).

Tuned once by eye: marsh first had 9% water and island rims so steep
they drew as rock; shape bias 0.10 -> -0.06 (33% water), island
height 3.2 -> 2.4, micro-biome edge ramp 0.14 -> 0.30 (both biomes).

Pictures (seed 2): build/terrenum/r2_palus2.png, r2_pinetum2.png,
r2_palus2_obl_media.png (-cx 150 -cz 150 -spatium 120),
r2_palus2_obl_prope.png (-cx 158 -cz 160 -spatium 44). Tool flags
new: -plaga, -sine-minore, -stratum minor.

Seen: the switch holds for these two; a new biome was numbers plus
two new drawn things (broadleaf tree, reeds). Marsh islands are all
the same kind of blob; reeds are uniform; the pine meadow reads
only as a colour change plus missing trees. Scale figures are also
placed in shallow water (they stand on the bed).

Known shortcut: `terrenum_colores` treats the colour struct as an
array of 21 floats.

## 2026-12-19 - round 3: several micro-biomes per region

Fran: "lets try several micro-biomes per region".

`TerrenumRegio.minores[]` (up to 4): each has a name, a recipe, its
own noise mask (wavelength, threshold) and a height window measured
on the MAIN recipe's ground above water (`supra`, `infra`), so a bog
only forms in lowland and a boulder field only on high ground.
Heights and colours blend through the list in order (a later entry
covers an earlier one by its mask weight); things come from the
recipe with the largest effective weight. `terrenum_pondera` gives
those weights. Recipe gained tree scale, rock scale, reed band
width, flowers.

Pine highland: `lucus` (old grove: trees 1.7x, dense, dark floor;
1 to 9 above water), `pratum` (meadow with flowers; 0.8 to 10),
`saxetum` (boulder field, rough ground, rocks 1.8x; above 7),
`uligo` (bog pocket sunk 2.6 units: a reed-ringed pond; 0.3 to 3.5).
Marsh: `harundinetum` (dense reed bed in broad shallows), `stagnum`
(open deeper pool, no reeds; only where the marsh is already low),
`tumulus` (wooded island).

Tuned twice by eye: first thresholds gave 13 to 15% total coverage
(the height windows cut most of each mask), lowered to about a
third: seed 2 pine highland main 67%, grove 6%, meadow 11%, boulder
field 10%, bog 7%; marsh main 64%, reed bed 14%, pool 12%, island
10%. Boulder fields were a solid sheet of overlapping rocks: flat-
ground rock chance 0.22 -> 0.11, scale 2.2 -> 1.8.

Pictures (seed 2): build/terrenum/r3_pinetum2.png,
r3_pinetum2_minor.png (mask map), r3_pinetum2_obl_media.png
(-cx 105 -cz 62 -spatium 130), r3_pinetum2_obl_prope.png (-cx 104
-cz 50 -spatium 50), r3_palus2.png, r3_palus2_obl_media.png
(-cx 128 -cz 128 -spatium 150). Only seed 2 was looked at.

Seen: the list holds; a micro-biome is a recipe that starts as a
copy of its biome's and changes a few lines. The height window is
what makes one read as a place. Order matters where masks overlap
and nothing decides it but list position. Tool now prints coverage
per micro-biome.

Cost: every height query evaluates the main recipe plus each
overlapping micro-biome, and the masks. The 1024-pixel top-down
picture takes noticeably longer than round 1 (not timed).

## 2026-12-19 - a region as a level in the walker

Fran: "maybe next step can be getting that into the engine as
something the player can navigate".

Found by reading mundus_latus.h / mundus_solum.h: a level is ONE
Statua read from the world file (first entry of kind LOCUS), and the
walk table is built from that Statua's tagged nodes. So a region can
go in with no engine change: build the region as a Statua.

lib/terrenum_statua.c (new): `terrenum_statuam_struere` makes one
Statua of a square of the region: node `solum` (walkable; ground in
flat faces, 1 unit, with a top-down colour texture at 2 texels per
unit), `aqua` (water; one plane at water level), `trunci` and `saxa`
(solid), `ornatus` (crowns, reeds, flowers; no tag). Things are the
picture tool's simple shapes (cones, boxes), not plastica props.
Every triangle's winding is fixed against an inside point so the
outward face is the front. One material per kind (12).
`terrenum_color_soli` added to the library (the tool keeps its own
copy of the same ramp).

`bin/terrenum -condere VOLUMEN [-titulus T] -semen N -plaga P`
writes it as a LOCUS entry, re-reads the GLB and builds the walk
table as the engine will, and prints the counts.

Seed 2, pine highland, 256 units: 165,856 triangles, GLB 18 MB,
walk table 1024 x 1024 with 67% walkable, built in about 1.3 s.
World file build/terrenum/mundus.volumen = that level + mushroom +
four of Fran's character models (local only).

Run on Windows: `bin/ambulator -volumen build/terrenum/mundus.volumen
-fenestra -machina -liber`. Keys sent by script
(build/terrenum/ambulare.ps1): character walked from 130,126 to
108,106. 1771 frames, mean frame 12.56 ms (vsync), GPU time mean
2.72 ms of which shadows 1.89; 0 warnings, 0 errors. Pictures
build/terrenum/amb1.png, amb_a..d.png.

Seen: lit, shadowed, fogged ground reads well; character scale next
to trees is fine. In amb_b the eye is inside a tree crown (the old
"trees block the camera" item). The single shadow map still looked
acceptable near the character; not examined far away.

Not looked at: the marsh as a level; the fixed (CPU) view on a level
this size; whether terrace risers stop the character (the walk
table's step rule allows 0.75 up per 0.25-unit cell, so probably
nothing on this terrain is too steep to climb); the Mac.

## 2026-12-19 - tests, house checks, first commit

probationes/probatio_terrenum.c (new): properties, not seed values
(the numbers are still moving): purity, biomes, continuity along a
line, micro-biome weights sum to 1, things inside their cell and
above water, colour range, and the region as a Statua whose walk
table has walkable, water and solid cells.

Plants on Windows (7): 6 red - triangle winding fix disabled,
micro-biome weights not reduced, thing outside its cell, hard
switch between recipes instead of a blend, things under water,
marsh biome never selected. NOT CAUGHT: half of the water plane
missing (the test only asks for more than 1000 water cells).

Mac word check flagged 19 new words (dz, iz, cz, nz, ...): the
x-axis short names are in the old tolerated list, the z-axis ones
are not. Renamed to d_z, i_z, c_z, n_z and so on rather than widen
the list. Formatter: a wide type in a declaration group pushes the
aligned initialisers past column 72 ("columnae-binae"); cure is to
put the wide declaration after a blank line.

## 2026-12-19 - endless ground: chunks around the player

Fran: "would it be worth trying to have 'infinite terrain' from a
seed? i wonder if that would be helpful for our chunk stuff soon";
then "yes, that sounds great" to: endless ground in chunks around the
player, in the walker.

lib/terrenum_tesserae.c (new): a store of chunks (32 units, integer
key). `curare(x, z, n)` drops chunks beyond draw radius + 1 and
builds at most n missing ones, nearest first. Each chunk has its own
arena, its Statua (from terrenum_statuam_struere) and its part of the
walk table. The walk WINDOW (3 x 3 chunks) is one MundusSolum
rewritten in place when the player enters another chunk and all nine
are alive - so mundus_gradi and the camera collision are unchanged.
A drop hook lets the caller release card objects before the memory
goes. Knows nothing about the card.

How it got into the walker without rewriting the latus:
`mundus_latus_locum_dare(m, statua, solum, x, z)` - the latus takes
a level handed in from memory and stops reading the volume's level.
The tool hands it an EMPTY Statua and the walk window, and in the
card scene replaces locatae[0] with the live chunks. Fixed view and
the CPU painter see only the empty Statua (character on nothing).

Which chunk owns a tree: the one its foot stands in (half-open
square); the crown may overhang. The old rule (3 units inside the
square) would have left bare strips along every chunk edge.

Build time per chunk on the Alienware, measured between frames:
18.6 ms -> 13.2 ms (walk table from the drawn face's corner heights
instead of asking the generator at each of 16,384 cells) -> 5.0 ms,
worst 8 (ground texture takes height and slope from the face too;
the generator is asked once per texel for recipe colours instead of
about seven times). Consequence: ground colour by slope is now per
drawn triangle, and walk height is the drawn face, not the
generator's curve.

Runs (Windows, seed 2, radius 4 = 81 chunks, about 170 parts drawn):
card time 2.4 - 2.6 ms a frame, 0 warnings, 0 errors, no leaked card
objects reported at exit; one run dropped 10 chunks. The scripted
walker gets stuck on trees, so no run travelled more than about 50
units; long travel is covered by the unit test (a jump of 1000 units
drops every chunk and rebuilds).

Not done: chunk versions and editing (rule 9), culling whole chunks,
chunks appear at the draw edge with no fade, floats far from the
origin, start position is fixed at (128, 128).

## 2026-12-22 - cliff bands (rupes)

Fran: "maybe we should just focus on cliff bands as a capability
that will be useful whatever we try to do next"; then "could we aim
for at least some cliffs that are about 4-5 the height of these
ones".

What a band is: a separate noise field per kind (`TerrenumRupes` in
the formula, `TERRENUM_RUPIUM_GENERA` = 2 kinds). Where the field
crosses its threshold the ground rises by `altitudo`; distance to the
threshold line is field value over gradient length, so the wall has a
fixed width in world units whatever the field's slope. A second,
slower field fades the band in and out along its length: where it
fades, the wall becomes a ramp, which is how you get up without
climbing. `ordines` stacks several thresholds `intervallum` apart.

Two kinds in the pine biome. Low: 6 units, 2 bands, thresholds 0.22
apart (wide plateaus between). Tall: three 9-unit steps with
thresholds only 0.02 apart, so the ledges are narrow and here and
there pinch out into one wall of up to 27 units. A first version
with ONE 27-unit step read as a blank wall in pictures; three steps
give ledges to rest on and a shape to read. The marsh biome has none.
All the numbers are mine, not Fran's.

Hard step, on purpose. `TERRENUM_RUPIS_LATITUDO` is 0.1, far less
than a one-unit ground face, so each wall is one face wide. With a
wall width of 1.2 the wall spread over two faces and drew as long
thin slivers alternating in direction. The price: the wall is a
staircase in plan (it follows the grid), which in practice reads like
jointed granite.

Shared diagonal rule: `terrenum_faciei_diagonalis` picks the diagonal
whose two ends differ least in height, and `terrenum_faciei_altitudo`
gives height and slope of the drawn face from the same rule. The
ground model, the ground texture and the walk table all call them, so
what is drawn, what is coloured and what is stood on agree.

Rock faces in the model: each triangle whose slope is at least
`TERRENUM_RUPIS_CLIVUS` (1.6) goes to a separate pile (material 12)
instead of the ground pile. `terrenum_statuam_rupis_struere` takes an
optional `TerrenumRupesMateria` (colour, normal and physical maps,
tile size, scale-mix ratio) and makes that material a projected one,
the same path as the volume outcrop. Without it the pile has one flat
colour. Dead end: averaging vertex normals across a wall did nothing
on screen, because the lit shader takes the face normal from screen
derivatives; removed.

Walk table: a cell is climbable where the drawn face's slope is at
least the same limit (`MundusSolum.scandibilia`), so the existing
wall query and the climbing controls work on terrain cliffs with no
change to the world library.

Trees, rocks and flowers are refused where `terrenum_clivus` is at
least 0.75 of the limit.

Measured on the Alienware (seed 7, 121 chunks): chunk build 11.7 -
12.9 ms average, 23 - 24 ms worst, up from 5 ms average before
cliffs. Not looked into yet; the granite textures are copied by
pointer, so the suspect is the extra generator work (two more noise
fields, each sampled three times per height).

Tests: probatio_terrenum sections "rupes" and "statuam rupis";
probatio_terrenum_tesserae section "rupes".

Not done: overhangs (it is still a height field); ledges are only
what the three steps give; no weathering weights and no snow on
terrain cliffs; a cliff can run into a lake; cliffs were not climbed
in play by me; every cliff chunk's model carries the same three
texture pointers and the renderer uploads them per chunk (no shared
texture between chunks); the CPU picture tool draws the faces in one
flat colour.

## 2026-12-22 (late) - granite boulders for the placeholder rocks

Fran: "lets go ahead with granite boulders and threading". The
terrain's rocks were a hand-made diamond inside each chunk's ground
model. Now the chunk store takes a small set of boulder models
(`terrenum_tesserae_saxa_ponere`, at most 16) and places one per
terrain rock as an INSTANCE: which form, the turn and the size come
from a hash of the rock's cell and the region seed, so the same rock
is always the same boulder. `TerrenumRegio.sine_saxis` tells the
ground builder to leave the diamonds out (the store sets it on its
own copy of the region). `terrenum_tesserae_saxa_locatas` lists them
for the renderer; the same model drawn many times is one draw call
per part there.

Walk table: the placed boulder's triangles go through the same
projection as the cliff cladding (`_triangulum_in_gressum`, split
out of `_molem_in_gressum`): tops are walkable, sides climbable. A
boulder's footprint can cross a chunk edge, so each chunk projects
the rocks of the neighbouring cells too (the existing one-cell
margin, 2.5 units; largest boulder radius about 2.7 with the centre
at least 0.37 inside its cell).

Walker: 8 forms from the `saxum` generator at startup, roundness
0.25 .. 0.6, 6 .. 12 faces, 256-pixel atlas each. Measured on
Windows /O2: 12 forms took 2.6 s at 128 pixels and 7.9 s at 256; the
128 atlas showed texels the size of a hand on a 4-unit boulder, so
256 and 8 forms. Nearly all of the time is baking the atlas from the
3D mineral field. This is a job for the worker queue.

Not done: the picture tool still draws diamonds (it uses the ground
builder directly); cannon landing still treats a rock as a disk;
boulders ignore slope (one height at the centre, sunk 12% of the
radius); size ignores what stands next to it (a boulder can overlap
a tree).

## 2026-12-22 (night) - generated birches in the terrain; broad-leaf share and tree age

Fran: "pretty soon we might switch out the the trees we have with our
birch trees"; "we can add the share of broad leaf settings, whatever
you think would be most naturalistic / realistic for biomes. i guess
including younger / older trees as well".

Terrain (lib/terrenum.c): three new formula fields. `pars_latarum` is
the share of trees that are broad-leaf where the biome's tree is the
pine; it is multiplied by a slow noise field (wavelength
`unda_latarum`, 55) so birches stand in groups, and raised at the
forest edge (low forest density), since birch is a pioneer of open
ground. `aetas_arborum` is the mean age 0..1; a tree's age is that
plus a slow "cohort" field (neighbours are of similar age) plus a
per-tree draw. Numbers (mine): pine forest 0.18 share / 0.5 age;
meadow 0.75 / 0.3 (sparse, young, mostly birch); old grove 0.04 /
0.85; the others inherit the pine forest's. TerrenumRes carries
`aetas`. This changes which KIND of tree stands in a cell for an
existing seed; it does not move, add or remove any tree.

Ground model: `TerrenumRegio.arbores_omissae` is a bit per tree kind
the ground model leaves out (the chunk store places those itself).

Chunk store: `terrenum_tesserae_arbores_ponere(t, kind, forms, n)`,
forms ordered young to old; a tree picks its form from its age with
one neighbouring form allowed by its hash, a turn and a scale 0.88 ..
1.12, all from the cell and the region seed. Trunk solid in the walk
table with the form's trunk radius. `terrenum_tesserae_arbores_locatas`
lists them for drawing.

Walker: ten birches from the generator at startup (height 5 .. 15.5,
trunk radius 0.10 .. 0.42, every fourth with two or three stems),
summer leaves. Ten forms take 5 ms to generate. Frame time unchanged
in two unattended runs (about 4 ms machine time, 768 parts in 283 draw
calls with a stand in view).

Tests: probatio_terrenum section "latas", probatio_terrenum_tesserae
section "arbores". Nine planted breakages: seven caught at once; a
trunk of radius 0 and trees of neighbouring chunks listed twice got
through until the tests checked a neighbouring solid cell and the
exact tree count.

Not done: the cone pines are still cones; the picture tool draws the
old cone for a broad-leaf tree; season is fixed at summer; a tree does
not know the slope or a neighbouring boulder; the cannon's landing
query still uses a 0.2 trunk.

## 2026-12-22 (night) - sugar maples in the endless terrain

Fran: "great! yes, we can put maple in terrain whenever its ready".

Terrain: a third tree kind `TERRENUM_ARBOR_ACER` and
`TERRENUM_ARBORES_NUMERUS`. `TerrenumFormula.pars_acerum` is the share
of BROAD-LEAF trees that are maples. A maple replaces a birch, never a
pine: the number of broad-leaf trees and of trees does not change.
The share is multiplied by local forest density (maple tolerates
shade and holds the interior; birch keeps the edges) and by its own
slow noise field (wave 70), so maples stand in groups. Numbers, mine:
pine upland 0.5, open ground 0.2, old grove 0.92 with its broad-leaf
share raised 0.04 -> 0.22, marsh 0 (sugar maple does not grow on wet
ground).

`TerrenumRes.apertura` (0 dense forest .. 1 open) is new for every
tree: one minus the smoothed forest density at the spot.

Chunk store: `terrenum_tesserae_arborum_gradus_ponere` splits a
kind's forms into openness rows (forest first); the row comes from
`apertura` with a small per-cell draw, the form within the row from
age as before. `arbores_ponere` resets a kind to one row. The
per-chunk tree list was only allocated when pine or birch had forms
(found because no maple was placed in the first test run): now any
kind.

Walker: 16 maples at start (8 ages x forest / open-grown), trunk
radius from `genitor_acer_mensurae`; 15 ms. Summer leaves only.

The ground model's placeholder and the picture tool draw a maple as
the old broad-leaf cone when no forms are set.

Eight planted breakages on Windows, all caught. Not done: per-tree
autumn colour (season is fixed), maples ignore slope and soil, the
picture tool does not show the real trees.

## 2026-12-22 (late night) - red spruce and white pine replace the cone pines

Fran: "great! lets go ahead with red spruce and eastern white pine"
(earlier: "maybe for conifer we could try red spruce and eastern
white pine").

Terrain: fourth tree kind `TERRENUM_ARBOR_PICEA` (red spruce);
`TERRENUM_ARBOR_PINUS` now means eastern white pine. Macro
`TERRENUM_ARBOR_EST_LATA` (birch or maple) replaces the old
"not PINUS" test in the ground model, the picture tool and the tests.
`TerrenumFormula.pars_piceae` is the share of CONIFERS that are
spruce. A spruce replaces a pine, never a broad-leaf tree; tree
counts do not change. The share rises with forest density and with
height above the water (spruce holds cool high ground and dense
stands; white pine the low, open, drier ground) and is multiplied by
its own slow noise field (wave 90). Numbers, mine: pine upland 0.6,
open ground 0.25, old grove 0.85.

Walker: `_coniferas_parare` builds 16 forms of each (8 ages x forest
/ open-grown) from lib/genitor_conifera.c at start: spruce 12 ms,
pine 18 ms. With every tree kind generated the ground model no longer
draws any placeholder tree in the walker. Renderer time per frame at
the usual spot 4.13 ms (was about 4.1 with cones); 2559 parts in 363
draws.

Four planted breakages on Windows, all caught. Not done: the 2D
picture tool still draws cones; trees ignore slope; no per-tree
season.

2026-12-23 - invisible boulders on crowded ground (Fran: "on mountain
tops where there are a lot of boulders sometimes some of them become
invisible"). Cause: the WALKER's draw list took at most 2048 boulders
a frame (SAXA_LOCATA_MAXIMA); with 121 live chunks four of five spots
measured near seed 7's mountain hit 2048 exactly. Dropped boulders
were still in the walk table, hence solid but unseen. Cap raised to
16384; measured 2064 - 2281 at the same spots. The store's own cap
(256 a chunk) was NOT hit; a new counter, TerrenumTesseraeNumeri
.saxa_omissa, says when it is, and the walker's exit report prints
both ("index picturae: ..."). No test plants the per-chunk overflow.

## 2026-12-23 — grass in the chunk store

terrenum_tesserae_gramen_ponere / _gramen_locatas: a chunk's grass is
a THIRD model (after ground and clad rock), in an arena of its own so
it can be dropped while the chunk lives. One grass chunk is built per
update, nearest the centre first; grass is dropped when its chunk is
more than radius + 1 chunks from the centre (same one-ring slack as
ground chunks, so walking back and forth across a chunk edge does not
rebuild). Details and measurements: lib/gramen.worklog.md.

## 2026-12-23 - seasons in the walker, step 1

Fran: seasons "on a configurable cycle ... a "fade to black" or
something right before sunrise and then the whole world switches to
the new season like stardew valley"; "reconfigure X to be a next season
button instead of switching to dithered mode"; lunge: "probably b is
more logical"; on the design: "yes, that sounds great".

- All in `tools/ambulator.c` (no library holds the season yet):
  `tempus_anni` 0 spring .. 3 winter. Tree shapes for all four seasons
  are generated at start (58 shapes x 4) and kept per season and kind;
  a switch hands the season's set to the chunk store
  (`_arbores_temporis_ponere`). Chunks hold trees by shape index, so
  standing trees change at once; counts per kind must match across
  seasons.
- Winter: scene snow 1.0 (unless `-nix` forces it), grass removed
  (`_gramen_temporis_ponere`; it rebuilds over a few frames on leaving
  winter). The terrain GROUND material is now `nivalis`
  (`lib/terrenum_statua.c`); the cliff rock material is not.
- Fade: a black pixel table drawn over everything (scene, character,
  HUD) with alpha, 0.6 s each way; the switch happens while black.
  GPU presentation only; other paths switch without a fade.
- Triggers: X (taken out of the gamepad report before the walker
  library sees it, so it no longer toggles the view in the open world),
  key `k`, and a day counter: the hour crossing 5.0 counts a day,
  `-tempus-dies N` days per season (default 3, 0 = manual only).
  `-tempus-anni N` picks the starting season (default 1).
- Library `ambulator`: B lunges while gripping a wall (was X); X only
  toggles the view.
- Known: each switch allocates a little in the chunk store's arena
  (matrices and spheres per shape); ground and grass colours do not
  change with season yet (step 2); rock faces of terrain cliffs take no
  snow; cladding and boulders do. Sheep, water, light and wind ignore
  the season.

## 2026-12-23 - ground chunks and grass through the worker queue (opifices spec step 5)

Fran: "performance is definitely pretty good but there is bits of
stuttering. i think step 5 investigation and maybe looking for other
performance wins might be good"; "(mostly seems to be based on chunks
loading, etc)"; after the measurements: "great! yes, lets go ahead. and
if there's any optimizations for the grass work as well as moving it
off the thread that's great".

Measured first (Windows /O2, `-iter 12 -sonus 0 -secundae 40`,
temporary timers, removed): per new ground chunk on the frame - mesh
9.4 ms, trees and boulders into the walk table 5.9 ms (max 30), heights
1.4 ms; per grass build 17.7 ms (max 31), 90 builds, NOT counted by the
walker's report before; rock receipt 0.24 ms/frame (max 14). Frames
that built a chunk: mean 24.6 ms, max 54. No draw over 20 ms after
start-up.

What changed in `terrenum_tesserae.c`:

- Everything the ground build reads moved into one struct, `SoliMores`
  (region, rock material, boulder forms, tree forms and grades). A job
  gets a COPY of it. The helper functions take `constans SoliMores*`.
- `_soli_opus` is the whole chunk build as a pure job: it fills a
  `Tessera` in the job's arena; on receipt the arena becomes the
  chunk's arena. The synchronous path calls the same function.
- A slot can now be "being built" (`struitur`): not live, skipped by
  every drawing and walking query, but occupied.
- With a queue, `curare`: reaps finished chunks (nearest first, at
  most `struendae`), builds missing WALK WINDOW chunks in the call
  (start, teleport), sends the rest (as many in flight as workers).
- Grass the same way (`_graminis_opus`); its job reads the chunk's
  ground texture, so a chunk with a grass job in flight is not
  dismissed until the job is reaped (per-frame paths defer, setters
  and destroy wait).
- Jobs are never abandoned while running (they hold pointers to
  boulder statues and rock images): setters and destroy WAIT for them
  (`_opera_exspectare`). A finished job whose chunk is out of range is
  discarded at reap.

Why wait instead of abandon: `opifices_abicere` on a running job
returns at once and the job keeps running; the caller could then free
what it reads.

Result, same walk: frames that brought in a chunk mean 1.6 ms (was
24.6), max 14 (was 54); 2025 frames in 40 s (was 1864).

Read for thread safety (2026-12-23): terrenum_statua, gramen,
statua (finire, positura, sphaerae_partium), statua_structor - no
writable shared state, no allocation outside the given arena, no
printing; sors state lives on the caller's stack. Recorded in the
index in `opifices.h`.

Claude's choices, not Fran's: walk-window chunks built in the call;
one grass reap per call; waiting in every setter (only saxa, rupem,
gramen and destroy strictly need it).

## 2026-12-23 - loading picture in the walker ("limen")

Fran: "for the loading do you want to ad a 16 color atkinson dithered
version of this picture as the "loading screen" / placeholder rather
than the current black screen. can just scale to make it full screen
then dither probably".

`tools/ambulator.c`: `_limen_parare` runs right after the pixel table
exists, before any world set-up. It reads the picture (`-limen`,
default `build/terrenum/limen.png`; PNG or JPEG), cuts the centred
part with the table's shape, scales it to the table (area averaging
when shrinking), dithers with `dithering_atkinson_colorum` over all
sixteen house colours and presents it with
`fenestra_praesentare_pixela` - the plain window path, since the GPU
renderer is only created after set-up. It keeps its own pixels and
never touches the game's table. `_limen_spirare` is called between
set-up stages: it pumps window events (so the system does not mark
the window as not responding) and presents again. No file: black
window as before. `-limen-imago FILE` writes the picture exactly as
presented, for inspection.

The picture itself is NOT in git (Fran's image, arrived as WebP,
which the house does not decode; converted to PNG with `sips` on the
Mac mini). It lives in the git-ignored `build/terrenum/`.

Claude's choices: the name, the default path, cropping (not
letterboxing), dithering at table resolution (960 x 540 at the usual
settings), the option for inspection.

Not verified: I could not capture the window during loading (screen
capture of this machine returns black even during play), so that the
picture is really on screen during set-up is confirmed only by the
routine reaching its present call and by `-limen-imago`. Not run on
macOS: whether the plain present shows before the Metal renderer
exists there is unknown.

Same day, after Fran saw it: "can we do kind of "cover" size for image
so it doesn't have white bands on sides and clips some on the top or
bottom (maybe center it?)". The bands were the picture's own white
paper border, not a letterbox. `_limen_linea_alba` now trims edge rows
and columns that are at least 95% near-white (each channel >= 240),
up to a tenth of each side, before the centred cover crop. The cut
part is then scaled to the table's EXACT size with `imago_scalare`
(`imago_extrahere_et_scalare` came back one pixel short each way).

## 2026-12-23 - seasons step 2: grass and ground colour, cliff snow, stubble

Fran: "that sounds good. i think we could do all of those although i
would probably keep the day length the same for each season for now"
(to: ground and grass colour per season, snow on the terrain's own
cliffs, winter stubble, no memory growth on season change; day length
left alone).

COLOUR IS A SHADER TINT, not rebuilt chunks. Ground texture and grass
both read the chunk's ground texture, so one per-frame value recolours
both and a season change costs nothing:
`StatuaPictrixLux.herbae[3]` + `herbae_vis` -> frame block
`quadrum.herbae` (rgb, w strength). `herba_temporis()` in
communis.umbrator: how green a (linear) colour is - green above red
and blue, relative to its brightness - decides how far it moves to
`herbae * brightness`. Sand, rock and snow are not green, so they do
not move. Applied in the lit shader to materials flagged
`StatuaMateria.viridis` (new; the terrain ground material only) and
always in the grass shader. Strength 0 (default): picture unchanged.

Material block encoding: `propria.tempestas.y` now carries two flags,
1 = takes snow, 2 = viridis, 3 = both; the snow test decodes the low
bit (`y - 2 floor(y/2) > 0.5`).

Walker table `HERBAE_TEMPORIS` (Claude's numbers, judged on pictures
at one spot): spring (0.85, 1.12, 0.25) at 0.6; summer off; autumn
(1.55, 0.88, 0.35) at 0.6 - a first try at (1.9, 0.8, 0.25) / 0.75
read as a wheat field; winter (1.6, 0.86, 0.55) at 0.9 (stubble; the
ground is under snow).

Winter stubble: grass stays in winter with density x 0.35, height
x 0.45, at most 3 blades (82,146 triangles where summer has 392,040).
Grass takes no snow, so it reads as straw through the snow.

Terrain cliffs: the cliff material is now `nivalis` too; only faces
that look up whiten, so ledges collect snow.

Memory on season change: `terrenum_tesserae_arbores_ponere` kept
allocating pose matrices and part spheres for every shape on every
call. The store now remembers them per statue pointer
(`formae_notae`, room for four seasons of every kind); a shape given
again allocates nothing. Callers must not change a statue they have
handed over.

Not caught by tests: a cache hit returning ANOTHER shape's matrices
and spheres (plant T6; the test shapes are alike). Not done: fallen
leaves, ice, season-aware sheep, day length (Fran: keep the same for
now), tint in the CPU picture path.

## 2026-12-23 - yellow birch as a fifth tree kind

Fran approved the order "commit, then into the terrain, then roots".
`TERRENUM_ARBOR_LUTEA` (appended, so the other kinds keep their
numbers); `TERRENUM_ARBOR_EST_LATA` includes it, so grass, sound,
sheep and the picture tools treat it as broad-leaf with no change.
New formula field `pars_luteae`: the share of BIRCHES (broad-leaf
that did not become maple) that are yellow - more in dense forest and
on low ground near water, in clumps of its own (slow field, seed +
10000, wavelength 80); paper birch keeps edges and openings. Values:
pine forest 0.40, meadow 0.10, old grove 0.55, bog 0.50, others 0.
At seed 7 over the test square: 3,767 broad-leaf = 2,199 maple + 562
yellow birch + 1,006 paper birch. Total trees and the broad-leaf
total are unchanged; only kinds move.

Walker: `_betulas_parare` now takes the generator title and kind and
builds ten shapes of each birch per season (yellow: 6 - 17.5 tall,
stouter, forking 0.35 - 0.85 by age).

Test note: the chunk-store tree section zeroes `pars_luteae` so its
paper-birch counts stay as written (the spot at -90, 40 lost most of
its paper birches to yellow), and tests yellow birch in a region of
its own. All numbers Claude's.

## 2026-12-23 - loading picture in the repo

Fran: "we can probably commit the loading picture, i've seen it and it
looks good". The picture is now `tools/ambulator_limen.png` (1344 x
896 PNG) and that is the walker's default for `-limen`; the old
default `build/terrenum/limen.png` was outside git, so every machine
needed its own copy. (`data/` is git-ignored: first try landed there
and was not tracked.)

## 2026-12-24 - birch on a boulder in the terrain

Fran agreed to both suggestions ("yes, i think both of those
recommendations seem reasonable"): an occasional yellow birch variant
with one round obstacle. In the walker (`_betulas_parare`) shape 7 of
the ten yellow birch shapes is generated by "betula_in_saxo" instead
(same keys); its obstacle radius is 0.95 (the boulder). So about one
yellow birch in ten, wherever yellow birch grows - NOT limited to
boulder-strewn forest as first suggested (the shape is picked per
tree by the chunk store, which knows nothing of nearby rocks). The
boulder is not walkable or climbable. Cost: building the ten yellow
birch shapes went from 8 ms to ~355 ms per season (the boulder's
texture is baked each time).

## 2026-12-24 — landform set into a region (castle sites)

`TerrenumRegio.forma` (`TerrenumForma`): an optional host landform.
`terrenum_altitudo` = bare height outside, `basis + altitudo(datum,
x - forma.x, z - forma.z)` inside `radius`, smooth blend over `margo`.
`terrenum_altitudo_nuda` is the height without it. Callbacks must be
pure and `datum` immutable: the region is copied to workers and the
pointer is shared between threads. Objects keep `spatium_rerum` from
the host's works and out of `area_rerum`; grass keeps
`spatium_graminis`; cliff cladding (`terrenum_moles`) is off wherever
the landform's weight is above 0. One landform per region for now.
First user: `lib/castella_terra.c` (see `lib/castella.worklog.md`).
`terrenum_tesserae` gained placed works (`..._opera_ponere`) for the
same purpose.

## 2026-12-24 — several laid landforms per region

`TerrenumRegio.forma` is now `formae[TERRENUM_FORMAE_MAXIMAE]` (8),
for castle sites in the endless ground (castella step 6). A slot with
`altitudo == NIHIL` is empty. Landforms must not overlap; the first
whose weight at the point is above zero applies
(`terrenum_forma_loci`). Height, tree and rock placement, grass and
cliff cladding all go through it. `terrenum_tesserae_formas_ponere`
changes the chunk store's landforms after creation; chunks already
built keep their ground. See lib/castella.worklog.md, same date.

## 2026-12-24 — far ground (`terrenum_longinqua`), far view step 1

Spec: project-specs/longinqua-spec.md, section III ("as built").

A second store beside `terrenum_tesserae`: 128-unit tiles, 16 x 16
quads, one part, a 64 x 64 texture of exact ground colours, built by
`terrenum_statuam_longinquam_struere` (same `_statuam_struere` body
as the near builder, with `texela > 0` meaning "far": no trees, no
rocks, no water plane, every material flagged `longinqua`, heights
lowered by `demissio`). One worker job per tile, at most
`TERRENUM_LONGINQUA_OPERA` (2) pending.

The hole under the near ground is cut in the pixel shader, not in
the mesh: `StatuaPictrixLux.foramen` (world x/z rectangle) plus the
material flag, which travels in `propria.tempestas.y` as value 4
next to nivalis (1) and viridis (2). The shader now decodes that
sum (`signa`), because adding 4 would have broken the old
`> 1.5` test for viridis. Far materials are skipped in the shadow
pass (`_colligere`, `c->umbrans`).

Things that were wrong in the first plan, found by reading:
- skirts are useless when the hole edge cuts through the middle of
  a far tile; the 1-unit lowering and an 8-unit overlap band do the
  job instead;
- castle landforms are NOT available far away (site index radius
  200), so the far store clears `formae`; far castle hills wait for
  step 4;
- water needs nothing (renderer pass without geometry) and the far
  plane needs nothing (reversed infinite depth).

First run drew only 189 of 289 far tiles ("imparatae 100"): the
renderer's model limit was 512. Raised
`STATUA_PICTRIX_STATUAE_MAXIMAE` and `_TEXTURAE_MAXIMAE` to 1,024
and moved one key bit from the part index to the model index
(`CLAVIS_STATUAE_BITA` 9 -> 10, `CLAVIS_PARTIS_BITA` 21 -> 20); the
compile-time check beside them guards the pair.

To judge the far ground alone: `-iter N` moves the terrain centre
away from the character, so the character stands on far ground.

## 2026-12-25 — far trees, far view step 2

`terrenum_statuam_longinquam_arboream_struere` puts one simple
shape per tree of the object cells into the far tile's own model:
one part per tree kind present, five extra materials after the old
thirteen (`TERRENUM_STATUAE_MATERIA_LONGINQUA + genus`), always
present so the store can recolour them. The near builders keep
thirteen materials (a test counts them).

What changed against the spec draft, and why:

- The draft said crossed quads for broadleaves and a cone for
  conifers. Pictures at close range showed cones and four-sided
  gems reading as spikes next to the lumpy real trees. As built: a
  kind marked `conica` is a 4-triangle cone (the walker marks kinds
  whose crown radius is under 0.14 of the height: red spruce);
  every other kind is a 16-triangle lump (bottom point, wide ring,
  smaller upper ring, top point). White pine is a lump too.
- Thinning almost never runs: seed 7 has 292 trees a far tile on
  average, 634 at most, against a cap of 600. The cap and the crown
  widening stay as a guard for denser country.
- Facet normals of far trees are tilted up by 1.2 before
  normalising; with true facet normals the sides away from the sun
  went near black where real crowns catch sky light.
- Season: the far store recolours materials of live tiles in place
  (the renderer reads material colour every draw), so a season
  change rebuilds nothing. A change of sizes, `adest`, `conica` or
  the cap drops every tile. Jobs in flight take the current colours
  on receipt.
- Bare broadleaves in winter are not drawn (`nuda`: material alpha
  0 with a cutout threshold, so every pixel is discarded). Solid
  grey lumps read as a crystal forest; real bare trees at that
  range are almost invisible.

Sizes and colours come from the walker's real tree models
(`_formam_metiri` in tools/ambulator.c): height, crown radius and
the area-weighted colour of leaf materials (`tremula > 0`) above
0.35 of the height; sizes always from the summer shapes so the
geometry does not change with the season.

Measured (seed 7, 1920 x 1080, travelling at 12 units a second):
7.9 ms a frame with the far view off, 8.6 ms with far ground and
far trees (step 1 alone was 8.4).

For pictures: walker option `-specula N` raises the eye N units and
looks 8 degrees down; `-radius 2` shrinks the detailed area so far
shapes stand beside real trees.

## 2026-12-25 — hand-over band, far view step 3

The hole under the detailed tiles had a hard edge: far shapes on
one side, real trees on the other, and a detailed tile appeared
whole. Now the edge is a band (default 32 units, walker option
`-transitus N`, 0 = the old hard edge):

- Renderer: `StatuaPictrixLux.foraminis_ora`. Inside the band, far
  materials are discarded where a per-pixel dither value is below
  the band weight, and every other lit or grass material is
  discarded where it is not, so each pixel shows exactly one of the
  two. OUTSIDE the hole, non-far materials are not drawn at all
  (emissive ones excepted: the cannon's arc and target). With no
  band, or an empty hole, nothing but the old far discard happens.
- The dither value needs the pixel position, which the shader
  language does not give. It is recovered as the clip-space position
  divided by its own screen derivative (that derivative is constant,
  2 / width), then fed to interleaved gradient noise. No texture,
  no new frame field: the band width rides in `venti_unda.w`, which
  is written whether or not there is wind.
- The spec's timed fade per tile became a moving edge:
  `terrenum_longinqua_foramen_lenire` moves each side of the hole
  towards the live square at 48 units a second, so a new row of
  tiles is uncovered by the band sweeping over it. A side may stay
  outside the live square by less than one tile, because the near
  store keeps tiles one ring beyond its radius; past that it jumps.
- Side effect, wanted: castle walls of a site beyond the detailed
  tiles are no longer drawn floating over the far ground.
- Far-edge haze: judged by picture, the existing fog already takes
  the last far tiles into the sky colour; no second fog term added.

Measured travelling at 12 units a second: 8.1 to 8.5 ms a frame
with the band on or off (no measurable cost).

Seen in pictures: lake beds in the band show a fine stipple through
the water (near bed and the far bed one unit lower alternate per
pixel). Fine at range under the depth blur; visible in a 3x crop.


## 2026-12-25 — far castles, far view step 4

Far tiles now take laid landforms, but not from the region they were
created with (still zeroed): `terrenum_longinqua_formas_ponere` keeps
its own list of up to 48 and each job copies the ones whose square
(radius plus margin) touches the tile into its region copy, at most
eight. Changing the list drops exactly the tiles a new or removed
landform touches (live or pending); equality is by function, data
pointer, centre, radius, margin, base and yard age, so a site whose
cell was reloaded counts as changed and its tiles rebuild once.

Lifetime: a job holds the landform's data pointer (the castle plan).
`opifices_abicere` on a running job does not stop it at once, so
`pendentes == 0` in the far store is not enough to free a plan. The
walker frees dismissed far sites only when the far store has nothing
pending AND the shared worker queue has nothing waiting or running.

Cost measured (Windows, seed 7, 60 s at 12 units a second): far
upkeep 422 ms in total with castles against 291 ms without, worst
frame 4 ms against 1 ms (one cell searched); the same 374 far tiles
built in both runs (no rebuilds), no GPU resources left at exit.
Frames were vsync-bound in these runs (about 16 ms either way).

## 2026-12-25 — footstep puffs in the walker

`tools/ambulator.c` uses the new `particulae` library: puffs where
the character walks, runs, lands or dashes, and droplets when wading
or swimming. Kind by place: droplets if the feet are under the water
level, snow if the scene is snowy, otherwise the dust kind nearest
the ground colour (earth, sand, rock). Emission is by distance
walked (a stride), not by time, read from the character's state of
the previous frame. Option `-pulvis 0|1`. See
lib/particulae.worklog.md for the drawing decision.

Scripted pictures: a walk from 0,40 or 300,-202 ends in a lake, and
near castle walls the camera is pushed into the character; 750,60 is
open ground. Button A is bit 0 of the scripted button mask.

## 2026-12-25 — snowfall and falling leaves in the walker

`tools/ambulator.c`, option `-cadentia 0|1`: a second particle pool
(2,560) apart from the footstep pool. Winter (or a snowy preview
scene): 1,800 flakes in a box of half side 26 around the character,
filled at once on entry, then topped up from above. Autumn, terrain
only: random cells around the character are tried (420 per second,
more in wind); a cell with a broadleaf tree drops one leaf from its
crown, coloured by species (birch yellow, yellow birch gold, maple
orange or red). Leaves land on the walk table (or the water) and lie
until their life ends. Crown height is a guess (3 to 9 units times
the tree's scale), not read from the tree shape.

Seen in stills only. Snow in a clear sunny sky looks odd; that is
for the weather step. Leaves are small and easy to miss in a still.

## 2026-12-25 - walker: weather (aura) step 1

The walker now keeps an `Aura` for the endless ground (not for scenes
or the interior). Each frame `_auram_curare` picks the kind from seed,
season, days passed in the season and the part of the day, steps the
state, and scales the walker's wind. `_auram_in_lucem` applies it to
the frame's light: sun and sky light factors, sky and fog colours
pulled toward grey and levelled (zenith toward horizon), fog density,
sun disc and stars hidden. Snow particles now fall only while the
weather is snowing, and their count follows its strength. `-aura 0..4`
forces a kind; the exit report prints an "aura:" line.

The place wetness passed to the picker is a constant 0.5: terrain has
no wetness per place yet. Clouds are not drawn; an overcast sky is a
grey gradient. With the clock stopped (`-hora` alone) the day number
never advances, so the weather is that of day 0 for that part of the
day.

## 2026-12-25 - walker: rain streaks (aura step 2, first half)

Rain is a sixth falling-particle kind (`CADENS_PLUVIA`). The model is
the snow lump, stretched at placement into a line (0.03 wide, 0.9
long) and tilted to the fall direction; emissive, coloured each frame
from the sky light under the weather. Recipe: straight fall at about
17 units/s, life 1.5 s, no gravity/drag/sway, slanted by the walker's
wind. Count follows `aura_effectus().pluvia`: 2400 in heavy rain,
about 1080 in rain.

- First try used the snow box (26 half-side): only a few dozen
  streaks showed, because thin lines far away are sub-pixel and the
  focus blur removes them. Rain has its own box, 14 half-side.
- Streaks pass through the ground and through roofs and tree crowns
  (no ground test: 2400 height lookups per frame avoided; under the
  ground they are hidden by depth). No splashes.
- A streak right in front of the camera draws very large. Not culled.
- Cost on this PC (GPU frame vsync-bound): frame 10.2 ms with 2400
  streaks against 10.0 ms before; draw submission 2.0 ms.

## 2026-12-26 - swamp formula read unset memory

`_formula_paludis` never set six TerrenumFormula fields added with the
birches (12-22, 12-23): `pars_latarum`, `unda_latarum`,
`aetas_arborum`, `pars_piceae`, `pars_acerum`, `pars_luteae`. The
swamp's trees (and those of tumulus, stagnum, harundinetum, which copy
it) therefore depended on whatever lay on the stack: any rebuild of
the walker could change their age and kind. Found when cutting up the
walker's main loop changed only the swamp pictures.

- Values now: age 0.5 as in the pine region, the other five 0, so the
  swamp has plain broadleaf trees. The look is a choice: edit these six
  lines in `_formula_paludis` to change it.
- The six were the only unset fields: `_formula_pineti` sets them all
  and the other formulas start from one of the two.
- Every formula now starts from `_formula_vacua()` (zeroes), and
  `terrenum_regio` zeroes the whole region. Test section "formulas
  plenas" dirties the stack with two patterns and compares; it fails on
  the old code.

## 2026-12-26 — base height from outside (`TerrenumFundamentum`), orbis step 4a

The region can carry a base-height function (the coarse world layer).
terrenum does not know orbis: the walker wires
`orbis_aquae_solum_in` through the function pointer.

- With a base, `terrenum_altitudo_nuda` = base + weight x (recipe
  height - `fundamentum.libra`). `libra` is the water level the recipes
  were written against (the old `regio.aqua`); `regio.aqua` becomes the
  sea level of the world (0). Weight is 0 where the base is below
  sea - 1 and 1 from sea + 6, so the sea floor is smooth and detail
  grows across the shore.
- The recipes' own rules (tree line, reeds near water, colour bands,
  minor recipes by height) expect a height above THEIR water. They now
  read `terrenum_altitudo_regulae`: how far the ground stands above the
  base (+3, floor 1.5), or the true height above the sea if that is
  less. So a pine wood at 300 units still looks like a pine wood, and
  nothing grows in the sea. Minor-recipe weights and recipe heights use
  `_libra_formulae`.
- Without a base nothing changes: the terrain suite's pinned values are
  untouched. New test section "fundamentum"; 3 of 3 planted faults
  caught.
- Known gaps: castle sites and landforms (`formae`) still take their
  base from `terrenum_altitudo_nuda`, untested on steep base ground;
  the far view's tree rule and the rock/cliff code were only looked at
  in pictures; lakes inside the land are not drawn (only the sea at
  level 0), so lake basins are dry hollows for now.

## 2026-12-26 Recipes by place (orbis step 4c)

- New hook `TerrenumRegio.loca` (`TerrenumLoca`): the host gives, for a
  point, up to `TERRENUM_LOCI_MAXIMI` (16) place weights in 0..1. A
  minor recipe with `locus = k + 1` takes weight k from the host
  instead of its own noise mask and height limits. Added with
  `terrenum_minorem_loci_addere(regio, genus, locus)`; seven recipe
  kinds `TERRENUM_LOCUS_*` (beach, swamp, meadow, high forest, alpine,
  bare rock, snow). `TERRENUM_MINORES_MAXIMAE` went from 4 to 12.
- The walker passes the orbis biome index straight through as the
  place index, so terrenum still knows nothing of orbis.
- Bug found by picture, not by test: the first version changed only
  `terrenum_pondera` (colours, trees) and left `_altitudo_formularum`
  on the old weights, so a snow place was coloured white but shaped
  like pine forest. Both now read one function, `_pondera_minorum`.
  The new test section "loca" pins "no host = same ground as without
  the minor" and "outside the place the ground is unchanged".
- `loca.flexus` moves the sample point by up to that many units of
  slow noise before asking the host, so borders do not follow the
  host's 16-unit cells. The walker uses 9.
- The wide meadow recipe drops the pine forest's cliff bands (the
  small meadow minor inside the pine forest keeps them): the first
  meadow picture was mostly a cliff.
- Cost: one host call per height or weight query. Chunk build went
  from about 60 ms to about 95 ms on the test island (another walker
  was using the GPU during most runs, so frame times were not
  measured cleanly).
- Known gaps: the swamp recipe has no standing water away from the
  sea (one water level per region until step 4d), so it is flat dark
  grass with scattered broadleaf trees and no reeds; lake and sea
  cells keep the main (pine) recipe; no new tree or plant kinds yet;
  far trees and the horizon take the same recipes but were only
  looked at in pictures.

## 2026-12-26 Water level by place (orbis step 4d)

- Two optional hooks in `TerrenumFundamentum`: `aqua` (where water
  stands at a point: flat per body, -1000 where there is none) and
  `libra_lenis` (a continuous level used only to shape the ground).
  `terrenum_aqua_loci` returns `aqua`, or `regio.aqua` without it.
- `aqua` is read by `terrenum_altitudo_regulae` (height above LOCAL
  water, expressed against `regio.aqua`, so every rule that compares
  with `regio.aqua` keeps working unchanged) and by the walk grid's
  swim surface per cell. `libra_lenis` is read only by the base blend
  in `terrenum_altitudo_nuda` (ground at or below it minus 1 is the
  base itself: smooth beds and shores).
- They were one hook at first; a continuous field cannot also say
  "no water here", and water appeared at several heights around a
  lake (see the orbis worklog, same date).
- `MundusSolum.aquae_altitudo` is still one number for the whole walk
  grid; the walker sets it each drawn frame to the level at the
  player (-1000 away from water). A run without the GPU path does not
  update it.

## 2026-12-28 tree species as data

- `terrenum_regio` returns a region WITHOUT species, so without trees.
  The game adds its own with `terrenum_speciem_addere` (or all at once
  with `arboretum_regioni_dare`). The walker does it in
  `ambulator_regio`.
- The share arithmetic branches on `ora > 0` on purpose: adding a term
  that is zero would change the last bits of the old results.
- `turmae_semen` and `turmae_sors` 0 are filled from a hash of the name.
  The five old species keep their old numbers in the table.
- `TERRENUM_CRESCIT_COPIA` is for plants outside the forest. It is tried
  after the forest and before rocks and flowers, so such a plant can take
  the place of a rock or flower but never of a tree. Below the waterline
  only species with negative `aqua_supra` grow. Reed cells come first.
- A species with COPIA counts as an ARBOR resource: it is drawn by the
  tree path and shows in counts of trees.

## 2026-12-28 - terrenum_colores read 21 floats through a 3-float array

- `TerrenumColores` is seven colours of three floats. The blend ran one
  loop of 21 over `colores.harena`. The members lie back to back, so the
  values were the right ones with MSVC, clang and gcc, and no memory
  outside the struct was touched. But indexing past `harena[2]` is
  undefined in C: gcc -O2 warns (`aggressive-loop-optimizations`,
  an error under our flags) and could cut the loop short one day.
- Now each colour is added by name. Same order of operations, same bits.
- Section "colores mixtos" checks all seven colours against their own
  sum. The strict gcc run (`tools/linux/probatio.sh`, -O2 -Werror)
  compiles this file and refuses the old form.
- A gcc scan of every `lib/*.c` and `tools/*.c` found no second case.

## 2026-12-31 - needles in the ground (ACULEI)

- Seen in pictures of the granite tors: smooth pointed cones, 6 to 9
  units high, on top of cliffs. They are bare ground. The ground mesh has
  one point per unit, so a raised patch of one or two points becomes a
  spike.
- Cause: two cliff lines (`_rupes`, of the two kinds, or of two blended
  formulas) just touch and their heights add up in one point; less often
  a road or a steep bank cuts a cliff so that one point is left.
- Rule (`rupis_pars_minima`): a raised place that consists of fewer than
  five grid points, all connected, is lowered to the highest ground at
  its edge. "Raised" = more than 1 unit (ACULEUS_ALTUS) above it. Ledges,
  long crests and walls stay. It works on the finished height (formulas,
  roads), not on each cliff line alone: that alone removed only a tenth.
- The plant weights still read the unchanged height, so no biome moves.
- Cost: extra heights only within 1.5 units (ACULEI_MARGO) of a cliff
  edge, in banks and road cuts. 1,000,000 heights across the island on the
  mini: 0.9 s before, 1.4 s after. Margins 1.5 and 2.5 gave the same
  result but for one point.
- New island only (`orbis_terrenum_insulam_parare`); 0 = old behaviour.
  Seed 1, all 67 million points: 2017 lowered, 1554 of them by less than
  2 units and 10 by more than 7. Points standing more than 1.5 above all
  eight neighbours: 112 -> 0. Castles, camps, caves, golem places, carved
  stones, towns and the sites of waterfalls and rock shapes of seeds 1 to
  3: the same to the last printed digit (5,429 lines).
