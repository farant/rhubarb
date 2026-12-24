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
