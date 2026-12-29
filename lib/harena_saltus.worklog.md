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
