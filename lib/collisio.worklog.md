# collisio worklog

## 2026-12-26 — first version

Written for the second Ginger Ale game (saltator), but with no game and
no renderer in it, because a physics module may build on it.

- **One axis at a time, x, z, y, each swept exactly.** The whole path is
  checked on every axis, so speed never tunnels. A diagonal move is
  three straight ones; at corners that favours landing on a ledge over
  bumping into its side only when the horizontal move clears it first.
- **Snap to the face.** After a contact the position is copied from the
  face that stopped it, so standing for hours gathers no error. The test
  rides a platform for 1,000 steps.
- **Tolerance 1/1024.** Touching within it is not overlap. A body that is
  deeper inside a box is not stopped by it: it can walk out, and nothing
  throws it across the level.
- **A moving box** carries what stands on it and pushes what is in the
  way. A body squeezed between two solids gets `compressum`; the caller
  decides what that means. The box always completes its own move.
- **Checked against a slow reference** (2,048 tiny steps per axis): 2,353
  random free starts among 24 boxes, no disagreement above 0.01.

Not here: slopes, rotated boxes, a broad phase. Cost is linear in the
number of boxes.
