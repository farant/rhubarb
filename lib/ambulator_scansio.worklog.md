# ambulator_scansio worklog

## 2026-12-31: climbing joined to the walker

- The OLD climbing in mundus.c is live in the walker: mundus_lusor sets
  `scandere_potest` as soon as the figure has a "hang" cycle, and the
  remade fox, raccoon and mushroom have one. It grabs any scandible cell
  while jump is held. With both on, the old one grabbed the wall in the
  frame after ours let go and carried the player to the roof. So while
  ours is valid it sets `forma.cyclus_pendendi = -1` every step. With
  -scansio 0 nothing changes.
- A tap must never grab. "Not rising + button held" was not enough: a
  second tap in the air, falling, grabbed 8 times in 1500 random moves.
  The button must now be held for 0.25 s; a jump held from the ground
  passes that before it stops rising (0.34 s).
- The triangles near the player are copied on the main thread (statues
  may leave), edges and holds are found in a worker.
- The scansor's hand end is the middle of the palm, the figure's hand
  node is the wrist: 0.04 to 0.06 apart, not an error.

## 2026-12-31, second note: real houses and cliffs

- A region stays trusted for grabbing up to REGIO_FIDES (5) from its
  centre and is renewed from REGIO_PROCUL (3): a jump alone moves the
  body more than 2, and with one limit the player never grabbed at the
  top of a jump while the worker was still building.
- Inside corner between two houses: a hold at the end of a band pulled
  the chest through the second house's wall, since only a thin ray was
  tested. Now the body has sides (`_latera_vacare`), never crosses a
  wall (`_corpus_excludere`) and does not hang inside solid
  (`_corpus_patet`). Section "vicinus" of probatio_scansio: nearest
  0.26 from the wall; -0.18 with the exclusion taken out.
- The camera's aim point sat under an overhang, so the free distance was
  0 and the camera went into the figure. While `corpus.scandit` the line
  now starts at the first free air within MUNDUS_OCULI_SCANDENTIS.
- Getting up: flat ground is now looked for up to 1.4 behind the edge
  (was 0.8), which ends the creeping along rounded cliff tops.
- Limits: smooth walls whose joints are only in the texture have no
  holds (castles 1 and 2).
- The stick's meaning on the wall is fixed when it is pushed
  (`iussum_*`) and stays until the stick itself moves by about 20
  degrees. Read anew each step, "up" became "left" after a leap round a
  narrow pillar, then "down", and the hands let go (3 of 4 real-time
  runs in the town). Leaps that turn the body now also cost more.
