# terrenum_moles worklog

## 2026-12-22 - step 1 of the cladding plan: one clad cliff in the picture tool

Fran: "yes, lets start on step 1" (project-specs/rupes-vestitae-spec.md,
sequence step 1: one cliff in pictures, build time and triangle count
measured). Mesh only: no material, no weathering weights, no walk
table, not in the chunk store or the walker.

How a chunk's slab is built (`terrenum_molem_struere`):

1. Ground heights on the one-unit grid for the chunk plus a margin of
   8; a face is "steep" by the same rule as the rock pile
   (TERRENUM_RUPIS_CLIVUS); a place is "near" if a steep face lies
   within 5 units. No steep face near the chunk: return with nothing.
2. A `Solidum` grid (cell 0.5) over the near places, aligned to whole
   world units.
3. World joint cells from `granitum_iuncturae_*` with the granite
   family's default parameters and the region seed (6 ft x 8 ft x
   4 ft = 3 x 4 x 2 units). A cell is kept when its top is no more
   than 0.5 above the highest ground within d of its centre, where
   d = 0.6 + 1.8 x (slow value noise, cell 14 units). So blocks stand
   a little in front of the wall everywhere and up to ~2.4 units in
   the "proud" stretches. On top of that single cells one step in
   front are kept by chance in proud stretches (`prominentia`).
4. Kept cells are added as convex solids (extended 0.75 into kept
   neighbours, as in genitor_cautes).
5. Height limit per column: highest ground within d + 0.9, minus 0.1.
   This trims blocks so ledges survive, makes block tops flush with
   the cliff rim, and buries everything on a flat top.
6. Joints opened as cracks (same rule as genitor_cautes), no wear,
   `solidum_reticulum_acutum`.
7. Only triangles whose centre lies in the chunk are returned, and
   triangles wholly more than 0.2 under the drawn ground are dropped.

Finds:

- The first rule (cell kept when its centre is under the ground) left
  half the wall bare: cells whose centre is just in front of the wall
  were dropped. The second (any part of the footprint behind the
  wall, limit = highest ground within 5) covered every ledge. The
  distance rule above is the third.
- `solidum_atterere` does nothing below half a cell (0.25 here), so
  rotunditas 0.2 was silently no wear. 0.3 made the blocks blobby.
  Default is now 0: joint faces stay sharp.
- The test must compare "buried" against the DRAWN ground (faces
  between grid points), not `terrenum_altitudo`: at a hard step the
  two differ by several units.

Measured (Windows, /O2, seed 7, view at -35 -70, 65 chunks with
rock): build 251 ms per chunk on average, 682 ms worst; 614 thousand
triangles in all, about 9.5 thousand per chunk, worst about 34
thousand; grids of 0.3 to 0.8 million points. Where the time goes
(one run, before the block region was tightened): adding blocks 64%,
meshing 22%, cracks 9%, ground heights 3%. Tightening the region
each block touches took the average from 323 to 251 ms with an
identical picture. Today's ground-only chunk build is about 12 ms.

Not done / not verified: chunk edges are not checked to agree (step
2); steep natural slopes that are not band cliffs also get scattered
slabs; ledges are narrowed by up to ~1.5 units (more in proud
stretches) and nothing checks a body still fits; no alcoves behind
the wall (the ground mesh is still there); low and tall cliffs share
one set of numbers; nothing in the walker.

## 2026-12-22 (later) - breaking up the columns on tall cliffs

Fran, on the step 1 pictures: "do you have any ideas for how to break
up the vertical lines on a sort of 'regular columns' of the taller
cliffs?" and, to trying staggered joints + mixed block sizes +
stronger horizontals first: "yes, that sounds great".

Cause of the columns: every vertical joint was one plane through the
whole cliff (cracks cut by `solidum_sulcare` over the full height),
and whether a cell was kept depended only on its place in plan, so
the steps between neighbouring columns also ran the full height.

What changed:

- COURSES (`_cursus`, `_cursus_basis`): in each sheet the two upright
  joint sets are shifted by a hashed share of their spacing, like
  courses of masonry. A sheet shares its shift with the sheet below
  with probability 0.55, up to four sheets, so blocks are one to four
  sheets tall.
