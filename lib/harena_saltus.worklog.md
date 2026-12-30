# harena_saltus worklog

## 2026-12-28

- Two players are two whole `SaltatorLudus` on one campus. The moving
  platforms are a pure function of the step number, so both copies stay
  equal without any code that couples them. Only the lantern and the
  collected hearts are merged after each step.
- `pugna_gradi` never runs on such a floor. The athletes are written from
  outside, so everything that reads `Pugna` (picture, sounds, hearts)
  works unchanged. `eventuum` must be set to zero by us each step.
- Every rest ledge has a lantern and the platforms repeat, so a level
  that can be finished once can be finished from each lantern on the way.
- Proving a level costs about half a second on average, up to 3 seconds
  (180 levels measured). It happens while the screen is dark after the
  stairs. If that ever feels long: raise the weight of the distance in
  `saltator_via.c`, or prove section by section.
- The dungeon stands still at `transitus == 1` while a platforming floor
  is played. Its next step then goes down as always.

## 2026-12-29: one double jump for everyone, and what you bought counts here

The body of each player is now built every step by `_corpus` from
harena_saltus_mores_corporis plus the athlete's upgrades: run speed
scales speed and accelerations, jump height scales height with the
same gravity (time grows with the root), and air jumps are
`pugna.saltus.aeris` (1) plus feathers.

A level is proved with the plain body and its free air jump, never with
bought items. That is also much faster: the search without any air jump
took up to 3 seconds on some seeds, with one it stayed under 0.1 s
on the same ten seeds. When the player owns upgrades the
search runs a second time with the real body, only so the robot has a
way that fits it.

The flip is picked in harena_pictura from `saltus_usi > 0` and the first
half second of the jump, so any mode that fills those two fields gets it.

## 2026-12-29 - game feel pass

- Stick: from 0.75 on it is full speed, so a slanted stick no longer slows.
- SALIT carries vis 1 (ground) or 2 (air), DESCENDIT the falling speed.
  Other modes still send 0, which means "as before": squash, dust amount and
  landing loudness only react to vis > 0.
- After a fall the view glides from the place of the fall to the lantern
  (`residuum_x/y`); the body is there at once.
- Dust was invisible: `statua_pictrix` drew puffs only when the scene had
  water. Fixed there; dry floors show jump, landing and dodge dust now.

## 2026-12-29 - dash

- Same button, buffer, speed, length and charges as in the fight
  (`pugna.fuga.*`, dash crystals): `pugna_fugam_sumere` and friends are the
  one rule. One dash per time in the air; a second one in the air costs an
  extra charge even when the ordinary one is ready again.
- `saltator_lusor_fugere` only moves the body: straight, no gravity in the
  air, ends at running speed. A jump or a wall ends it early. The speed is
  not kept on purpose: with the slow air braking a dash jump would cross
  half a level.
- Spikes and pits still hurt while dashing (fuga_tuta is about attacks).
- The route finder does not know the dash, so every level is proved without
  it. Levels that REQUIRE it would need a seventh input there.
- After an air dash `tempus` starts past the flip, else the figure flips
  again.
