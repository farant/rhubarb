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
