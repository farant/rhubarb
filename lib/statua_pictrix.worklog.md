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
