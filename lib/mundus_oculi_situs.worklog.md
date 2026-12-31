# mundus_oculi_situs worklog

## 2026-12-30: the camera of a swimmer

While swimming the feet are 1.3 under the surface, so for a character 2
high the aim point was only 0.2 above it. Everything closer than 0.5 to
a surface counts as blocked, so the very first step of the line was
blocked, the free distance was 0, and `mundus_oculum_ponere` fell back
to its minimum of 2 units instead of 7.

Now the aim point of a swimmer is at least `MUNDUS_OCULI_SUPRA_AQUAM`
(1.0) above the water. The lift fades in between the depth of a ford
(0.9, `MUNDUS_VADUM`) and the swimming depth (1.3), so walking in and
out does not jump. On land and in fords nothing changes: pictures were
byte for byte the same. The dungeon has its own camera.

## 2026-12-31 - walls beside the camera

On the river steps of the hill town the camera looked INTO the side wall:
the blocking test only asks about the cell under the point, but the near
plane (0.2 away, 55 degrees, 16:9) reaches about 0.3 to the side. Pulling
the camera closer does not help, the wall runs along the line of sight.
Now `mundus_oculum_ponere` lifts the camera over walls up to 1.0 higher
than itself: fully within 0.3 of the wall's CELL, fading to nothing at
0.7, and fading out for walls 1.0 to 1.5 higher (houses are the town
camera's job). The distance is to the cell's edge and not to sample
points, so it grows without a jump. Never up into a roof. Measured on the
steps: 454 frames too close before, 6 after.