- BENCHES (`_scamnum`): each course multiplies the "how far in front
  of the wall" distance by 0.3 .. 1.3, so whole courses sit back or
  forward.
- JOINTS ARE FACES NOW, not cracks through the volume: a face between
  two kept cells is either closed (the cell extends 0.75 into its
  neighbour: one mass, no line) or open (the cell is set back by half
  the gap). Decided per joint plane, per sheet, per pair of cells
  along the joint. Only between front cells (cells with a missing
  neighbour in their sheet), so the inside stays solid. Sheet joints
  open at 0.4 of the rate, decided by the upper cell alone.
  `solidum_sulcare` is no longer used here (and the copy of the grid
  it needed is gone).
- SUPPORT: with courses a kept cell can sit over nothing. From the
  bottom up, a cell with neither ground nor a kept cell under its
  centre is dropped (`_status_infra` finds the cell below through
  that sheet's own shift).
- `TerrenumMolesForma.cursus` (0 .. 1, default 1) scales shift and
  benches; 0 gives the straight columns back.

Finds: the first version (every sheet its own shift and bench, sheet
joints as often as upright ones) read as a brick wall with slabs
hanging in the air; the support rule and the shared courses fixed
that.

Measured (same view as above): 187 ms per chunk on average, 497 ms
worst, 548 thousand triangles (was 251 / 682 / 614): cheaper, because
the crack pass is gone.

Deliberate breakages on Windows, 12 in all: 8 caught. Not caught:
cell 0 accepted (the grid refuses it anyway); the distance in front
of the wall replaced by nonsense; shift ignored (benches alone still
change the mesh, so the "differs from cursus 0" test passes); support
rule removed (no test looks for hanging blocks).

Not done: a block may still overhang by up to half its width; steep
natural slopes still collect level slabs; tilted joints and large
cross-cutting breaks (ideas 4 and 5) not tried.

## 2026-12-22 (evening) - lean, worn brink, thin plates, scorecard

Fran brought a table of cliff checks (structure, debris, cleanup,
readability; each a number with a target and a corrective transform)
and agreed to: "do 1 and 2 then walker" - 1 = step-back going up +
brink erosion, 2 = thin plates, with a scorecard printout. The table
is a scorecard for tuning local rules, NOT a correct-and-remeasure
pass at build time: chunks are built independently from hashed world
coordinates. Where the rest of the table belongs: bays/buttresses,
gullies, skyline, routes -> the cliff band generator (the cladding
only reaches ~2.5 units in front of the wall); talus and fallen
blocks -> their own step; colour and shadow range -> material and
renderer.

The cell rule is now one function, `_iudicare`:

- LEAN (`inclinatio`): the distance in front of the wall grows by
  0.05 per unit below the cliff's brink (at most 10 units), so lower
  blocks stand further out. First tried the other way (upper blocks
  recede 0.12 per unit): the terrain wall is vertical and stays
  where it is, so the upper courses simply uncovered it.
- BRINK (`ora`): a front cell whose top is within 1 unit of the brink
  of a cliff at least 3 high is dropped with probability 0.35.
- THIN PLATES (`laminae`): a cell whose part above its own ground and
  below the height limit is between -0.2 and 0.9 thick is dropped.
  A cell counts as inside only when its top is under its own ground;
  judging by the centre let blocks that barely poke out pass as
  "inside", which is where the level slabs on steep slopes came from.
- Counters in the result: remotae, tenues, pendentes (cells dropped at
  the brink, as thin plates, as unsupported; margin included).

Scorecard in `bin/terrenum -obliquus -vestita` (line "census"): rock
area by face slope (upright over 60 degrees with its mean angle,
diagonal 20-60, flat, underside) and the three counters. Same wide
view as before: upright 62% (mean 88 degrees), diagonal 6%, flat 22%,
underside 10%; dropped: brink 485, thin 2315, unsupported 186;
423 thousand triangles (was 548), 184 ms per chunk, 493 worst.

Against the table's targets: mean face angle 88 (target 70-85: the
lean is in steps, block faces are still upright); diagonals 6%
(target 10-20%). Not measured yet: relief at three widths, joint
spacing spread, ledge continuity, gullies.

