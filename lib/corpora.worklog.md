# corpora - worklog

## 2026-12-28 - the world and the solver

Written from general knowledge of the published "soft step" method (small
substeps, soft contacts, a second pass without softness). No other
engine's source was read.

- State is one block of arrays joined by index, plus the tree's block.
  Save is two copies and a checksum. The work memory is separate and
  holds nothing between steps. Allocation happens only at creation; with
  workers, opifices makes one arena per job.
- Shape pairs are kept sorted by shape number. New pairs come only from
  shapes whose wide box changed. A pair left out for lack of room marks
  its shape, so the next step looks again.
- Workers read the state and write to their own arena. The owner writes
  everything back in a fixed order. That is the whole reason why the bits
  do not depend on the number of threads.
- The softening gives back 2.9% of every normal impulse. Friction and
  rolling resistance limited by it were 2.9% too weak: a box on a ramp
  slid 3% too far. `onus` adds that part back, but only at points that
  carry load. Taking the larger of the old and new impulse instead gave
  friction to unloaded corners, and a stack of ten needed twice as long
  to settle.
- Fast bodies: conservative advancement against static shapes, with a
  lower bound of the distance along one axis. Shapes that already touch
  cannot use it (long bodies turn through a thin wall), so then a small
  sphere in the middle is stopped instead, and the speed into the wall is
  removed. Three earlier versions let 48, 32 and 6 of 200 bodies through.
  4000 random throws at a 2 cm wall, up to 190 m/s: none passes.
  Moving bodies can still pass through each other.
- The turn between two orientations is fastest in the middle of a
  straight blend, so the bound is chord / distance to the origin.
- Free spin about the unstable axis loses energy (39% left after ten
  seconds at 20 rad/s). The implicit step never gains any.
- `Nodus` holds the three numbers of a pair that every step reads. With
  5000 sleeping boxes a step fell from 0.55 to 0.10 ms.
- Tight boxes are compared before the contact search. The skipped result
  must be cleared: the threads test caught uninitialised bytes in the
  state.
- A ground box may be at most 1000 times wider than thick
  (corpora_forma refuses thinner solids).

## 2026-12-28 - ground with a hole (step 4)

- `corpora_solum` finds the contacts, the world keeps them in the common
  pool with `forma_b == FORMA_SOLI`, and the solver treats the ground as
  a massless body that moves only along the contact direction. That is
  why a moving hole gives no friction.
- Seen from a body the rim is concave, so a flat-faced solid can only
  touch it with corners and edges. No face test is needed and every
  contact is exact.
- The corner rule matters most: a bottom corner less than 15 mm in the
  ground always counts as ground, also when the rim passes over it. An
  earlier version let the vertical edge above such a corner touch the
  rim. The push was sideways, and a hole at 5 m/s threw a crate 1.2 m.
- A corner between the circle and the receding wall misses the circle.
  Its edges are clamped onto the rim (`_sub_ora`), else 3 of 3021 random
  solids had no contact at all.
- The judge in probatio_corpora_solum walks the rim in 2000 points and
  measures depth against every face. It finds a graze late by about 5 mm,
  so contacts reported up to 2 mm early are not errors.
- Crate on the rim: tips at 1.370 m from the middle, computed 1.414. The
  hole moves on while the crate starts to lean, and one degree of lean
  is what counts as tipped.
- The saved state grew (version II), so the fixed hash of probatio_corpora
  changed. Hash over placements and velocities alone, old and new
  library: both 0x2F516CB9. The motion did not change.
- Planted faults, each caught by a named scene: corner rule removed, cone
  test open, rim always up, no rim, ground always up, no waking, no top
  speed, no growth limit.

## 2026-12-29 - pairs and boxes without the big records, same bits

Two costs grew with sleeping bodies. `_iunctiones_purgare` opened every
`CorporaIunctio` (about 500 bytes, 27,000 of them with 5,000 bodies
asleep) to ask whether its shapes had moved; it now marks the bodies with
a moved shape in the step scratch (`opus.agunt`) and asks the 12-byte
`Nodus` first. Merging the new pairs walked the whole order twice; the
order is sorted, so `_locus_paris` gallops and bisects, and the tail moves
with memmove. The free list is popped in the same order as before, so
places and digests are identical.

`corpora_forma_capsa` turns four corners at a time. Only difference from
the old loop: between corners at exactly 0 and -0 either may win, which
adding a margin erases (with margin 0 only the sign of a zero in the box
could differ).

Alienware, one thread, other work running, minimum of three, 500 awake +
5,000 asleep: pairs 0.505 -> 0.175 ms, solve stage (contains the box
updates) 1.39 -> 1.23 ms, whole step 3.22 -> 2.72 ms.
