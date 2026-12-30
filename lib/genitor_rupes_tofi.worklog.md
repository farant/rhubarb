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
