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

## 2027-01-02: rough far ground right after a start

- Seen on a loaded PC: for 1-5 s after the curtain lifts, far ground (coarse
  faces) lies over the near ground, once over the character.
- The far ground is only left out inside `foramen`, the square in which ALL near
  tiles live. Two causes made that square tiny just after a start:
  1. The curtain lifted once the character could stand. The square then grew at
     48 units/s even where the tiles were ready.
  2. Caves are searched at the start place before the first tiles, but after a
     jump to the saved place they are searched beside the building. A mouth
     found late tears down the finished tiles it touches
     (`terrenum_tesserae_aperturas_mutare`), once the character's own tile: 5 s
     without near ground.
- Now the walker keeps the curtain shut until 64 units all around are ready
  (`terrenum_vivum_propinqua_usque`) and the cave cells within 80 units are read
  (`antra_circa_nota`), at most 6 s. Under any curtain the hole jumps to its goal.
- Alienware, two saves: near ground incomplete after the lift 0 ms in all 6 new
  starts; in the old way up to 1.1 s here, 6.9 s in an earlier run. Extra
  time idle: about 0.15 s (old island) and 0.5 to 1.2 s (new island); with all
  cores busy 4 to 6 s.
