# Granite family: plan

**Status: APPROVED 2026-12-21 (Fran: "yes, that sounds great", then
the answers at the end). Step 1 BUILT 12-21 (family type, section 2
parameters, derived rates 2.4, panel groups, three named granites as
favourites); see lib/genitor.worklog.md. Step 2 BUILT 12-21 (surface as
a layer stack on a 2D tile at true scale, on the block and in the
picture tool); see lib/granitum_superficies.worklog.md - the field is
NOT yet 3D. Step 3 FIRST HALF BUILT 12-21 (joint parameters 3.1 in
the family, joint grid, boulder generator `saxum` with face count,
roundness, burial, size; favourites shared by the family); see
lib/granitum_iuncturae.worklog.md. SHAPE PASS BUILT 12-21 (Fran's
list of boulder ideas: skewed and unequal cuts, rounding by
exposure, late breaks and edge chips that stay sharp, tilt; a
"potato" measure in the tests); same worklog. Step 3 SECOND HALF BUILT 12-21 (3D
mineral field `granitum_campus`, baked into one texture atlas per
boulder at its place in the rock, so grain runs across edges and into
the neighbouring boulder; parameter `tabula` picks the atlas size);
see lib/granitum_campus.worklog.md. The texture items of Fran's list
(4.x relief, 6.x weathering masks, cracks in the maps) are NOT built.
Steps 4 onward not built.**


The model is `project-specs/granitum-spec.md` (Fran's document,
saved verbatim; section numbers below, such as 2.3.1, are its IDs).
This plan says how that model lands in the code we have: the
generator projects (`include/genitor.h`, `genitores/`), the material
maps (`project-specs/materiae-spec.md`) and the terrain
(`include/terrenum.h`).

Direction (Fran, 12-21): thorough, naturalistic asset generation,
even where the geometry stays low-poly; work one rock family at a
time; rocks are props and also cliffs, ground and climbable surfaces;
use reference photographs.

## What exists and where it falls short

- **Generators.** One generator owns up to 32 parameters and returns
  one model. The granite model has about 150 parameters shared by
  five tiers. A generator that owns its parameters cannot express
  "the boulder is a piece of the cliff" (1.4).
- **Stone texture** (`textura_genita`, built in materials step 3). A
  repeating 2D tile seeded per object. Useful plumbing (integer
  arithmetic, picture tool, maps in the renderer). Wrong for granite:
  it draws cracks inside the tile, and it is not in world space, so a
  boulder's grain cannot continue the cliff's (14.2.3).
- **Terrain.** A height field from a seed with biome recipes. No rock
  bodies, no joints, no overhangs.
- **Panel.** One flat list of a generator's parameters. Favourites
  save one generator's values.

## Decisions proposed

**D1. A family is a parameter set, not a generator.**
New type: a *family* (`familia`) declares the shared parameters with
the spec's IDs, grouped by section. Granite is the first family.
Generators belong to a family and read its set; a generator may add a
few parameters of its own (size of this boulder, which preset view).
Presets (section 13) and favourites save the family set, so one
favourite describes the rock for every tier.

**D2. Free and derived parameters are separate in code.**
Free parameters are stored and shown in the panel. Derived ones
(2.4, 3.3, 5.8) are computed by one function per family and shown
read-only. The gating rules (section 12) are a second function:
given a set, it returns the corrected set and a list of what it
changed and why, so the panel can say "polish removed: no ice in the
history" instead of silently drawing something else.

**D3. Shared fields are functions of world position.**
Joint field, inclusion field, mineral field (14.2) are pure functions
`(family set, seed, x, y, z) -> value`, in integer fixed point like
`textura_genita`, so every machine and every tier gets the same
answer. A prop records the world position it was cut from (14.3.2).

**D4. Surface maps are baked per object from the 3D fields.**
The renderer samples 2D maps. So for each model we bake colour,
normal and physical maps by evaluating the mineral field at each
texel's 3D position. Small props get their own small maps; a cliff
gets a tile baked over a flat patch of the field plus large-scale
variation in vertex colour. Sampling the 3D field in the shader
(no baking, no repetition) is the better end state and is noted as a
later step; it needs the field written in the shader language too.

**D5. Units.** The spec is in feet. A character is 2 world units
tall, and Fran (12-21) expects most characters to be about 3 to 4
feet tall in the long run. DECIDED: **1 world unit = 2 feet** (a
4 ft character). Family parameters are stored in the spec's units;
one conversion constant, so the scale can move later.

**D6. History is a list, kept small.** A family set holds up to four
stages (5.6.1). The panel edits them as four fixed slots; the
accumulated dials (5.8) are derived. For the first steps only the
accumulated dials are read, so the stage list can arrive after the
surface and boulder tiers work.

**D7. Panel gains groups.** The panel shows the family's groups as a
first level (rock body, fractures, history, surface, growth), then
the parameters of one group. Enumerated parameters (feldspar hue:
white, cream, salmon, pink, brick red) show their names, not numbers.

**D8. Reference photographs.** `genitores/granitum/exempla/` holds
photographs, named by preset (13.1.1 Franconia Notch and so on).
They stay out of the repository unless Fran says a picture may be
committed. Each preset gets a comparison sheet: photograph beside our
render of that preset, written by the picture tool.

