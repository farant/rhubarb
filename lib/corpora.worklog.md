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
