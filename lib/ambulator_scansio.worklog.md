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
