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
