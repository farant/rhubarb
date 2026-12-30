# aliger - worklog

## 2026-12-29 - first version of the flying machine

Fran's Retro Diffusion model (`volans.glb`, 63 separate parts, no rig) is
animated in code; nothing was bought.

- `aliger` is the flight itself, with no picture and no player: energy
  flight. The drag is fitted so that hands-off gliding settles at
  `celeritas` along a `lapsus` degree slope, whatever `gravitas` is, so
  those three can be tuned apart from each other.
- Below `tarditas` the nose may only point down (`TARDITATIS_CASUS`). That
  is the whole stall: it cannot hover, and it always recovers by itself.
- The downstroke alone pushes, but `impulsus` is the average over a beat.
- `lenitas` limits the sink rate close to the ground, so an untouched
  glide lands softly.
- `aliger_lusor`: the jump button pedals, so `salire_vult` is cleared each
  step. `retro_tentus` stops a stick still held back after touchdown from
  taking off again at once.
- `sessor_positura` starts from the rest pose, not the walk pose. Limbs of
  one bone are stretched (0.6 to 1.35) to reach the pedals; limbs of two
  bones bend. The rabbit's legs start far below the waist under a long
  skirt, so its seat point is moved up (`TUNICA`).
- Bone finding is copied from `unda_positura`. A third pose module should
  turn it into a shared one.

Known limits: the machine goes through tree crowns (only trunks are
solid), and the tired state is only visible as the wings stopping.

## 2026-12-29 - slow-flight drag (two mistakes in one evening)

First version: with the nose held up and pedals always turning it climbed
for ever (+67 units per minute). Adding drag that grows as the wings slow
(`TARDA`, inverse square) stopped that, but below about 13 u/s the drag at
the resting slope was then larger than the pull: a slow machine stayed at
8 u/s and never recovered. The Mac run of `lapsus` caught it.

Now the extra drag is charged only for asking the wings to lift: when the
stick is pulled back, or when the path is above the resting slope. With
the stick at rest it is zero at the resting slope, so the drag there is
always below the pull and the speed comes back from any start.

`probatio_aliger` checks both sides: `reditus` starts at every speed from
3 to 30, `ascensus` sweeps stick positions for "always pedalling" and for
"pedal, rest, pedal". On a finer grid the best rhythm just keeps its height
(-0.2 units per minute). Raising `impulsus` to 6.5 opens a climb again
(+14 per minute).

## 2026-12-29 - Fran flew it: climb freely, keep the weight

Fran on the MacBook: "pretty free mobility", nice to climb; the difference
from creative mode should be momentum, not a limit. So the endless-climb
rule is gone and its test is turned around.

- Pedalling never tires (`vigoris_tempus` 0; a positive setting brings
  stamina back) and gives POWER, not a fixed push: slow wings pull harder.
  So both a climb and level flight settle at a speed of their own. Stick
  back: about 5.6 up at 9 forward. Stick at rest: 1.6 up at 23 forward.
- Above cruising speed the drag grows by the power 1.4 instead of 2, so a
  dive keeps its speed. A 2.5 s dive and a pull gives back 28 of 69 units
  without pedalling (it was 19).
- The slow-wing drag is off while pedalling, and capped below the pull at
  the stall angle. Without the cap the machine could hang at 3 u/s with
  the stick held back.
- Tree crowns are soft (`arborum_comae`): the path is turned along the
  leaves and the machine is pressed out, at most 9 units per second.
