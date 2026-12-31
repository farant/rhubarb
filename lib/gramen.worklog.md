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

## 2026-12-23 — step 2: wind

All in the renderer; lib/gramen.c did not change (the mesh already
carried what wind needs: uv.y = height along the blade, uv.x = a
random number per tuft).

- Two new values in the per-frame block every scene shader shares
  (approved in the spec): `ventus` (wind vector in eye space, its
  length is the strength = tip displacement in units under a full
  gust; w = gust phase in cycles) and `venti_unda` (wind direction in
  the world, cycles per unit). Filled from StatuaPictrixLux.ventus,
  venti_unda, venti_celeritas and the existing tempus.
- The standard vertex stage moved out of communis.umbrator into
  vertices.umbrator so the grass shader can have its own. planus,
  umbrosus and lucidus include it; herbosus does not.
- Grass vertex stage: tip moves along the wind by uv.y squared (root
  stays), drops a little so the blade does not get longer. Strength
  varies with GUSTS: two crossed sine waves of world position and
  time, so a gust visibly crosses a meadow; plus a small fast flutter
  per tuft. The gust value rides to the pixel stage in situs.y (the
  pixel stage only reads situs.x z) and brightens bent blades a
  little, which is what makes the gust fronts readable.
- Phase is sent in CYCLES wrapped at 1000 so the sine keeps precision
  after hours; the shader's multipliers (1.7, 9) keep whole cycles
  across the wrap.
- No wind (the default of the light record) leaves the block zero and
  the picture identical, whatever the time.
- Walker: -ventus N (hundredths of a unit, default 16; 0 none);
  direction fixed for now.

Measured (Windows /O2, 1080p, seed 7, x -44 z 25, 25 grass chunks):
scene pass 1.84 ms without wind, 1.99 ms with — inside run-to-run
noise.

Not done: the C twin of the wind field (spec 3.4) waits for its first
C reader (sheep, smoke, trees); wind does not change with weather,
place or hour; trees do not move; shadows on grass do not move with
the blades' own bend (grass casts none).

## 2026-12-23 - masks sampled at every fourth corner

Fran, on moving grass to the worker threads: "if there's any
optimizations for the grass work as well ... that's great".

Timed inside `gramen_tesseram_struere` (Windows /O2, 58 builds, mean
54,405 vertices): corner arrays 14.5 ms, counting pass 0.55 ms, writing
pass 1.5 ms, `statua_finire` 2.9 ms. The corner arrays were the cost:
1,089 corners, each asking `terrenum_saxetum` (which recomputes height
and slope) and `terrenum_silva`, about 12 microseconds a corner.

Change: heights still at every corner; the two masks only where both
indices are multiples of `LARVAE_PASSUS` (IV), the rest filled by
bilinear interpolation between those. If the face count is not a
multiple of IV every corner is asked, as before. Chunk edges still
agree (a 32-unit edge starts and ends on asked corners).

Result: a build 6.9 ms (was about 19.5). Same spot before and after:
394,110 -> 392,040 triangles, pictures indistinguishable to me.

Why it is safe to coarsen: steep ground is already cut per tuft by
`_copia_loci` from the face gradient; the masks only carry the slow
part (forest shade, rock fields).

Not caught by the suite: a wrong interpolation weight (plant G2: u
fixed at 0, masks blocky at 4 units). Leaving every other corner
unfilled IS caught.

## 2026-12-28 no grass under lakes and rivers

- Height above water was measured from the sea (`regio->aqua`), so
  grass grew on lake beds. It now uses `terrenum_aqua_loci`.

## 2026-12-30 gramen_tegimen: how much grass hides a small thing

- Patchiness (`_macula`) and blade height (`_vigor`) were private noise inside
  the sowing loop, so nothing outside could know where grass is tall. Both are
  now functions shared by the loop and by `gramen_tegimen`. The sown grass is
  meant to be unchanged; the arithmetic order is the same.
- First user: birds on the ground (lib/aves.c), which take the least covered
  of the places they consider.
