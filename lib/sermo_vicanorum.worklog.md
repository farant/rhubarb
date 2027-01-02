# sermo_vicanorum, sermo_bulla, ambulator_sermones: worklog

## 2026-12-30: villagers speak

- `sermo_bulla` was cut out of `sermo_mercatoris` so that several speakers
  share one kind of bubble. `SermoAreae` holds the rectangles already drawn
  this frame: a later bubble moves up instead of covering an earlier one. The
  merchant is drawn first, so trading is never covered.
- At most one villager speaks to the player and one pair is overheard at the
  same time. Villagers do not start while the merchant is talking.
- Lines are data: `linguae/<pack>/vicani.tsv`. The most specific line that was
  heard longest ago wins (trade before place before time).
- The talks (`colloquium:ID:PART`) stand in every pack with the same ids, so a
  crow and a badger can talk with each other. A new talk must be added to
  every pack.
- `incola_vitae_ars` must follow `incola_vitae_praescriptum`; both take the
  clothes from `_vestitus`. probatio_ambulator_sermones compares them.
- The distances are in world units and were chosen by eye in the hill town:
  6 to be spoken to, 9 to lose the voice.
- (Bubbles through walls: cured the same evening, see below.)
- Known: nothing in the game calls `eruditio_verbum_discere` yet except the
  option `-verba`, so the English glosses do not appear in normal play.

## 2026-12-30 (evening): no speech through walls

- `ambulator_sermonum_conspectus` walks the straight line between the two
  heads (2.6 above the feet) over the height table of the ground
  (`mundus_solum_summum`), the same table that keeps the camera out of walls.
  A well or a parapet does not hide anybody; a house does.
- The table holds one height for each cell, so the room under an arch counts
  as open (the arch is a separate layer, `tegmina`).
- Hidden for 600 ms: the villager falls silent and the bubble fades. Shown
  again: at once. Somebody who comes from afar counts as hidden until seen.
- A talk needs both speakers in sight.

## 2027-01-01 - Welsh, macrons, one Cardo

Salamanders speak Welsh (Fran), so the town smith does; LINGUA_CAMBRICA
stands last in `enum Lingua` because the numbers are saved. The crows'
stress accents became macrons. Both packs read one font,
`linguae/latina/latina.ttf`, cut from the full Cardo with
`tools/litteras_secare.pl` (pure Perl, no fontTools): the 132 letters the
old file had keep their outlines and widths. The Welsh pack names it as
`../latina/latina.ttf`.
