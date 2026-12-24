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
