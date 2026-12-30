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
