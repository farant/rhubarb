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