Deliberate breakages for this pass, 5 of 5 caught (17 in all today,
13 caught).

## 2026-12-22 (night) - first look in the walker

Fran: "i think that all sounds good to start" (one chunk's rock per
frame, walk table left alone). The chunk store (terrenum_tesserae)
has a switch `terrenum_tesserae_vestitum_ponere`; with it on, a call
of `curare` that built no ground chunk builds the cladding of one
live chunk (nearest first) as a second model in the chunk's own
arena, with the rock material (projected granite tile) when one was
given. `terrenum_tesserae_moles_locatas` hands them to the painter;
the release listener hears them too. Walker: `-vestita`.

Measured in the walker (seed 7, radius 5, start -30 -48): 98 of 121
chunks got rock, 176 ms average, 531 ms worst - each of those is one
long frame while the world loads; after loading the frame time is
unchanged in feel (5.7 - 13.8 ms average frames in two runs, the
difference is presentation time, not ours).

Seen in my own two picture runs (no keys): blocks with the granite
tile, shadows between them, sitting on the terrain wall.

NOT DONE: the walk table does not know the blocks - the character
walks through them and climbs the terrain wall behind; chunk edges
not checked to agree (spec step 2); the build is on the frame (no
slicing, no helper process); the terrain wall behind is still drawn
with its own rock faces (z-fighting is possible where a block face
is flush with it; none seen in two pictures); weathering weights and
snow on the cladding; flat facet normals only.

Deliberate breakages of the store's part: 6 of 6 caught.

## 2026-12-22 (night, later) - rock in the walk table

Fran, after trying `-vestita`: "visually there can be a ledge with
the cladding but the character will fall through it instead of
walking on it". Fix in the chunk store (`_molem_in_gressum`): each
rock triangle is projected onto the chunk's walk cells (0.25 units);
a cell whose centre lies under rock higher than its ground takes the
rock's top height and becomes climbable. Block tops are then walked,
and block sides are walls to the existing wall query (a climbable
cell more than a step higher). Tree trunks stay solid. One height
per cell, so no walking under an overhang (Fran accepted that
earlier).

Consequences in the store: the walk window is not written until the
rock of each of its chunks has been tried, so `terrenum_tesserae_
solum` is NIHIL for the first calls; rock for window chunks is built
on any call (before far ground), the rest only on calls that built
no ground. The walker repeats `curare` at start until the table
exists.

