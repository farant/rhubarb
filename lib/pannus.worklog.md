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
