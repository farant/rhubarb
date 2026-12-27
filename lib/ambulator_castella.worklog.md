# ambulator_castella - worklog

## 2026-12-26 - moved out of the walker (main-loop split, slice 9)

One game file for everything the walker did with castles: one ordered
castle (`-castellum`), the sites of the endless terrain, and the simple
shapes of far sites. It came from `tools/ambulator.c` unchanged; the 32
reference pictures and the extra castle scenes are byte-identical.

- It belongs to the game layer, not to a kit: it ties castles, terrain
  tiles and the arboretum together the way this game wants them.
- It has no clock and does not know the renderer. The walker measures
  times, and passes a callback that frees a statue's graphics resources.
- `cellas_curare` before `muros_curare`: the new ground shapes must reach
  all regions before dismissed sites are deleted, because tiles hold
  pointers into the shapes.
- `regiones[0]` is also the region handed to the tiles.
