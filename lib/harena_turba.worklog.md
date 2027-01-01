# harena_turba

## 2026-12-31 - swarm floor, first playable

Fran: "an interesting kind of level that would maybe start showing up as
your build gets stronger too would be kind of 'vampire survivor' type
levels". Modelled on `harena_bellum`: own floor kind, same camera, all the
player's powers.

Decisions
- Creatures are real `Pugna` creatures (limit raised 64 to 256), so every
  skill already works on them. Weak ones never split (scale under 0.9); the
  tough one (scale 1.9) does.
- `_terra_movere` skips `collisio_movere` when no rock is near: the field
  is flat, so walls and ground are plain clamps.
- A choice freezes the world inside the step: no `pugna_gradi`, and
  `harena_descensus` clears every event list, or the picture and the sound
  would replay the last step's events sixty times a second.
- Chosen skills live in `turba.aucta.modi` and are OR-ed into the modes at
  the top of `harena_descensus_gradi`. Saved skills are never touched.
- Creatures left more than 21 units behind come back on the spawn ring with
  a NEW id, otherwise the picture drags them across the field.
- Every floor from 2 on already belongs to some kind (side-scroller, hole,
  war, giant), so the swarm floor has to replace one: it goes first in
  `harena_descensus_locus`. Floor 8, then every ninth, so side-scroller,
  cart and race are replaced in turn. Needs `harena.turba.puncta` skill
  points in use.

## 2026-12-31 - no floors of its own yet; first robot runs

- `harena.turba.per` is 0: one floor plan for all the new level kinds is being
  made elsewhere (Fran fixed the minecart to 5, 11 and 17, and "8, then every
  ninth" hit 17). The rule and its condition (ten skill points in use) stay.
- A strong build emptied the field, so missing monsters now come faster the
  more of them are missing (`EMISSIO_DESUNT`).
- In a choice each button counts by itself: one held since before the choice
  is silent but does not block the others. The robot, holding throw, used to
  hang there for ever.
- Cost: rules 0.07 ms per step with 192 monsters on the mini.

## 2026-12-31 - upgrade cards after Fran's first game

- Left and right did nothing, up and down chose: the rule took `x - z` for
  "right on the screen", but the camera makes it `x + z`. The first test fed
  in the same wrong diagonal, so it was green. The test now goes through
  `harena_directio_mundi`, as the real input does.
- Only jump (A, Space) takes a card. Strike and throw are held in a fight, so
  they took cards by accident.
- The common lights are purple, like the bar: blue was lost among the slimes.

## 2026-12-31 - any floor from 2 on; mercy after a fall

Fran: "its probably safe to show up any time since the level itself has all
the upgrades right?" So `harena_ordo` draws it from floor 2 and
`harena.turba.puncta` is 0. Checked with robots without skill points, eight
whole levels each (throwaway program, falls per level on floors 2, 4, 8, 16):

| robot | before | after |
|---|---|---|
| sword and acorns | 0.1, 1.0, 1.1, 3.8 | 0.1, 0.9, 0.6, 2.0 |
| same, steps back from a crowd | 0.5, 0.3, 1.3, 1.4 | 0.1, 0.3, 0.6, 1.5 |
| sword only | 12, 16, 16, 16 | 5.5, 5.4, 7.8, 11 |
| sword only, steps back | 13, 20, 12, 15 | 6.1, 6.3, 6.3, 9.4 |

- A smaller crowd alone did NOT help: fewer monsters give fewer lights, so
  the weak player stays weak. What helps: a power at once after each of the
  first five falls, and monsters as they were earlier in the level. The
  giant gets fewer hearts, and loses an eighth when the player gets up.
- Who never falls sees no difference at all.
