# pugna_ictus worklog

## 2026-12-29: a skill tree for the melee swing

Fran liked the bow's tree and asked for one for melee. Same shape (7
branches of 3, 28 points), its own page, each point counts on every page.

- What changes the swing itself is written into `PugnaAthleta` before the
  step (`pugna_ictus_ante`), because the hit test, the lunge and the
  combo timing live in `pugna.c`. All those fields are 0 without skills and
  are not part of `pugna_signatura`. `probatio_pugna_ictus` compares 2000
  steps with and without this library: equal bit for bit.
- Everything after the hit happens in `pugna_ictus_gradi`, between the fight
  and the elements, so a blade that hits also freezes in the same step.
- Quake reports an ordinary slam event from `pugna.c`. That is why barrels,
  dust, sound, Big slam and Thunder slam work with it without extra code.
- The last hit is always the third gesture (`PUGNA_ICTUUM - I`); longer
  combos repeat the first two. No new animations were needed, so it works
  for every character.
- `vibrat`, `longe` and the `concussio` fields are only there for the
  picture, which therefore needs no combat numbers.
