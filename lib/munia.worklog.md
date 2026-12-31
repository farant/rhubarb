# munia worklog

## 2026-12-30: first slice

- Name: `victus` was taken (it means "defeated" in the games), so `munia`.
- Distances in units, directions as 1024ths, all integers: a town must be the
  same on every machine, because villagers and players will share it.
- The well's square is packed: four directions are tried and the one that
  lets most loose parts (trough, bucket) stand is kept. The trough finds room
  in most towns, not all.
- Bakery sites: only house fronts with a door on the lane BELOW the house
  (floor = lane). Towns have 1 to 10 such fronts, four on average; a front
  must hold the oven (1.75 units) and the counter (1.5) clear of the door. In 4 of 200
  seeds none fits. That is not a fault: bread then comes from outside.

## 2026-12-30 - smithy

Third kind of place, only data in `munia.c` plus props in `oppidum_munia_statua.c`; nothing in the solver changed.

- Charcoal and iron come from outside, water from the well, ironware goes to the houses. `Vectura.raritas` is new: one house in five wants ironware on a given day, every house wants water and bread.
- Siting: near a gate (carts, animals), pushed away from the square (noise, fire). 190 of 200 seeds have one; the rest have no free wall for it.
- Work spots next to a house corner: a face can be long enough for the anvil while the smith would stand pressed against the neighbour's corner (seed 188). Rejecting such faces cost a bakery in other towns, so the worker steps aside along the wall instead, at most 24 parts (`_a_muro_cedere`).

## 2026-12-30 - tavern

Barrels, one or two small tables with stools, jug and cups while it runs, a lantern, and a laurel branch over the lane: that branch is how a house selling wine was marked in Italy, so no lettered sign.

- Needs wine and firewood (from outside), bread (from the bakery), water. Gives meals; one house in three eats there in the evening. When the bakery stops, the tavern stops.
- `MuniaOpus.aversus` became `vultus` with three values: to the part, to the lane, along the wall to the middle of the part. The last one is for guests who face each other over the table.
- Whoever sits is nearer the wall than a standing body allows, so `MUNIA_ACTIO_SEDET` is exempt from stepping aside and from the wall check.
- 151 of 200 seeds have one: it is placed after bakery and smithy, and small towns run out of free fronts.

## 2026-12-30 - farmyard

First place outside the walls, so a third kind of site: `MUNIA_SEDES_CHORS`, a rectangle of 10 x 8 units with its front to the road. Its parts stand at fixed spots; the logic for walls is not used.

- `oppidum_munia` looks along both sides of the gate road for ground that lies within 2.5, then up to 5 units of the road's height, flattest first. 184 of 200 seeds have a yard; the others are too steep.
- `oppidum_munia_occupare` now also changes the ground: the yard is levelled to the road's height, blended back over 10 units, marked as trodden, and cleared of plants. The road itself is never touched (test `chors`).
- That is why the walker works the places out before the first ground tiles are made, not when the town's models are built.
- Roadside cypresses keep off trodden ground (`_spatium` in `oppidum_apparatus.c`), but only when `Oppidum.calcatum` is set: without a farmyard the town must keep all its trees (its prop suite counted 1839 checks instead of 1891 before that).
- With a farm, firewood for bakery and tavern comes from it and no longer from outside. Only the data changed for that.

## 2026-12-31 - people at the well and the square's parapet

The town's test over 200 seeds (`probatio_oppidum_tecta`, section `iunctum`) found a work spot inside the parapet of the square (seed 103). `oppidum_obstaculum` knows houses only. `_vacuum_circa` adds the low walls and the parapet, for placing and for judging. In the square a person may now also step back from the edge, up to 1.5 units. Seated guests are exempt in that test: they sit on the stool, which counts as part of the table's solid.
