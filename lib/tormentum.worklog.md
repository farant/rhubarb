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
