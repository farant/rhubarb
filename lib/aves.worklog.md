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

## 2026-12-30 - gulls walk down to bare sand, and what the birds cost

On the new island the beach is mostly beach grass; the bare strip at the
water is so narrow that ten random tries almost never hit it (cover 0.7 to
1.0 under standing gulls). A gull therefore starts from its chosen spot and
walks downhill in steps of 1.5 m until the cover is light or the beach
ends. The other ground birds no longer pick the beach at all
(LITORIS_BONITAS in ambulator_aves.c).

Cost on the mini, simulation only, player moving 5 m/s from the forest to
the beach over 24,000 frames: mean 0.009 ms, 99% 0.21 ms, 99.9% 0.39 ms,
maximum 2.6 ms (4 frames over 0.5 ms). Whole hidden walks of 4000 frames
with and without birds: 39.3/43.2/40.4 s against 39.1/39.5/44.2 s, so the
difference is below the noise.

## 2026-12-31 - water birds: loon, mallards, great blue heron, kingfisher

- `AvesTerra.lacus` answers "how deep is fresh water here, and at what level".
  Sea and dry ground both give 0; NULL means no water birds at all.
- `_lacus_apertus` asks for the same level 7 units away in four directions.
  That is what keeps swimmers off streams, which slope.
- `_vadum_eligere` (heron) starts in any water and walks uphill along the
  bottom to 0.05-0.45 deep. Random points almost never hit that thin ring.
- The kingfisher tries 20 random branches per attempt and keeps one with
  fresh water within 8 units, below it. Where no tree overhangs water there is
  no kingfisher (seen at the bare cirque lakes of the new island).
- Mallard drake and hen are two genera for model and voice, but share
  `greges[AVIS_ANAS]`. Both must be in `_gregalis`: without it every duck was
  born at its own spot round the player and the flock was 70 units wide.
- When one mallard is frightened the others get `iter_mora` and rise within
  half a second. In a lake too small to land in again they get `pavor`
  instead, and each leaves by itself.
- Loon test: at noon both loons may be under water when the "player comes
  close" step starts, so the test first waits for each to surface.
- Cost on the mini, walking along a lake with 2048 branches: mean 0.0015 ms a
  frame more than without water birds (0.0087 against 0.0076 at the worst
  place); largest frame 2.2-2.3 ms with and without them.

## 2026-12-31 - the heron walked on water

`AvesTerra.altitudo` in the walker answers with the water surface over a lake
(so that nothing flies through it). The heron took that as the ground: it
stood on the surface, and the uphill walk along the bottom had no slope to
follow. `_fundus` = level minus depth now gives the bottom. The lake test had
handed in the bottom as `altitudo`, which hid this; it now hands in the
surface, as the walker does, and compares the heron's feet with the bottom.

Kingfisher on the new island: present at 10 of 10 places along the streams.
