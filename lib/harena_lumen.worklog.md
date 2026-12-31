# harena_lumen

## 2026-12-30 - experiment: radiance cascades in the dungeon

- Lamps are not listed anywhere: `statua_lucens` finds emissive
  triangles in whatever is about to be drawn. Flames, crystals, wall
  lamps, explosions and even the white sword arc become lamps.
- Dungeon walls are drawn only 1.5 high and the near ones sink. The
  cells get upright walls, a hidden wall from 1.5 to 3.0 and a ceiling,
  else all light would leave upwards.
- The run with `-fixus` has the same signature with and without light:
  the fight does not know about it.
- The scene shader lights at most 8 lamps directly, 4 with shadows. A
  room with its neighbours holds 20-28 glowing things, so some lamps on
  screen do not shine on their wall. This is the main limit found.
