# corpora_solum: worklog

## 2026-12-28 rocks that never came to rest

17 of 60 boulders on the hole ground kept trembling and sank about
20 mm; on an ordinary slab none did. The choice of four ground contacts
by largest area could leave out the deepest corners. Now the four come
only from points within 2 mm of the deepest, and up to four more of the
next deepest are added. corpora.c splits them into joints of four.
Scene "sedent" in probatio_corpora_foramen guards it.

## 2026-12-29 tall things on seven or eight corners rock for ever

A tall thing on a round foot (frustum of 7 or 8 sides) never comes to
rest on the hole ground: it keeps turning at 0.01 to 0.03 rad/s. Same on
uneven ground, whose points are chosen by the same function. On a slab
(at most four points) it rests. Runs of 240 (three crowns, four heights,
twenty pushes) still awake after 30 s:

    corners    3..6    7    8    9..12
    now           0   47  132        0

**Cause.** Up to eight corners are ALL kept, so nothing is chosen anew
from step to step. They come in ring order, and the solver goes through
them in that order, one after the other, always the same way round. Eight
points for three degrees of freedom leave the solution open, and the
fixed sense of rotation feeds in a small turn each step. With nine or more
the choice by area gives four opposite ones.

**Proof.** Each of these alone brings all 240 to rest: the same eight
points in the order 0 4 2 6 1 5 3 7; every second pass backwards; the
choice by area already from five, or from seven, corners on.

**Not cured, on purpose.** The gentlest one, the other order for seven and
eight corners in `corpora_soli_plana_eligere`, is six lines:

    si (planorum > VI) { ordo 0 4 2 6 1 5 3 7, those < planorum }

It still changes pinned results: three digests of
probatio_corpora_acervi (coins, dishes), the one of probatio_ignis_area,
start and end of the meadow. Every other claim of these suites holds.
Cost per step: no difference that can be measured.
probatio_corpora_pes counts the fault for 7 and 8 and guards the others.
Until then: a tall thing gets a foot of at most six corners.
