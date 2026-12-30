# terrenum_tofus worklog

## 2026-12-30: tuff on terrain cliffs

- Beds are level in WORLD height, so every cliff in a region shows the
  same beds at the same height. Even index = hard, odd = soft.
- Shape: for each height slice y, the distance to the ground that rises
  above y (marching triangles on the slice, exact below one cell). Rock is
  that region grown outward: hard beds far, soft beds little. A grown
  region always touches the ground, so nothing can float and no clean-up
  pass is needed. About 0.1 to 0.3 s for a tile.
- The sandy slope is a height surface made from the distance to the wall
  about 2 units above the ground. Fallen blocks are tilted boxes added to
  the same solid; small ones are common, large ones rare.
- Triangles are cut along the bed boundary. Classifying whole triangles
  gave a saw-tooth line between hard and soft beds.
- Weather weights go into the texture coordinates (exposure, streak). The
  streak weight stays 0; our own rain streaks are written into exposure,
  as in genitor_rupes_tofi.
- Loose granite boulders are left out where the ground is tuff.
- Later overhang work: this is a solid field, so real overhangs fit. The
  walk table still holds one height per cell, as for granite.
- Open: bare gray ground (the biome's rock color) on top of tuff hills.
