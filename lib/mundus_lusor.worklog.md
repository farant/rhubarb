# mundus_lusor - worklog

## 2026-12-27: settings changeable from the shared table

`mundus_lusor_constitutio` and `tormentum_lusor_constitutio` bind the
two settings structs to the registry (`lusor.oculus.*`,
`tormentum.*`). The walker copies the registry's structs into the
character every step: nothing else holds a copy, so no change flag is
needed. The ranges of lowest and highest tilt do not touch, so the
lowest can never pass the highest.

See `lib/mundus_latus.worklog.md` of the same date for the split.

## 2026-12-27: the walker moves the player at the end of its step

Before, the paint decision (`ludus_fenestra_pingendum`) moved the
player as a side effect. Now `_gradum_facere` does it last, and the
paint decision only asks whether something moved. Order and elapsed
time are the same, so every picture is identical, and sheep, weather
and sound still see the player of the previous step.

NOT A SPEED-UP: the frame time the walker reports (`quadrum medium`,
`quadrum_medium_ms`) no longer includes moving the player, because the
clock starts at the paint decision. Do not compare that number with
runs from before this date.

## 2026-12-28: looking up to 80 degrees

The lowest tilt was -5 because the eye orbits the character: lower, it
goes into the ground behind, and the rescue (lift the eye, aim again at
the character) undid the tilt. Now the orbit stops at
`MUNDUS_OCULI_INCLINATIO_INFIMA` (-5) and only the view tilts on, so the
eye stays where it was and the character leaves through the bottom of
the picture. Where a slope or wall lifted the eye and aimed it down,
the remaining way to -80 is shared out over the stick's way, so there
is no jump and the sky can always be reached.
