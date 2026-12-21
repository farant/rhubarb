# textura_genita worklog

## 2026-12-21 - first version: stone (materials step 3)

- Library makes three tiling square images from nine knobs (all
  0 .. 1) and a seed: colour, tangent-space normal map (green = up
  the image), and a physical map (red occlusion, green roughness,
  blue metal = 255 so the material's own metal number decides).
- ALL arithmetic is integer fixed point (UNUM = 65536, products
  through s64); no libm, no floats after the knobs are read. The test
  pins an FNV digest of the three images, so a Mac/Ubuntu run that
  differs from Windows fails the suite. Reason: favourites and recipe
  sheets store knobs and a seed, not pixels, and the same sheet must
  give the same rock everywhere.
- Tiling comes from the lattice, not from blending edges: value noise
  and Worley cells both take their lattice coordinates modulo the
  period, and the normal map's finite differences wrap.
- Stone recipe: (1) large Worley cells warped by low-frequency noise,
  each cell a TILTED plane (so neighbouring pieces differ in height
  even where no crack is drawn); (2) cracks along cell borders, opened
  and closed by a wide noise mask so they do not form a regular
  paving; (3) a second, finer cell layer for sparse hairline
  fractures; (4) strata: random step per horizontal band plus a thin
  groove, bent by noise; (5) two octaves of fine grain. First version
  had constant-height cells with a uniform dark outline and read as
  dry mud or cobbles; the tilt and the crack mask fixed most of that.
- `bin/genitor textura lapis -o X.png [-par T=V] [-semen N]` writes a
  sheet: the three maps on top, 3 x 2 tiles lit from the upper left
  below (shows seams and how visible the repetition is).
- `genitor_lapis` (generator "lapis") puts the material on a plain
  block so it can be judged at game scale: UVs come from world
  position (`tegula` = world units per tile), so a bigger block shows
  more tiles rather than a stretched one. Its first nine parameters
  mirror the texture's table; a test compares the two tables.
- Walker: `-genitor lapis -mundus rupes` starts in the recipe
  `genitores/lapis/mundi/rupes.stml` (30 x 14 wall, two blocks).
  `-mundus` is new and works for any generator's recipe.
- Cost: about 0.15 s for 256 x 256 on the Alienware; every panel
  change rebuilds each distinct form's texture (the default scene has
  7 forms, about a second). Not cached yet.
- Direction from Fran (12-21): rocks are props AND large cliffs /
  climbable ground (Assassin's Creed Origins to Valhalla), so the
  material has to hold up on a 30 m wall. Repetition at that size is
  visible with tegula 4; step 4 (shape) should bring large-scale
  variation (vertex colour or a second, much larger tile) rather than
  a bigger texture.
- Not done: only block faces get UVs (no triplanar mapping for
  arbitrary shapes yet); seasons (snow, wet) ignored; no caching.
