# charta_stilus / charta_signa: worklog

## 2026-12-31 First still picture of the island

- `charta_stilus` is paper, pen and inks; `charta_signa` is the little drawings
  (mountains, trees, castles). Neither knows the island. The island's content is
  in `tools/charta.c`, which builds it the same way as `tools/ambulator.c`.
- Mountains take a real west-east height profile of 49 points, so a peak on the
  map has the outline of that peak. Signs are drawn from north to south and each
  one first clears the paper behind it (`charta_tegere`).
- Trees are placed by counting the game's own trees and their species.
- Two runs on the Alienware gave the same PNG byte for byte. Not compared
  between machines: the height samples are floats, so small differences are
  possible there.
- Not done: tests, the entries in strata.stml and docs/ginger-ale.md, the house
  formatter and the lint gates (this was committed on Windows).
- The hill town is not on the map: it has no place on the island yet.
