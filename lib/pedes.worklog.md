# pedes worklog

## 2026-12-31

- The walk cycles are drawn on a flat floor. On a slope of 27 degrees the
  sole went up to 0.30 units into the hill (figure: 2 units tall), on stairs
  up to 0.44. After pedes: 0.07 on slopes, 0.08 walking on stairs, 0.21
  running up stairs (the toe grazes the edge in passing).
- Do not low-pass the foot's height: on a hill at 9 units/s it lags by
  0.3. Only what the slope does NOT explain (a step's edge) goes into
  `error`, which fades out. Same idea for the hips: they are carried by the
  MEAN slope over 1.5 units, so on stairs they rise evenly while the body
  itself hops from step to step (15 units/s before, 6 after).
- A flying foot must look ahead with ITS speed, not the body's: it is more
  than twice as fast.
- `SCELETUS_PELVIS` is the root at y 0 in our figures; the height of the hips
  is `SCELETUS_CRUS`.
- Downstairs the body really falls from each step (0.15 s in the air), so
  ambulator_pedes keeps working in short drops without a jump.

## 2027-01-01 - the first frame, 100 ms

On the Alienware the walker's first frame, and every change of character,
took about 100 ms in `ambulator_pedes_aptare`. It was `sceletus_legere`: the
"barrels" of chest and head cast 256 rays each through all triangles. Feet
never use them (`sceletus_intra` is for the motion judge and the film
makers). They call `sceletus_ossa_legere` now, which is the same without
barrels; section `ossa` of probatio_ambulator_pedes compares the two byte
for byte on all four characters. Use it for anything that runs in play.
