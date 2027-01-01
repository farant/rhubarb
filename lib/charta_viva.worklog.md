# charta_viva / charta_visus / ambulator_charta worklog

## 2026-12-31 The map in the game

- Two layers in `charta_viva`: layer 0 is the whole sheet and always kept;
  layer 1 is the closer drawing (3 times as fine) and only the pieces inside
  the window the open map asks for are drawn. Up to 72 of them stay (1 MB
  each), the longest unseen go first.
- While walking ONE job runs at a time. While the map is open the world stands
  and up to 4 run together. The result does not depend on that: the suite
  compares runs with 0 and 4 workers byte for byte.
- Every piece carries a counter (`aetas`) that grows when it is drawn again, so
  the screen side uploads only what changed, at most 2 pieces a frame.
- Seams at finer scales had one more cause: two grid points can choose the SAME
  real tree and draw it at two sizes; which one came last depended on the sort.
  Now trees at one spot are ordered by height, then seed, and drawn once.
- `charta_visus` keeps three sizes of each piece (512, 256, 128, box filter)
  because the card's sampler has no smaller levels; pen lines shimmered when a
  piece was shown at a third of its size. Pieces are placed at whole pixels.
- What a character has explored is kept as squares of 64 units, not as indices
  of castles or caves: a later change of the island must not break a save.
  The line in the save is a run length code, under 1 KB in practice.
- `ambulator_chartam_reddere` must run right after a save is opened or closed,
  BEFORE the next `_possessiones_condere`: otherwise the last character's map
  is written into the next one's save.
- The map does not learn while a jump is pending, a curtain is down, or the
  character is inside a house: the coordinates then are not on the island.
- Default: on where a person plays, off in hidden, timed or fixed step runs
  (`-mappa 1` asks for it). Without workers the 12 s of ground reading would
  stand on the game thread.

## 2026-12-31 — found by looking at the running game

- **Blank pieces.** Only pieces whose explored squares had *changed* were
  owed, so paper without any known land was never drawn and stayed flat.
  A new stratum now owes every piece (`_omnes_debere`).
- **Slow filling.** A piece waited for the forests of its nine neighbours,
  also where nobody has been. `charta_tessera_silvosa` says when a forest
  can matter (trees are only drawn on SEEN land); otherwise the slot stays
  NIHIL and the picture is the same. The whole sheet comes before the
  closer drawing.
- **Lost at a restart.** The save is opened before the terrain, so the
  first `_chartam_reddere` had no island key and did nothing; and the save
  is closed after the map is destroyed. Now the record is read again once
  the island is known, and kept in `prima` when the drawing goes away.
- The vine border (`pampinus_ora`) is made once per consilium with the
  sheet's seed, so every gradus has the same plant.
