# pannus worklog

## 2026-12-30 - first version (raccoon's jacket)

Position based dynamics: velocity from forces, then 4 rounds of threads,
stray limits, limbs. The order in a round matters: limbs last, so a limb
always wins over a thread or a limit.

- **The rest shape already holds the weight.** Gravity acts only as the
  difference between world gravity and body gravity. An upright still
  figure therefore keeps the modelled shape to within rounding, and a test
  holds that.
- **Points live relative to the figure's origin, in world axes.** The
  figure's own movement comes back as a force (`inertia`) and as air
  (`aer`), both smoothed over 0.05 s, because game time comes in whole
  milliseconds.
- **Laxitates.** Where the modelled jacket is already nearer to a limb than
  the margin (or inside it: tail at the slit), that rest distance is what
  the limb may enforce. Without it the cloth would jump off its rest shape
  in the first step.
- A point on the far side of a limb's axis leaves along its own rest
  normal, not backwards through the body.
- `corpora` was read first: it is rigid bodies only, nothing to reuse here.

`pannus_statua` slices the stiff parts with horizontal planes and rays from
the body's axis to get the net, then ties each vertex to a cell with a
remainder in the cell's own axes. At rest the vertices come back to where
they were.

Cost on the mini (M-series, -O2): about 0.17 ms per call at 60 calls a
second, 140 points and the whole jacket surface.

## 2026-12-31 - cost, and MSVC with small structs

Alienware (MSVC /O2 /fp:precise): 0.61 ms per call, 3.5 times the mini.
MSVC passes and returns our three-float StereometriaVector through memory.
Writing the three hottest loops with plain f32 (limb sieve, threads, vertex
cell) brought it to 0.37 ms; clang gained nothing. The film frames are the
same byte for byte on the mini (cksum over 120 frames).

Walker on the mini, 8 alternating runs: 444 frames without cloth, 436 with
(-2%). Measure on/off in the order 0 1 1 0: a machine that warms up makes
whichever comes first look different.
