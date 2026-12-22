# materia proiecta: layered, projected materials for meshes with no texture layout

Status: DESIGN FOR REVIEW (2026-12-22). No renderer code written.
Depends on: `materiae-spec.md` (steps 1-3 built), `pictura-gpu-spec.md`
(the ten rules), `granitum-plan.md` D10 (a surface is a stack of layers).
First consumer: generator `cautes` (lib/genitor_cautes.c), which makes
an outcrop as one mesh with no texture coordinates.

## 1. Why

A mesh extracted from a volume has no flat layout. Baking an atlas per
mesh (what boulders do) does not scale: a boulder at 256 px is already
about 1.2 texels per inch, and a cliff has a hundred times the area.
So the surface has to come from where a pixel IS, not from coordinates
stored on the mesh.

Fran, 12-22: "is 'live blending' of a few textures something that you
have considered" - yes: the material is a stack of layers blended per
pixel, and the first version may hold one layer.

## 2. What exists today (checked in the code)

- Vertex data (`Statua`): position (3), normal (3), texture coordinate
  (2). No colour channel, no spare channel.
- Lit shader (`lib/umbratores/lucidus.umbrator`): gets eye-space
  position and the texture coordinate; computes a FLAT normal per pixel
  from screen derivatives of the position (materials decision "flat
  facets stay"); samples three 2D maps per material (colour slot 1,
  relief slot 2, physical slot 3).
- The shader language has screen derivatives. It has no 3D textures and
  no texture arrays.
- World position is NOT passed to the pixel shader; the shadow code
  rebuilds what it needs from eye space.
- The granite tile (`granitum_superficies`) already produces the three
  maps as a seamless tile at a true scale (512 px = 48 inches).

## 3. Decisions proposed

**P1. A material may be marked "projected".** A projected material
ignores the mesh's texture coordinates. Its three maps are sampled by
world position, three times (planes x-z, x-y, z-y) and blended by the
face normal. One number on the material gives the tile size in world
units. Everything else about a material is unchanged, and ordinary
materials do not change at all.

**P2. The blend uses the flat face normal** the shader already
computes, sharpened (weights raised to a power, about 4 to 8). With
flat facets most pixels take one projection; only faces near 45
degrees mix two.

**P3. Model-space position, not world-space.** The vertex shader passes
the position before the instance transform (plus a per-instance offset
for "where in the rock this model sits"). Grain then stays fixed to a
rock that is rotated or moved, and two outcrops cut from the same rock
can still continue each other's grain through the offset. This costs
one more interpolated value.

**P4. Relief in projected space.** For each projection the tangent
directions are the two world axes of that plane, so the relief map
needs no derivative reconstruction; the three bent normals are blended
with the same weights.

**P5. A material is a short stack of layers.** Layer 0 is the base
(projected three ways). Layers 1..N-1 are overlays, each with its own
three maps, tile size and a weight rule. First version: N = 1. Second
version: N up to 3. An overlay is sampled ONCE, in the projection the
pixel is dominated by, to keep the sample count down
(3 x 3 + 2 x 3 = 15 samples at N = 3, against 27 if every layer were
projected three ways).

**P6. Weights come from three sources, multiplied:**
1. per vertex, written by the generator (see P7);
2. per pixel, from the pixel itself: slope of the face (tops against
   walls), height, and a slow noise in model space;
3. the layers' own height maps: an overlay appears first in the low
   places of the layer under it (height-blend), so moss sits in the
   grain and dirt in the cracks instead of fading in like fog.

**P7. Vertex weights ride in the texture-coordinate channel.** A
projected material does not use its two texture coordinates, so they
carry two generator-written weights in [0, 1]. For rock:
`s` = exposure (0 sheltered .. 1 open sky: drives lichen, bleaching,
growth on tops), `t` = wetness/streak (below an open joint or an
overhang: drives dark streaks). No vertex format change. If a third
weight is wanted later it needs a real new channel - that is a
separate decision.

**P8. Scale mixing is a layer.** The same tile sampled at a second,
larger size and blended by a slow noise is the cheap cure for visible
repetition (the 4-foot tile WILL repeat on a cliff). It is expressed as
an overlay layer whose maps are the base maps.

**P9. No 3D textures, no shader-computed minerals.** A 3D texture of
the mineral field at useful resolution is about 64 MB per map and needs
a new texture type on both backends; computing Worley grains per pixel
is expensive and shimmers. The cost of P1 is that a crystal cut by an
edge does not match across the two faces. Judged acceptable at play
distance; revisit only if it is seen.

## 4. What changes, by layer of the system

- `Statua` material: flag "projected", tile size, and (version 2) up to
  two overlay records (three map indices, tile size, weight rule
  numbers). Model file format gains these fields; old files read as
  not projected.
- `statua_structor`: one call to mark a material projected and set its
  tile size; (version 2) one call to add an overlay.
- `statua_pictrix` (renderer): passes the model-space position; binds
  overlay maps to further slots (3 more per overlay). Batching key
  already includes the material.
