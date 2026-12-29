# sonus_musicus worklog

## 2026-12-29 - music inside the game

- `auditus` is one output per process and `sonus_ambiens` owns it, while
  `cantor` wants its own `concentus`. The concentus gets a borrowed exit
  that shifts its seats up by `SONUS_AMBIENS_VOCES`, so its own rector and
  the ambient rector never hand out the same seat. The mixer has 64 voices
  now, 32 for each side.
- Only one side may read the mixer's notices. `sonus_ambiens_curare` reads
  them and queues the ones for foreign seats
  (`sonus_ambiens_nuntium_alienum`), so call `sonus_musicus_curare` AFTER it.
- The song sets the reverb of the shared mixer. When it stops, `aula_missa`
  is set to -1 so the ambient sound sends its own again.
- Leaving a place must call `sonus_musicus_sistere`: nobody feeds the cantor
  any more, and held notes would drone.
- The song book is read at the first request, about 12 ms on the Alienware.

## 2026-12-29 - fades with a chosen length, and going back

- `sonus_musicus_evanescentiam_ponere` sets how long the old piece fades.
- One interrupted piece is remembered, with its bar. If that same piece is the
  next one asked for after the interruption, it goes on from the start of the
  bar, fading in over `SONUS_MUSICUS_REDITUS`. `sistere` forgets it.
