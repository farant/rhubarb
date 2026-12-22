# solidum worklog

## 2026-12-22 - first version (volume grid for single-mesh rock)

Fran asked whether the outcrop refinements were heading towards "a
single monolithic mesh"; they were not, so this library is the middle
step that makes it possible: describe the rock as a signed distance
grid, run the geological steps on the grid, extract triangles once.

Things that were not obvious, in the order they bit:

- **Touching solids leave a crack.** Two convex solids that share a
  face give value 0 on that face (min of two fields that both reach 0
  there). A grid point on the face counts as outside, and the weathering
  step sees air along the whole joint. Callers that want ONE body must
  make the pieces overlap (genitor_cautes pushes each covered side out
  by 0.75).
- **The weathering "radius" is a sigma, not a reach.** Three box blurs
  per axis are close to a Gaussian whose deviation is the radius; the
  support is three times that. A flat face closer than about 3 radii to
  an edge recedes a little. An edge recedes about 0.55 radius per face,
  a corner about 0.8 (from Phi(s)^2 = 0.5 and Phi(s)^3 = 0.5).
- **Weathering never adds.** result = max(old, f) where f comes from
  the blurred occupancy, rescaled so its slope at a flat face is 1
  (4 w^3 / (3 w^2 + 1) cells for box width w). Grooves and hollows are
  therefore kept; a plain "blur and threshold" would fill them.
- **Grooves must measure depth from the uncarved body.** The first
  version measured depth from the current surface, so each new groove
  crept along the walls of earlier ones, and with every joint open the
  upper sheets came loose and the cleanup removed them (caught by the
  generator test "top stays at 6.0", not by eye). `solidum_sulcare`
  takes a copy of the body made before any groove.
- **A groove thinner than the mesh can show still cuts.** Grid points
  lying exactly on the joint plane went positive with a half-width of
  0.02, disconnecting the body invisibly. Grooves stop where their
  half-width falls under 0.35 cell.
- **Surface nets chamfer grid-aligned edges by a full cell.** A box
  whose faces sit exactly on grid points loses about 8 percent of its
  volume in the mesh; off-grid faces lose less (about 3 percent). Tests
  bound volume loosely for that reason.
- The mesh is open where the solid leaves the grid (no cap). The
  generator uses that on purpose below ground.

Not done: sharp-edge extraction (dual contouring) - fresh breaks are as
soft as the cell size; mesh simplification; per-vertex outputs (true
normal from the gradient, exposure) - the field has them, nothing
returns them yet; variable weathering other than bottom-to-top.

## 2026-12-22 - deliberate breakages

26 planted in solidum.c: 25 caught (two only after added assertions:
the slope of the field at a flat face after weathering, and a solid
whose faces lie in the last cell of the grid). One not catchable:
skipping the "both radii under one cell" early return changes nothing,
because each radius is guarded again further down.

## 2026-12-22 - crisp edges: solidum_reticulum_acutum

The plain mesh puts each cell's vertex at the average of the edge
crossings, which cuts every corner: a cube of half side 1.1 on a
0.25 grid reached 3.10 of 3.30 along its diagonal, fracture faces on
`cautes` had toothed rims. `solidum_reticulum_acutum(s, piscina,
acies, ...)` keeps the same cells and triangles and moves the vertex
to the point that best fits the planes through the crossings (normal
= field gradient there), pulled weakly (TRACTUS_MEDII 0.05) to the
average so flat and edge-only cells stay determined. Measured: cube
corner 3.290 (3.300), volume 10.640 (10.648, was 10.369); octahedron
apex 2.074 (2.078, was 2.026), volume 11.961 (11.972, was 11.847).

What mattered, in order found:

1. Gradient at grid NODES, interpolated to the crossing, does not
   work. A central difference straddles the kink at a solid's edge
   and gives a normal between the two faces - the edge stays round.
   Choosing per node the smoother side fails on ties: at a node
   exactly on the kink both sides are perfectly linear with
   different slopes (cube corner got 3.16).
2. Gradient AT THE CROSSING: along the cell edge it is the node
   difference itself; across, five values on parallel grid lines
   (each interpolated at the same t), and the one-sided difference
   from the side with the smaller second difference. The crossing
   sits at a generic place between nodes, so one side is clean.
