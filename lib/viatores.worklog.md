# viatores worklog

## 2026-12-31 - first version

- A traveler's place is a function of game time only. The game day is
  1200 s, so one hour is 50 s and a villager's stroll (about 0.5 units a
  second) covers little: a trip between towns takes days. That is why
  they rest at night beside the road instead of vanishing.
- Round trips are fitted a whole number of times into the game year
  (seasons x days per season); the rest of the time is spent waiting at
  the ends. So nothing jumps when the year starts again.
- A trip that cannot be walked in half a year used to be squeezed in,
  and the figures slid over the ground much faster than their feet.
  Now such a traveler walks only a stage of the road (`pars`).
- The game day changes at 5 o'clock, not at midnight:
  `ambulator_viatorum_tempus` counts the hours 0 to 5 as 24 to 29.
- `mora` (ambulator_viatores) is how far someone is behind the timetable
  because the player stood in the way. It shrinks at 30 % extra speed.
- Turning back swaps the right-hand side; `latus` changes sign so he
  walks across the road instead of jumping.
- Not done: greetings, carts, overtaking (two walkers of different speed
  in the same direction can pass through each other).

## 2027-01-01 - a waiting place of one's own

- Found by the town thread: at a road's end the waiting place was chosen
  by `k % 3`, so two travelers could stand in exactly the same spot
  (438 pair-hours a year on island seed 1, all ends together).
- Now everyone gets a place of their own at both ends when the travelers
  are made: three side by side, then rows further back along the road.
  PLACES are compared, not numbers, because several roads can end at the
  same junction. On seed 1 nobody waits closer than 1.08 units to another
  and the furthest place is 5.9 units before the end.
- The timetable is squeezed by those few units over the whole trip
  (`_contrahere`), so arriving and leaving stay smooth.
- At night beside the road the old `k % 3` offset stays: it is only met
  by chance there (checked over the year, every 0.1 hour).