First attempt had the window chunks wait for ALL ground (121 chunks
at radius 5): the walker refused to start ("solum generatum parari
non potest").

Measured in the test place (seed 7, nine chunks around -35 -70):
22,738 of 147,456 cells raised, 12,489 by more than 2 units.

NOT VERIFIED: nobody has walked or climbed on the blocks yet - the
table is tested against a bare one, the body is not. Not done: the
terrain wall under a block stays climbable where it shows; blocks'
undersides are ignored; the cannon's landing query still answers
from the generator (ground height, not rock).

Deliberate breakages: 6, all caught (one only after a test was
added for window-first order).

## 2026-12-22 (night, last) - character switching broke with cladding

Fran: with `-vestita`, switching character "most of the time ...
doesn't work and you just end up with no character at all". Cause
(by reading, then fixed; the switch itself was NOT replayed by me):
the model builder copies each texture image, and the renderer knows
a texture by its pixels' address, so every rock model brought three
new GPU textures. About 100 clad chunks filled the renderer's 512
texture slots; a newly switched character then got none and was not
drawn. Also ground plus rock can reach 338 models against a limit
of 256.

Fix: after the builder finishes, the rock model's texture entries
are pointed at the shared rock images (three GPU textures for all
rock); `STATUA_PICTRIX_STATUAE_MAXIMAE` 256 -> 512.

Memory: Fran's long session showed 1.3 - 3 GB in the task list; my
40-second standing run after the fix shows 410 MB. Whether memory
still grows while walking (chunks dropped and rebuilt) is NOT
measured.

## 2026-12-22 (late) - cheaper build, same mesh

Measured first (picture tool, seed 7, 63 clad chunks, /O2), time per
phase: keep rule 0.2 s, block adding 6.8 s, height limit 0.14 s,
cleanup 0.19 s, meshing 4.2 s. My earlier guess that interior cells
were the cost was not what the numbers said: the cost was the cube
of grid points visited per block and a mesher scanning the whole
grid four times.

Changes (see lib/solidum.worklog.md): each block is added inside the
box of its eight corners plus three grid steps (`_capsa_cellulae`;
falls back to the radius cube when planes are nearly parallel), the
add stops at the first excluding plane, the crisp mesher visits
surface cells only.

Result: picture tool 184 -> 66 ms per chunk average, 491 -> 170
worst; walker (radius 5, 98 chunks with rock) 157 -> 60 average,
504 -> 196 worst. Picture hash identical to before (same view, 63
chunks); test chunk: 5882 triangles, area 592.19 on both paths.

Deliberate breakages (Windows), 11: 8 caught. NOT caught: inverted
box accepted (no effect: the loops do not run); box margin 0 (area
-9% on the test chunk) and box from four corners only (-29%) - the
suite asserts properties, not seed values, and no property sees a
truncated block. Evidence for those two is the identical picture.

Still a hitch: 60 ms average inside one frame. The rest is the
thread library's job (project-specs/opifices-spec.md). Remaining
cost by phase: adding 1.8 s, meshing 1.6 s of 4.2 s total.
Not tried: skipping surface cells that end up buried; a coarser
grid far from the player; a disk cache.

## 2026-12-29 - openings in front of cave entrances

Fran found cave entrances (antrum.h) blocked by cladding. The rock
is built from the terrain alone and did not know about them, and the
walk table keeps ONE height per cell, so a block hanging over a
doorway is a wall too.

Measured, world `-terrenum 7 -orbis 256`, all 44 mouths in 32 x 32
cells of 160: rock in the doorway at 29, on the path within 8 units
at 12. After: 0 and 0. Loose boulders (terrenum_res_cellae): none in
a doorway, antrum's own check already covers them.

Cut: `TerrenumApertura` (terrenum.h), a flaring strip open to the
sky, 2.4 half width at the threshold, 10 long, 0.45 behind the
threshold (just past the gate's black plane). Blocks whose centre is
in it are dropped whole; the rest is cut at the edge in the solid,
so no slivers. The walker hands the mouths over together with the
gate models (`terrenum_tesserae_aperturas_mutare`); a mouth that
turns up after its chunk was clad (a jump) rebuilds the chunk.

One mouth, (400, 899), lies in a natural hollow whose terrain walls
are 4 to 5 units high all round: open now, but you climb in.

## 2026-12-31 - openings again: tuff and schist

Fran found a cave door filled with tuff. The tuff builder never got the
openings. Schist slabs were only dropped when their CENTRE lay in the
opening, so long ones still reached into the door. Both solids are now
cut at the edge like the granite; a fallen slab lying beside the opening
is left out if it would reach in.

Counted with probatio_antra_patent (the walker's own region, every cave),
rock higher than 0.75 in a 2.4 wide strip up to 9 units out:

    world                caves   blocked before          after
    new island (1, 512)  183     20 tuff, 15 schist      0
    seed 2, 256          40      3 tuff, 2 schist        0
    seed 19, 256         40      6 tuff, 1 schist        0
    old island (7, 256)  44      0                       0

Not the cause: the cave search spread over frames. A chunk clad before
its cave is found is dropped and rebuilt, whatever the rock.
Loose boulders 6 to 9 units out are allowed (you can walk around); within 6
antrum.c refuses the place itself.

A new kind of rock near caves must cut the openings too.

Pictures of Fran's door (436, 1565) then showed two leftovers: ivy
growing on the freshly cut face stuck out through the black plane, and a
sharp mesh corner did too (the face lies only 0.1 behind it). Ivy now
keeps 0.6 away; tuff and schist are cut 0.25 deeper
(TERRENUM_APERTURAE_LAXITAS). Granite keeps its cut, because the old
island must not change: at 3 of 307 doors a corner of it still crosses the
black plane (how far was not measured), but no triangle centre lies in
the doorway or on the path.
