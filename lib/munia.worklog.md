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
