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
