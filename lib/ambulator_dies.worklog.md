# ambulator_dies worklog

## 2026-12-29: each character keeps its time and season

Before, every start of the walker was summer, day 0, 11 o'clock, and the
clock stood still without `-dies`. Fran asked for normal days, seasons every
three days, and saves that remember both.

- `possessiones.tempus` holds minute, season and days into the season. The
  weather is not saved: it follows from seed, season, day and part of day, so
  it comes back by itself (`_diem_reddere` clears `aura_valet`, which makes
  the weather start at full strength instead of drifting there).
- `_diem_reddere` (tools/ambulator.c) puts the character's day into the world
  after its save is opened. `_diem_curare` writes the world's day back each
  frame, but only after that (`dies_redditus`): a run that never restored the
  day must not overwrite it. It waits while the black veil moves, because the
  season has not changed yet although the day is already counted.
- The file is written when the day or the season changes, and with every
  other save (acorns, skills, dungeon, leaving).
- A saved day wins over `-hora` and `-tempus-anni`. They are the start for a
  character without one. In play, t and T move the clock and X changes the
  season; both are then saved.
- Only in the common world (seed 7, 256 wide), like the place. Runs with
  `-passus` neither read nor write it, so reference pictures stay as they are.
- The minute is rounded DOWN when written and read as its middle. Down: days
  are counted when the clock passes 5; someone leaving at 4:59:50 must come
  back before 5, or a day is lost. Middle: otherwise the binary fraction can
  lose a minute at each start.
- Default day: setting `dies.secundae` (1200) and `dies.tempori` (3 days per
  season) in the settings table, only when a person plays in endless ground.
  `-dies` and `-tempus-dies` win over the table; `-dies 0` stops the clock.
