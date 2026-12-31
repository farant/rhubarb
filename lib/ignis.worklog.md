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

## 2026-12-30 Barrels that roll farther

- Measured on an open floor (radius 3.2, push 420, barrel 0.6 x 0.9 m).
  Lying across the push at 2.8 m: 7.1 m before, 17.9 m now. At 3.3 m:
  3.8 -> 9.9. Standing at 2.8: 2.8 -> 10.3, at 3.3: 1.8 -> 4.8.
- What held them: (1) the fuse. Every barrel a blast could reach was lit
  and gone 10 steps later, so the survivors were the ones hardly touched.
  (2) The barrel had 8 sides, not 16: each facet it rolls over costs
  about a third of the spin's energy. (3) Its weight. There is no
  damping, and sleep came at the right time.
- Sixteen sides alone roll on for 7 to 10 seconds, as on ice. So the
  barrel has rolling resistance (0.15 of its radius): 3 to 5 seconds.
  The two together make a slow push feel as before.
- Settings live in IgnisDolium (ignis.h); yard and dungeon share it.
