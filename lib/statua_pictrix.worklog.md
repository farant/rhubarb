# statua_pictrix worklog

## 2026-12-18 - born: our models on the graphics card (GPU spec step 3)

Fran: "yes, that sounds great lets go ahead" (step 3 of
project-specs/pictura-gpu-spec.md). This library is the scene layer
between the game and `pictrix`: it takes the SAME input the CPU
painter takes (a list of `StatuaLocata` and a `StatuaOculus`) and
turns it into draw records. It contains no Direct3D; it only calls
the pictrix interface, so it compiles everywhere and does nothing
where pictrix refuses to exist.

Goal of the step: the same picture as `statua_scaenam_pingere_oculo`,
unlit in the new sense (the old flat shade only), so any difference
is a bug. Realistic lighting is step 4.

What it matches from the CPU painter, on purpose:
- eye matrix and light direction come from statua_pictura
  (`statua_oculi_matrix`, `statua_oculi_lux`), not a second copy;
- flat shade 0.35 + 0.65 * max(cos, 0) from the geometric normal.
  The shader gets the normal from screen derivatives of the eye-space
  position, so vertices carry only position and texture coordinate
  (20 bytes);
- nearest texel, wrap/mirror/clamp per material done in the shader
  (one sampler for everything, rule 10: materials are data);
- alpha cut-out, two-sided materials, emissive = unshaded;
- the same sphere test per part (`statua_sphaera_extra_visum`), so
  the "skipped" count equals the CPU painter's.

Preparation (rule 8): `statua_pictrix_parare` uploads geometry and
textures. Both are shared by a content key (two hashes plus sizes)
with reference counts, so the same model loaded twice costs one copy
and `dimittere` frees only what nobody else holds. A model that was
not prepared is skipped and counted (`imparatae`), never drawn wrong.
Preparation is synchronous for now; the "not ready yet" answer exists
in the interface so that can change without touching callers.

A mirrored node matrix (negative determinant) flips the winding; the
part then uses a second pipeline that culls the other face.

Depth compare in pictrix changed from "greater or equal" to
"greater": with equal depth the FIRST record now wins, as in the CPU
painter. A test with coplanar rectangles holds it.

Measured against the CPU picture (software device, 160 x 96, a pixel
counts as different above 2/255 in any channel): flat quads 0-3 of
about 1000-1700 covered pixels; a textured quad 6-16 of 3916; the
rock golem 25-40 of about 1500; the mushroom 20-27 of about 2200.
The differences sit on silhouette and texel edges (the two
rasterisers round differently). Thresholds in the test: 1/40 for
quads, 1/20 textured, 1/10 for models.

Measured in the game (this PC, real clearing, free view): 632-633
records drawn per frame, 968 parts skipped by the sphere test, card
time 1.0 ms in a 1920 x 1080 window and 1.25 ms full screen at
3840 x 2160. The CPU painter needed about 20 ms for a 480 x 264
picture of the same view.

NOT done, and the spec said it: instancing of repeated props. Every
part is its own record with its own parameter block. At 633 records
the program's side costs about 1.7 ms per frame, so nothing forced
it yet; it belongs with sorting in step 4. Also not done: mip chains
(textures are point-sampled like the CPU painter), preparation spread
over frames, anything on the Mac (pictrix has no body there).

## 2026-12-18 - step 4: instancing, and the lit path

### Records are now sorted and grouped

Visible parts are collected with a key (cull mode, model, part),
sorted, and every run of equal keys becomes ONE record with an
instance count. The node-to-eye matrix moved from the per-record
parameter block into a per-instance vertex attribute (64 bytes,
one dynamic buffer written once per frame); the projection moved to
the frame block. Both paths (flat and lit) share this code, so the
CPU-comparison tests cover it.

`StatuaPictrixNumeri`: `pictiones` still counts visible parts;
`coacervatae` is new and counts the records after grouping; `pictae`
now counts records the card drew (compare it with `coacervatae`).

What it bought in the real clearing: almost nothing. About 597
visible parts became about 525 records. The level arrives as ONE
model with about 1,580 parts, each prop baked in as its own geometry,
so there is nothing equal to group. Instancing will pay when the
extracted scene keeps props as separate placed models (spec step 8,
chunks, or a change in mundus), not before. The machinery is in and
tested with repeated models.

The sort is by state only, not by depth. Opaque geometry with a depth
buffer does not need it; front-to-back within a state would save
overdraw and is not done.

### The lit path

`statua_pictrix_scaenam_pingere` runs three passes on a
pictrix_ordo frame plan:

- `caelum`: sky gradient by view ray, sun disc and glow, into the
  float target `lux`. It runs FIRST and the scene draws over it. That
  costs one cheap full-screen pass of overdraw and avoids a
  depth-tested sky.
- `scaena`: the instanced records with the lit shader into `lux` and
  `profunditas`.