- `lucidus.umbrator`: one branch on the material flag. Not a second
  shader: shadows, lighting and physical shading are shared.
- Uniform block: per-material numbers (flag, tile size, blend
  sharpness, per-overlay rule numbers). Size to be checked against the
  current block.
- Generators: `cautes` writes the granite tile as the base layer and
  the two vertex weights; `solidum` can already answer "how open is
  this point" (the blurred occupancy that weathering computes).

## 5. Against the ten GPU rules and the materials spec

Nothing here crosses a rule as far as I can see: no new pass, no new
resource type, no dependence between features (a projected material
with N = 1 and no weights is just a different way to find `uv`). It
does add fields to the material and one interpolated value, and it
reverses one sentence of `materiae-spec.md` ("a material's maps are
addressed by the mesh's coordinates") for marked materials only.
"Flat facets stay" is kept and used (P2).

Open for Fran: smooth shading for rock. A quarter-unit volume mesh
shows its facets on rounded parts. The generator knows the true
gradient at every vertex, so smooth normals are available; using them
is a renderer decision and would be a per-material switch.

## 6. Order of work

1. Projected flag + tile size, N = 1, no weights: granite tile on
   `cautes`. Judge repetition and the 45-degree faces in pictures.
2. Scale mixing (P8) as the first overlay, weight from slow noise only.
3. Vertex weights from the generator (exposure, streak) and a second
   overlay ("weathered granite": the same family, stained and pitted).
4. Height-blend (P6.3), then growth layers (lichen, moss) when there is
   a generated texture for them.

Each step is testable the way the materials steps were: a reference
picture of a known mesh, sums over pixels, and a deliberate breakage
per shader line.

## 7. Not decided / not checked

- Cost on the Mac (Metal) backend: not measured.
- Whether 9 or 15 samples per rock pixel matters at 4K: not measured;
  this PC is forgiving.
- Mip selection for projected coordinates near silhouette edges
  (derivatives of a projected coordinate are well behaved, but the
  blend seam between two projections may shimmer): to be looked at in
  step 1.
- Terrain ground could use the same mechanism (rock meeting ground
  with no hard line). Not designed here.

## 8. Built

**Step 1 BUILT 2026-12-22** (P1 - P4, one layer, no weights):
`StatuaMateria.proiecta` (tile side in model units, 0 = ordinary),
`statua_structor_materiam_proicere`, model file field
`extras.projected`, shader built-in `lege_derivatis`, the projected
branch of `lib/umbratores/lucidus.umbrator`. The generator `cautes`
carries the granite tile (512 px = 2 units) this way. Differences from
the text above: the per-instance offset of P3 is not built; the blend
power is fixed at 8 in the shader, not a material number; no new
uniform field was needed (two unused numbers of the material block
were free). Notes: lib/statua_pictrix.worklog.md.

Seen in the first pictures (Conway, close): grain at true scale and
continuous over edges; sloped faces near 45 degrees look smeared where
two planes mix; repetition not yet judged on a large wall.

**Step 2 BUILT 2026-12-22** (P8, scale mixing): `StatuaMateria.mixtio`
(0 = none; else the ratio, above 1, of a second and larger reading of
the same colour texture), `statua_structor_materiam_miscere`, model
file field `extras.projected_mix`. In the shader the larger reading is
taken ONCE, in the plane that dominates the face, and mixed over the
base by a slow value noise in model space (up to 0.6); the same noise
at two slower scales varies the tone (about 0.86 to 1.14). The noise is
computed in the shader (a hash without sine, eight corners), not read
from a texture. `cautes` uses ratio 5.3. Differences from the text
above: this is not a general overlay record, only one number; the
larger reading takes colour only (no relief, no physical map); the
strengths are fixed in the shader. Why the tone term: on a wide wall
seen from far the 2-unit tile did not show as a repeat, it averaged to
one flat grey - the missing thing was variation, not hidden seams.

**Step 3 BUILT 2026-12-22** (P7 weights; weathering): a projected
material gets `StatuaMateria.tempestas` (0 = none, else strength up
to 1; `statua_structor_materiae_tempestatem`, `extras.projected_weather`).
With it the texture coordinates of the mesh are two weights in
[0, 1]: s = exposure, t = streak. The lit shader darkens sheltered
places (down to 0.4), draws dark streaks down steep faces (two
octaves of noise stretched along y make narrow columns) and pales
open up-facing tops in patches. The outcrop generator `cautes` writes
the weights from its volume: exposure = share of 9 upward rays that
leave the rock within 3 units; streak = on a steep face, how near
above (within 3 units) the face ends.

DEPARTURE from the plan as told to Fran: the "second surface" is NOT
a second generated texture. All four texture slots of the lit pass
are in use (colour, shadow map, relief, physical map), so the
weathered look is colour computed in the shader. A real second tile
(stained, pitted relief) needs a fifth slot or a texture array:
not done. The weathering does not change roughness or relief.
