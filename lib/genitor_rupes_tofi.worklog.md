# genitor_rupes_tofi worklog

## 2026-12-29: gray shape in three kinds

Spec: the "Tuff asset generation" doc. This is shape only, stopped for Fran's
verdict before surface or color.

**Layers.** `strues` is the neutral stack of beds (wall, cap, steps) with a
front profile per height. It knows nothing about tuff, so sandstone can reuse
it. `tofus` is the parameter family and the crack positions.
`genitor_rupes_tofi` turns both into one distance field and one mesh.

**Bed heights never come from the seed.** Only the parameters and the bed index
move them. On terrain, heights must come from the world, so that a bed runs
through neighbouring pieces at the same level.

**Crack spacing is a guess** in the spec (3.3.2), so it is a setting
(`spatium`, default 14 ft). Unevenness is `variatio`.

**Finds while tuning**
- A crack thinner than the grid meshes as torn teeth. Open cracks are at least
  2.2 cells wide at the mouth.
- Full edge sharpness in the mesher also tore thin cracks. ACIES is 0.
- Steps with full stretch offsets looked like a pile of books. Lower hard beds
  use 0.4 of the offset, and a soft bed runs down into the hard one below.

**Overhangs.** As with granite, the walk table holds one height per spot, so
the ground under a cap's rim is blocked and nobody can stand in the hollow.
What helps the proper fix later: the profile is a plain function of height
(`strues_frons`), so floor and roof intervals can be read from it or from the
field, without looking at the mesh. What would make it harder: storing the
cliff as a height map, or letting the terrain cladding assume one surface
height per spot. Do neither.

## 2026-12-29 (later): less even, then surface and color

**Shape.** Faces carry broad ridges and hollows (`asperitas`). Every hard bed
has its own cracks: `tofus_iuncturam_quaerere` takes the bed index, because
cracks die in the soft bed between them (3.3.3). In about one stretch in five
part of the front slab has fallen, along a slanting, wavy lip. At two in five,
with straight lips, the wall looked like shelves.

**Color** is one material per bed, and three tints for a hard bed (darker,
normal, freshly fallen and paler), so a face has one color (10.1.4). The bed
index picks it, never the seed. The two textures are nearly colorless; the
material multiplies them. `color` = 0 keeps the plain gray shape.

**Masks** use the weather weights that projected materials already have:
exposure (darkens hollows and cracks, and here also the damp foot) and rain
streaks. Only the topmost hard bed gets streaks, so none runs into a sheltered
hollow (11.1.6). `bin/genitor pingere` reads these weights as texture
coordinates and shows false stripes: judge color in the walker.

**Tuning the masks in the walker.** The shader pales upward faces that have
full exposure, so the soft slopes turned white like snow. Exposure is capped
(0.62 hard, 0.38 soft) and the soft bed color is brighter to make up for it.
Even streaks everywhere looked like tree bark; they now come in groups.

**Shade.** Four photos and two Corot paintings, measured by another thread,
all have warm dark brown shade, not the gray-violet of spec 10.1.3. Ours is
lit by blue sky light and came out neutral gray, so the beds are more
saturated than they would be otherwise.

**Frost and bark (second look).** The shader's own rain streaks are short
and dense by design (noise with a fixed scale), so on a pale rock they read
as bark. The tuff now writes none of them (second weight 0) and carries its
streaks in the exposure weight instead: few, 1 to 2.5 units wide, from the
rim down, a third of them pale. Exposure must stay at or below about 0.36,
or upward faces get white patches; the textures are brighter to compensate.
Soft beds get three materials by how much sky a triangle sees, the darkest
warmest, because sky light alone turned the shade under the cap gray.
