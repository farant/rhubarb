# gramen worklog

## 2026-12-23 — step 1: one grass mesh per chunk, no wind

Spec: project-specs/gramen-spec.md (approved by Fran the same day).

Decisions and why:

- ONE mesh per chunk, not one model per tuft. The renderer's bulk
  drawing collects, culls and sorts every copy on the CPU each frame;
  fine for thousands of trees, wrong for hundreds of thousands of
  tufts. A chunk's grass is one draw and costs nothing per tuft.
- A blade is ONE triangle (wide base, pointed tip). Two-segment
  blades would bend more nicely in wind but double memory; revisit
  in step 2 if the lean looks stiff.
- No new vertex attribute. Texture coordinates carry t = height along
  the blade (0 root, 1 tip) and s = per-tuft random. The grass shader
  (lib/umbratores/herbosus.umbrator) reads the GROUND texture by the
  vertex's world x z (StatuaMateria.herbosa = texture side length), so
  grass is the ground's colour, darker at the root and lighter at the
  tip. At range it ends without a colour seam.
- The grass model points at the ground model's texture pixels and
  does not copy them: the renderer recognises a texture by its pixel
  pointer, so grass and ground share one GPU texture.
- Lit as an upward-facing surface (spec 3.3), receives shadows, casts
  none (the renderer skips herbosa materials in the shadow pass).
- Roots stand on the ground FACETS (terrenum_faciei_altitudo with the
  same step as the ground model), not on the raw height function:
  otherwise tufts float or sink on rough ground.
- Tuft cells are global (cell index from world position), so two
  neighbouring chunks never repeat or drop a tuft at the shared edge.
  Test: one 64-unit square has exactly as many tufts as its four
  32-unit chunks.

Found while measuring (Windows /O2, seed 7, x -44 z 25, 1080p):

- First version asked terrenum_saxetum and terrenum_silva once per
  tuft: a grass chunk took up to 150 ms at 4 tufts per square unit and
  up to 500 ms at 12. Now those two slow masks are sampled once per
  ground corner (33 x 33) and interpolated: a grass chunk adds about
  20 ms (chunk build max 41 ms without grass, 49 - 66 ms with).
  Still on the main thread, one grass chunk per update; moving it to
  opifices is step 3.
- GPU cost is small: scene pass 1.41 ms without grass, 1.64 ms at
  density 4, 1.80 - 1.93 ms at density 9 (default), 2.06 ms at 12.
  Radius 2 (25 chunks) at density 9: about 480,000 triangles.
- Memory is the real cost: a triangle is 108 bytes in the model
  (positions, unused normals, coordinates, indices) plus 60 on the
  GPU. Default settings: roughly 50 MB of models and 30 MB on the
  GPU. NOT measured on the laptop.

Not done (later steps of the spec): wind; fade-out at the edge of the
grass radius (it simply stops, hidden today by the shallow focus);
grass stands inside boulders and tree trunks (no footprint rule yet);
variation by biome and wetness beyond the two slow noise fields
(patch density, patch height); worker-thread build; snow; the flat
(dithered) path draws blades with ground-texture colours taken at the
blade's s t, which is wrong but harmless.
