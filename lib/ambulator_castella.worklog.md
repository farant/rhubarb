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

## 2026-12-30: two ways to read a castle that is already freed

Found by reading, after one segfault in a long hidden run. The address
checker then showed the first one (read in `antrum_quaestionem_gradui`,
freed by `castella_situs_index_purgare`); the second is not shown. A
`TerrenumForma` holds a bare pointer to its `Castellum`, so every copy of
a `TerrenumRegio` with shapes in it must be refreshed or dead before
`castella_situs_index_purgare` frees the castle.

1. `regio_limacum` in tools/ambulator.c (slimes, camps, crows, caves) was
   copied once at the start and never given the new shapes. After the
   first castles were freed it still pointed at them; coming back near
   one read freed memory. It is now the third region in
   `_castella_curare`.
2. `ambulator_castella_muros_curare` freed castles when no tile job was
   pending. A dismissed tile throws its job away and lowers the pending
   count at once, but the job may still be running and reading the shape.
   `OpificesNumeri.relicta` now counts thrown-away jobs that still run,
   and nothing is freed until it is 0.

## 2026-12-30: places come from the seed, not from the loaded castles

Refreshing `regio_limacum` made the search for caves, crow flocks and
camps see whichever castles happened to be loaded when a cell came near,
so a place would have depended on the way the player came. (Before, it
depended on the castles loaded at the start of the session.) The three
searches now ask `castella_loca` for a region whose shapes are all the
castles of the castle cells they touch, built from world and cell only.
The refreshed copy is for heights. `probatio_castella_loca` compares
places reached from two sides, with and without loaded castles.
