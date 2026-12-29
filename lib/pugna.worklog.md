# pugna worklog

## 2026-12-28 - real ground, foreign player, creatures with a home

- `Pugna.terra` (NIHIL = flat room) replaces the box collision by two
  callbacks. All height tests are now relative to `solum`, the ground
  under the body; in the room that is 0, so old fights are bit for bit
  the same (12 seeds x 7200 steps of automaton play, signature every
  step, old build against new).
- `alienus`: the walker owns the body while LIBER. pugna returns before
  the motion; a jump that cancels a strike only reports SALIT.
- Bodies more than 1.6 apart in height do not touch (only with terra):
  otherwise a strike on a cliff edge hit slimes below.
- `externus` cannot be a name: latina.h makes it `extern`.

## 2026-12-28 - `aliena`: a creature the caller moves

- For the boss (lib/gigas.c). Strikes on it are only counted (`accepti`,
  `acceptum`); distances to it are measured from its side, not its middle
  (`_eminentia`). Fights without one are bit for bit the same: 24 seeds
  x 7200 steps of automaton play, one and two players, signature every
  step, old build against new. That comparison caught a first version
  which also changed big slimes.
