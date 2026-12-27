
## 2026-12-26 — tile size is a setting; HORIZON store (orbis step 4b)

The store can now be created with its own measure
(`terrenum_longinqua_creare_mensura`: tile side, faces, texels, sink,
horizon flag). `terrenum_longinqua_creare` passes the old constants, so
the far view is unchanged. The walker creates a SECOND store as the
horizon ring when the coarse world is on: tiles of 1024 units (16 faces
of 64 units, 64 texels of 16 units), radius 8, so about 8,700 units
each way, 289 tiles.

- Horizon tiles carry the material flag `horizontis` instead of
  `longinqua`: the renderer cuts them inside a second rectangle
  (`StatuaPictrixLux.foramen_horizontis`), which the walker sets to the
  far view's square shrunk by one far tile.
- No trees out there, so `_silvam_tingere` darkens each texel toward one
  canopy green by the forest density (x1.7, capped at 0.85). One summer
  colour: the horizon does not follow the season yet, and a season
  change does not repaint it.
- `terrenum_longinqua_index` still means the DEFAULT tile size; the
  store uses its own side inside `curare`.
- Cost seen in the walker: all 289 tiles built in the first seconds on
  the workers; frame time unchanged (8-11 ms at 1280x720).
- Known gaps: the hole follows the player, not the set of far tiles
  actually alive, so right after a jump there can be a gap until far
  tiles arrive; castle hills are not in the horizon; lake basins are
  dry (as in the near ground).
