# TERRENUM — solum generatum mundi

*Born 2026-12-19, from a talk about GPU step 8 (chunks). Fran: "it
might be worth it to take some time iterating on the 'map' a
little"; "i'm thinking generated and i am thinking terrain that is a
hybrid between 'heightmap style' (although possibly multilevel)
ground with rocks and stuff kind of like assassins creed origin or
spyro"; "maybe this is something we can iterate on where you send me
screenshots and i can give you feedback"; "at some point there might
be broad stroke brushes that serve a kind of abstract function of
painting 'forest' or 'fence' or 'hedge' areas, etc that could have
their own generation layers that are combined".*

**Status: PROPOSED 2026-12-19. Fran asked for this spec ("yes, spec

**Built so far (2026-12-19):** the generator with recipes, two biomes and micro-biomes; a region as one walkable level; endless ground in chunks around the player (`lib/terrenum_tesserae.c`, `bin/ambulator -terrenum SEED`). See `lib/terrenum.worklog.md`.
sounds good"). Nothing in it is approved as a build sequence yet.
A first sketch of step 1 exists (lib/terrenum.c, tools/terrenum.c),
uncommitted, to make pictures to talk over.** "terrenum" is a
working name until the word check has seen it. Section IX lists what
is not verified.

## I. Intent

A generated outdoor world for `$world`: ground with real height,
with rocks, trees and other things placed on it by rule, made from a
seed. It replaces "one hand-made clearing" as the thing the renderer
draws and the character walks on.

It is also the consumer that GPU step 8 (chunks,
project-specs/pictura-gpu-spec.md rule 9) lacked: the clearing is
too small to need chunks, culling or rebuild-on-edit. Here a chunk
of terrain is the natural unit, so step 8 is built as part of this
work, not ahead of it.

The character of the terrain is decided by looking: the first steps
make top-down pictures only, Fran reacts, the generator changes.
No 3D until the pictures are liked.

Not in this work: caves and true overhangs as terrain (see T2),
water that flows, an endless world, an editor.

## II. Decisions proposed

- **T1. The ground is a height field.** One height for every point
  of the ground plane, computed from the seed and the position.
- **T2. A second level comes from placed meshes**, not from the
  ground: arches, bridges, ledges, cliff pieces, boulders one can
  stand on. Stacked height layers and voxel terrain are not planned.
- **T3. A chunk depends on the seed, its own position and the
  layers below it (III), never on a neighbouring chunk's result.**
  So chunks are made in any order, off the frame, and one chunk is
  rebuilt alone after an edit.
- **T4. A finite region first**: 8 by 8 chunks of 32 units (256 by
  256 units; the clearing is about 64). Chunk keys are two signed
  integers, so a larger or endless world stays open.
- **T5. Generation is layers** (III). Each layer is a small pure
  function with a few named numbers; the picture tool can show each
  layer alone.
- **T6. Intent is data.** Where the forest is, where a fence or a
  hedge runs, is a mask or a stroke. A generator fills it in.
  Whether the mask came from another generator, from a file drawn by
  hand, or later from a player's brush makes no difference to the
  layer that reads it.
- **T8. Biomes are a switch over recipes** (Fran 2026-12-19: "a
  kind of macro 'switch statement' ... biomes and the sort of micro
  biomes with biome that affect generation within a region"). A
  *recipe* is a named set: the numbers of every layer, which layers
  run, which things grow and by what rules, the ground colours. Two
  levels pick a recipe:
  - the **biome** of a region (pine highland, marsh, dry scrub, ...)
    picks the recipe for the whole region;
  - a **micro-biome** is an area inside the region (a bog in the
    forest, a burnt patch, a meadow, a boulder field) that swaps or
    adjusts part of the recipe there. A micro-biome is an intent
    mask (III layer 3), so it can be generated or painted (T6).
  Where two recipes meet, *heights* are mixed by the masks' weights,
  so the ground never tears; *things* switch by the stronger mask,
  with the border made ragged by noise.
- **T7. The look is low-poly**: flat-shaded ground coloured by
  height and slope, no terrain textures at first. (Open: VIII.1.)

## III. The model

**Region.** A seed, a size, and a list of layers.

**Layers, in order.** Each reads only layers above it in this list.
Before them comes the *biome* (T8): it picks the recipe all layers
read their numbers from.

1. *Shape* (coarse): where the land is high or low over the whole
   region, where water is. Broad noise now; later also strokes
   ("a ridge here", "a valley here").
2. *Height*: the shape plus detail: hills, ridges, terraces and
   plateaus, flattened places. Gives `height(x, z)`.
3. *Intent masks*: named areas over the region at coarse
   resolution: `forest`, `meadow`, `rock field`, and whatever is
   added, micro-biomes among them (T8). Generated from height, slope and noise by default;
   paintable (T6).
4. *Strokes*: lines with a kind and a width: `path`, `fence`,
   `hedge`, `wall`, `stream`. A path may also press itself into the
   height (a flattened band), which is why strokes are known before
   the final height in that band is taken.
5. *Things*: what each mask and stroke becomes in a chunk: trees in
   a forest by spacing and slope rules; fence posts and rails along
   a fence stroke; hedge segments along a hedge; boulders in a rock
   field. Each generator is seeded per chunk and per kind.

**A brush**, in Fran's sense, is an edit to layer 3 or 4: paint
"forest" over an area, draw a "hedge" line. The edit marks the
chunks it touches; those chunks regenerate their things (and their
ground, if the stroke changes height). This is the same path a
player's base-building edit will take.

**Chunk.** A square of the ground plane. Holds what is derived for
that square: the ground mesh, the list of placed things, walking
data, bounds for culling, and later the trace grid for bounced
light. Each has a version; an edit raises it and the derived data is
rebuilt.

**Things that cross chunks** (a fence, a stream, a large rock) are
decided at region level (layers 1 to 4), and each chunk reads its
part. A placed thing belongs to the chunk holding its origin; its
bounds may reach into neighbours, and culling uses the bounds.

## IV. How it meets the GPU rules

- Rule 8 (preparation during play): a chunk's ground mesh is the
  first geometry made at run time. It goes through the same
  preparation path as a model, off the frame; a chunk may be "not
  ready yet".
- Rule 9 (nothing assumes a static level): by T3 and the chunk
  versions.
- Rule 10 (materials are data): ground uses one fixed pipeline;
  colour comes from vertex data.

## V. What it drags in

- **Walking on heights.** The character's height comes from the
  ground; a slope limit; solid things block. The walk map today is
  flat cells of 0.25 units read from the level's GLB
  (include/mundus_locus.h); it becomes per-chunk data.
- **Shadows.** One shadow map covers the clearing today. It must
  follow the eye, and later be split by distance.
- **Culling.** Per chunk, for the scene and shadow passes.
- **Seams.** Neighbouring chunks share their edge samples because
  both ask the same function; lighting at an edge needs one more
  row, also from the function. Drawing far chunks at lower detail
  would bring cracks at borders: not planned yet.
- **The existing level format.** `<res>` and `<sparsio>` of a level
  sheet place things on a GLB ground. Whether a terrain region is a
  new kind of level sheet or a new thing beside it is open (VIII.4).

## VI. Sequence proposed

1. **Height, in pictures.** The height function and a tool that
   writes a top-down picture of a region. Iterate with Fran until
   the land has the right character.
2. **Recipes.** The numbers move out of the code into a recipe;
   two or three biomes exist as recipes and a region picks one. One
   micro-biome as a mask that adjusts the recipe locally.
2b. **Masks, strokes and things, in pictures.** Forest and rock
   masks, a path, a fence or hedge stroke, drawn as marks on the
   same picture. Iterate again. A mask read from a hand-drawn
   picture file is the first "brush".
3. **One chunk in 3D.** Ground mesh for a chunk through the
   renderer, in the walker, with the free eye. Flat-shaded, coloured
   by height and slope.
4. **Walking on it.** Height under the character, slope limit.
5. **Things in 3D.** Trees and rocks from layer 5 as instances of
   existing `plastica` props.
6. **The region: chunks.** All 64 chunks, built off the frame,
   culled per chunk, shadow map following the eye. An edit (a key
   that paints or erases forest under the character) rebuilds only
   the touched chunks. This is GPU step 8.
7. **Second level.** Arches, ledges and cliff pieces as placed
   meshes one can walk on.

Steps 1 and 2 need no graphics card and run on every machine.

## VII. The picture loop

`bin/terrenum -semen N -imago VIA -obliquus` writes a three-quarter
view from above instead: the ground cut into flat faces, trees as
cones, rocks, and figures 1.7 units tall for scale (`-cx -cz` what
to look at, `-spatium` how wide, `-gyrus`, `-declinatio`). It is a
small picture-maker inside the tool, not the game's renderer: no
shadows, no perspective.

`bin/terrenum -semen N -imago VIA` writes one PNG. The picture is
the region from above, north up: colour by height and slope with
hill shading, contour lines, chunk borders, and marks for things.
Flags pick the seed, the region size, the picture size and a single
layer to look at alone.

Each round: pictures for a few seeds go to Fran; Fran says what is
wrong or wanted; the layer numbers or the layers change; the round
is noted in `lib/terrenum.worklog.md` with the seeds used, so a
liked result can be found again.

Until the picture loop settles, the generator's numbers are
expected to change freely, and the library has no promise of
stable output for a given seed. When Fran likes a result, a test
pins it (a checksum of sampled heights and of the thing list for a
few seeds).

## VIII. Open questions for Fran

1. **Flat-shaded facets or smooth ground?**
2. **How designed should it feel?** Noise alone gives land without
   places. Candidates: a start clearing always present; one or two
   landmarks per region placed first, with paths between them.
3. **Scale.** How tall is a hill next to the character (about 1.7
   units)? How far should one walk between things worth seeing?
4. **Is a terrain region a level sheet** (so doorways, named props
   and scatters carry over) **or a new kind of place?**
5. **Water:** ponds as flat blue ground at a fixed level are cheap.
   Wanted at all?

## VIII-b. Cliff bands BUILT (2026-12-22)

Fran: "maybe we should just focus on cliff bands as a capability that
will be useful whatever we try to do next"; "could we aim for at
least some cliffs that are about 4-5 the height of these ones".

Built: steps in the ground height from a separate noise field per
kind (`TerrenumRupes`), two kinds in the pine biome (low: 6 units;
tall: three 9-unit steps with narrow ledges, up to 27 units), bands
that fade into ramps along their length, steep faces drawn as rock
with the projected granite tile, steep faces climbable, nothing
scattered on them. Details and numbers: lib/terrenum.worklog.md.

Departures and choices that are Claude's, not Fran's: every number;
a hard one-face-wide step instead of a sloped wall; three steps for
the tall kind instead of one wall.

Not built: overhangs, weathering and snow on terrain cliffs, cliffs
kept out of lakes, boulders and outcrop set pieces placed by the
terrain generator.

## IX. Not verified

- No terrain has been drawn in 3D; mesh size, frame cost and the
  look of flat shading on this ground are guesses.
- The height function uses floating point. The same seed may give
  heights that differ in the last bits between compilers and
  machines. Thing placement compares such numbers with thresholds,
  so a thing at an exact threshold could exist on one machine and
  not on another. Not measured. It matters only if two machines must
  agree on a world (saved worlds moved between machines, or play
  together).
- Chunk size 32 and region size 256 are first guesses.
- Whether `plastica` props can be drawn as hundreds of instances
  without changes has not been checked.
- How the existing walk map code would be split per chunk has not
  been read in detail.
