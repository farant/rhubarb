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

## 2027-01-01: visits to the town

Travelers whose road ends at a town can walk in, rest, and leave again.
`ambulator_deversoria` picks the places (square, tavern, well in turn)
and the way from the road's end along the town's own walkway map.

- Still no state: how far someone is inside the town follows from the
  time since arrival and until departure (`mora`, `mora_tota` in
  `ViatorIter`, true hours with the nights counted). So a loaded save
  and a fresh start agree. In town they also walk at night, otherwise
  someone would sleep in the middle of a lane.
- One visits only when there is time for both ways and two hours of
  rest. In the river cliff town (island seed 1, about 275 units each
  way) 9 of 16 do so within a year, mostly in its second half. Between
  hours 30 and 96 and between 103 and 142 nobody rests there. More
  visits would need a change in the timetable, not here.
- The way begins at the road's end itself and the direction is taken
  across the joint. The first version started at the nearest town point
  and people jumped 1.4 units at the gate.
- A place must also stay clear of the straight line from a lane to each
  villager's station. Without that rule a villager walked through a
  resting visitor (distance 0.01), because his own goal lay behind.
- Villagers avoid visitors through `incola_vitae_hospites_dare`: the
  visitors have indexes above the player's (`incolarum`), so the rules
  "like a villager" now ask `!= incolarum`, not `< incolarum`.

### Later the same day: somebody is in town on every day

Nine visits a year were too few. Now `viatores_hospitium_dare` gives a
traveler a minimum stay at one end (13 walking hours: a full day for
both ways and the rest) and the part of the year in which the middle of
that stay falls. `ambulator_viatores_oppido_dare` spreads the 16 who
have a place evenly over the year.

- Seven of the 16 never reached the gate: their road is longer than a
  year allows, so they only walked a stretch of it, chosen by `pars`.
  That stretch now ends at the town.
- Seed 1, 12-day year: all 16 come, at most 3 at once, nobody rests in
  49 of 288 hours, and in all but 5 hours someone is resting or walking
  in the upper half of the way.
- The stretch of a long road near its far end loses these seven.

## 2027-01-01: travelers talk

Travelers use the villagers' speech (`sermo_vicanorum`), passed in as
guests (`ambulator_sermones_hospites_dare`, glue in
`ambulator_viatores_sermones`). Their indexes follow the villagers'.
A traveler greets with the common greetings, then tells one thing
about the journey at once; villagers wait 9 s between lines, which a
walker would have used to leave. While speaking, the traveler stands
and faces the player; the delay goes into `mora`, like being blocked,
and is walked off afterwards (at most 45 units late, the timetable
wins at 60). Lines for everybody ("omnes") that are not greetings are
about the town and are not said by travelers. "Bonum iter!" stood under
plain `viator` at first and crowded out the better lines.
