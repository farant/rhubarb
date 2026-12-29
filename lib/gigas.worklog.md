# gigas worklog

## 2026-12-28 - the mossy golem boss

- The boss occupies one creature slot of `Pugna` with `aliena` set: the
  fight finds it, blocks bodies and collects strikes (`accepti`,
  `acceptum`), but does not move it or take its health. All rules live
  here, so the fight room, a dungeon floor and the walker can share them.
- `gigas_gradi` is for its own room (writes the exit, lets a standing
  player help up the other). `gigas_curare` is the boss alone, for
  callers that step the fight themselves.
- Heights come from `Pugna.terra`. Waves, slam and sweep do not reach a
  player whose ground is more than 2 above or below.
- Tuning by `gigas_automaton` over 24 seeds: it stands in sweeps, so it
  is a weak player. With the default numbers it wins 3 of 24 alone and
  18 of 24 as a pair, fights last 30 to 50 seconds. A person should do
  better; the numbers are settings (module `gigas`).

## 2026-12-28 - waves invisible in the dungeon hall

- Fran saw it: in the dungeon the ring did damage but could not be seen.
  The drawing clipped the stones to the boss's own room, centred on the
  origin; a dungeon hall lies elsewhere, so only stray stones showed in
  other rooms. Now the caller says where the walls are
  (`gigas_fines_ponere`, after `gigas_ponere`); rules and drawing both ask
  `gigas_intra_fines`. Without limits (open ground) the ring is whole.
- The drawing now also follows `Pugna.terra`, so circles, stones, dust
  and the golem lie on the ground at its real height.

## 2026-12-29 - the troll, and more than one boss

- `GigasGenus`: GIGAS_LAPIDEUS is the golem, GIGAS_TRUX the troll. Same
  creature slot, openings, stages and `gigas_quatere`, other attacks:
  club strip, leap onto a circle, whirl (circle that follows it), charge
  (strip to the wall). Aim is fixed at 65% of the warning. Charging into
  a wall is the longest opening. In the air it cannot be hurt.
- Angry (stage 2 and 3) it repeats, and the last of a club chain becomes
  a leap at whoever dodged. Stage 3 clubs also send a wave.
- After a club, leap or whirl the act is HAERET; the drawing tells them
  apart by `prior`, so a chain that changes act must set `prior`.
- Several: `gigantes.c`. The fight does not push two `aliena` bodies
  apart, so it does that itself, and it limits who may attack through
  `Gigas.cedit`. With one boss every call is the old one: golem fights
  over 8 seeds are bit-identical to before.
- Tuning with `gigantes_automaton`, 24 seeds, no skills, won alone / as a
  pair: golem 3 / 18, one troll 8 / 21, two 1 / 8, three 0 / 4. The
  first numbers let it win 24 of 24 against one troll. It has no
  skills, so with skill points the groups are meant to be fair; that is
  not measured. Numbers are settings (module `trux`).
