# genitor_cautes worklog

## 2026-12-22 - first version: the outcrop as one mesh, shape only

Same joint cells and the same columns as `scopulus` (it calls
`genitor_scopulus_columna`, so its first four own parameters MUST stay
in the same positions as scopulus's), but built in a `solidum` grid:
body, fallen-out blocks, debris, open joints, weathering, fresh breaks,
cleanup, one mesh. Flat mean colour of the rock; no texture (the
projected material is a separate design: project-specs/
materia-proiecta-spec.md).

What pictures taught, in order:

1. Defaults of 0.3 / +0.5 weathering melted the rock into a blob;
   0.1 / +0.25 keeps planes.
2. Slab grooves (constant width, cut to a depth) made the rock read as
   separate blocks with gaps - the masonry look again. V-shaped grooves
   whose width varies along the joint (closed in places) read as cracks
   in one body.
3. A block fallen out of a face left the block above it floating. Rule
   now: a block with one above it may fall out only if the upper block
   is held from the side by a neighbouring column that loses nothing in
   those two sheets.
4. Deep grooves on sheet joints left top blocks standing on thin necks
   (looked like floating). Sheet grooves are now 1.0 x width deep,
   upright joints 2.5 x.
5. Small crumbs floated near the top after breaks and grooves:
   `solidum_purgare` drops everything not connected to rock at or below
   ground.

All numbers are mine (overlap 0.75, groove depth factors, variation
0.85 over a 2.5 unit period, debris size 0.25 - 0.5 of a cell, break
depth 0.5 - 1.8, defaults).

Known and not fixed:
- Groove edges show teeth where the groove is about one cell wide.
- Flat shading shows the quarter-unit facets on rounded parts (renderer
  decision, see the design note).
- Overhangs exist in the mesh but the ground grid holds one height per
  cell: the walker stands on the top surface only; climbing uses the
  grid, not the volume.
- Breaks are not sharp (cell-sized softness).
- Debris pieces are plain small cells, unrotated.
- The picture tool's ground disc is smaller than a big outcrop, so rock
  below ground shows past its edge.

## 2026-12-22 - deliberate breakages

17 planted in genitor_cautes.c: 14 caught (one after an added
assertion: the middle column keeps its top block over eight seeds with
hollows at 0.6). NOT caught, and no test added:
- grooves measured from the carved body instead of a copy (the fault
  the tests found earlier no longer shows since sheet grooves became
  shallow);
- a block falling out without the support rule;
- no cleanup of loose pieces.
All three need a "the mesh is one connected piece" measure, which the
tests do not have yet.

## 2026-12-22 - mesh taken with crisp edges

`solidum_reticulum_acutum(..., 1.0f, ...)` replaces
`solidum_reticulum`: fresh fracture faces and unworn block corners
now end in straight edges instead of a one-cell bevel with teeth.
Same triangle counts. See lib/solidum.worklog.md for how the vertex
is placed and what was tried. Judged on pictures from the CPU picture
tool (seed 3, default and fracta=1 rotunditas=0.2); not yet looked at
in the walker.

## 2026-12-22 - vertex weights from the volume (material step 3)

`_pondera`: exposure = share of 9 rays (one up, four at 45 degrees,
four lower diagonals) that stay in air for EXPOSITIO_LONGE 3 units,
started 0.8 cell off the surface along the field's gradient. Streak =
on a steep face (|n.y| < 0.4), walk upward at a point 1.5 cells
INSIDE the face; the first height where that point is air is where
the face ends (top rim or the mouth of a joint); weight falls from 1
at the rim to 0 at STRIA_ALTE 3 units below. Computed per triangle
corner (three field walks per triangle, not shared between
triangles); generation time for the default outcrop was not measured
separately (whole picture tool run 0.5 s).

All numbers are mine, not Fran's. Not done: exposure ignores
neighbouring objects and the ground; streaks do not follow the slope
around ledges (straight up only); weights are not smoothed.
