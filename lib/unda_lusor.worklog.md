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

## 2026-12-29 - second version, after Fran played it

- Fran's points: the character looked as if it floated, large boulders
  threw it up too often, and it stood in the idle pose meanwhile.
- Boulders: `_fundamentum` is a morphological opening (minimum, then
  maximum) over a 1-unit grid. Anything narrower than about 4 units is
  removed from the ground; wide ground, slopes and cliff edges stay. The
  wave rides at the higher of that ground and "height minus
  `mores.tegit`". So a boulder up to `tegit` vanishes and a taller one
  is that much lower. Keep `tegit` below `altitudo`, then the feet stay
  above every hidden boulder.
- `ascensus` (how much it climbed just now) decides whether it flies off
  a crest: after a short climb the ground must fall away by
  `HIATUS_SAXI`, otherwise by `HIATUS`.
- `libra` is the smoothed height that carries the body, the boulder
  under the feet and the slabs.
- Measured on seed 7 from (128, 128) over the first 34 units of a
  boulder field: 2 throws and 0.91 s in the air before, 1 throw and
  0.53 s now.
- `unda_positura`: no animation clips. Every bone is turned towards a
  direction in the space of the MODEL, not of the bone, so one pose fits
  every skeleton (names in the tables at the top of the file). The feet
  decide how far the body sinks.
