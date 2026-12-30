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

Known limits: the machine brushes off tree crowns (only trunks are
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

## 2026-12-29 - three finds after free climbing

- Quitting in the air: the saved place is now the last dry, gentle ground
  the machine flew over (looked at twice a second), in the same saved line
  as before. Loading already moves the character to the nearest cell they
  can stand on.
- On the ground, pedalling straight at a boulder held the machine there
  forever. It now turns towards the lower side until the way is free.
- "Pale patches with straight edges in the sea" was not the sea: the
  opening of the horizon ring was a fixed square, so while the distant
  tiles were still being built a gap showed the sky below the horizon.
  `terrenum_vivum` now keeps the opening inside the square of tiles that
  exist. Settled pictures are byte for byte the same.

## 2026-12-29 - the camera shook while climbing and flapping (Fran)

Measured in `probatio_aliger_lusor` (section oculus_quietus): in a steady
climb, how much the camera target's velocity changes from one frame to the
next, and how much the camera's pitch moves.

- Each wing beat pushed the machine, so its speed and (stick full back)
  its climb angle went up and down with the beat: 2.6 degrees of camera
  nod. The push is now even with the same mean; the beat is only drawn
  (`aliger_statuam_locare` lifts body and rider by 0.1 with the wings).
- Physics runs in fixed steps of 1/120 s, frames do not. With 16/17 ms
  frames some frames got one step and others two: jumps of up to the whole
  flight speed. `aliger_pingendam_implere` gives the state between the last
  two steps, and picture, rider and camera all use that (`picta`).
- After: at most 0.010 u/s per frame and 0.000 degrees, at 30, 60 and
  about 150 frames per second and two uneven patterns.

## 2026-12-30: the machine as a mount

- D-pad right (key G) calls it, A (E) gets on, B (E) gets off. D-pad left stays free, d-pad down stays the cannon. LT + left stick click is gone.
- `aliger_vocatio` drives the empty machine kinematically, not through `aliger_gradi`: arriving is a promise, flight physics is not. It rolls if a straight line of ground samples is dry and gentle (seven directions behind the camera are tried), otherwise it flies in; a rolling machine that gets stuck or takes 7 s takes off. Branches do not stop it.
- The place next to the player is chosen again when they walk 3 units on. Water counts only when nothing dry is near. No place at all: the call is refused and nothing changes.
- A button that got you on must be released before it beats the wings (`saltus_tacet`), and the pad button is hidden from the walker until then.
- Getting off in the air is refused, so the machine is never lost by hand any more. It still disappears when the player is carried elsewhere while riding (`purgare`).
- Getting on and off: the body travels on a small arc for 0.45 s and the drawn pose is mixed between walking and sitting per bone, in world space (`sessor_posituram_locare`, `sedet`).
- Castle hills are steeper than 0.6 per unit, so a call there was refused although the grass was open. Order now: gentle dry spot, steep dry spot (up to 1.3), water. A refused call shows "No room here" for 1.8 s.
- Facing: it stops facing where the camera looks, not where the walker faces, so the camera does not swing round when you get on.
- Brake (tester's find): getting on at a beach rolled the machine 25 units into the sea with nobody steering. `mota` is FALSUM on mounting; until the first pedal or stick input the brake holds.
- Getting off in deep water put the character inside the machine (no walkable cell beside it). `_exitum_eligere` now tries the same three sides again in water, 2.6 away.
- A B that closes a workshop panel and is still held no longer counts as a new press for the machine.
