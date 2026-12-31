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

## 2026-12-31 - oculus vicorum (town camera)

In a narrow lane the ordinary follow camera had only two answers to a
wall behind the player: go closer or climb over the head. Leaving a house
gave a view straight down on the hat. `MundusLusorMores.oculus_vicorum`
(off by default; the walker sets it inside the hill town only) uses
another rule set, in `mundus_oculi_vici_*`:

- The eye has a place in the WORLD (`oculi_locus`) and moves there with a
  finite speed. It goes over a roof, never through a wall.
- Limits: 4 units and 46 degrees. Among the places inside the limits a
  price decides (added steepness, distance from 7, hidden or not), with a
  bonus for the present choice so that it does not waver.
- A place beyond or above a house is allowed; the renderer then cuts the
  house out (`StatuaPictrixLux.velum`, `StatuaMateria.cedens`, sign 64).
  Shadows are kept, and the ground below the knees is never cut.
- No place inside the limits, or the line runs through a house for more
  than 30 %: after a short wait the eye turns to the lane by itself. Never
  while the player is turning it by hand; then the old rule still helps.
- After a door: `mundus_oculi_gyrus_liber` picks the free direction.
- Stuck between towers for 0.6 s: a cut. The lag behind a hand-turned
  view is up to about 3 units, so only more than 3.5 counts as stuck.

`probatio_oppidum_tecta`, section `vicus`, measures all this from every
door of five towns. `-oculus-vici 0` in the walker brings the old one back.

## 2026-12-31 - town camera: no jumps, whole houses give way

The first town camera cut to a new place whenever it was stuck (up to 482
units/s in one frame). Now:

- `MundusOculiArcus`: when the straight way is blocked, a path of three
  segments (rise, turn, descend) round the player. Tested point by point.
- A cut only if neither way is open for 0.6 s and the view is really bad
  (too far, too near, or the player hidden). `oculi_caligo` darkens the
  picture 0.075 s before and after it.
- `rectam_patere`: the straight way may not pass through the player's own
  head either. Leaving a house used to fill the view with the hat.
- View turning is limited to 240 degrees/s.
- `oppidum_cedens`: the WHOLE house between camera and player fades
  (0.22 s in, 0.35 s out). It also looks 0.4 s ahead along the smoothed
  motion, so a house is mostly gone when it comes into the line. Arches
  and town walls are not houses: they keep the round hole.

`probatio_oppidum_tecta`, section `motus`: speed, turning, walls, and the
picture (share of the screen covered by a near wall, a 12 x 7 ray grid with
the same house geometry as the shader). Its routes that leave the test
ground (x beyond +-79) are skipped; they used to count as "stuck".
Remaining leaps are close corners: at most 15 per kind of walk, under 0.4.
