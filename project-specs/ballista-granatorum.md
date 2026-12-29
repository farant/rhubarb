# Grenade launcher for the dungeon: plan

2026-12-28. Fran's idea: "once we have physics maybe a grenade launcher
type gun and more 'ammo' things for that (would recharge similar to air
dash)". Nothing here is built. It waits for the physics kit
(`include/corpora.h`, today on `ginger-ale/vorago`) in the branch the
dungeon uses.

## What the player sees

- The merchant sells the **launcher** once, then **grenade pouches**:
  one more grenade each, like dash crystals for dashes.
- A new button fires a grenade in a low arc in the facing direction.
  Hold to aim farther. It bounces, rolls, and goes off after a short
  fuse or when it touches a creature.
- Grenades come back by themselves, one at a time. Small icons beside
  the dash diamonds show how many are ready.
- A blast sets off the existing barrels. It hurts creatures and pushes
  loose things. The player who fired is pushed but not hurt (setting).

## How it fits

| Part | Where | Job |
|---|---|---|
| Purse and shop | `peculium` | two new wares: BALLISTA (max 1), GRANATUM (max 5, offered only with the launcher) |
| Ammo | new `granata.c/.h` | ready count, recharge clock, flying grenades, fuse; no drawing |
| Flight | `corpora` | one MOBILE sphere per grenade, resultus about 0.45 |
| Blast | `explosio` | `explosio_tangere`, then `explosio_ferre` per hit; barrels already listen to it |
| Drawing, sound | `harena_merces_pictura`, `harena_sonus` | models from code: no cost |

Recharge copies the dash rule: a clock runs while something is missing
and gives back one unit. First numbers: 1 grenade at the start, 3 s per
grenade, 3 damage, radius 2.5, at most 6 in the air.

## Order of work

1. Merge the physics kit. Give a dungeon floor to `corpora`: the
   existing collision boxes as FIXUM boxes, plus the ground plane.
2. `granata` with its own test: throw, bounce, fuse, recharge, and the
   same seed giving the same flight.
3. The two wares, the button, the count on screen.
4. Blast against creatures, barrels and the golem.
5. Two players, side-scrolling floors (off there at first, as the other
   upgrades are), recorded runs.

## Things to get right

- Locked gates, walls and room edges must stop a grenade. Fast small
  spheres against thin walls are the risk: test at the highest speed.
- A blast must not reach through walls; `explosio_tangere` leaves that
  to the caller.
- Physics steps must use the fight's fixed 1/60 step, so that recorded
  runs replay exactly.
- Pets ignore grenades and are not hurt by them.

## Questions for Fran, when it starts

1. Which button? The free ones on the gamepad must be checked then.
2. Should your own grenades hurt you? Proposed: no, only a push.
