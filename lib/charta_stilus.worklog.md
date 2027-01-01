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

## 2026-12-31 Half-explored map and the closer drawing

- `charta -iter X,Z,...` draws only what a traveller knows. A 136 x 136 grid of
  64-unit squares holds 0 unknown, 1 glimpsed, 2 visited. Glimpsed is a real
  line-of-sight test over the highest ground of each square. The land is masked
  by that grid only; found castles, camps and caves come from the distance to
  the path (in the game: one bit each). The walk in the picture is made up.
- The choice and place of every sign do not depend on what is known, so the map
  never rearranges itself as it fills in. A sign is drawn whole or not at all.
- Closer drawings (`-pixela 9000`): pen widths stay, signs grow with the 0.6th
  power of the scale, wide rivers get two banks, every tree sign stands on a
  real tree. Sign choice depends on the scale, and the noise and tree grid start
  at the picture's corner: a cut-out made with -cx/-c_z is NOT identical to the
  same part of a larger drawing. Tiles for the game need world-anchored grids.
- Time at 9000 x 9000: about 240 s, of which 144 s counting trees and 50 s PNG.

## 2026-12-31 Pieces that join, and the map that fills itself in

- The island's content moved from `tools/charta.c` to `lib/charta_insulae.c`
  (game layer); the tool only composes pieces now. Four pure stages: ground
  (`ChartaFundus`), plan of one scale (`ChartaConsilium`), forest of a piece
  (`ChartaSilva`), the piece itself.
- No seams, because: a piece is a window into the whole sheet
  (`charta_fenestram_ponere`) and all arithmetic stays in sheet coordinates;
  a line's tremor comes from its own end points, no longer from the order of
  drawing (so lines differ slightly from the first pictures); the blur of the
  coast mask is a direct mean of three, since a RUNNING sum rounds differently
  depending on where the row starts; coast distances are read with a margin of
  160 pixels because the waves reach 130.
- The plan reads 8-unit fields of the whole island instead of full-size ones.
  That is where the time went before: whole island at 3072 pixels now takes
  4 s island + 12 s ground (finding castles and caves) + 0.05 s plan + about
  2.6 s for all 36 pieces on 7 workers (it was about 20 s of drawing).
- `charta_viva`: ONE job at a time, nearest changed piece first; a piece is
  redrawn only when a square of knowledge near it changed. The job draws in a
  short-lived arena and hands over only the picture (1 MB), otherwise each
  finished piece would keep about 8 MB alive.
- `compile_tests_fontes_generare.sh` on Windows leaves the new files out of the
  first list. Run it on a Mac.
