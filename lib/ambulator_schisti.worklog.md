# ambulator_schisti worklog

## 2026-12-30: seen from far away

Fins and ridges are up to 30 units high, so popping in at the edge of the
near ground was not a finished state. Each place now also has a far
figure, one slot per place (`procul`), built two at a time on the same
workers.

- Same generator, same seed, same foot: only `cella` 0 and no leaves or
  rubble. In the test the crest differs by less than 0.1 unit, so nothing
  jumps when the near model takes over.
- The change-over is the existing one: material flag `longinqua` plus the
  renderer's `foramen` with a soft edge. No renderer change.
- Test: 28 to 43 thousand triangles near, 8 to 15 thousand far. In the
  world, with the longer shapes, about 30 thousand far. The generators
  have no wider cell; that would be the next saving.
- The far figures do not ask where castles stand. That would build castle
  sites up to 1000 units away. `ambulator_sedes` already keeps castles off
  the shapes; if the near check still drops a place, its far figure goes
  too.

## 2026-12-31: very distant fins looked like black sticks

Seen on a pale hill about 1000 units away. Two causes:

- The hill there belongs to the third ground layer (`horizontis`), and
  only that layer gets the renderer's haze. The far figure was
  `longinqua` and stayed clear. A figure whose whole footprint lies
  outside the far-ground square is now `horizontis` as well, so it gets
  the haze of the ground it stands on. The flag follows the walker.
- The schist picture is darker than the colour the far ground uses for
  schist (factor 1.9, 1.6, 1.3 for r, g, b, measured at start from the
  pictures). The figure's colour moves to the ground's from 240 to 640
  units.

The figure's materials are written on the walker's thread each frame; the
statue belongs to that slot alone. The renderer reads materials when it
draws, so nothing is uploaded again.

A ridge seen from its flat side showed a black slot like a window: one
block left alone near the crest, its end in shade. `solae_supra` in
schistus_moles.h drops a block without neighbours above a height; only
the ridge generator sets it (62 % of the height, the line above which it
never leaves blocks on purpose).
