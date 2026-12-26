# mundus_oculus worklog

## 2026-12-18 — third-person frame of the world (experiment, step 2)

Fran asked (12-17) for a free third-person camera "more like spyro",
keeping Atkinson. Step 1 was the renderer (statua_pictura worklog,
12-17). This is step 2: one frame of the world from behind the
character. Nothing in the game uses it yet; `bin/mundus oculus` makes
still pictures and prints times.

What it does
- `mundus_oculum_ponere`: the eye looks at a point 3/4 up the body
  from a given distance, turn and tilt. The line from that point back
  to the eye is walked in steps of 0.25; a sample is blocked when it
  is less than 0.5 above the top surface of its cell
  (`mundus_solum_summum`, new: any kind of cell, no interpolation).
  The eye stops at the last free sample. If that is nearer than 2, it
  stays at 2 and is lifted above the surface instead, and the tilt is
  re-aimed at the body.
- `mundus_oculi_scaenam_pingere`: level + bodies as placed models in
  ONE perspective picture; `mundus_oculi_picturam_redigere`: one
  Atkinson pass over all of it. Bodies are not dithered separately
  with exemplaria as in the fixed view.
- Light is fixed in the world and equal to the fixed view's
  (`statua_lux_mundi(MUNDUS_GYRUS, MUNDUS_INCLINATIO)`).
- `mundus_corpus_locare` was lifted out of mundus_pictura's
  `_corpus_pingere` so both views pose and place a body the same way.

Measured (Alienware, MSVC /O2, real clearing, three spots, best of 5,
clock() so 1 ms steps):

    960x540   draw 17-24 ms   Atkinson 16 ms
    640x360   draw  8-13 ms   Atkinson  7 ms
    480x270   draw  6-9 ms    Atkinson  4 ms
     64x36    draw  2-3 ms    (what is left of the fixed cost)

So 480x270 fits 60 a second, 640x360 about 50, 960x540 about 25.
At 960x540 the cost is now per pixel (fill + Atkinson), not geometry.

KNOWN LIMIT, seen in the first picture: a tree stood between the eye
and the character. The walk map knows a tree only as its collider, a
low box (top 1.2 above the grass), so the line of sight passes "over"
it while the visible trunk and crown are far taller. The map cannot
keep the eye from looking through tall props. Step 3 lets the player
turn the camera; a real fix needs either prop heights in the map or a
test of the line against the drawn depth.

Not measured: shimmer. Atkinson re-run each frame will crawl when the
eye moves (mundus_pictura dithers the ground once for exactly that
reason). Stills cannot show it; step 3 will.

Plants, 24, all red (Windows): twelve in statua_pictura (radius not
scaled; longest axis under skew; each of the four sides and the near
plane dropped; near test too eager; sphere index within the mesh
only; radius halved; axis reversed; light turned the wrong way),
eleven here (camera not behind; target at the feet; nothing blocks;
no re-aim; no lift; body marked as level; no background index; light
stuck to the view; no spheres; never lifts; tilt not clamped) and one
in mundus_solum (empty cell answers).

## 2026-12-23 - camera pushed by surfaces: exact distance + eased return

Fran: "the camera can be very jittery when its being pushed back by a
surface like ground or trees. maybe smooth it out somehow"; "lets do
camera smoothing before seasons".

Cause: the camera was placed fresh every frame at the last free 0.25
step along the line behind the character, with no memory. So the
distance moved in 0.25 jumps on sloping ground, and snapped in and
straight back out when something crossed the line.

- `mundus_oculi_distantia_libera`: same walk, then six bisections
  between the last free and first blocked step (4 mm). Result is
  always a FREE point. `mundus_oculum_ponere` uses it.
- `mundus_oculi_distantiam_lenire` (pure): closer applies at once (the
  camera is never inside rock), farther eases with time constant
  `MUNDUS_OCULI_REDITUS` 0.35 s (Claude's number).
- `mundus_latus` keeps `oculi_distantia` between frames
  (`oculi_distantiam_curare`, beside `oculum_vertere`, real elapsed
  time) and passes it as the line length, never below
  `MUNDUS_OCULI_DISTANTIA_MINIMA` so the old "lift above the surface
  and re-aim" close-up still happens.
- Test: moving the body 0.01 at a time toward a wall, the free
  distance never drops by more than 0.02 per step (it was 0.25 jumps).
- Not done (judge after playing): ignoring thin obstacles such as a
  trunk crossing the line; giving the line thickness so easing starts
  before contact; the pull-in itself is still instant; no test of the
  `mundus_latus` wiring (only the two library functions are tested).
