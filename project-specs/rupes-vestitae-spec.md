# RUPES VESTITAE — terrain cliffs clad in rock volume

*Born 2026-12-22. Fran, after the first cliff bands: "so i guess one
of the next things here would be kind of 'cladding' of cliffs with
granite?"; on three ways to do it (material only, placed pieces, rock
mesh in place of the ground face): "yes, i think #3/taking advantage
of our volumes is what i would imagine".*

**Status: step 1 of section VI BUILT 2026-12-22 (mesh in the picture
tool only: `terrenum_moles.h`, `bin/terrenum -obliquus -vestita`;
numbers and finds in lib/terrenum_moles.worklog.md). Steps 2-6 not
built.** Same day, still inside step 1: joints offset per layer,
lean, worn brink, thin plates removed, scorecard (worklog). A FIRST LOOK
in the walker exists (option `-vestita`: one chunk per frame, walk
table unchanged); it is not steps 2-3 done. Measured in step 1: about 250 ms and 9.5 thousand triangles
per chunk with rock (worst 680 ms, 34 thousand), against about 12 ms
for today's ground-only chunk, so step 3 needs the build off the
frame and step 6 (savings) matters. Originally: PROPOSED 2026-12-22. Section VIII lists
what is not verified.

Depends on: cliff bands (`terrenum-spec.md` VIII-b, built), the volume
outcrop (`lib/genitor_cautes.c`, `lib/solidum.c`, built), the joint
field (`include/granitum_iuncturae.h`, built), the projected material
with weathering weights (`materia-proiecta-spec.md` steps 1-3, built).
`orbis-spec.md` is upstream of this later (grain, rock type, age).

## I. Intent

A terrain cliff today is the ground mesh stood on end: one ground face
wide, flat panels, long thin triangles, a staircase in plan, with the
granite tile painted on. The cliff should instead be rock with a shape
of its own: blocks, joints, ledges, cracks, worn tops, a broken
skyline and a foot that meets the ground. The same code that makes the
volume outcrop makes it; the cliff band says where.

Not in this work: overhangs or caves the character can walk under (the
walk table holds one height per cell), rock types other than granite,
cliffs placed by fields (orbis), far terrain.

## II. What exists (read in the code, 2026-12-22)

- Cliff bands: `_rupes` in `lib/terrenum.c` adds steps to the height
  where a band's noise field crosses a threshold. Faces steeper than
  `TERRENUM_RUPIS_CLIVUS` go to their own pile in the chunk model and
  are marked climbable in the walk table.
- `Solidum`: a grid of density values with fill (`solidum_addere`),
  cut (`solidum_demere`), grooves along a plane (`solidum_sulcare`),
  wear (`solidum_atterere`), removal of loose pieces
  (`solidum_purgare`) and a mesher that keeps crisp edges
  (`solidum_reticulum_acutum`).
- Joint field: three sets of parallel planes with jittered spacing.
  `granitum_iuncturae_cellula` gives the block a POINT lies in and
  `granitum_iuncturae_plana` the six planes of a block. It is a
  function of position and seed, so it is the same for every caller.
- The volume outcrop builds a body from kept blocks, drops some, opens
  some joints into cracks, breaks corners, wears it, meshes it, and
  computes exposure and streak weights per vertex from the volume.
- A terrain chunk is 32 units, built between frames, about 12 ms each.
  A chunk never reads a neighbour.

## III. Decisions proposed

- **V1. The band decides where; the volume decides the shape.** The
  cliff line, its foot height and its top height come from the height
  function as today. Nothing about gameplay position moves: the
  plateau and the ground at the foot stay where the bands put them.
- **V2. A slab of volume along the cliff line, per chunk.** For each
  chunk that has cliff faces, a density grid covers the cells within
  a set distance of those faces (first guess: 3 units either side),
  from a little under the foot to a little over the top.
- **V3. Everything is in world coordinates.** The grid's points sit
  on a world lattice (origin a multiple of the cell size), the joint
  blocks are the world's, and every random choice is hashed from
  world position and seed. Two chunks then compute the same values on
  their shared edge without reading each other.
- **V4. The body is made of joint blocks.** A block is kept if its
  centre is behind the cliff face (inside the high ground). A share of
  the blocks just in front are kept too (buttresses), a share just
  behind are removed (alcoves, steps). Shares are numbers per cliff
  kind. Then, as in the outcrop: some joints open into cracks, corners
  break, the top wears more than the face.
- **V5. A chunk builds with a margin and emits its own cells.** Wear
  and block decisions near the edge need neighbours' rock, so the grid
  extends past the chunk by the reach of those steps; only mesh cells
  inside the chunk are emitted.
- **V6. The ground mesh stays under it at first.** The rock volume
  always encloses the old wall face, so the face is hidden and there
  can be no hole. Removing the hidden faces is a later saving.
- **V7. The walk table reads the volume.** Per walk cell: the height
  is the top of the highest rock in that column if there is rock, else
  the ground. A cell is climbable where the rock surface is steep.
  One height per cell stays the rule: an overhang is drawn, and the
  character stands on top of it or on the ground beside it, never
  under it.
