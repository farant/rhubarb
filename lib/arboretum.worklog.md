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

## 2026-12-28 six new rows: fir, beach grass, cattail, blueberry

- Fir and blueberry each have TWO rows with one generator: a forest fir
  and a wind-bent one above the trees, a tall bush and a mountain mat.
  A row has one set of models for all its places, so a plant that looks
  different in two biomes needs two rows.
- `ventosa` (set in `aptare`, off by default): the plant was shaped by
  the wind, so the tiles turn it by at most 20 degrees from +x instead
  of at random. Bent firs and beach grass use it.
- Cattails stand 0.7 below to 0.25 above the local water, lakes and
  river shallows included. Known: the terrain does not know salt water,
  so a few stand in the sea where a meadow or swamp reaches the shore.
- probatio_terrenum's forest counts use the first five rows only: fir
  takes a share of the spruces and moved them.