**D10. A surface is a stack of layers** (Fran 12-21: "composite
textures that are kind of blending/layering of generated textures on
different scales"). The surface generator is not one recipe but an
ordered list of layers, each with its own scale and a blend mask:
base minerals (fine), large crystals, large-scale tone variation (a
much bigger period, which is also what hides tile repetition on a
cliff), then weathering, staining and growth layers driven by the
masks of section 10. Each layer writes colour, height and roughness;
the stack blends them and the normal map is taken from the blended
height at the end. Layers are reusable across families (lichen on
granite and on a later rock is the same layer).

**D9. Generic stone stays.** `lapis` remains as a plain placeholder
material; it is not grown into granite.

## Steps

Each step ends with pictures for Fran and, where a preset applies,
a comparison with a reference photograph.

1. **Family set and panel groups.** The `familia` type; granite's
   parameters for section 2 (rock body) declared with IDs, ranges and
   defaults; derived rates 2.4; favourites and recipe sheets save a
   family set; panel shows groups and enumerations. No new pictures
   yet beyond the panel.
   Done when: a granite project appears in the project list, its
   panel shows the rock-body group, a favourite round-trips.

2. **Granite surface (section 2, tier 1.3.5).** Mineral field in 3D:
   grains of quartz, two feldspars and dark minerals in the given
   fractions, grain size and uniformity, large crystals with size and
   alignment, rimmed feldspars. Built as the first layers of the
   stack of D10 (minerals, large crystals, large-scale tone). Baked to colour, normal (grain
   relief) and physical maps (quartz glassy, feldspar matte, mica
   glint). Presets 2.6: Barre, Conway, Kinsman.
   Done when: the three named granites are told apart at a glance on
   the cliff-wall preview, close up and from a distance.

3. **Joint field and boulders (sections 3.1, 9.1 to 9.3).** Two or
   three joint sets with strike, dip, spacing, variance. A boulder is
   one joint-grid cell: proportions from the spacings, face count,
   roundness from the rounding dial, burial depth; texture taken from
   its source position. Size classes from cobble to large block.
   Done when: a scatter of boulders shows angular and rounded
   extremes, and a boulder cut next to another continues its grain.

4. **Block-branch outcrops (7.2, parts of 8.2 and 8.3).** A stack of
   joint-grid cells with rounding, stripping and collapse: castle,
   tor, boulder pile (7.2.7). Real 3D meshes with clefts and
   overhangs; toppled blocks around the base (9.4.11). The walking
   rules need a way to ask a mesh for ground height and walls; that
   interface is designed in this step because climbing will use it.
   Done when: the three forms of 7.2.7 come from the same joints by
   changing two dials, and a character can walk up to and around
   them without passing through.

   **First part BUILT 12-21** (generator `scopulus`,
   `lib/genitor_scopulus.c`): a pile of joint cells, columns worn
   down from the rim (steps and ledges), every cell a rounded block
   from the boulder machinery with its own baked atlas, grain
   continuous through the pile. NOT built: overhangs and clefts
   (columns only lose cells from the top), toppled blocks around
   the base, the tor and boulder-pile forms, collision with the
   mesh (the walker still treats it as one circle), climbing.

   **Volume version BUILT 12-22, shape only** (generator `cautes`,
   `lib/genitor_cautes.c` over `lib/solidum.c`): the same cells and
   columns merged in a distance grid, with fallen-out face blocks,
   debris at the foot, joints opened as cracks, weathering, fresh
   breaks, and ONE mesh extracted. Flat colour, no texture: the
   surface is the projected material of
   `project-specs/materia-proiecta-spec.md` (approved by Fran
   12-22, not built). NOT built: sharp breaks, per-vertex exposure,
   collision and climbing that read the volume.

5. **Surface weathering and growth masks (sections 10, 11).** Surface
   age, moisture, exposure, shelter computed on the finished mesh;
   fresh scars, rust at joints, dark water streaks, lichen types by
   climate. Gating rules for these (12.2, 12.4).

6. **History stages and sheeting (5.5, 5.6, 3.2, 6.6).** The stage
   list, peel operator, slabs, scars and steps (8.1); dome branch
   (7.1) as an outcrop-scale form.

7. **Landform tier into the terrain (14.1.1).** Spacing field (3.5)
   chooses the branch per region; the terrain generator places domes,
   block outcrops and pinnacles and asks the same fields. Ice-carved
   forms (7.4) and inclusions (section 4) follow.

Steps 1 to 4 are the first arc. After step 4 we decide whether to
continue down this list or start a second family (a layered rock,
14.5.1) to find out what the family type must share.

## Answers (Fran, 12-21)

- **Scale.** "that sounds like a reasonable scale, although a lot
  our characters so far are probably more on the order of 3-4 feet
  tall give or take long term" - so 1 unit = 2 feet, see D5.
- **Order.** "we can do surface or shapes first, whichever you think
  is most appropriate" - surface first, as the steps stand: it is the
  smallest piece and the easiest to check against photographs.
- **Photographs.** Claude searches for reference pictures per preset;
  they stay out of the repository (D8).
- **Baked maps first** (D4): not objected to; stands.
