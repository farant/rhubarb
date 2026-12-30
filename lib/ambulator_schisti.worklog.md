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
