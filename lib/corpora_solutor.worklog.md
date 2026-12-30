
## 2026-12-29 - four lanes in the solver, same bits

Velocities, motion, normals and the two friction directions are now four
floats (fourth is zero), and each contact loads the two bodies' velocities
once, works on all its points, and stores them once. Points moved out of
`Vinculum` into one packed array: most contacts have one or two points,
and the old struct carried room for the maximum in every contact.

Order of operations is unchanged, so digests are identical, also with the
plain C fallback of `corpora_quaterna_interna.h` and with 3 workers.
Alienware, one thread, other work running, minimum over repeats: fixed
scene of 2,989 pairs 1.41 -> 1.25 ms. With the settings for small things
(8 substeps, 120 Hz, 0.5 mm) solving 500 rocks went 3.5 -> 2.8 ms.

## 2026-12-30 - a cure for the creeping plank, tried and not taken

Contacts between two bodies are solved point by point in ring order,
always the same way round, with friction at every point. A plank with
pots on two upright barrels creeps 4 mm/s for ever in 13 of 24 positions.

Tried: friction as one force and one twist per contact, and the points
forwards in one substep, backwards in the next. It holds the plank (0 of
180 awake, before 57), makes the special order of seven and eight ground
corners unnecessary, halves the drift of box stacks (10 mm, before 19 mm)
and costs no time. It was not taken because piles must come to rest and
some still do not: 8 of 120 awake after a minute, before 6 of 120, and
the meadow's pile of the scripted game, which rests today, is one of them.
Code, numbers and all variants: branch ginger-ale/corpora-frictio,
b35fe4e03 (it renews the reference numbers of 16 test programs and makes
recorded ghosts invalid).

Next step for whoever goes on: find what keeps those piles awake. It
happens with every variant, mostly in the meadow, and things move visibly
(up to 0.5 m in 30 s with today's solver).
