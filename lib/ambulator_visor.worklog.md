# ambulator_visor worklog

## 2026-12-29 - aiming in the open world

- Buttons live in `tools/ambulator.c` (`_bullas_teli`, `_clavem_teli`), not
  here. `lib/ambulator.c` still thinks Y is the catapult and LB/RB change the
  character: the pad reading is translated before it gets there, so that file
  did not have to change.
- The aim ray starts at the player, not at the eye. With the camera behind the
  shoulder an enemy between the eye and the player would otherwise be "hit"
  first, and the shot would go backwards.
- A creature near the ray counts by its distance beside the ray in degrees
  (`adiutorium`). One that the ray really touches always wins over a nearer
  one beside it.
- Acorns fly in an arc to a target POINT, so the target height matters: the
  middle of a creature is where the crosshair sits on it, kept within 20 to
  80 percent of its height.
- `pugna_solum.c`: anything thinner than 0.3 now keeps its own radius. Before,
  a thrown acorn collided with the ground as wide as the player.
- A creature that is hit from far away gets its sight raised to the distance
  plus 6, otherwise slimes stood still and died. The golem heals to full while
  it sleeps, so a hit wakes it (`_visum_ponere` in ambulator_gigas.c).
- The weapon is suspended, not put away, while the character swims, climbs or
  sits at the catapult (`licet` false).

## 2026-12-29: the crosshair and the hand disagree near rocks

The eye looks over a boulder that the hand is behind. The crosshair went red on
a golem while every acorn burst on the boulder after 0.03 s (seen in the live
game, seed 7, near -1107 309). `_via_libera` now follows the shot from the hand
(straight for an arrow, the arc of `missilia_iacere` for an acorn) and
`meta.attingitur` is false when ground or rock is in the way, so the crosshair
is grey. Trees are not part of the height table and are not seen by it.

For tests by hand through the query port: `specta G I` has positive I looking
down. Slimes and golems appear only at some distance, so start further away and
walk up to them.

## 2026-12-29 - the shoulder camera and the surfing board

Joining overworld shooting with surfing: `via` followed `promptum` alone, so
with a weapon out the shoulder camera (closer, to the right) stayed on while
surfing and worked against the wider surf camera. Now the caller sets
`vehitur` while the board has the player. `via` then eases to 0 and back to 1
afterwards, over the same time as drawing the weapon. `promptum` and the
chosen weapon are left alone. Aiming needed nothing: `adductus` already
depends on `agitur`, which is off on the board.

## 2026-12-29: the weapon made the character run by themselves (found by Fran)

`_bullas_teli` pressed the run button when the stick was "moved", but compared
the raw s16 reading with 0.5 as if it ran from -1 to 1. A real stick at rest
never reads exactly 0, so run was always on, and a charge without intent goes
straight ahead. Scripted sticks read exactly 0, so no test saw it. Two changes:

- `ambulator_visor_currit` wants a quarter of the stick's way (f32: both axes
  at -32768 overflow s32).
- While the weapon is out the body is always in `spectat` mode: it moves where
  the stick says at once, also backwards, instead of the wide arc of a charge,
  and stands without intent even with run held. The facing follows the way of
  walking, or the target while shooting and aiming.

Scripted runs should use a small stick value such as 0.02 for "at rest".

## 2026-12-29: big element acorns filled the screen

The flames, ice and lightning are not mainly the burst: they are drawn around
each flying acorn at up to four times its radius, and skills make the acorn
0.8 wide. After a burst on a near rock the split acorns pass right by the
shoulder camera. `ambulator_visor_corpus` limits the DRAWN radius to 0.07 of
the distance to the eye (a full-size acorn is untouched from about 11 units, a
plain one from about 3); `ambulator_visor_locare` draws from a copy, so the
fight and the dungeon keep the real size. Sparks and smoke closer than 3.6
units shrink and vanish at 1.2 (`ambulator_pugna_picturam_tenuare`). Both
follow `visor.via`, so nothing changes with the weapon away.

## 2026-12-29: the second character of a session could not shoot

Leaving to the start menu and entering any other character calls
`_mundum_renovare` (tools/ambulator.c), which began the fight anew and put back
two of the three hooks: `missilia` was missing, so the crosshair stood there and
nothing flew, neither acorn nor arrow. The menu and the weapon were written on
separate branches and met in a merge without conflict. Now `_pugnam_incipere` is
the only place that begins the fight and joins the hooks. The weapon also starts
put away and with full acorns, not as the character before left it.
