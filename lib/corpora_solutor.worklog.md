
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

## 2026-12-30 - what keeps a pile awake: weight ratios

Followed one body at a time. A restless pile is kept awake by one body,
because sleep needs the whole island slow. In the meadow it is nearly
always a fence post (9 to 16 kg, 14 cm thick) on the floor with a rock of
3 to 35 t on it. Smallest scene that still moves: that post, that rock,
the pit (meadow, shuffle 18, thing 4).

1. Contact stiffness follows the lighter body, so the rock sinks in: 29 mm
   at 1:1, 46 at 30:1, 69 at 100:1, 132 at 300:1, right through at 1000:1.
2. Sunk 13 cm into a 14 cm post, no direction of least overlap is clearly
   best. From step to step the contact flips between a face (4 points) and
   an edge (1 point); one point pushes on one side only and tips the post,
   the floor's correction pushes it back. The position moves 5 to 7 mm a
   step while the velocity stays small: 3 to 4 m of path in 10 s.

Holding on to the old contact longer when the overlap is deep did not help
(240 piles per variant: meadow 12 restless before, 14 and 16 after).

What helped is weights that are closer together, 300 shuffled piles:

    real weights                              19 restless
    100 kg (m / 100 kg)^p,  p 0.5              7
                            p 0.4              6
                            p 0.33             6
                            p 0.25             5
                            p 0.33 + b35fe4e03 4
    p 1/3 as built (orchard not repeated:
    it had none in any variant)                4 of 240

vorago_caverna.c does this for the hole game's pit, where weight is seen
by nobody. The solver is unchanged. The last ones have the same fault
without the ratio: a thin part pressed 56 to 100 mm deep between things of
equal weight. The cure for that would be a stiffer contact deep inside.

b35fe4e03 judged again beside it: 4 instead of 6 of 300 is within chance,
so it still does not pay for renewed reference numbers and ghosts.
