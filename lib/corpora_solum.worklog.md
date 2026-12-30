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

**Cured the same evening** with the gentlest one: seven and eight corners go
in the order 0 4 2 6 1 5 3 7 (`corpora_soli_plana_eligere`). Six and fewer,
nine and more, are untouched. All 240 runs rest for every number of
corners; probatio_corpora_pes guards it. No measurable cost per step.

Pinned results that changed: probatio_corpora_acervi (coins five and ten,
dishes), probatio_ignis_area, probatio_vorago, _sagitta, _gradus (all five
levels), _iactus. Every other claim of the physics suites holds, except
that the scripted hole floor of probatio_harena_vorago_voces (as of
cb4bd1793) no longer hears the line about a fallen friend; the newer
version of that suite (8e5219ed0) passes.

**The game does not get slower.** Same hole, same steering, 17 trees, four
hole sizes: undermined to falling 0.31 s, falling to swallowed the same to
a few hundredths, before and after. Each level played 60 times with a
little random error in the steering: means within 1.1 s of each other. One
scripted run alone (orchard 101 s, then 119 s) says nothing: the runs
scatter by 7 s and more.

**Not this fault:** a plank with pots on two barrels walks about 4 mm/s
in 13 of 24 positions, bit for bit the same with the cure. Those contacts
are between two bodies (corpora_tactus), not with the ground.