- `tonus`: `lux` to the window: exposure, an ACES-like curve
  (Narkowicz's fit), then linear to screen colours.

Lighting, all in linear light: albedo x (sun x cos + hemisphere
ambient). The ambient blends a ground colour and a sky colour by how
far the face normal points up. The normal is the flat face normal
from screen-space derivatives, as before. No specular term: our
models carry no roughness. No shadows: step 5. Emissive materials
are not lit; they output albedo x `emissio`.

Texture colours are converted from screen colours to linear IN THE
SHADER, after sampling. That is only exact because sampling is
nearest-texel. The day textures are filtered they must become sRGB
textures so the card converts before filtering.

The default light (`statua_pictrix_lux_ordinaria`) was tuned by eye
on one view of the clearing, on a screenshot, not on the television:
sun 2.6 / 2.45 / 2.15, exposure 0.45. The first values (sun 3.0,
exposure 0.7) washed the grass and stone out.

### Tests

The spec said lit passes get stored reference pictures. I did NOT do
that. The lit tests compute what a pixel must be from the formula
(light 1.0 -> 232, 0.5 -> 206 after the curve; 255 and 188 without
it) and check properties: sun angle, light from behind, linear
albedo, texture decoding, exposure, emissive, sky above/below the
horizon, the sun disc where the eye looks at it, each pass switched
off, each target shown. Reason: a stored picture of a 3-term
formula would only pin the tuning numbers, and those will move.
Stored pictures make more sense from step 5 on (shadow edges).

### Measured (this PC, real clearing, free view, 1920 x 1080 window)

Card time for the three passes together 1.4 - 2.3 ms across three
runs (sky 0.34-0.58, scene 0.54-0.94, tonemap 0.49-0.79); the flat
path was 1.0-1.5 ms in step 3. The spread between runs is larger
than the difference between passes, so read these as "about 2 ms",
not as a ranking. Whole frame 3.4-3.5 ms without waiting for the
display.

## 2026-12-18 - step 5: sun shadows and fog

Two new passes in the lit path. Order is now `umbrae`, `caelum`,
`scaena`, `nebula`, `tonus`. Each switches off alone.

### Shadows

One shadow map, 2048 x 2048, depth only, drawn from the sun with an
orthographic box. No cascades. The box is a square of side
2 x `umbrarum_distantia`, centred half that distance ahead of the
eye (on the ground plane of the eye's heading), extended two radii
toward the sun so tall things behind the camera still cast. The
centre is snapped to whole map texels in light space, so the shadow
edge does not crawl when the eye moves; it still changes when the
eye TURNS, because the centre moves with the heading.

Casters are a SECOND collection, against the light box, not the
eye's frustum. A tree behind the camera must cast into view; the
first version of this in my head reused the visible list and that
would have been wrong. Cost: the clearing draws about 1,560 caster
parts per frame against about 790 visible ones, because the box
covers most of the level. The sphere-against-box test is
conservative (a big ground quad counts as soon as its sphere
touches the box).

Emissive materials cast nothing (a lamp's glass would shadow its
own light later). Alpha cut-out casts with holes: the depth-only
pass runs a pixel shader that only clips, through pipelines flagged
`sine_colore` in pictrix.

Receiver: offset along the normal by 0.75 to 2.5 map texels (more
at a grazing sun), plus a constant depth bias, then 16 taps read
with Load and weighted as a bilinear 3 x 3 (no comparison sampler
yet) for a soft edge. Outside the box the sun is simply
unshadowed, with a fade over the last tenth so the edge of the
shadow area is not a line. Shadow removes the SUN term only; sky and ground light stay,
which is why shadows are not black.

A switched-off shadow pass needs no special case: the plan clears a
target nobody wrote, and an empty map (depth 0 = far) shadows
nothing.

Not built: cascades; shadows from anything but the sun; a
comparison sampler; any stabilising under rotation; shadow distance
chosen from the scene instead of a constant (36).

### Fog

A full-screen triangle after the scene, alpha-blended into the lit
target, reading scene depth. Exponential in distance with a falloff
in height, integrated in closed form along the ray, so looking down
into a pit and looking across the level both come out right. Sky
pixels (depth 0) are left alone; the sky gradient already is the
far colour. Density 0 skips the pass.

This is absorption toward one colour. It is NOT in-scattering from
the sun and has nothing to do with god rays; those need the shadow
map marched along the view ray and are a later pass.

### Tuned by eye, once

Default density started at 0.012 and washed out walls 20 units
away; 0.005 keeps mid-distance contrast and still softens the far
trees. Judged on screenshots of the clearing on this PC's monitor,
not on the television.

### Tests

Still computed values and properties, no stored pictures: shadow
where the geometry says, none beside it, no self-shadow on the
lit side, ambient remains in shadow, pass off, caster outside the
eye's view, cut-out, emissive, outside the box, unlit eye, the map
shown; fog at a known optical depth (half coverage -> 165), sky
untouched, nearer less, oblique ray more, height falloff both
ways, eye above the layer, pass off.

### Measured (this PC, real clearing, free view, 1920 x 1080 window)

Card time for the five passes 1.85 - 2.15 ms in two runs (shadows
0.44, sky 0.11-0.19, scene 0.80-0.92, fog 0.15-0.19, tonemap
0.35-0.41). Whole frame about 3.7 ms without waiting for the
display. Step 4 was 1.4 - 2.3 ms for three passes, so the two new
passes sit inside the run-to-run spread.

## 2026-12-19 — shaders come from the shader language (umbrator step 5)

The six scene shaders (planus, umbrosus, lucidus, caelum, nebula,
tonus) are no longer strings in this file. Their sources are
`lib/umbratores/*.umbrator` (eight files: the six plus the shared
`communis` and `triangulum`), and
`include/statua_pictrix_umbratores.h` +
`lib/statua_pictrix_umbratores.c` are GENERATED from them by
`./tools/umbratores_generare.sh` (build action `umbratores_statuae`,
under the generata gate: the committed files must equal the
generator's output byte for byte; checked on the Mac and on Windows,
same bytes).

- The five hand-kept block structs are gone too; `TruncusQuadri`,
  `Propria`, `PropriaCaeli`, `PropriaNebulae`, `PropriaToni` are now
  typedefs of the generated structs, so the C layout and the shader
  layout can not drift apart. What each member carries is written in
  the `.umbrator` source.
- To change a shader: edit the `.umbrator` file, run
  `./tools/umbratores_generare.sh` (Windows:
  `UMBRATOR_BIN=bin/umbrator.exe ./tools/umbratores_generare.sh`
  after `./tools/windows/instrumentum_struere.sh umbrator`), commit
  source and generated files together.
- The generated header also carries entry names and resource masks
  per shader; this file does not use them yet (pictrix takes the
  fixed entry names "vertices" and "pixela").
- Differences in the emitted HLSL against the old strings, none of
  them visible: blocks are a struct inside the cbuffer
  (`quadrum.lux`, not `lux`); `clip(x)` became `if (x < 0.0)
  discard;`; loop counters are declared at the top of the function;
  varyings are `TEXCOORDn` instead of `POSITION`/`TEXCOORD`; the
  vertex index goes through `(int)`.
- Evidence that nothing changed: the card suites
  (probatio_statua_pictrix, probatio_pictrix, probatio_pictrix_ordo,
  probatio_ambulator) pass unchanged, and one free-view frame of the
  real clearing was looked at (shadows, fog, sky, tonemap all there,
  debug layer 0 warnings, 0 errors). NOT done: a pixel-exact
  comparison of a whole frame before and after (the walker's
  `-imago` saves the CPU picture, and the card frames saved in step
  5 were another size).
- Still hand-written HLSL elsewhere: the overlay in
  `lib/pictrix_ordo.c`, the demo in `tools/pictrix_specimen.c`, the
  backend's own blit in `lib/pictrix_windows.c`, and test shaders.

## 2026-12-19 — the lit-test gaps the shader breakages found, closed

Breaking the shader sources (step 5 of the shader language) showed
four wrong values that `probatio_statua_pictrix` let pass. Three
were real gaps and now have a step each; a fifth turned up while
closing them:

- dark end of the texture colour conversion (`c / 12.92`): a
  texture of octet 10 under a hundredfold sun, expected 177.
- the sky gradient's exponent 0.45: eye pitched 30 degrees up,
  zenith 1, horizon 0, centre pixel expected 223.
- the fog's clamp on the density exponent: eye 10 above the fog
  level with density (ln 2 / 4) * e^10, expected the same half
  cover as even fog.
- (new) the fog's second clamp, on the path exponent: eye 10 above
  a face lying flat, looking straight down, expected 206.

Each was shown red by re-applying its breakage (10.0 for 12.92,
0.9 for 0.45, +-3 for +-30 in either clamp).

The fourth "gap" was misnamed. The breakage replaced the sky colour
in the fallback for a normal of length zero (`m <= 0.0`), not in
the ambient blend; swapping sky and ground in the blend itself was
already caught (the face lying flat). The fallback can not be
reached by a rasterised triangle as far as I can see, so it stays
without a test.

## 2026-12-19 - water pass (aqua)

Water is a full-screen pass between the scene and the fog, not
geometry: the shader (lib/umbratores/aqua.umbrator) intersects each
view ray with ONE horizontal plane (StatuaPictrixLux.aquae_altitudo)
and paints where that hit is nearer than the scene depth. This gives
depth below the surface for free (scene depth minus hit distance), so
shallow water is clear and tinted, deep water opaque; a soft edge and
a foam band sit where depth goes to zero. Reflection is the same sky
gradient the sky pass uses, mixed in by Fresnel, with the disc as a
glint. Four sine waves tilt the normal (lux.tempus moves them), damped
with distance so they do not sparkle.

Why a screen pass and not a water mesh: the ordo cannot read the depth
target and depth-test against it in one pass, and endless terrain
would otherwise need a transparent plane per chunk sorted after the
solids. Cost measured in the walker: about 0.05 ms.

Limits, all deliberate for this stage:
- one water level for the whole picture; the eye must be above it
  (below: nothing is painted);
- water needs scene depth behind it: over empty sky nothing is drawn
  (terrain always has ground under water);
- no refraction, no real reflections of trees or hills, no shadows on
  the water, the surface itself does not move (only its normal);
- the fog pass still uses the depth of the lake BED, so distant water
  gets slightly more fog than its surface should;
- the plain and dithered renderers know nothing of it. Generated
  terrain in the walker drops its water plane
  (TerrenumRegio.sine_plano_aquae), so those two show dry lake beds.

Shader language gained sinus and cosinus (22 built-ins); a variable
called cosinus in lucidus.umbrator was renamed incidentia.

## 2026-12-21 - physical materials, step 1 (numbers)

Spec: project-specs/materiae-spec.md (Fran approved the plan 12-21).

- `StatuaMateria` gains `nitor` (= 1 - roughness) and `metallum`.
  Stored as SHINE so a zeroed material is matte and not metal: every
  site that creates a material memsets it, and a forgotten roughness
  of 0 would have been a mirror.
- GLB reader: `roughnessFactor`, `metallicFactor`, clamped to 0..1.
  ABSENT metal reads as 0 (the format says 1): a material with no
  pbr block at all would otherwise be dark metal. The writer already
  wrote both factors as constants (0 and 1); it now writes the real
  values and refuses out-of-range ones.
- `Propria.varia` z = nitor, w = metallum (both were free; no block
  layout change). `Quadrum.sol.w` = strength of specular light, from
  the new `StatuaPictrixLux.nitor` (ordinaria: 1).
- `lucidus.umbrator` `physica()`: Cook-Torrance (GGX, Smith-Schlick,
  Schlick Fresnel), eye space, flat normal. `directa` is irradiance
  (diffuse has no 1/pi), so the specular term is multiplied by pi,
  which cancels the pi in GGX. Roughness clamped to 0.08 and the
  GGX x visibility product to 24: the sun is a point here and a flat
  facet has one normal, so an unclamped mirror flashes whole facets.
  Fill light: Fresnel-weighted sky/ground blend along the REFLECTED
  view direction (no sky cube yet).
- With strength 0 the shader returns the old expression before
  calling `physica` at all. The mutation "ignore the switch" is NOT
  caught by any test and cannot be: at strength 0 `physica` reduces
  to the same value. The branch is kept for cost and for bit-exact
  old pictures.
- Test section `materia`: every expected light value is computed by
  hand for the head-on case (normal = view = light = half vector) and
  compared against a matte reference render of that exact light, so
  the tone curve drops out. Values seen: matte 205 (old 206), glossy
  centre 240 / side 211, metal 115, black under sky 49.
- Walker: key `n` switches specular light off and on.
- Seen on screen (my own runs, 3 pm): effect is subtle on Fran's
  characters (one roughness number per part, no maps); mushroom cap
  and wizard hat get a sheen, the golem (roughness 1) is unchanged.
- Not done: maps (step 2), `plastica` props cannot set shine yet,
  the CPU dither renderer ignores the fields, water has its own
  lighting and is untouched.

## 2026-12-21 - physical materials, step 2 (maps)

- `StatuaMateria` gains `tabula_normalium`, `vis_normalium`,
  `tabula_physica`, `occlusio`. The two indices are texture index
  PLUS ONE so a zeroed material has no maps (`textura` keeps its old
  -1 convention; every creation site memsets, and a forgotten 0 would
  have meant "texture 0").
- GLB: `normalTexture` (+ `scale`), `metallicRoughnessTexture`
  (green roughness, blue metal), and `occlusionTexture` ONLY when it
  names that very texture (red). With a metal/roughness map an absent
  `metallicFactor` reads as 1 (the format's default), otherwise the
  blue channel would be multiplied away; without a map it stays 0
  (step 1 decision). A material with no colour texture takes its
  wrap flags from its first map.
- Maps go to texture slots 2 and 3, both through sampler slot 2:
  linear with mips (`pictrix_texturam_creare(..., gradus)` - first
  user of mips in the scene renderer), raw UVs, repeat if the
  material repeats on BOTH axes, else clamp. Mirrored repeat is not
  honoured for maps. A texture is created with mips if ANY material
  of its model uses it as a map (decided at `statua_pictrix_parare`).
- An empty slot is the backend's white texture: roughness and metal
  factors then apply unchanged, so no "has map" flag is needed for
  the physical map. The normal map does need one: `Propria.tabulae.x`
  (strength, 0 = none); `.y` is occlusion strength.
- Tangent frame from screen derivatives (`relevum` in
  lucidus.umbrator; the model carries no tangents). Schuler's
  cotangent frame drops the determinant, so its SIGN is lost; here
  the sign is recomputed from `n . (dp/dx x dp/dy)`, because `n` is
  flipped to face the viewer and the derivative handedness differs
  between backends. Green = up the image = decreasing v, so the
  bitangent is subtracted.
- Shadows are looked up with the FLAT normal (offset along a tilted
  normal would leak); sun and fill light use the relief normal.
  Occlusion dims fill light (diffuse and specular), never the sun.
- `StatuaPictrixLux.sine_tabulis` switches all maps off (CPU side:
  nothing bound, strengths zero). Walker key `m`.
- Tests (section `tabulae`): one-pixel maps so the value is the same
  everywhere and the light can be computed by hand; tilt toward
  image-up and toward +u, each lit from both sides; the supine quad
  seen from above checks the frame follows the face.
- Seen on screen: three test cubes (stone, polished, bronze) from a
  TEMPORARY generator, not committed: flat faces show raised studs,
  maps off gives plain boxes.
- Found on the way, NOT fixed: a model without animation cycles added
  as a CHARACTER to the volume makes the walker ignore `[`, `]` and
  Esc (arrows and tool-level keys still work).
- Not tested: mips and repeat (maps in tests are one pixel, UVs in
  0..1); Metal behaviour of the sign logic beyond the Mac suite run.

## 2026-12-22 - projected materials, step 1 (materia-proiecta-spec.md)

A material with `proiecta > 0` is read by position in the model
instead of by texture coordinates. What was not obvious:

- **A branch needs explicit derivatives.** `lege` (Sample) inside an
  `if` gets hoisted or flattened by the HLSL compiler, so every lit
  pixel would pay nine samples. The shader language gained
  `lege_derivatis(t, c, uv, d)` (SampleGrad / gradient2d); the
  derivatives of the model position are taken once outside all
  branches. The built-in table allows four arguments, so both
  derivatives ride in one f4 (xy along screen x, zw along y); the
  fourth argument's text is emitted twice, so keep it a plain variable.
- **Planes are skipped under weight 0.02.** With the eighth power on
  the face direction almost every pixel of a flat facet reads one
  plane: three samples, not nine.
- **v runs down on upright planes** (uv = (z, -y) and (x, -y)), so
  "green of the relief map = up" holds on walls as it does for mapped
  meshes. Relief reuses `relevum` with the projected derivatives, so
  no tangent data is needed.
- **Colour comes through the smooth sampler with mip levels** for a
  projected material (the renderer uploads its colour texture like a
  map). Ordinary materials still read the nearest texel at level 0.
  Side effect: the sRGB-to-linear conversion is applied after
  filtering, so it is slightly off between texels of very different
  brightness.
- **The model position is a new interpolated value** (`Vertex.situs`)
  in every scene shader, since they share one vertex stage.
- The ordinary three samples at the top of the pixel shader are still
  taken for projected materials (their results are discarded).

Not done: per-instance offset (two models continuing each other's
grain), overlays and weights (spec steps 2-4), the CPU painter, a
test of the physical map under projection, any measurement on Metal.

Deliberate breakages, step 1 (Windows): 25 planted, 22 caught (one
after an added assertion on the builder's repeat flags). NOT caught,
no test added: the physical map ignored under projection; the z plane
reading (x, z) instead of (x, -y) (the test texture has one row, so v
does not matter); the projected colour texture uploaded without mip
levels (quality only).

## 2026-12-22 - projected material, step 2: scale mixing

A wide unworn wall (genitores/cautes/mundi/murus.stml) seen from far
was one flat pale grey with step 1: the tile's mip levels average to
its mean, so "repetition" showed as no variation at all. Step 2 adds
`StatuaMateria.mixtio` (ratio of a second, larger reading of the same
colour texture; `propria.tabulae.w` in the shader). The larger reading
is one sample in the dominant plane, offset by (0.37, 0.61) so the two
scales never line up, mixed by `strepitus` (3D value noise, hash
without sine) of cell 0.5 x ratio tiles; tone is multiplied by
0.86 + 0.19 n1 + 0.09 n2 with cells of 1 and 0.31 x ratio tiles.
All inside the projected branch, derivatives explicit
(`lege_derivatis`), so no sampling-in-branch problem.

Test trap found: a model prepared (`statua_pictrix_parare`) BEFORE
`proiecta` is set has a colour texture with no mip levels, so fine
stripes alias instead of averaging. The mixing step of the test
therefore runs after the re-preparation, and asserts the unmixed fine
stripes are flat (this now catches "projected colour texture without
mips", uncaught in step 1).

Not done: relief and physical map at the larger scale; strengths as
material numbers; the noise differs in the last bits between GPUs
(float hash) - tests assert ranges, never exact pixels.

## 2026-12-22 - projected material step 3: weathering by vertex weights

`StatuaMateria.tempestas`; the per-material shader block grew a fourth
row (`tempestas`, x = strength). uv of a projected material carries
exposure (x) and streak (y).

Finding: the first strengths (shelter 0.55, streak x0.33 at 0.8 with a
soft threshold) measured only about 4% darker in the picture and read
as nothing, though a debug view of the weights showed them landing
correctly. Sharpening the threshold (x2.5), a second finer octave and
a darker stain made them read. Lesson: check a weight with a false
colour view before doubting the generator.

Test trap: the weights are vertex data, so a test must release and
prepare the model again after changing `coordinatae`.

Not done: a second texture layer (slots full), roughness/relief
change in stains, strengths as material numbers; CPU painter ignores
all of it.

## 2026-12-22 - snow as a frame-level term

Fran: seasons are coming, snow "some kind of calculation based on
angle of things ... and maybe a shader"; agreed to build it as a
world-wide shader term before any second texture layer.

`StatuaPictrixLux.nix` (0 .. 1, clamped) rides in `quadrum.caelum.w`
(was always 0): no block layout change. A material opts in with
`StatuaMateria.nivalis` (sent as `propria.tempestas.y`); the builder
sets it on every material it makes, the file reader only on
`extras.snow`, so uploaded characters stay bare. Shader: cover =
saturate((up-facing - lerp(1.2, 0.3, nix) + two octaves of noise) x 6),
times the exposure weight when the material is weathered; cover
blends colour to (0.84, 0.87, 0.93), flattens relief to the face
normal, sets roughness 0.92, metal 0.

Trap hit: `nix` was first added in the MIDDLE of StatuaPictrixLux;
`statua_pictrix_lux_ordinaria` is a positional initialiser, so `nitor`
silently became 0 (one test caught it). New fields go at the END.

Not done: snow has no thickness; nothing on the CPU painter; the
endless terrain walker does not set snow (preview worlds and -nix
only); no snow texture or sparkle; water does not freeze; the noise
is in model space, so scattered copies of one model share a pattern.

## 2026-12-22 (night) - crash after raising the model limit

Fran's walker crashed twice (access violation) "traveling through
blocks" with `-vestita`. Windows' crash record gave the same code
address in two builds; a linker map (`LINK=/MAP:...` in the
environment of tools/windows/instrumentum_struere.sh) put it 0x3e
bytes into `_pictionem_componere`.

Cause: earlier the same day I raised
`STATUA_PICTRIX_STATUAE_MAXIMAE` from 256 to 512, but the draw key
packed the model slot into EIGHT bits (2 face, 8 slot, 22 part).
A slot above 255 spilled into the face bits and was read back as
slot & 0xFF - another model, or an empty slot whose `statua` is
NIHIL. It needed more than 256 prepared models, which only happens
after travelling past many clad chunks; my 40-second standing runs
never got there.

Fix: key is now 2 face, 9 slot, 21 part, with named widths and a
compile-time check that the limit fits the slot bits. Test: models
prepared up to the limit, all but the last released, the last one
drawn (two draw calls, pixels painted).

Lesson: a limit raised by editing one number - look for where the
index is packed.

## 2026-12-22 (night) - memory leak: every prepared model left its vertex copy in the renderer's arena

Fran, after wandering the endless terrain for about 11 minutes: "can
you look at memory usage of walker right now". Measured on his
running walker: 1.0 GB in memory rising to 1.5 GB over four minutes
(2.0 GB committed), against about 410 MB for a fresh run standing
still.

Cause, found by reading: `_geometriam_tenere` builds the interleaved
vertex array "in temporary memory" and hands it to the backend, which
copies it. The temporary memory was the renderer's own long-lived
arena and was never given back, so each model prepared cost
vertices x 20 bytes for ever. In the endless world every ground chunk
and every rock cladding mesh is a new model. A second, small one:
each prepare allocated a fresh texture-index list for its slot.

Fix: `piscina_notare` before the vertex array, `piscina_reficere`
right after the backend has copied it (nothing else is allocated from
the arena in between). A slot keeps its texture-index list across
release and reuse (`Inscriptio.capacitas`).

Measured (Windows /O2, seed 7, -vestita, new walker option `-iter 20`:
the chunk centre travels east at 20 units a second with no keys; 170
seconds, about 3,400 units, 1,276 chunks built and 1,144 released):
- without the fix: 306 -> 918 MB in memory, 569 -> 1356 MB committed
- with the fix:    310 -> 522 MB in memory, 640 -> 866 MB committed
The fixed run still ends higher than it starts. Samples swing by
100 MB with what is in view, so one run does not say whether a
smaller leak remains. NOT settled.

Test: probatio_statua_pictrix prepares and releases one model 200
times and requires the arena's use to be unchanged. Two planted
breakages (no restore; slot list dropped on release) both caught.

## 2026-12-22 (late night) - the star field turns with the sun

Fran: "could we have the stars kind of moving with the sun so to
speak, like more 'realistically' with the night day stuff".

Stars were fixed to the world (the sky shader hashed the world view
ray). Now `StatuaPictrixLux.stellarum_axis` / `stellarum_gyrus` give
an axis in the world and an angle; the renderer builds the three rows
of the INVERSE rotation (`_gyrum_stellarum`) into the sky's uniform
record (`gyrus_x/y/z`) and the shader looks the star up at the turned
ray. No axis: identity, the picture is byte-identical to before. The
horizon fade still uses the world ray.

lib/diurnum.c fills the axis with the axis the sun already travels
around (east x the tilted path) and the same angle, so stars rise in
the east and set in the west with the sun and moon. The same stars
are up at the same hour every night: no sidereal drift, because the
cycle has no day count yet (add with the season cycle).

The angle wraps at 06:00 (from the end of the circle back to its
start); the picture is the same, and the day-cycle continuity test
now compares that one field as an angle.

Six planted breakages on Windows (three renderer, three day cycle).

## 2026-12-23 - depth blur with a tilt-shift mode (pass "acies")

Fran: "i'm curious how expensive / implementation works for something
like bokeh/tilt shift"; "i think those would be interesting to try
after the sheep"; "do you think it makes sense to maybe work on grass
and tilt shift / depth blur stuff next?".

One new full-screen pass between fog and tone, shader
lib/umbratores/acies.umbrator, writing a new RGBA16F target
"lux_hebes". It runs while the picture is still linear light, so
bright things spread properly. Settings live in StatuaPictrixLux
(acies_*); radius 0 (the default) means the pass draws nothing and the
tone pass reads the light target directly: picture identical to
before, cost zero. The tone pass now declares two inputs and picks one
per frame (`acies_picta`), so switching the pass off with the pass
toggle also leaves the picture as before instead of black.

Method (single pass, "scatter as gather"): each pixel has a blur
radius, from depth (distance from a focus distance, with a sharp zone
and a ramp) or from screen height (a sharp horizontal band:
tilt-shift), mixed by `acies_fascia`. 40 taps on a golden-angle spiral
inside the maximum radius; a tap counts only if ITS blur circle
reaches this pixel. A tap that is behind the centre pixel has its
radius clamped to twice the centre's, which keeps a blurred
background from smearing over a sharp object's outline. The running
mean is updated as mean += (tap - mean) * w / n, so with all weights
zero a sharp pixel comes out bit-identical (tests rely on this).

I planned a half-resolution intermediate target; it was not needed.
Measured at 1920 x 1080 on the Alienware: the pass costs about 1.1 ms
at full resolution (whole renderer 3.3 -> 3.9 ms per frame). The
renderer has no scaled targets, and adding them is renderer plumbing I
would raise with Fran first; revisit if a weaker GPU needs it.

Radius is clamped to 0.05 of the picture height: beyond that the 40
taps get sparse. Even at 0.012 a fine regular grain shows in dark
blurred areas (the taps are the same spiral for every pixel). A
per-pixel rotation of the spiral would trade it for noise; not done.

Walker: option -acies 0|1|2 and key f. Mode 1 (default): everything
from the eye to twice the character's distance is sharp, then blur
grows over 40 + 3 x distance units, radius 0.007; while the cannon is
aiming or counting down it switches to the band. Mode 2: band always
(centre 0.5, half-width 0.14, ramp 0.30, radius 0.012). All numbers
are mine, by eye from two still pictures.

Seven planted breakages on Windows: six caught. Not caught: pass
drawing even at radius 0 - the picture is identical then (all taps
land on the pixel itself), only time is lost; no test measures that.

Same day, after pictures from several camera angles (Fran: "i almost
like the more dramatic blur / miniature diorama style. i am just
trying to think if there are particular camera angles or something
where it would read weird"). The screen band reads well from a high
slanted camera (cannon view) and badly in two cases: camera straight
down (ground all at one distance, yet top and bottom blur) and tall
things crossing the band (a trunk sharp in the middle, blurred at foot
and top). A fourth walker mode, shallow focus from real depth (sharp
zone 0.18 x character distance, ramp 1.1 x, radius 0.012), gives the
miniature look without those two faults, but does nothing in the
cannon view, where everything is about equally far. Fran: "shallow
focus in play and tiltshift in cannon view is a good approach". That
is now the walker default (-acies 3); modes 1 and 3 switch to the band
while the cannon aims.

The walker also gained -ficta "sx sy dx dy buttons seconds;...": a
scripted fake gamepad for my own picture runs (camera tilt, running,
cannon), so no keys are sent to a window Fran may be using.

2026-12-23, later - focus pull in the walker (Fran: "sure, lets add
the held button version"). Holding the left trigger (key l toggles)
slides the sharp zone from the character out to the horizon in 0.45 s
and back on release. The sharp zone is an interval [near, far]: near
goes linearly from 0.82 to 2.5 character distances; far goes out
LOGARITHMICALLY to 2,000,000 (past the shader's sky distance of
1,000,000), so a wave of focus runs outward and the sky sharpens last.
Linear or reciprocal motion of the far edge would make everything
sharpen in the last frame. Walker only; the renderer is unchanged.
Not judged in motion by me (stills at both ends only).

2026-12-23, later still - shadows reach twice as far, and a vignette.
Fran: "the edge is often in sight and you can watch the shadows sort
of fill in as a line in the distance"; chose "bigger map with wider
box" as the first step. Shadow map 2048 -> 4096, default reach
(umbrarum_distantia) 36 -> 72: same 3.5 cm a texel, four times the
ground. The fade at the box edge went from the last 10% to the last
25% of the half-width (it was there already; at 3.6 units wide it read
as a moving line). Measured in the walker (Windows, 1920 x 1080, seed
7, x -44 z 25): shadow pass 1.24 ms at 2048 / reach 36; at 4096:
2.13 ms reach 36, 2.36 ms reach 72, 3.17 ms reach 120. So most of the
extra cost is the bigger map, not the extra casters. Walker option
-umbrae R overrides the reach. Next step if wanted: two maps (near
sharp, far coarse); memory of the 4096 map is 64 MB.

Vignette: StatuaPictrixLux.marginum_umbra (0 .. 1), applied in the
tone shader to the linear light before the curve, through the spare
y of the tone block (no layout change). The walker fades it in with
the focus pull (0.55 at full pull). Fran: "a light vignette sort of
overlay when we pull focus".

## 2026-12-23 — grass material and shader

StatuaMateria.herbosa (0 = not grass; otherwise the side length of
the ground texture in world units). In the lit path such a part is
drawn with a fourth pipeline family, "herbosi"
(lib/umbratores/herbosus.umbrator): colour from the material's
texture read by the vertex's x z in the model, shaded root to tip by
uv.y, varied by uv.x; lit as an upward-facing surface; one shadow
lookup. The shadow pass skips herbosa parts. The flat path draws them
as ordinary parts. sol_attingit moved out of lucidus.umbrator into
lib/umbratores/umbra.umbrator so both shaders include it. Twelve
scene pipelines now (was nine). Spec: project-specs/gramen-spec.md.

## 2026-12-23 — wind in the frame block

Quadrum gained `ventus` and `venti_unda` (see lib/gramen.worklog.md,
step 2). StatuaPictrixLux gained ventus[2], venti_unda,
venti_celeritas; zero wind = block zero = same picture. The standard
vertex stage now lives in lib/umbratores/vertices.umbrator; a scene
shader that wants its own vertex stage (herbosus) leaves that include
out.

## 2026-12-23 — wind in trees (sway and leaf flutter)

Fran: "what do you think about vertex shader wind for trees as well?
or at least a little ambient movement"; "yes, lets go ahead with it".

- StatuaMateria.ventosa: the whole thing leans along the wind by its
  height in the model (y above 0) squared, so the foot stays planted.
  1 = an ordinary tree (the top of a 10-unit tree moves about 0.15 in
  the default breeze, more in a gust). Give EVERY material of a tree
  the same value or the parts separate.
- StatuaMateria.tremula: a small fast wobble on top (leaves), a smooth
  function of the vertex's place so neighbours move together.
- Both travel in the per-draw block (tempestas z, w), which is bound
  to the vertex stage on Direct3D and Metal; no new pipeline, no new
  vertex attribute. Per-branch motion would need a stiffness value
  per vertex and is NOT done.
- Gust phase comes from the INSTANCE origin in the world (c3 through
  two new frame values, mundi_x and mundi_z = rows of space -> world),
  so one tree moves as a whole and different trees are out of step.
  Grass did not need this: a grass chunk's coordinates are world
  coordinates.
- The shadow pass gets the same wind in the SUN's space, so a tree's
  shadow moves with it (tested with a caster outside the view).
- statua_structor_materiam_ventilare sets both; the birch, maple,
  spruce and pine generators call it (bark and twigs sway; leaves
  sway and flutter; needles flutter half as much).
- Not stored in model files: generated trees only.

Measured (Windows /O2, 1080p, seed 7, x -90 z 40, forest): renderer
total 5.3 ms without wind, 5.5 - 6.0 ms with wind 40 over two runs;
too noisy to call, small either way.

Seen once and not explained: one screenshot run came back with the
GPU picture missing (only the dithered character on a blank ground)
while Fran was running something in his own terminal; the rerun was
fine and the renderer reported no errors either time.

Not done: culling spheres do not grow with the sway (a tree top at
the very edge of the view could be culled a moment early); the CPU
picture tools and the flat path ignore wind.

## 2026-12-23 - Milky Way band in the sky pass

Fran: "it might be cool to add some kind of "milky way" band to the
night sky. wouldn't want to be so bright that it's distracting"; on the
pictures at two strengths: "i think we can definitely go for more like
strength 200" (so the built-in factors were doubled and 1.0 is that
look).

- `StatuaPictrixLux.via_lactea` (0: none, picture unchanged; 1: the
  agreed look), sent as `nox.y` of the sky block. It is multiplied by
  the star strength, so the day cycle fades it with the stars;
  `diurnum` sets it to 1 always. Walker: `-lactea N` in hundredths.
- All in `caelum.umbrator`, in the ROTATING star frame (same `gyrus`
  rows as the stars), so the band turns with the sky. A great circle
  with a fixed pole; a "centre" direction in the band plane makes one
  side wider, brighter and warmer. Glow = gaussian across the band x
  three octaves of value noise (squared, so it is patchy); a dark lane
  near the middle wanders by two noise terms and has varying width and
  presence; a second, denser grid of small stars whose share of filled
  cells rises inside the band.
- Cost: sky pass measured 0.72 ms at 1920 x 1080 looking at the band
  (Fran's walker was running too, so treat as rough). The band code is
  skipped by a branch when strength is 0 or the pixel is below the
  horizon.
- Walker `-suspicere GRADUS`: lifts the capture camera 30 units and
  looks up, for sky pictures (trees hid the sky from the ground).
- Not done: no moon; band does not reflect in water (the water pass
  has its own sky colour); value noise is lattice-aligned if you look
  for it; brightness is not tied to moonlight.

## 2026-12-24 — hole for far ground; world rows without wind

`StatuaPictrixLux.foramen` + `StatuaMateria.longinqua`: the lit
pixel shader discards pixels of a far material whose world x/z lies
inside the rectangle; far materials are left out of the shadow pass.
The material flags in `propria.tempestas.y` are now a sum of 1
(nivalis), 2 (viridis), 4 (longinqua), decoded in the shader.

Bug caught by the new test section `foramen`: `quadrum.mundi_x` and
`mundi_z` were only filled inside `_ventum_ponere` AFTER its early
return for zero wind, so with no wind every pixel's world position
read as (0, 0). Wind sway did not care (no wind, no sway), but the
hole would have cut all or nothing. The rows are now filled before
the early return. The test runs with no wind on purpose.

Model and texture limits 512 -> 1,024; sort key bits: model 10,
part 20 (see lib/terrenum.worklog.md, same date).

## 2026-12-25 - scene wetness (StatuaPictrixLux.umor)

`umor` (0..1) rides in the spare fourth component of the packed
ground light (`quadrum.humus.w`), the same way scene snow rides in
`caelum.w`. In the lit shader, after the snow block: a weight of
`umor * (0.45 + 0.55 * up-facing)` darkens the albedo (down to 0.68)
and scales the roughness map value (down to 0.3), so up-facing
surfaces are wetter than walls. The grass shader only darkens (0.80).
Emissive materials return before this and are unchanged. The field is
the last one in the struct; the positional default initialiser in
`statua_pictrix_lux_ordinaria` must name every field (clang on
Linux and Mac refuses a missing one; MSVC does not, so Windows
built it and the first Ubuntu run failed at the library compile).

First values (albedo 0.58, grass 0.72) made rain scenes read as night
again on top of the weather's dimming; eased.

The sheen is weak in practice: under cloud the direct sun (and its
highlight) is nearly gone and the ambient reflection is a flat grey
sky, so wet mostly reads as "darker". A real sky reflection would
need a sky map.

Deliberate breakages: wetness never packed, wetness not clamped -
caught. "No extra weight on up-facing faces" escaped the first test
(the tone curve made the ratio check pass anyway) and got two bounds:
an upright face stays above 92 percent, a tilted one drops below 90.
The CPU picture tool ignores wetness.

## 2026-12-25 - cloud sheet in the painted sky (StatuaPictrixLux.nubes)

Clouds are drawn inside `caelum.umbrator`, after the gradient, disc,
stars and Milky Way, and mixed over them by density, so they hide
all of those. The view ray meets a plane 420 units above the eye;
the divisor is `radius.y + 0.10`, which bends the sheet down towards
the horizon so the hit point never runs to infinity (no aliasing
shimmer low in the sky). The hit point plus the eye's world x z plus
a drift offset is the noise coordinate, scaled by 1/380: clouds are
fixed in the world and pass overhead as the walker moves.

Density: four octaves of the sky shader's own value noise, with the
"phase" as the third coordinate so shapes evolve; cover sets the
threshold (0.80 at none, 0.22 at full), slope 5. Shading: a second
two-octave sample offset towards the sun; where density falls away
towards the sun the cloud is lit. Sky light is desaturated 70
percent for cloud colour (blue sky light made blue clouds). Rain
darkness lowers the base colour and the lit share. Clouds fade out
between elevation 0.015 and about 0.16.

New fields are appended to StatuaPictrixLux AND to the positional
initialiser in statua_pictrix_lux_ordinaria (see the wetness entry).
The generated C struct of the sky block (`UmbratorCaelumCaelum`)
gets the new members only after `umbratores_generare`.

Not done: cloud shadows on the ground; clouds in water reflections;
the CPU picture tool. Sunset clouds come out grey against the pink
sky, not warm: the low sun's light is weak in the mix.

Deliberate breakages (renderer fill): cover not clamped above 1,
phase dropped, drift dropped, sky light not passed - caught. Lower
clamp removed - not caught and cannot be: the shader itself ignores
cover at or below zero.

## 2026-12-26 - cloud shadows on the ground (aura step IV part 2)

`StatuaPictrixLux.nubium_umbrae` (0 .. 1). Where a cloud of the sky's
cloud sheet stands between a point and the sun, direct sunlight is
reduced; ambient light is untouched.

- The sky's noise (`sors_cellae`, `strepitus`) moved to a shared
  include `strepitus.umbrator` and was renamed `strepitus_caeli`
  (with `fractio_caeli`): `lucidus.umbrator` has its own, different
  `strepitus` for weathering, which must not change.
- Two new values in the shared per-frame block: `nubium_umbra` (xy =
  what to add to a point's world x z to get its place in the cloud
  field: sheet drift plus the sun ray's travel up to the sheet; z =
  shape phase; w = density threshold) and `nubium_vis` (x strength).
- `nubium_umbra()` in `umbra.umbrator` samples two octaves of the
  same field (the sky uses four): shadows are soft and cheaper. Used
  by `lucidus` and `herbosus`, multiplied into the shadow-map factor.
- Same height (420) and divisor (`sol.y + 0.10`) as the painted sky,
  so in principle a shadow lies under the cloud that casts it. NOT
  verified by eye against a particular cloud.
- Strength fades to zero as cover passes ~0.9 (overcast already dims
  the sun evenly through the aura factors; a second uniform dimming
  would double count) and as the sun drops below ~12 degrees (the
  ray's travel goes to infinity).
- A new `StatuaPictrixLux` field must be named in the positional
  initialiser (done).

Tests: section "umbrae nubium" (120 sheet positions: some shadowed,
some not; half strength lighter; clamps; no clouds / no strength /
full cover / sun on horizon change nothing; drift along each axis
moves the shadows). Planted faults: 6, all caught after the test was
tightened (low-sun fade and one-axis drift escaped the first version).

Not done: CPU picture tool ignores it; water does not show cloud
shadow; cloud colour at sunset unchanged.

## 2026-12-26 — horizon materials: second hole and distance haze

`StatuaMateria.horizontis` (flag value 8 in `propria.tempestas.y`):
pixels inside `StatuaPictrixLux.foramen_horizontis` are discarded, with
a dithered edge `foraminis_horizontis_ora` units wide; such materials
cast no shadow and ignore the near hole. `horizontis_caligo` (a
distance; 0 = off) fades them toward the sky's horizon colour by
1 - exp(-distance / caligo), in the lit shader itself, because the fog
pass is far too thin at these distances. Three new block fields at the
end of `Quadrum` (`foramen_latum`, `foraminis_lati_ora`,
`horizontis_caligo`). Seen only on Windows (Direct3D) by me so far; no
automated test draws it; the CPU picture path ignores all of it.

## 2026-12-26 Water level texture (orbis step 4d)

- The water pass takes an optional level texture
  (`StatuaPictrixLux.aquae_librae`, `aquae_tabula`): RGBA8, one texel
  per world cell, level in two bytes (`statua_pictrix_libram_scribere`,
  1/64 unit), blue = still water (no shore foam). The lowest level
  (-64) means NO water in that cell. The shader takes the level of
  the cell under the SCENE point of the pixel, the nearest texel,
  never blended: a body of water has one level. (The first version
  blended four texels; with levels that differ between neighbours
  that drew water at in-between heights.)
- Without a texture the depth image is bound to slot 1 again and the
  shader never reads it.
- New fields went at the END of `StatuaPictrixLux`: the default
  initializer is positional (inserting in the middle broke it).
- Known gaps: an eye below a lake's level sees no water of that lake
  (only possible inside its basin); the CPU picture path ignores the
  table.

## 2026-12-28 river ribbons in the water pass

- `StatuaPictrixLux.fluminum_*`: one mesh in world space, 28 bytes per
  vertex, drawn after the flat water with the same colour function
  (`lib/umbratores/undae.umbrator`). The pass has no depth
  target, it READS the depth image, so the shader compares depths
  itself.
- `Aqua` gained the world-to-screen matrix; only the ribbons use it.
- Whitewater comes from the vertex value `ruina`, 1 on a fall.

## 2026-12-28 - vapores: soft see-through puffs

- `StatuaPictrixLux.vapores`: camera-facing discs drawn last in the
  water pass (`lib/umbratores/vapor.umbrator`). They fade where they
  meet solid things and close to the camera, so no cut line shows.
- Not sorted: all are white under the same light, so order hardly
  shows.
- Vertices are rewritten each frame into one buffer; indices are fixed.

## 2026-12-28 - registry: 4096 models, pointer hash

- 1024 models were not enough for the clad island with castles; see
  `ambulator_defectus.worklog.md`. Now 4096 models and 4096 textures;
  sort key 2 + 12 + 18 bits; device tables 16384 buffers and 8192
  textures on both platforms.
- `_inscriptionem_quaerere` was a linear scan, called for every placed
  model several times a frame. It is a chained hash by pointer now.
- Geometry and texture searches stop at the highest slot ever used.

## 2026-12-28 puteus: a round cut in the ground

- `StatuaPictrixLux.puteus` = x, z, radius. Pixels of materials marked
  `perforabilis` inside that circle are discarded, in the colour pass
  and in the shadow pass. Radius 0: nothing is cut.
- The circle is vertical and endless, so mark only the ground and what
  grows on it.

## 2026-12-29 - speed without changing a picture

Walker, mini, 1920x1080 hidden, 300 frames, mean per frame before ->
after (all steps here plus the Metal timer change in
`pictrix.worklog.md`): near trees 9.3 -> 5.6 ms, night 7.0 -> 4.0,
castle 9.7 -> 6.3. 32 reference pictures identical after each step.

- Shrinking the window to 240x136 still cost 7.3 ms of 9.6: the frame
  was held back by geometry, not pixels. Models come with three own
  vertices per triangle, about 2.4 M shadow and 2.6 M scene triangles a
  frame.
- `_coniungere`: vertices with equal bytes are written once at upload.
  Triangles, their order and all numbers stay, so the picture stays.
  The index buffer holds a second list "by position only", which the
  shadow map uses (it needs no uv). About -20 % frame time.
- Shadow draws of materials without cut-out use the `plani` pipeline:
  same vertex shader, and into a depth-only target it runs without a
  pixel shader. Anything that DISCARDS in `umbrosus.umbrator` must be
  excluded here too: the well (`puteus`) is, while one is open.
- `_umbra_inutilis`: a caster whose bounding sphere, swept away from
  the sun to the bottom of the shadow map, stays outside one side of
  the eye's view is left out. Halves the shadow triangles. If
  `vertices.umbrator` ever moves vertices further in the wind, the
  bound here must follow.
- Tried, no gain, dropped: sky after the scene at depth 0 (both
  machines), drawing near batches first (both machines), keeping one
  Metal encoder open across passes with the same target.
- What is left is mostly triangle count: trees and boulders. Cheaper
  distant models would help but would change pictures.

## 2026-12-29 — dungeon: off-screen parts, content keys, sort order

- `statua_pictrix_sphaerae` keeps the part spheres of a registered model
  beside it, so callers that place models without spheres (the dungeon)
  can have parts outside the view left out:
  `statua_locatae_sphaeras_supplere` fills them in after
  `statua_locatae_parare`. A sphere bounds the model AT REST: parts that
  the shader moves (wind, grass) need a margin of their own.
- This also ended silent losses. The dungeon allows 4096 drawn pieces a
  frame, and the busiest effects room passed that on 535 of 600 frames;
  hearts, ice chunks and mushroom pads were dropped without a word.
  Leaving off-screen pieces out was NOT enough: the true peak found so
  far is 4229 (floor 7, seed 3, room of barrels, all upgrades), and the
  placed models reached 2022 of 2048. An earlier version of this note
  gave 2573, which was the maximum of one short run. The limits are now
  16384 pieces and 8192 models (`harena_fenestra.h`), and both the
  dungeon game and the walker report when one is passed.
- Content keys hash words instead of bytes: uploading a model is mostly
  hashing. Keys never leave the process, so their values may change.
- `_visas_ordinare` replaces `qsort`: digits of the 4 key bytes, bytes
  equal in all keys skipped. It is stable, `qsort` was not promised to be.
- Water, fog and depth blur say when they have nothing to do (`vacat`,
  see `pictrix_ordo.worklog.md`).
- Looked at and left alone: reading the 16 dungeon models takes about
  110 ms (JSON 40, animation channels 33, PNG 19). It happens once, at
  start or behind the black curtain of the first cave.
- Measuring trap: without `-res` a worktree finds no models and draws
  simple figures, with one log line each. Check the log before trusting
  a time.

## 2026-12-29 - guard for discarding shadow materials

`_pictionem_componere` draws shadow casters without a pixel shader
unless it knows that `umbrosus.umbrator` may discard them. A discard
added to the shader alone would give wrong shadows without any error.
Section "custos umbrae" of `probatio_statua_pictrix` reads the
generated shader text and fails when the number of discards or one of
the two known conditions changes. The fix is then: exclude the new case
in `_pictionem_componere`, add a picture check to `_sectio_umbrae`,
update the expected text.

## 2026-12-29 - collecting parts: work per frame, not per part

`_colligere` computed the view planes (tan, two sqrt), the scale of the
node matrix (sqrt) and the sphere centre anew for every part, some of
them twice. Now the planes are one `StatuaCribrum` per frame, the scale
is once per node and the centre once per part. `qsort` became a byte
sort; the function is the one from the dungeon thread, word for word.

FIXED on the way: this file had its own `_amplificatio` = longest axis.
For slanted axes (a turned part under uneven scale) that is LESS than
the true stretch, so a sphere could be judged outside too early. Both
the light box and the useless-shadow test (new today) used it. Now
`statua_amplificatio` from statua_pictura, which is never too small.

Not kept: reusing the walker's painted 2D table while its draw list is
unchanged. With the cheap pattern fill it adds 3 % on the mini. On the
Alienware the CPU part falls by about 0.5 ms (11 %), but true time per
frame (long run minus short run) shows no clear gain: 5.3 against
5.5 ms, single runs 3.5 to 7.7. The reported GPU time rises with it
(about 7 to 10 ms), yet the card is no busier: those numbers are spans
with waiting in them, not work.

## 2026-12-29 - quality levers ("potato" rendering)

`StatuaPictrixQualitas` (all off by default; 32 walker and 15 dungeon pictures byte-identical to 432a33718). Tools: `-qualitas S` (words in `pictura_qualitas.h`), `-charta N` (choose the graphics card, D3D only; 2 = Intel UHD 630 on the Alienware), lines "onus" (triangles, graphics memory) and "cauda" (time of the last 100 frames).

Mac mini, 1024x600, seed 7, day, standing still (frame ms / whole-process peak MiB). Today: 2.3-2.5 / 1215.

| lever | ms | MiB | note |
|---|---|---|---|
| no shadows | 1.9 | 1120 | shadow map alone is 64 MB |
| shadow map 1024 | 2.3 | 1148 | memory only |
| shadow reach half | 2.2 | 1196 | shadow triangles 1.72 M -> 0.53 M |
| near tiles radius 3 / 2 | 2.0 / 1.8 | 1125 / 1088 | picture only; collision window is separate |
| no grass | 2.1 | 1065 | 30 MB vertices |
| no distant land | 2.15 | 1047 | at 1080p it was SLOWER than with it (3.2 vs 2.9 ms), unexplained |
| picture scale 0.5 | 2.3 | 1105 | at 1080p 2.9 -> 2.3 ms |
| no blur | 2.3 | 1196 | at 1080p 2.9 -> 2.4 ms |
| cheap light shader | 2.3 | 1205 | at 1080p 2.9 -> 2.6 ms |
| textures 32 | 2.3 | 1181 | no time |
| skip tiny (0.04) | 2.4 | 1193 | no time on this GPU |

Presets: potato = `scala=0.5,umbrae=1024,umbrarum-ratio=0.5,textura=128,parva=0.02,umbra-parva=0.04,sine-acie,sine-tabulis,simplex` + `-radius 3 -gramen 1`: 1.8 ms, ~760 MiB; dungeon ~195 MiB (today 491). Smallest = `scala=0.5,umbrae=0,textura=32,parva=0.04,sine-acie,sine-tabulis,simplex` + `-radius 2 -gramen 0`: 1.3 ms, ~630 MiB; dungeon 355 MiB (higher than potato, repeatable, unexplained).

Where the outdoor memory is (malloc_history, normal look): graphics accounted ~205 MB; ordinary memory ~840 MB: distant land with its trees ~236 MB, tree and boulder models' builders ~290 MB (arenas kept after building), near tiles ~140 MB, castles ~120 MB. Freeing the builders and dropping CPU copies after upload would change no pixel.

Traps:
- "Skip tiny" first judged single parts by radius/distance. The dungeon camera is far away with a narrow field, so hero, enemies, doors and wall pieces vanished. Now the whole statue is judged, with the field of view, and anything with animation cycles is always drawn.
- Long run minus short run is NOT a frame time in the first hundreds of frames: the world is still being built. Use "cauda" after 400 frames.
- Textures at 64 lose the mushroom's spots; 128 keeps them.

## 2026-12-29 - "Potato" as a setting

`pictura.tuber` (include/pictura_constitutio.h), off by default. Walker: F3 anywhere, or left/right in the character list; `harena`: first line of the Tab list; runs without a person: `-tuber 120,300` flips it at those frames. `-qualitas` on the command line wins over the setting. The setting can change while statues are prepared, so `statua_pictrix_qualitatem_ponere` now remakes the textures of prepared statues when their size limit changes: anything that later drops CPU pixels after upload must keep a way to do this.

The dungeon memory puzzle (smallest preset 355 MiB, potato 195) was the measurement, not the preset. On the Mac mini Metal grows its own pool of working memory (IOAccelerator, ~20 MB to ~200 MB) while hidden runs draw frames without a pause. Without shadows more frames per second go by, so the short run already caught the grown pool; a 60,000 frame potato run reaches 424 MiB as well, then the pool turns "reclaimable". Our own accounted memory is lower without shadows (metae 1.8 against 5.9 MB). For dungeon memory compare `footprint` of runs long enough, or the "onus" line.

## 2026-12-29 - the levers on a weak chip (Intel UHD 630, `-charta 2`)

1024x600, mean of the last 100 frames, one hidden run each, Windows. The first outdoor run (38 ms) was the chip waking up and is dropped; treat differences under about 2 ms outdoors as noise.

| | dungeon ms | outdoors ms |
|---|---|---|
| today | 9.3 | 26.9 |
| picture scale 0.5 | 4.1 | 19.1 |
| no shadows | 6.6 | 20.6 |
| shadow map 1024 | 8.5 | 23.0 |
| no blur | 9.4 | 23.4 |
| cheap light shader | 6.0 | 30.5 (one noisy run, not trusted) |
| skip tiny 0.02 / 0.04 | 9.3 / - | 26.7 / 25.8 |
| textures 32 | 9.3 | 26.9 |
| no grass | - | 26.1 |
| near tiles radius 3 / 2 | - | 25.7 / 24.0 |
| no distant land | - | 24.3 |
| Potato | 2.4 | 13.1 |
| smallest | 1.6 | 8.8 |

On a weak chip pixels cost more than triangles: scale and shadows lead. Fire 7 ESTIMATE (its chip is perhaps 5 to 10 times weaker): Potato dungeon 12-25 ms, Potato outdoors 65-130 ms, smallest outdoors 45-90 ms. So the dungeon should be playable there and the open world probably not yet.

## 2026-12-29 - walker memory before and after the compact copies

Mac mini, 1024x600, 400 frames, peak footprint, two runs each: normal 1,313 -> 1,153 MB, Potato 732-736 -> 575-584 MB; frame time unchanged. What the Potato run still holds (malloc_history): tree models 112 MB, distant land 111 MB, castle surface textures 32 MB, grass 22 MB, castles 15 MB, ground 21 MB. The tree and distant-land blocks are the processor-side copies of geometry the graphics card already has. Dropping them after upload is the next big saving, but models are uploaded again when they are re-prepared, so that path must be able to rebuild them first.

Two traps on the mini: switching a checkout between versions left stale objects (walker crashed in dispensator until everything was rebuilt), and `cp` over an existing signed binary makes macOS kill it (`rm` first).

## 2026-12-30 - statua_pictrix_restituere

Creation is split: memory once, device resources in
`_res_machinae_creare`, which the rebuild calls again. Prepared models
are uploaded again from their own memory, each in ITS OWN slot, because
callers keep the sphere pointers of a slot. This leans on the old rule
that a prepared model lives until it is released (quality changes
already read them all). Quality, passes and scale stay. Test: pictures
before and after are identical to the pixel.
## 2026-12-31 - lamp shadows were redrawn in full, all the time

Town square at 21:00, 14 lamps: 84 shadow faces, 30 of them redrawn per frame on average, 3.6 million triangles. The time showed up under "caelum" in the walker's `tempus machinae` line (the lamp pass has no line of its own and counts to the next one). It was the same at 1280x720 and 2560x1440, which is what gave it away. Three causes, each hiding the next:

1. `statua_pictrix_parare` cleared every stored face whenever ANY model was prepared (landscape tiles stream in constantly), because the signature named a model by its address and an address can be used again. Now each prepared or renewed model gets a number (`Inscriptio.numerus`), and the signature uses that. Renewed cloth gets a new number too; its shadow used to be right only thanks to the constant clearing.
2. One windblown leaf made its whole model count as "everywhere", so all faces of all lamps were stale. Now each windblown part is its own thing with its true reach (`_venti_motus`). Things that cast no shadow (flames, lit glass, water) no longer count (`_umbram_iacit`, shared with the drawing).
3. People carry no spheres (`StatuaLocata.sphaerae` NIHIL), so each of them touched, and was drawn into, all faces. The lamp code now asks `statua_pictrix_sphaerae` itself.

Also: a lamp whose whole sphere is out of view keeps its old faces, and gets all stale ones redrawn at once in the frame it comes back.

Result: about 7 faces and 0.29 million triangles per frame. Mac mini, 1280x720, mean frame 9.7 -> 5.4 ms.

How the picture was checked: a reference build of the old code with `FOCI_MOROSAE` raised to all faces redraws every shadow every frame. 60 pictures of a walk with a turning camera (15 frames, square and lane, with and without wind) are bit-identical to it. The walker's "onus:" line now prints faces and triangles per frame: look there first, it needs no quiet machine.

## 2027-01-01 - whole models are judged once per frame, before their parts

Profile of the island (mini, `sample`): a third of the drawing time went into `_colligere` and the lamp shadow signature. Each frame went through every part of every located model up to four times (eye, sun shadows, lamp signature, lamp shadows), each time with a hash lookup, a matrix product and three square roots per node, to skip 17 to 19 thousand parts and draw 1 to 5 thousand.

Now `_locatas_parare` runs once per frame and writes a flat array (`LocataParata`: world sphere of the whole model, wind reach, registry index, number of parts). The passes read that array first and open the model only if the sphere touches their volume. The model-space sphere (`FormaTota`) is worked out once per frame for all models that share the same matrices (trees, stones, walls); nothing is kept from frame to frame.

The mean of "scaenam pingere" on the mini, builds run in turn on a quiet machine: town at night 2.29 to 0.94 ms, walking by day 1.00 to 0.64 ms. About 5,100 models, 1,000 distinct ones with 3,500 nodes, per frame; `_amplificatio_celer` and `_punctum_ferre` are the by-pointer, one-square-root forms of the stereometria calls, used only for these outer spheres. 18 pictures of five fixed-step scenes are byte-identical to the build before.

Worth knowing:
- The whole sphere is larger than the part spheres it holds, plus a margin (`TOTIUS_CAUTIO`, `TOTIUS_MARGO`) for rounding far from the origin.
- Sun shadows also use the "shadow cannot be seen" test on the whole model, with its largest wind reach.
- A model far from every lamp no longer enters the lamp signature at all. Before, its loose box sphere could touch a lamp although none of its parts did.
- With "skip tiny" on, models out of view now count as out of view, not as tiny.
