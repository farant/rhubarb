# aves

## 2026-12-30 - robins and blue jays

- Fran asked for ambient robins and blue jays. Crows (corvi) stay the only
  birds that circle, because circling means "dungeon here"; these never do.
- Birds live in a ring around the player, not in the world. A bird that must
  appear where the player looks flies in from the side instead of popping up.
- Perches: the first version put birds on wood inside the crown. In pictures
  every perched jay was hidden by leaves, and in tall pines they sat 14-18
  units up, out of the camera. Now they sit on upward faces at the outer edge
  of the crown, 2.4 to 9.5 units above the root.
- The bird material is `ubique`, so the depth of field does not blur it. At 15
  units a blurred robin is invisible in grass.
- Drawn at 1.25 x the model, which is itself about twice life size; grass is
  0.38 high. Setting `aves.scala`.
- Cost on the Alienware, walking, 3000 trees: 3.5 us per frame for behaviour,
  1.0 us for perches, 1.1 us for placing; worst single frame 0.43 ms. The
  ground is only asked when a bird chooses a place, starts a flight or runs.
- Not done: birds do not know castle walls or camp tents; they may land there.

## 2026-12-30 - cardinal, goldfinch, chickadee, gull, woodpecker

- Fran chose "Add all five". What sets a genus apart sits in one table,
  `NATURAE` in lib/aves.c (speed, wing beat, how close they let you come, how
  far out they live, bounding flight, gliding). Each genus has its own
  `_X_agere`; flight, fear and appearing are shared.
- Gulls glide along the shore in arcs and never circle: circling still means
  "dungeon here". Shore is the caller's callback `terra.litus`; the walker
  calls low flat land shore when the sea is 16 or 42 units away in one of
  eight directions. Lakes are not shore.
- Gulls first lived 42-50 units away and nobody would have noticed them. Now
  they look for a place within the normal ring, and only if there is no shore
  in it, up to 1.8 times farther.
- The woodpecker needs trunks, not perches: `aves_rami` collects near-vertical
  faces that do not sway, 1.5 to 4.6 above the root. In pictures from the game
  its tail must touch the bark, or it seems to float.
- Goldfinches are absent in winter.
- To photograph one bird: the walk with -passus is repeatable, so one hidden
  run reports where the birds are and a second one looks there.
- Birds in tall grass looked like confetti: they are drawn `ubique` (always
  sharp) while the soft focus blurs the blades in front of them, which leaves
  hard-edged holes. Mixing blurred foreground with the sharp bird in
  acies.umbrator hardly helped (too few bird pixels in the disc), so that was
  dropped. Instead `terra.gramen` tells how covered a place is and
  `_humum_eligere` takes the first nearly bare one, or else the barest of its
  ten tries.
