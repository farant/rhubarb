# ignis: worklog

## 2026-12-29 blast, sweep, fuse

- The line to a body does not end at its nearest point but 20% further
  towards its middle: the nearest point often lies on the ground or
  against a wall, and rounding then hid neighbours at random.
- Only CORPORA_FIXUM and the ground stop a blast. Doors (DUCTUM) do not,
  as in the brief ("static bodies").
- A chain never explodes in the same step: lighting only sets a fuse of at
  least one step. So one loop in index order is enough and nothing calls
  itself. Neighbours are lit from their own test, not from the caller's
  list, because that list may be full.
- Sweep: conservative advancement of a sphere, moving things taken
  backwards along their speed. Turning is ignored: only the straight
  motion counts. The engine lets a 60 m/s ball through a 4 cm board that
  comes towards it in 47 of 50 throws; the sweep reports all 50.
- Test trap: several random draws inside one call. C does not fix the
  order, gcc and clang differ, and the pinned hash differed for that
  reason alone. Draw into variables, one per statement.
- Planted faults (16), each caught by the scene written for it, control
  green: no wall test, no falloff, push at the middle, no top speed,
  sender included, target flag lost, DUCTUM included, list overrun, chain
  at once, threshold ignored, later fuse wins, movers taken as still,
  last hit instead of first, sender in the sweep, hole ignored, capsule
  side ignored, step too long.
- Demo tool: from the second picture of a run on, a green striped triangle
  covered the left edge. `captura` keeps its read-back buffer in the arena
  it is given; the tool gave it a frame arena and rolled it back, so the
  PNG writer overwrote the picture. Roll back BEFORE the capture (as
  tools/vorago.c does). Screen output was never affected. Check: a picture
  taken third in a series equals the same picture taken alone.
