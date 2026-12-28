# genitor_culmus worklog

## 2026-12-28 - dune grass and cattails, first version

Fran asked for new plants per biome (dune grass, swamp reeds among
them). Two generators, "ammophila" and "typha", share one builder and
the same seven parameters: a species is one row of numbers and three
colour tables.

A blade is four segments along an arc (seven triangles), drawn from
both sides. Dune grass about 420 triangles, cattails about 370. Shapes
are from my own knowledge, no reference photos.

The mesh is the same all year, only colours change, so cattail heads
stand in spring too (last year's). Blades and heads lean to +x with
`ventus`: the placer turns the plant. The cattail's foot goes 0.35
units under the ground so it can stand in shallow water.

First dune grass was too dark and its seed heads looked like arrows:
lighter colours, wider and more arched blades, longer thinner heads.

Twelve planted breakages on Windows, all caught. Not placed in the
terrain yet: that waits for the species table.

The Mac mini caught what Windows hid: two random draws stood as
arguments of one call. C leaves the order of argument evaluation open
(MSVC right to left, clang left to right here), so one seed gave a
different plant on each machine. One draw per statement now.