- **V8. Material and weathering are the outcrop's.** The same
  projected granite tile, the same exposure and streak weights from
  the volume, snow as a material flag. The weight code moves out of
  the outcrop generator into a shared place.
- **V9. Built off the frame, in two stages if it must be.** If the
  slab makes a chunk too slow to build between frames, the chunk
  appears with today's plain face and the clad version replaces it
  when ready (GPU rule 8). Measured before deciding (VI.1).
- **V10. Parameters per cliff kind, in the biome recipe**: cell size,
  slab depth, share of buttress and alcove blocks, crack share, wear.
  Low cliffs and tall cliffs can differ, and a kind can have none.

## IV. How a chunk's cliff is built

1. Find the chunk's cliff faces (already known: the rock pile).
   None: nothing more to do, the chunk costs what it costs today.
2. Bounding box of those faces plus the slab depth plus the margin;
   snap to the world lattice; make the grid.
3. For each joint block that touches the box: keep or drop (V4),
   `solidum_addere` the kept ones. "Behind the face" is asked of the
   height function: a point is behind if the ground above it is at
   plateau height.
4. Cut the top: nothing stands higher than the plateau plus a small
   allowance, so the top of the cliff meets the grass.
5. Cracks, broken corners, wear, loose pieces removed.
6. Mesh the cells inside the chunk; weights per vertex; add as one
   more part of the chunk's model with the projected material.
7. Walk table from the volume (V7).

## V. What it drags in

- **Build time.** The default volume outcrop is roughly 12 by 10 by 9
  units; a chunk with a 27-unit cliff across it is 32 long by 6 deep
  by 30 high, several times the volume. This is the main risk.
- **Memory while building**: the outcrop uses a 16 MiB work arena.
- **Triangles**: a clad chunk will have many times the triangles of a
  ground chunk. No level of detail exists for chunks.
- **A shared place for the outcrop's steps** (block keep and drop,
  cracks, corners, weights), so the outcrop generator and the terrain
  do not carry two copies.
- **Trees and rocks at the edge**: scatter is refused on steep ground
  faces today; it must also be refused where the slab stands.
- **Water**: a cliff can still run into a lake.

## VI. Sequence proposed

1. **One cliff in pictures.** The slab for one chunk in the terrain
   picture tool, no engine change. Build time and triangle count
   measured. Pictures to Fran. This step decides V9 and the cell
   size.
2. **Edges agree.** Two neighbouring chunks' slabs, with a test that
   their shared edge has the same vertices.
3. **In the chunk store and the walker**, ground kept under it,
   material and weights on.
4. **Walk table and climbing from the volume.**
5. **Tuning by pictures**: per-kind numbers, the foot (fallen blocks,
   as the outcrop's rubble), the skyline.
6. **Savings**: drop hidden ground faces; anything measurement asks
   for.

## VII. Open questions for Fran

1. **How deep is the relief?** How far blocks may stand out from, and
   step back into, the cliff line. First guess: up to 2 units out, 2
   in, on a 27-unit cliff. More reads better and costs more.
2. **Low cliffs too?** The 6-unit cliffs could get the same treatment,
   a lighter one (blocks only, little wear), or stay plain.
3. **Ledges.** The three-step tall cliff has ledges from the bands.
   Should the cladding add its own smaller ledges by leaving block
   tops standing proud, as places to rest while climbing?
4. **Overhangs drawn but not walkable under**: acceptable for now?

### Answers (Fran 2026-12-22)

"i think possibly low cliffs would have a similar treatment but i
wouldn't be surprised if it needs to be a little different to look
proper. i think there would be some areas standing proud but it would
not be everywhere, we would need some kind of noise pattern or
generative element to decide when they should be proud probably.
overhangs we can't walk under is okay for now".

- 2: low cliffs get the treatment, with their own numbers (V10), to
  be tuned by pictures.
- 3: proud areas, not everywhere. So the share of buttress blocks
  (V4) is not one number: a slow noise field along the cliff (world
  position, own seed offset) sets it, so some stretches are flush and
  some stand proud. The same field is the natural input for an orbis
  field later.
- 4: accepted.
- 1 (relief depth): not answered; the first guess stands until
  pictures.

## VIII. Not verified

- Nothing here is built or measured. The build-time worry in V is an
  estimate from sizes, not a measurement.
- Whether `solidum_atterere` and the crisp mesher give the same values
  at a shared chunk edge with a margin of the size guessed has not
  been tried. The mesher places a vertex from neighbouring samples, so
  the margin must cover its reach too.
- `genitor_cautes.c` was read for its structure and step names, not
  line by line for what can be shared as is.
- That the rock volume always encloses the ground wall face (V6)
  depends on the block share numbers; a removed block behind the face
  could expose it. The cut in step 4 and a rule "never remove a block
  the ground face passes through" are the proposed guard.
