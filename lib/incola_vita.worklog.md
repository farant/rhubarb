## 2026-12-30 villagers in lanes

- Life (incola_vita) draws nothing and knows no town; ambulator_vicani copies the town's lane map into it. That made a made-up village enough for most tests.
- Two walkers who both step aside can wait for each other for ever. Only the one the other presses on gives way, and patience ends any wait.
- Partners must not leave a talk in the same frame, or they walk off inside each other: the farewell is staggered.
- Snapping direction on arrival is only right at standing places. In lanes it looked like a sideways jerk.
- Cost, hill town seed 1, square, 1280x720, busy PC: 0 villagers 10.9 ms GPU, 20 villagers 11.8 to 12.7 ms, 324 more draws. No simpler distant figures needed yet; beyond 95 units nothing is drawn, beyond 28 the pose changes every 4th frame.
- Not done: the player can push through a villager; daily routines.

## 2026-12-30 work

- Work movements lead both hands with the existing two-bone arm solver to places in WORLD units (rope, table, oven), so one set of laws fits a 0.93 and a 1.05 villager, badger or crow.
- Arms are short (about 0.63 units) and shoulders sit at 1.04: the peg height the well asks for (1.75) cannot be reached. Hands pull between 0.84 and 1.27 on a rope that runs to the pulley at 2.55.
- Held things are separate shared statues, one draw each. They hang on a hand matrix; dough and rope hang on the villager's feet.
- Errands: door (takes bucket or basket), work place, door (puts it down). Things only appear and vanish at doors. A person in the way keeps the same target, so an errand survives a detour.
- Only villagers with empty hands work; the others never bake the extra movements, which saves memory.

## 2026-12-30 jitter

- Seen by Fran in the town: villagers jittered near others. Measured with 20 villagers in ten towns (`probatio_ambulator_vicani`, section tremor): path zigzags per minute alone 0.2, one other within 3 units 196, crowd 584, player in the way 852.
- Cause: the sidestep target was judged from the walker's own current offset and own facing. Once far enough aside the obstacle no longer counted, the walker drifted back to the habitual side, and it counted again, almost every step. Proof: with only the sideways part off, 860 fell to 2; with only the speed part off it stayed at 868.
- Cure: obstacles are measured from the middle of the lane, so the walker's own movement cannot change the decision; the chosen offset is remembered and changing it costs; speed and sideways speed change gradually; facing follows the intention, not the last tiny displacement. Now 0.01, 3.7, 3.4 and 3.9 per minute.
- Two walkers allowed to pass through each other kept walking inside one another when both went the same way. The permission now ends then, and of two side by side the higher index falls back.
- The player slides around villagers (`ambulator_vicanis_cedere`), at 0.62 units, less than the 0.72 villagers keep themselves, so a standing player is never pushed.

Later the same evening, after Fran named walls, corners and the player:

- More cases measured, before and after, zigzags per minute: player walking through 416 to 0.3, player standing 852 to 0.8, crowd 561 to 2.5, one other 196 to 0.7. Body turns in narrow lanes 62 to 0.2, at corners 14 to 1.4.
- Whoever follows is decided by the direction of the PATH, never by the facing. Two on crossing paths used to follow each other and wait for ever.
- A permission to pass exactly one neighbour flips between two neighbours and nobody moves. After six seconds a stuck villager may pass all villagers, until nobody is near.
- Facing looks 1.3 units ahead along the path. The sideways habit is a constant (0.65); narrow places clamp only the position, so the changing width of a lane no longer moves the target.
- A path starts already on the habitual side (its first point has no width), so nobody swerves when leaving a door. Speed is corrected for the longer outside of a bend.
- While the player moves faster than 1.2 a villager keeps its side and stands until the player is past.

2026-12-31, drawing water: the hands' cycle now runs backwards while the bucket goes down, waits under water, then runs forwards. The time inside the cycle depends only on the time left (`mora`), so the bucket always ends exactly where it began. `funis` is the rope pulled out, from `incola_funis_tractus`, the same curve that moves the hands. `ambulator_puteus` draws it. A trip to the well now always takes 9.9 s (was 9 to 14).

## 2027-01-01 - the blacksmith

- One extra resident, appended last, and only where the town has both smithy stations. The others keep their seeds, so no town's other people changed.
- The smith has the heroes' skeleton (`heroes/smith.stml`), not the villagers'. `incola_faber` turns life cycles into the sheet's cycles and scales walking time by the foot's own speed (measured at start), so the foot does not slide.
- The smith's spots in `munia.c` moved from 24 to 38 parts off the forge and anvil: hammer arm and tongs are longer than a villager's reach. `probatio_incola_faber` measures hammer face, horseshoe and anvil top against each other; change the sheet or the anvil and it tells you.
- A figure sheet loses its cloth here (villagers have none); the apron is stiff.
