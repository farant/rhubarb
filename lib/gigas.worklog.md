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
