# circuli_undae

## 2026-12-31 — first version

Fran's idea: rings on the terrain while earth surfing, a second colour only
charged jumps reach, a combo with a timer, and a high score to beat.

- **Rings are laid by a ghost.** `UmbraUndae` is a copy of the real
  `UndaLusor` + `MundusLusor`, stepped at 1/30 s with the same functions, so a
  line is always rideable. The copy needs `mundus.corpora` pointed at its own
  body, `oculus_liber = FALSUM` (otherwise the camera search runs per ghost
  step) and lighter steering than the player's.
- It tries up to 9 headings, 1.9 s each, and scores them. The four sharp ones
  are only tried when no gentle one works. The work is capped at `LABOR` ghost
  steps per call, so the search spreads over frames.
- **Gold rings**: when the chosen heading has a lip far enough away, the ghost
  rides it again with a full charge released just before the lip. The arc only
  counts when it is well above the uncharged flight, and only when the plain
  line underneath is allowed as well (the player may not jump).
- Nothing is laid outside the walk table (`MUNDUS_SOLUM_NIHIL`): the generator
  knows no trees or houses.
- Combos can be switched off (`circuli.catenae`): then there is no timer and no
  multiplier, and the score is for the whole ride. Fran's message could be read
  that way.
- `circuli_dux` rides the rings by itself. It is the proof that a line works,
  and what makes the films. Walker: `-circuli 2` (or 3: never charges).

## 2026-12-31: gaps and rare gold jumps

Six hidden 60 s rides with counters for why a heading was refused showed:

- Most refusals were "unknown ground": the walk table only reaches so far around
  the player. The ghost used to start over; now it keeps its place and asks again
  (`CIRCULI_UMBRA_EXSPECTAT`), because the table moves along with the player.
- A segment that ended in mid-air left the ghost unable to turn, so every retry
  failed the same way. A try now goes on until the ghost lands.
- Charged arcs were dropped as soon as they left the table. In the air that is
  allowed now: the generator still knows land and water there, and a gold ring
  over ground whose trees are unknown must hang above treetop height.
- The charge may begin before the ghost's segment does: an edge as near as
  0.6 s ahead is enough, the ghost simply starts with a full charge.
- Preferring downhill always led into the sea. Below 35 units the preference
  turns around.

## 2026-12-31: marsh, bridges, the old banner

- A shallow marsh is walkable ground in the walk table, so rings stood over its
  water. `ambulator_circuli` now asks the generator for the water level as well
  and refuses ground below it; a bridge deck lies higher and stays allowed.
- Six rides started right in front of six bridges on the new island (trial join
  with the roads): the line led along the bank, never over the deck.
- "New high score!" is cleared by the first ring of the next run.

## 2027-01-01: rings further apart, wider bends

Fran found the rings a little too hard. The numbers behind the change:

- Surfing speed is 18 units/s and the wave turns at most 150 degrees/s, so the
  tightest circle has a radius of 18 / 2.62 = 6.9 units (11.5 at 30 units/s
  after a charge, 15 at the limit of 40).
- The ghost used 0.45 of that turning rate and rings stood 14 units apart
  (0.8 s). On the flat test ground a rider who keeps straight for 0.6 s after
  each ring missed 12 of 25 blue rings.
- Now: 22 units (1.2 s), 0.3 of the turning rate, gentler headings (15 and 30
  degrees, the sharp ones only when nothing else works). The same late rider
  misses none (section "sero" of the suite; `CirculiDux.mora` is the delay).
- After a gold arc the rider is fastest, so the line prefers straight on for two
  rings.
- Fewer rings fit in the same distance, so the timer grew with them: 5.5 s at
  the start, 3.4 s at the least, which still forgives one missed ring.
- The distance is a setting: `circuli.spatium`.

Six places on the island, 60 s each, rings taken / blue rings missed (rides with
gold jumps, so often faster than 18 units/s):

| rider | before | now |
|---|---|---|
| turns at once | 359 / 24 | 235 / 17 |
| turns 0.5 s late at every ring | 86 / 160 | 122 / 55 |
