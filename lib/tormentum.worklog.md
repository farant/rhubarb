## 2026-12-19 - rules library, then the aiming view

Fran's idea: a power that turns the character into a cannon, an
aiming view with an arc and a ground marker, a 3-2-1 countdown, then
the character flies to the target. Two points from him fix the maths:
the arc "would sort of be the same length", so a near target gets a
higher arc; and the cannon model should pitch to the chosen angle.

So the muzzle speed is FIXED (60) and the HIGHER of the two ballistic
solutions is taken: tan e = (v^2 + sqrt(v^4 - g (g d^2 + 2 h v^2)))
/ (g d). Flat-ground maximum is v^2 / g = 100 units at 45 degrees;
the target is kept between 15 and 95. The cannon has its own gravity
(36), not the body's.

The library is pure (no world, ground or picture). The caller tells
it the ground under the target after every move
(tormentum_solum_dare); `iactus_valet` is "landing allowed AND
reachable".

Aiming view (lib/mundus_latus.c): the first version put the camera
behind and above the player; the arc of a near shot (apex ~50 units)
left the top of the screen. Now the camera looks at the midpoint,
lifted by a third of the arc's height, from a distance set by the
larger of the ground distance and 1.5 x the arc height - so the whole
arc is always in view, and the view scale is about constant (which
matches "the arc is the same length"). It is far out (100+ units):
the edge of the loaded chunks can show.

Arc and marker are 2D lines over the picture (projected through the
frame's eye), not geometry: nothing hides them, including hills in
front. Thickness above ~2 px did not visibly take effect in the
card path - not investigated.

Landing rule on generated ground (terrenum_tesserae_descensus):
answered by the generator, so it works where no chunk is built; deep
water gives the surface; within 0.5 of a tree trunk or rock is
refused. Steep slopes are NOT refused.

Not built: firing (A), countdown, flight, landing, cooldown marker,
the cannon model. The camera jumps on entering and leaving the aim
view (no easing). The initial target is 40 ahead of the body's
FACING, which need not be where the camera looks.

## 2026-12-19 - the shot: confirm, countdown, flight, landing

A (or Space) while aiming confirms; the countdown is three seconds
with the target fixed and the aim view kept. The big digit is seven
filled rectangles (dark, then bright on top), not font text - the
pane has no large-text path and three digits did not justify one.

Flight: a new "carried body" in the world rules
(mundus_corpus_ferre / mundus_corpus_dimittere, field `fertur`).
While carried, mundus_gradi leaves the body alone; the pane writes
the arc position every tick, status CADIT (the fall clip). At the
target the body is released in the air and the ordinary rules land
it (landing clip) or drop it into water (swim). No new status and
no special landing code.

At launch the camera angle is set behind the flight direction, then
the ordinary follow camera runs. In a forest the follow camera ends
up inside tree crowns after landing (crowns do not block the
camera, only trunks block landing) - seen in my pictures.

Cooldown: a bar under the dash markers fills over 8 s after landing.

Not built: the cannon model (the character just stands during the
countdown), sound, a trail, easing of the camera at entry, launch
and landing. Arrival height is the generator's ground at the target;
the walk table's face height can differ by a little, so the body
drops or snaps by that much. If the landing chunk's walk table is
not written yet (window moves with the player, one chunk built per
frame) the body would fall - not seen in a 65-unit shot, not tested.

## 2026-12-19 - tuning after Fran played the shot

Fran: recharge about 50% faster, range about 1.5x, air-dash pose on
the way up, dash usable on the way down, fewer chunk edges in the
aiming view.

- Muzzle speed 60 -> 73.4847 (v^2/g = 150 on flat ground), target
  range limit 95 -> 142, recharge 8 -> 5.33 s. Flight time is now
  about 3.3 s (far) to 4.1 s (near, high lob).
- mundus_corpus_ferre takes the status to show: the pane passes ICIT
  while rising (the dash clip plays once and holds its last frame)
  and CADIT once past the top.
- tormentum_descendit / tormentum_abrumpere: past the top of the arc
  the dash button releases the body and dashes from there (needs a
  ready dash); the recharge starts as after a landing. Rising, the
  shot still cannot be left.
- Chunk edges: the walker now loads ground around
  mundus_latus_focus (midpoint of the shot while aiming, counting
  and flying) while the walk window stays around the character
  (terrenum_tesserae_curare_circa), and the default radius is 5
  (121 chunks). In my picture slivers of edge remain in the top
  corners at a far target. 6 does not fit the store's 169 slots with
  its keep-one-extra-ring rule.

The pane test's level is tiny, so the released body is over nothing
there: the test checks the release and the spent dash, not the dash
movement. Seen working in my own run (picture: dash ring, one marker
spent, recharge bar started).
