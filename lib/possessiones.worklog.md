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

## 2026-12-29: old and new builds share one save

- The bow first went into the skill line and raised its version (3). Builds
  without the bow kept such a line word for word but could not use it: the
  player had no skills there. The skill line is version 2 again, exactly as
  before, and the bow has a value of its own, `possessiones.arcus`. A value a
  build does not know stays in the file when that build saves.
- Rule: a value that exists never changes its format; a new part gets a new
  value and raises `POSSESSIONES_GRADUS`.
- `possessiones.gradus` is the highest number that ever wrote the save. A
  save with a lower number is copied to `*.ante-N` before anything is
  written; without the copy it is not opened. The same contents are not
  copied twice, and an older build does not lower the number.
- Lines of version 3 (written by test builds for a day) are still read and
  split into two at the next save. A build older than the change cannot read
  them until then, but keeps them.
- If the skill line is unreadable the bow's line is left alone too: its
  points come from the skill line, so it would be cut down.
- Tried with the real older library (trunk 89aa35587) and the new one taking
  turns on one practice save: acorn skills, points and acorns came through
  both ways, and the bow survived the older one's saves.

## 2026-12-29: the melee tree has its own value too

`possessiones.ictus`, one line ("ictus 1 ..."), read after the skill line
like the bow. The other two lines did not change by a byte. The grade is 3
because the start menu took 2 on its branch.

## 2026-12-29: joined with the start menu's save (step V)

The start menu (3f220370f) already writes step IV without the melee line. If the
joined build also said IV, a playtest save at IV would gain the melee line with no
".ante-N" copy beside it. So the joined build is step V: a save at IV is copied
once, opens with every melee point free, and keeps name, figure and place.
Test: section `quarta` in probatio_possessiones.c.

## 2026-12-29: points handed back at opening

`_aperire` calls `artes_conciliare` after it has noted what the file holds, so
points handed back count as a change and the next save writes them. Closing
without a save loses nothing: the same happens at the next opening. The step
stays V. Test: section `communia`.

## 2026-12-29: the character's own day (step VI)

`possessiones.tempus`, one line "1 minute season days": time of day in
minutes (0 to 1439), season (0 spring to 3 winter), days into it. No other
line changed. Older builds keep the line without knowing it. A line that is
damaged, out of range or of another version counts as none, like the place.
A save from before step VI is copied to `*.ante-N` once, as always.

## 2026-12-30: learned letters and words (`eruditio`, step VII)

- Two text values per language: letters in the order they were found with
  how often each was practised (`5:3,17`), and word ids. The sign numbers
  of `kana.h` are part of the save from now on.
- Step VI belongs to the hour and season of a character
  (`claude/project-thread-om6otm`), which is not in this branch. When the
  two are joined, keep VII and both fields.

## 2026-12-30: steps VI, VII and VIII joined

One save now holds the day (VI), letters and words (VII) and the carved
stones (VIII). They are separate values, so a file of any earlier step,
or of either branch alone, opens with everything it had; what it lacks
starts empty. Test: section `iuncta`.
