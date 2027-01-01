# Splitting tools/ambulator.c

Agreed 2026-12-31. The walker's main file has about 14,000 lines and 340
functions, and nearly every branch changes it. Of the last 38 merges, 19
conflicted, in 150 places; the worst were the structs (20), the option
reader (15), the step (14) and the usage text (11).

## Goal

Each feature's connecting code gets a file of its own. The walker keeps
`principale`, its loop and the order of the calls. Libraries, not a
framework: no hidden registration, no callback table that runs the loop.

## Shape

- `ambulator_nexus_X` (layer `ludus`): the functions of feature X that
  need the walker's state. The feature's logic stays in the existing
  `ambulator_X` and kit modules.
- `ambulator_cursus.h`: the struct `Cursus` and a small common part
  (`ambulator`, `pro`, `piscina`, `terra`, `constitutio`,
  `possessiones`, hour and season, `tempus`). A feature's own state
  becomes one member struct declared by the feature.
  `ambulator_nexus_oves` is the pattern: the header names the walker's
  struct only as `structura Cursus`, the C file includes
  `ambulator_cursus.h`.
- Options: each feature declares a table (name, kind, limits, default,
  target field, help line); the walker lists the tables, one line each.
- Touch input (the walker on the iPhone, `claude/ambulator-iphone`) plugs in
  after the split as a feature of its own: its layout, struct and options
  live in an `ambulator_nexus_X` file. Where the loop calls it is settled
  when it is wired in.
- The save format does not change.
- Neighbouring one-line entries of two branches simply keep both.

`ambulator-divisio.tabula` lists every function with its step and its new
file. `tools/ambulator_rami.sh -probare` checks it against the source;
`tools/ambulator_rami.sh BRANCH` lists what a branch changes per function
and where that function goes.

## Steps

| Step | What | Lines |
|---|---|---|
| 0 | Proof: checksum, save comparison, scenes, this table | adds only |
| 1 | Option tables | 900 |
| 2 | Shared header, common struct | 600 |
| 3 | Map, sheep, stones, houses, flying and surfing (one merge each) | 700 |
| 4 | Birds, crows, fireflies | 400 |
| 5 | Camp and wheel | 310 |
| 6 | Town, villagers, talking | 480 |
| 7 | Dungeons and doorways | 480 |
| 8 | Combat and skills | 380 |
| 9 | Start menu and saving | 570 |
| 10 | Terrain and water, in three merges, late | 1300 |
| 11 | Drawing, time, reports: as needed | rest |

Steps 1 and 2 run in one go while no other branch merges. Each step is a
pure move in a commit of its own. Suspected bugs are reported, never fixed
in a move. For each step the hashes before and after are written down, so
that a waiting branch merges up to "before", takes "after", and carries
its own changes over with `ambulator_rami.sh`.

## Proof for each step

1. Same options, `-passus 0 -signatura FILE`: identical files.
2. The save written by both runs: `bin/servata_conferre` says `idem`.
3. The fixed pictures of the walker and the other games: no pixel
   differs.
4. The tour of the playtest build (scenes, keys, gamepad) passes.
5. Frame time is not worse.

Not covered: sound, dust and leaves, companions, camps between frames,
and how the game feels.

## Order that must not change

- Step: menu, dungeon, house, skill tree, stones, map, camp or wheel,
  then the world.
- Time of day, season and sheep run before the settings are read (in
  dungeons and houses after).
- Terrain, then the light of the field, then rest counting, then jumps.
- `victus` of the giant is read before the fight and used after it.
- Birds, fight, surfing and flying run before the character moves;
  houses giving way, villagers and the saved day after it.
- `eventa = _x() || eventa` always calls `_x`.
