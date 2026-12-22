# granitum_iuncturae / polyhedrum / genitor_saxum worklog

## 2026-12-21 - granite step 3, first half: joint field and boulder shapes

Plan step 3 (project-specs/granitum-plan.md) was split in two. This
half: joint parameters in the family, the joint grid, boulder shapes.
The boulders still wear the 2D surface tile of step 2; the 3D mineral
field (so neighbouring boulders continue each other's grain) is the
second half and is NOT built.

- **Eight joint parameters joined the family** (group "3.1 joints",
  indices 15 to 22): strike, angle between the two sets, dip of each
  set, spacing of each set, spacing variance, and sheet thickness
  (3.2.2), which closes a cell above and below. `GRANITUM_PARAMETRA`
  is now 23; `GRANITUM_PARAMETRA_CORPORIS` (15) is the rock-body part
  the surface generator reads. One new derived value, the joint
  regime of 3.3 from the mean spacing (wide above 60 ft, close below
  5 ft). Favourites written before this lack the new parameters and
  get the defaults.
- **Interpretations of mine, not the document's.** Two near-vertical
  sets plus horizontal sheets (the document allows a third set and
  curved sheets). Joint `i` sits at `(i + (hash - 0.5) * variance *
  0.9) * spacing`: order can never flip, and variance 1 clusters
  joints as 3.1.4 asks. The 0.9 is my number. Sheets are flat and
  evenly spaced apart from the same variance.
- **The field is the same for every seed.** A boulder's seed picks
  WHICH cell (indices in -32..31 for the two sets, 0..7 for sheets);
  the field itself is seeded with 0. So a scatter of boulders is a
  scatter of pieces of one rock body, which is what step 4 (cliffs as
  stacks of cells) needs. `cella_prima` / `cella_altera` step to the
  neighbouring cell.
- **Angles use `cos`/`sin` from the C library**, positions are f32.
  Unlike the surface generator this is NOT byte-identical across
  machines, and no digest is pinned. Only the per-joint hash is
  integer (`fixus_fortuitum`). If cliffs later need two machines to
  agree on a cell boundary to the bit, this must move to fixed point.
- **Shape.** `polyhedrum_facies` clips a big quad on each plane
  against all the others. Face count 6 is the cell. 5 is a wedge (a
  plane through two opposite edges). 4 is a corner pyramid (a plane
  through three corners; one sixth of the cell's volume). Above 6
  each extra face chops a corner; two chops can land on the same
  corner, so "9" means "cell plus three chop planes", not always nine
  visible faces.
  First version of 4 used two planes through the centre: slivers.
- **Rounding** pulls every surface point towards a superellipsoid
  inscribed in the solid, measured from the solid's OWN centre and
  its own extent on each side along the three joint normals. Exponent
  `2 / roundness`, capped at 40; below 0.02 nothing moves. The first
  version measured from the cell centre: fine for the whole cell,
  but wedges and pyramids (whose centre is elsewhere) collapsed into
  shells with inverted faces. The inside point given to the builder
  for winding is the same centre.
- **Mesh.** Each face is a fan from its centre, each fan triangle cut
  4 x 4, flat triangles (the builder has no smooth normals). A
  six-face boulder is 384 triangles. Texture coordinates are a planar
  projection per face with a per-face offset: seams show where faces
  meet. That goes away with the 3D field.
- **Favourites are now per family.** A generator with a family reads
  and writes `genitores/<family>/electa`; a favourite saved by a
  sibling generator loads with the family values and this
  generator's own parameters at their defaults (and no spread on
  them). Barre, Conway and Kinsman therefore work for boulders. A
  favourite saved from the boulder panel names `saxum` and lands in
  the granite directory.
- **A recipe sheet holds at most 8 rules.** The row world
  (genitores/saxum/mundi/saxa.stml) was cut from nine to eight.
- **Parameter limit.** Boulder is 23 + 6 = 29 of 32. Sections 3.2,
  5 and the cliff generator will not fit; the limit has to grow
  before step 4.
- **Cost.** About 0.15 s per boulder, nearly all of it the 256 px
  surface tile, which is identical for every boulder of a scene and
  is generated and uploaded once per form anyway. Not cached: the
  second half replaces it with a per-boulder bake.

## 2026-12-21 (later) - shape pass on the boulder

Fran pasted a list of boulder ideas collected from art tutorials and
geology ("planes before detail, one protected hard edge, noise
last") and said "yes, lets do the shape pass next". What was built,
all in `lib/genitor_saxum.c`:

- **Skew** (`obliquitas`, list 1.2, 1.4). Each of the six cell planes
  has its normal bent by up to 0.22 of a random vector; the plane
  keeps its distance from the cell centre.
- **Unequal cuts** (`facies` 7 to 14, list 1.1, 1.3). Each extra
  face is a random plane through the cell. The FIRST is deep (cuts
  at 0.42 to 0.60 of the way out) and gives one dominant face; the
  rest are shallower (0.60 to 0.88). A later cut can remove nothing.
- **Rounding by exposure** (list 2.1). The rounded solid is exactly
  "soft planes moved in by r, then grown by a sphere of radius r".
  Corners lose most, edges less, face centres nothing. r = roundness
  x 0.95 x the inscribed radius of the SOFT planes alone, so chips
  and late breaks do not change how round the stone is (the stone
  was rounded first, broken after). Closest point on the shrunk
  solid by Dykstra's alternating projections (40 rounds).
- **Late breaks** (`fracturae`, list 2.3, 2.4) and **edge chips**
  (`fragmenta`, list 3.2): HARD planes that cut the rounded solid
  and keep sharp edges. Chips lean towards the base 70% of the
  time. A hard plane that enters the rounded solid by less than
  0.12 r is dropped before meshing (it would pinch the surface).
  The hard planes are the "young faces" the weathering masks will
  want later; nothing stores that flag yet.
- **Tilt** (`nutus`, list 7.1): rotation about a horizontal axis by
  half to all of the given angle, before burial.
- **Mesh.** A face is: an inner polygon that stays flat (the face
  offset inwards by the bevel width of each edge), a strip per edge
  (2 x 4), a patch per corner (4 x 4). With no rounding the face is
  a plain fan: a six-face block is 24 triangles. Typical rounded
  boulder: 1,800 to 2,300 triangles. Triangles of no area are not
  emitted.
- **Limits raised**: parameters 32 -> 48 (boulder now uses 33),
  planes of a polyhedron 16 -> 32.

Dead ends, so nobody repeats them:

- Per-plane radii with a superellipsoid-like norm: jagged teeth at
  full roundness. One radius for all soft planes is what makes the
  "shrink and grow" solid exact; per-face radii (list 2.2, underside
  less round) are NOT done for that reason.
- Projecting points of a hard face back onto its plane after
  rounding, without removing vanished planes: spikes.
- Smooth vertex normals: no effect. The lit shader computes a flat
  normal per pixel from screen derivatives (materials spec, "flat
  facets stay"), so model normals are ignored. A rounded edge is
  therefore always visibly faceted; more bevel rows = smaller
  facets. Changing that is a renderer decision for Fran.
- Subdividing the face middle but not the strips: cracks
  (T-junctions). Both now share the same division along an edge.
- Radius from the nearest plane of ANY kind: a chip close to the
  centre made the whole stone nearly sharp. Found by a test, not by
  eye.

Tests (`probatio_genitor.c`, section saxum): volume of the closed
mesh (cell 24, wedge 12, corner pyramid 4, rounded cell about 18),
each parameter's effect on it, and the potato measure of list 10.4:
`_pars_plana` = share of surface area in the three largest clusters
of triangle normals (within 10 degrees). Default boulders: over 0.4
when sharp, over 0.3 at roundness 0.35, lower at 1.0. `_pars_versa`
= share of area facing inwards; it is not exactly zero (one seed in
eight had 2 of 2,291 triangles flipped, 0.00002 of the area, thin
slivers in a bevel) and the test allows 0.00005.

Still open: at roundness near 1 a few small zigzag facets remain
next to chips; spall scars (list 3.1) are not a feature of their
own; with fracturae and fragmenta both 0 no hard edge is guaranteed
(list 2.3); a boulder has no "young face" record for the masks.
