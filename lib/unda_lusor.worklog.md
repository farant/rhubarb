# unda_lusor worklog

## 2026-12-29 - first version (earth surfing, Fran's idea)

- The wave follows the ground by arc length: a cliff costs as much time
  as it is high. The ground is "lifted" by a cone (slope `UNDA_CLIVUS`)
  so the wave starts to climb one unit before a wall instead of
  hitting it. Anything steeper than `CLIVUS_MURI` is climbed straight
  up, with the sideways part of the motion along the wall.
- Flying off an edge: when the ground falls away below the ballistic
  arc. The upward speed is smoothed over about 0.1 s
  (`_impetum_lenire`), otherwise every small stone throws the rider.
- Bug found by the test: rising past the edge of a cliff the rider
  touched the lifted ground and "landed" at once, so there was no leap
  at the top. While rising, touching the ground by less than
  `ALTUS_MURUS` only pushes the rider up.
- Trunks are SOLIDUM cells above a `fundi` floor: never climbed, only
  pushed around. Ending is postponed while inside a trunk or where the
  walking grid is not built yet; there `procul` (the generator) gives
  the height, so streaming never stops the wave.
- Leaping off: we carry the body until its upward speed is below
  `SURSUM_FINITUM`, because the world cuts a jump short when the
  button is released.
- The slime check, dust and sounds live in `ambulator_unda`; the slabs
  in `unda_pictura` are only drawn, they do not block anything.
