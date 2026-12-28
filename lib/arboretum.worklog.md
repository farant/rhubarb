# arboretum - worklog

## 2026-12-26 - moved out of the walker (main-loop split, slice 8)

The code that makes the trees of four seasons and the granite rocks came
from `tools/ambulator.c` (`_betulas_parare`, `_acera_parare`,
`_coniferas_parare`, `_saxa_parare`, `_formam_metiri`,
`_arbores_longinquas_ponere`). Seeds, ages and every generator parameter
are unchanged; the 32 reference pictures and a scripted year (summer,
autumn, winter, spring) are byte-identical.

- The library makes models and fills tables. It prints nothing and keeps
  no clock; the walker still reports counts and times.
- `arboretum_longinquas_legere` returns a table and does not touch the
  distant terrain, so a caller with two distant rings can give the same
  table to both.
- The struct is big (four seasons of model lists): keep it inside another
  struct or in a piscina, not on the stack.
- Known coupling, left as it was: the walker's castle plants use yellow
  birch models 2 and 5 by number (`SITUS_BETULAE_FORMA`), so they depend
  on the order of ages here.

## 2026-12-28 species come from the game's table

- The five species are no longer known here. A game passes an array of
  `ArboretumSpecies`; the walker's own list is `lib/ambulator_silva.c`.
- The order in that array IS the species number (models, distant tree
  materials, castle plants). Append new rows, never insert.
- `aptare` may be NIHIL: the generator then gets "aetas" and "apertura"
  and the trunk radius runs between `truncus[0]` and `truncus[1]`.
- Radius 0 means the player walks through the plant (grass, shrubs).
- Proof of the move: every tree, size and age in 36 test areas equal
  before and after, and all walker picture sets byte-identical.
