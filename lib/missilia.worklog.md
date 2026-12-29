# missilia / iactus / harena_iactus

## 2026-12-28
- Modifiers are rows in `lib/iactus.c` (`MODI`), applied PONE, ADDE,
  MULTIPLICA whatever order they were chosen in. Elements or a skill tree
  should add fields and rows there, not branches in `missilia`.
- Thrown things move through the fight's own ground with `athleta = VERUM`,
  because creatures are stopped at the edge of a chasm and players are not.
- The body used against walls is capped (`CORPUS_SOLIDUM`), else a Big acorn
  thrown beside a wall starts inside it.
- Aim is a fraction of the range, not world units, because recordings store
  axes as -100 .. 100. Zero means "nearest enemy".
- Recordings have a third form (8 axes, 8 actions), written only when someone
  aimed or threw. Old recordings still read.
