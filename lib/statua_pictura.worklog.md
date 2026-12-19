# statua_pictura worklog

## 2026-11-09 - T4 of project-specs/statuae-plan.md

- **Framing is on the rest pose, not on all clips** (changes spec
  decision 15 and `statua_finire`, committed in T2). The golem's
  `boulder_throw` moves node `fx_boulder` 7.85 units from a model
  about 2 units tall; a sphere over every pose was five times the
  golem and the golem covered under 2 % of the picture. Now
  `Statua.centrum / radius` cover the rest pose only (golem radius
  1.475, mushroom 0.990), and whatever a clip moves outside leaves
  the picture. `STATUA_SPHAERAE_EXEMPLA` is gone.
- Consequences in the renderer: geometry may be anywhere, so (a) the
  depth buffer starts at 1e30, not at the far plane (a far boulder is
  still drawn while it is in view), and (b) near-plane clipping is
  live code, not a formality (the boulder can fly past the eye).
  Section "prope" forces both with a deliberately wrong tiny radius.
- **Fill rule.** Screen positions are snapped to 1/16 pixel and the
  edge functions are 64-bit integers, so two triangles sharing an
  edge agree exactly; a pixel centre exactly on an edge belongs to
  the triangle for which that edge is top or left. Proved on a
  square: the two halves alone sum to the whole (38 x 38 at 64 x 64),
  no pixel in both. A float version of the edge functions is not
  guaranteed to give that.
- **Camera sign conventions** (pinned by tests): positive `gyrus`
  turns the model's front toward the viewer's right; positive
  `inclinatio` puts the eye above (the model's top tips toward the
  viewer). The light is fixed to the view at (-0.5, 0.7, 0.5): a face
  straight on gets 0.68, a face turned to the left or tipped up gets
  more, a face turned away gets the 0.35 fill.
- Mirrored nodes (negative determinant) flip the facing test, as glTF
  requires.
- Vertex normals in the model are not used: one brightness per
  triangle from its own face normal.
- **Seen by eye** (scratch dump, not in the tree): golem lit and
  flat, mushroom lit, golem mid-throw at 360x450. Textures the right
  way up, cutouts cut, eyes glow, facets read.
- **Measured** (scratch program against the -O2 test archive, 200
  frames, 360x450, pose + render, fresh arena each frame): golem
  0.55-0.62 ms, mushroom 0.82 ms. Target was 5 ms. Matrices by value
  and the per-node channel scan are not worth touching.
- Plants: depth test off -> "profunditas"; alpha test off ->
  "excisio"; every face a front -> "tergum" (and "profunditas");
  diagonal edge always included -> "quadratum" (double paint).
  The same edge always excluded stays green, correctly: the other
  triangle owns that edge.
- Order note: the implementation was written before the test file
  this time; the plants are what show the tests bite.

## 2026-11-10 - scene entry: several placed models, parallel view (mundus-plan T3)

`statua_scaenam_pingere` shares the rasterizer with `statua_pingere`
through three switches in `Tabula`: `parallela` (projection without
the divide, no near-plane clip, back face judged by `normalis.z > 0`
instead of the eye-point dot product), `signum` (the byte written to
the cover map: 1 for the old entry, index + 1 for a placed model) and
the fixed-point origin. `statua_pingere` sets `signum = I`,
`parallela = FALSUM`; its two pinned digests did not move.

Why an integer origin and not a centre point: the world pixel of a
vertex is rounded to 1/16 pixel BEFORE the origin is subtracted
(`_proicere_parallele`, in f64), and the origin is a whole number of
pixels, so the fractional part of every vertex is the same in every
picture. Two pictures whose origins differ by whole pixels agree byte
for byte on shared pixels, depth included (test "scaena_lapsus"). A
float centre would give sub-pixel drift and a different raster every
frame. Depth is `-E(p).z` in world units with no translation, so
depths from separately rendered pictures (ground region, a body's
box) can be compared directly.

Test gotcha: hand-built models need `statua_finire` before
`statua_positura` (it builds `ordo`); without it positura reads a
NULL order and the suite dies with exit 139.

Measured (scratch `scaena.c`, real level 32,614 triangles, all
submitted, 45/35 degrees): 3.7 ms at 360x438 and 5.6 ms at 480x541
with 40 pixels per unit; 5.0 ms at 360x438 with 16. The golem alone
at 40 ppu in 128x128: 0.1 ms.

Plants, four red: origin scaled wrongly; depth inverted; back-face
test inverted; cover byte always 1.

## 2026-12-17 — free eye in perspective (`statua_scaenam_pingere_oculo`)

Third painter, for a third-person view of mundus: placed models as in
the parallel scene, but in perspective from an eye anywhere. Same
rotations as the parallel scene (E = rot_x(inclinatio) * rot_y(gyrus)),
so the same two angles look the same way in both.

- Light: the light direction lived as a constant in eye space, which
  is right for a fixed view and wrong for one that turns (the whole
  world would change brightness with the camera). It is now a field of
  `Tabula`; the new painter turns a WORLD direction into eye space.
- Depth: the rasterizer needs a quantity linear on the screen, so it
  works in z' = 1 - prope / w (za -1, zb -prope) and a last pass turns
  covered pixels into distance along the view axis. No far plane.
- No culling yet: every triangle is transformed.

Measured on the Alienware (MSVC /O2), the real clearing, 34,714
triangles, eye a few units above the grass, field of view 60:
960x540 about 26-30 ms to draw + 16 ms Atkinson; 640x360 about 16-18
+ 7-9; 480x270 about 14 + 4. The floor of about 10 ms is the triangle
transform, so skipping parts outside the view is the next gain. The
eye must stay above the ground: from below the grass is a back face
and is not drawn.

Plants, nine red: aspect ignored; turn sign; eye position ignored;
depth left raw; light stuck to the view; light not turned; point
behind the eye accepted; field of view unchecked; cover byte always 1.

## 2026-12-18 — parts outside the view are skipped

`StatuaLocata.sphaerae` (from `statua_sphaerae_partium`, one sphere per
part, in MESH space so any pose keeps it valid). Only the free-eye
painter reads it: a part whose sphere lies wholly nearer than the near
plane or outside one side of the view is not transformed at all. NIHIL
keeps the old behaviour. `exitus->partes_pictae / partes_praeteritae`
count, so a test (and `bin/mundus oculus`) can see it work.

- The field is new in a struct that callers fill member by member, so
  every caller had to set it (mundus_pictura, plastica_specimen, the
  tests). A forgotten one is a wild pointer only if that caller uses
  the free-eye painter, but set it anyway.
- Sphere radius under the node matrix: with perpendicular axes the
  longest axis is exact; otherwise (non-uniform scale under a
  rotation) the longest axis UNDERestimates, so the square root of
  the sum of squares is used there. A test has a rhombus whose tip
  reaches 5.66 from its centre while the longest axis says 4.1.
- Also new: `statua_oculi_axis` (where an eye with these two angles
  looks, in the world) and `statua_lux_mundi` (the world direction of
  the view-attached light of a given view, so a free eye can light the
  world as a fixed view does).

Measured (Alienware, the real clearing, 1584 parts): 400-700 parts
drawn, 900-1200 skipped. The floor at a tiny picture fell from about
10 ms to 2-3 ms. Drawing at 960x540 is 17-24 ms (was 26-30), so most
of what is left is filling pixels, not transforming triangles.

Plants, twelve: see mundus_oculus.worklog.md for the list and result.
