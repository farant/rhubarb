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
