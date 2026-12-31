# moderamen_fictum worklog

## 2026-12-26 - moved out of tools/ambulator.c

First slice of the walker's main-loop split. `_fictam_agere` and
`_ficte_movere` held the parser and the circle of the smoke run; both
are now here, unchanged in arithmetic (32000 for a full stick, single
precision angle), so old picture sets still compare equal.

What stayed in the walker is what the walker does WITH a reading: the
left trigger means "aim far", X changes the season, and the reading goes
to `ambulator_notitiam_accipere`. No game meaning belongs here.

Kept on purpose, because this was a move and not a change:

- a malformed segment ends the series silently (the pad goes to rest);
  the option `-ficta` is not checked when the walker starts.
- the analog trigger values stay 0; only the button bits are set.
- `tempus_ms` and `sedes` of the reading stay 0.

## 2026-12-31 - the walker feeds the reading into the real gamepad's ring

`_fictam_agere` no longer handles the reading itself. It hands it to
`moderamen_accipere`, and `_moderamina_haurire` does with it what it does
with a real gamepad. `-ficta @FILE` plays a tour (itinerarium.h) through
the same entrance.
