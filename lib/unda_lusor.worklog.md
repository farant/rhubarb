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

## 2026-12-29 - slabs behind the rider, slimes

- Riding downhill, the slabs already behind stood higher than the rider
  and hid the legs from the camera. `_demissio` (unda_pictura) lowers
  every slab whose top would rise above the feet, by at most
  `GLEBAE_DEMISSIO`. The slabs of the final crest are exempt.
- A slime straight ahead was pushed ahead of the wave and ridden over.
  `_limaces_iactare` now throws it to the side (alternating when it
  stands in the middle) and a little up. Traced in a hidden run: 2.8
  units aside, 2.1 above the ground; the crest gives `vy` 9.

## 2026-12-29 - charge, burst, ramps (Fran: "lean into the skateboard")

- The jump button belongs to the wave while it carries the player: held =
  charge (`onus`), released = burst (`_erumpere`), a tap under 0.15 s = a
  small hop. The wave is left with its own button; pressed during a charge
  it leaps off as the jump button used to.
- `salire_vult` arrives BEFORE this step, `saltus_manus` is written by the
  walker AFTER it (`ambulator_pulsare`). So the step that sees the press
  must not look at the held flag yet, otherwise every press is a tap.
- Speed above `mores.celeritas` fades (`IMPETUS_OCCASUS`), grows downhill
  (`PROCLIVITAS`), never passes `mores.summa`.
- Ramps: the highest upward speed off an edge (`volatus`) grows with the
  speed of the wave. A burst up to 0.3 s before the edge or 0.15 s after
  it multiplies it (`labrum`, `LABRI_VIS`).
- A charge released in the air is kept and bursts on landing.
- Landing: speed along the slope that is landed on, so a fall onto a
  downhill slope becomes speed; never below the ordinary speed.
- Lake cliff, seed 7: about 2 units above the edge without a charge,
  about 9 with a full one released just after the edge.

## 2026-12-29 - spins in the air

- Sideways intent in the air (after 0.2 s, more than about 30 degrees off
  the course) spins the rider; the course itself then bends at 40 % so a
  jump still goes where it was aimed. Let go and the spin completes itself.
- `gyrus` is added to the body only (`unda_positura`), `facies` stays the
  course: camera, slabs and physics never see the spin.
- Landing within 60 degrees of a whole turn = clean: `gyri` counts, burst of
  0.35 charge per turn. Otherwise `titubat`: half the extra speed is lost,
  never the ordinary speed.
- A spin only starts when a whole turn still fits before the ground 0.75 s
  ahead (`_gyrus_capitur`). Without it, steering during a small hop turned
  the rider half round and cost speed. Below that, steering bends the
  course at full strength.

## 2026-12-29 - carving

- A sharp turn on the ground (more than 60 % of the turning speed) fills
  `sectio` in 0.6 s; coming out of it, or swinging to the other side, gives
  a burst of up to 0.3 charge. So weaving pumps speed, as on a skateboard;
  the decay and `mores.summa` keep it bounded.
- The slabs on the outer side come from `sectio` in `unda_pictura`.

## 2026-12-29 - camera beside cliffs

- The camera stops at the first rock on the line behind the rider, so with a
  wall at the back it was drawn to 0.7 units (seed 7, -744 1010, gyrus 0:
  0.8 s in the gorge, just while charging). Now `_elationem_quaerere` looks
  for a steeper angle (up to +50 degrees) with at least 65 % of the line
  free, for the present place and for the one 0.4 s ahead.
- `oculi_elatio` is kept apart from the ordinary angle: it rises fast,
  sinks slowly, and belongs to the player as soon as they turn the camera.
- In a fall the place ahead must not lie below the ground, or every angle
  looks blocked and nothing rises.

## 2026-12-29 - charged cliffs are ramps (Fran: "more upward momentum")

- Why short walls threw the rider forward: `vy` is smoothed over 0.1 s of
  way, so a wall of 3 units is over before `vy` has grown, and `planum` never
  fell below half the speed.
- `agger` = charge released by hand on the ground (or released in the air and
  bursting on landing). It holds 0.8 s, and stands still while on a wall.
  `murus` = height climbed steeply just now. At the top `_aggerem_flectere`
  bends the ordinary launch towards 105 % of the speed up and 15 % forward,
  by charge x wall height (0.7 .. 1.7 units, after `tegit`).
- Released up to 0.25 s after the edge, or up to 2.5 units past a wall that
  did not throw: it still counts.
- `_agger_patet`: on a ledge with more wall ahead nothing is launched, or the
  arc would hit the wall and lose everything.
- Spins and carving burst too, but never set `agger`; without a charge the
  ride is unchanged (same end point in three hidden runs).
- Seed 7, 344 -590 gyrus 180: 18 units above the edge instead of 2.4.
- Setting `unda.agger` 0..1; 0 = as before.

## 2026-12-29 - hands are not exact

- A charge released 0.25 s after the edge used to do nothing, so holding
  longer could be worse. Now the edge throws in full until 0.4 s after it and
  fades to nothing at 0.8 s; before the wall a released charge holds 0.8 s and
  fades until 1.5 s. Later than that the charge is kept for the landing.
- Section `manus` of the suite releases from 0.5 s before to 0.4 s after the
  edge: a full charge is always clearly higher than half a charge, and holding
  on after it is full costs nothing.
- `rampa` is now called `agger` (setting `unda.agger`): a real Latin word, so
  the word check knows it.

## 2026-12-30 - B gets off the wave (Fran)

- While surfing, B used to reach `mundus_latus_icere` (the dash): it asked
  for a dash and did not end the ride. Now B ends the ride, also during a
  charge (a plain stop, no leap). Left stick press and R are unchanged.
- `ambulator_undam_exitum_capere` takes the press while the wave holds the
  character and keeps it silent until B is released, so that one press never
  becomes a dash after the ride. A B already held when the ride starts does
  not end it.
- A panel (skill tree, workshop) shows the walker an empty reading, so B used
  to close it would look newly pressed one reading later:
  `ambulator_undam_exitum_tacere` keeps that press from ending the ride.

## 2026-12-31: the camera inside tree crowns

At surfing speed the follow camera flew through crowns and the picture went
solid green for a moment: the walk table knows only a tree's trunk. Pulling the
camera in for every crown would make it jump, so trees give way instead, as
houses do in town: `StatuaPictrixLux.frondes` (xyz the player, w strength).
Everything the wind bends (`StatuaMateria.ventosa`, not grass) dissolves in a
narrow cone between eye and player and within 4 to 6.5 units of the eye.

- Shadows stay. Strength follows the camera's retreat (`unda_lusor_frondes`),
  so it is 0 unless someone surfs.
- `apertus` cannot dissolve anything (cost, see harena_lumen.worklog). Only
  parts whose sphere is near the eye or the line go to `lucidus`; they get a
  bit in the sort key (CLAVIS_FRONS), so parts per statue are at most 131,072.
- Still there: a trunk right behind the player pulls the camera close for an
  instant, as on foot.
