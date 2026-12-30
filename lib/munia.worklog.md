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
