# genitor_scopulus worklog

## 2026-12-21 - first outcrop: a pile of joint cells

What it is: `latitudo` x `longitudo` columns of joint-grid cells,
each up to `altitudo` sheets high. `genitor_scopulus_columna` gives
the height of one column: full height minus a loss of
`erosio * altitudo * (0.6 * rim + 0.7 * random)`, where rim is 0 in
the middle column and 1 on the edge. The two weights sum to more
than 1 on purpose, so full erosion takes rim columns to the ground.
The middle column never drops below one cell, so there is always a
rock. Columns only lose cells from the top: no overhangs, no clefts.

Each cell is one call of `genitor_saxum_cellulam`, which is the
boulder generator's build split out (lib/genitor_saxum.c): planes,
rounding, atlas bake, triangles around the cell centre. The outcrop
moves each cell by (cell centre - origin) and adds the triangles.
Nothing else is shared between cells, so the grooves along the
joints are just the rounded edges of two neighbours.

Decisions (mine, not from Fran's document):

- One atlas per cell, default 128 px (`tabula` 1). A 4 x 4 x 4 pile
  is up to ~60 cells, so `STATUA_STRUCTOR_MATERIAE_MAXIMAE` went
  from 16 to 128. If the builder is full, the remaining cells are
  skipped silently and what was built is returned.
- `tecta`: bit k set = side k of the cell (order of
  `granitum_iuncturae_plana`) is covered by a neighbour or the
  ground. Covered sides get 0.35 of the texel density
  (`PONDUS_TECTAE`), which leaves more of the atlas to the visible
  sides. They are still meshed, because the rounded edges of a
  covered side show in the groove.
- A cell covered on all six sides is not built. The bottom side
  always counts as covered (ground or the cell below), so the
  middle of the bottom sheet of a full 3 x 3 x 3 pile is skipped as
  well as the centre cell: 25 cells, not 26 (my first test said 26).
- Rounding per cell is `rotunditas * (0.6 + 0.16 * open sides)`:
  an exposed corner block is rounder than one buried in the pile.
- `fracta` is the share of cells that get one or two extra cuts (a
  broken corner). The first version gave every cell seven faces and
  the pile looked like a heap of wedges.
- Temporary memory: one scratch arena, marked and restored per cell
  (mesh arrays and the bake are ~1 MiB each; the builder copies the
  textures it is given).

Measured on Windows: default 3 x 3 x 3 outcrop ~18,000 triangles,
4 x 4 x 4 at erosion 0.7 ~32,000; the picture tool takes ~2 s for
the default including drawing.

Test trap: the preview-world suite built every world in one arena
and the new world took the section over credo's 256 MiB ceiling; it
now empties the arena after each world.

Open: hidden sides still cost triangles (about half of a buried
cell's mesh is never seen); each cell is ~128 px for a 6 x 8 x 4 ft
block, so grain is coarse up close - this is what the planned
world-space material is for; collision is one circle; no test looks
at the picture.
