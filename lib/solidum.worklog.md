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
