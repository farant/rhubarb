# diurnum worklog

## 2026-12-19 - first pass: day and night from the hour

Fran: "a day night cycle might make sense as well"; "yes, lets start
with the day-night cycle". Done before water on purpose: water
mostly reflects the sky.

`diurnum_status(hora)` is pure: hour -> sun position -> the whole
StatuaPictrixLux block plus the direction to the light. No state, no
card. Everything is driven by ONE number, the sine of the sun's
height (`elevatio`), through a table of five keys (night, twilight,
horizon, golden hour, day). The day key is filled from
`statua_pictrix_lux_ordinaria`, so noon equals the clockless look and
a test holds them together.

Decisions:

- Sun rises +x at 6, sets -x at 18, path tilted 35 degrees towards
  +z so noon is not straight overhead. Day and night are equal. The
  moon is exactly opposite the sun.
- One directional light. Sun until its sine is -0.06 (afterglow),
  then moon. At the hand-over both strengths are zero, so the flip in
  direction is invisible. The test `continuitas` walks the day in
  0.01 h steps and asserts the direction only flips in the dark.
- That test caught a real flaw on its first run: the sun DISC colour
  popped from 3.0 to 0 at the hand-over. The disc now fades between
  sine -0.012 and -0.06.
- Light direction is clamped to sine >= 0.2 (DIURNUM_LUCIS_INFIMA) so
  shadows do not stretch without end. The painted disc keeps the true
  position: StatuaPictrixLux gained `astrum` (disc direction),
  `discus` (disc colour) and `stellae`. All zero = old behaviour.
- Fog colour has its own column. First try used the horizon colour;
  at sunset that turned the whole scene muddy orange-brown.
- Stars are in the sky shader: 3D cells along the view ray, a
  sine-free hash (the shader language has no sin), one point per
  rare cell, faded out at the horizon. Fixed to the world; they do
  not turn with the hour.

Walker: `-hora H` (clock stands), `-dies N` (seconds per full day),
keys t / T step an hour. Only the lit renderer shows it.

Not done: moon phases, clouds, stars turning, sun/moon hidden behind
the horizon line (the disc is added over the below-horizon colour
too), night being shorter than day, any gameplay hook. Exposure is a
table value, not measured from the picture.
