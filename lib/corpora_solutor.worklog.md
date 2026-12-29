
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