3. A solution outside the cell (more than LICENTIA 0.05) means the
   planes disagree - thin grooves, uncertain gradients after
   weathering. Clamping it made spikes on the outcrop; rejecting it
   (vertex keeps the average) removed most of them.

Not done: no check for self-intersection or flipped triangles beyond
the generator's existing "triangles face outward" test; rims of
fracture faces still show a few notches where a cell fell back to
the average; rounded parts are unchanged (their facets are a matter
of grid size and flat shading, not of vertex placement).

Same day, later. Seen in the walker on the Conway outcrop: sharp
teeth along joints narrower than a grid cell. Rule added: a cell whose
crossings include two normals facing opposite ways (dot below ADVERSA
-0.3) holds a feature the grid cannot resolve; it keeps the average.
Deliberate breakages (Windows), 11 planted: 7 caught at once; 2 after
added assertions (flat-face vertices equal to the plain mesh's;
corner reach of an unworn block in the generator test). NOT caught,
no test: "solution outside the cell is rejected" and "solution is
clamped" - the thin wedge in the test never produces an outside
solution (longest edge 0.51 either way). The opposite-normals rule
has no test either. All three were justified by pictures only.

## 2026-12-22 - cheaper add and cheaper crisp mesh (for cliff cladding)

Profile of the cliff cladding build (65 chunks, picture tool, /O2):
block adding 58%, crisp meshing 36%. Three changes, all meant to
leave results unchanged:

1. `solidum_addere_in_capsa`: union limited to an explicit box. The
   radius cube of `solidum_addere` visited about four times the
   points a slab-shaped block needs.
2. Union early-out: the add keeps the minimum, so the first plane
   whose distance reaches the stored value rules the point out.
3. `solidum_reticulum_acutum` visits surface cells only: one cheap
   sign pass over all cells, the vertex solve once per surface cell
   (it ran twice: count pass and write pass), and edges walked from
   the surface-cell list. Every sign-changing edge from point p has
   cell p among its four cells, so the list finds them all, in the
   same order as the full scan. Output is byte-identical (same
   picture hash on 63 clad chunks).

Margin a caller must leave around a block's box: THREE grid steps
gave the identical picture, two did not (same triangle count and
area, slightly different vertices). Reason: the crossing gradient
reads five values on parallel grid lines, so it reaches two steps
past a crossing edge's outer point. With a smaller margin a far
block's distance no longer lowers the field there; harmless, but not
identical.

Not done: `solidum_reticulum` (the plain mesher) still scans
everything twice; `solidum_demere` has no box form.

Same day, second pass (Fran: "any optimizations we can get before
threading will only be helpful"). Measured before choosing: of the
crisp mesher's time the sign pass was 8%, vertex solving 77%, edges
15% - so no sign bitset. Of the points the add visited, 20% were
further than 3.5 grid steps from the block - so no row spans.

4. Crossing normals once per edge: each crossing edge touches four
   cells and each cell recomputed its gradient (ten clamped reads
   per transverse axis). Now the cell whose lowest corner is the
   edge's base point computes it once (`NormalisCostae`, three per
   surface cell); the others look it up through `cellae`. Edges on
   the last grid row have no owner cell and are computed directly.
   Vertex solve 1238 -> 664 ms.
5. `_unire`: the add's own loop. Same arithmetic in the same order
   as `_distantia` over `solidum_locus`, but the y and z products
   once per row and no call per point. Adding 1.8 -> about 0.9 s.
   More than PLANA_ORDINIS (16) planes fall back to `_miscere`.

Picture hash still identical after both. Cladding build 184 -> 39 ms
per chunk average, 491 -> 95 worst (picture tool).

Deliberate breakages, 9: 6 caught. NOT caught by the suite: stored
normal's "zero gradient" status ignored; crossing t reversed in the
edge table; wrong neighbour read for the edge's far value. The last
two DO change the cladding picture hash (checked by planting them),
so the hash comparison had teeth; on the suite's simple solids a
flat face has the same gradient at any t. A test with a reference
(unshared) path does not exist.
