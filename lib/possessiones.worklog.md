# possessiones worklog

## 2026-12-29: two ways the shared save could be lost

- Move from `build/ambulator/` to the home folder. If the old file was in
  use or unreadable, the walker created an empty home save, and the move
  was never tried again. `possessiones_transferre` now tells "nothing to
  move" from "move failed"; on a failure the walker says why, runs without
  saving and tries again at the next start. The copy is written as
  `*.transitus`, read back, compared, and only then renamed.
- A skill line that cannot be read (damaged, or from a newer build) used to
  become a new tree and was overwritten at the next save. The line is now
  kept word for word, the rest of the save works, and skills are not saved
  in that run (`possessiones_artes_ignotae`). Before anything is written a
  copy of the whole file is laid beside it, `*.artes-HEX`, once per distinct
  line; without that copy the save is not opened at all.
- An old file damaged for good therefore blocks saving until somebody moves
  it away. That is meant: nothing is thrown away silently.
- The dungeon tool's `build/harena/artes.txt` is no longer overwritten when
  it cannot be read.
- Rehearsed on Windows with a practice home: old save held by a second
  walker twice (nothing created), then released (77 acorns, all items, 8
  pets arrived).
- Who already started a build with the fault has an empty home save beside a
  full old one. A home save in which nothing was ever written counts as
  absent: it is set aside (`*.prior-N`) and the old one moves in. "Never
  written" is read from the index (no time, no summary), not from the
  contents: a player who spent everything must not get the old acorns
  again. A home save with anything of its own is left alone, and so is the
  old file, always.
