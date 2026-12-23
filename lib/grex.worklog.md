# grex worklog

## 2026-12-23 - first version: sheep herds

Fran: "i was thinking of having sheep as a kind of ambient mob ...
simple ai behavior that lets them wander around maybe drink water
sometimes ... possibly at some point we would add some kind of
flocking stuff but that's probably not necessary right away"; to the
design I proposed (herd with a drifting centre, state machine, same
ground rules as the player, sites from the seed, standalone library):
"yes, that sounds great".

Design choices (mine):
- A herd, not single animals: home from the seed, a centre that
  random-walks near home, each animal picks targets around the
  centre. No boids.
- Sites: the world is cut into site cells (80 units for sheep); a
  cell has a herd with probability 0.45, 4 - 9 animals. The caller's
  callback approves the spot (three candidates tried).
- Each animal has its own random stream (seed, site cell, index), so
  the order herds are stepped in changes nothing.
- States: hidden (no walk table under it), stand, graze, walk, drink,
  flee. Night (hour before 5 or after 21): mostly stand.
- Water: when the herd's thirst timer runs out it probes 12 rays up
  to 30 units for the nearest shore and everyone walks there once.
  "Water" is an AQUA cell or walkable ground more than 0.3 under the
  water surface (sheep do not wade deep or swim).
- Fear: danger closer than 5 units makes an animal run directly away
  (with a little spread); herd-mates within 10 units of the first one
  to bolt run too. A blocked runner turns about 50 degrees. While
  any animal flees the herd centre follows the herd, so they settle
  where they stopped instead of walking back at the player.
- No path-finding. A blocked walker stands and picks another target.
- Animals of one herd closer than 2.2 body radii are pushed apart.

Walker (tools/ambulator.c): model "sheep" is read from the world
volume (Fran's file, not in the repo); without it there are no sheep
and one line says so. Option -oves 0 (none), 1 (default), 2 (a full
herd of 12 in every 30-unit cell, for measuring). A herd may live
where the ground is above water, forest density under 0.35, rock
field under 0.5 and slope under 0.45. Scale 0.55 of the character
normalisation, my choice by eye.

Measured (Windows /O2, seed 7, usual spot, 12 s each): no sheep frame
12.86 ms; 6 sheep 13.07; 60 sheep drawn (156 alive) 13.12. A sheep is
28 parts; draw count did not rise (391) because parts of one model
batch. Renderer time per frame did not rise measurably.

Twelve planted breakages on Windows. Seven caught at once. Five were
not: dismissal (my plant was a no-op at radius 0 - test now also
dismisses with a real radius), step rule in movement (flat test
ground - a raised walkable platform added), deep shallows (the pond
had no shallow ring - added), separation (only checked at the end -
a crowded herd added), hiding when the walk table is gone (only
checked before first appearance). After the tests were strengthened
all five were caught.

Not done / known gaps: animals do not avoid other herds; the player
walks through sheep; herds forget where they wandered when dropped;
animals outside the walk window are hidden, so a herd at the edge of
the window pops in; facing of the model (assumed +z like the
characters) was only judged from a distance; no sounds; the sheep
model also shows up in the playable-character list because it is
stored as an ordinary model.
