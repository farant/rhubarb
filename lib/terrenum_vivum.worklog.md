# terrenum_vivum - worklog

## 2026-12-26 - moved out of the walker (main-loop split, slice 11)

The three terrain rings (near tiles, far tiles, horizon), their shared
job queue, the holes between them and the timing. From
`tools/ambulator.c`.

- A kit, not game code: it knows no player and no castles. The game says
  which point to keep alive.
- `incipere`, `longe_curare` and `prope_curare` are separate because the
  walker changes castle shapes between them. The timing runs on across
  those calls, as it did before, so the numbers stay comparable.
- The wall clock comes in as a function pointer, so tests are exact.
- `claudere` must run before the graphics device goes. The near ring's
  pointer stays set afterwards; the exit report still reads its counts.
- One small change at start-up: the splash screen is refreshed once after
  the first ground is ready, not also in the middle of building it.
