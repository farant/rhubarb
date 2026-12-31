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
- Known: a bubble is drawn over walls, so a villager just behind a wall can
  be read through it. The camera inside a wall shows only bubbles.
- Known: nothing in the game calls `eruditio_verbum_discere` yet except the
  option `-verba`, so the English glosses do not appear in normal play.
