# genitor_scaena worklog

## 2026-12-21 - rock tops become ground (climbing step 1)

Before: every generated thing was a disc of solid cells 8 units
high (`_solidum_ponere`), so an outcrop was an invisible cylinder.

Now a generator can say its top surface is ground (`Genitor
gressibilis`, true for `saxum` and `scopulus`). For such a thing
`_rem_inscribere` walks the mesh triangles, transformed by the
thing's placement, and for every walk-grid cell whose centre lies
under a triangle keeps the highest y. `_petram_iudicare` then sets
the kind of each rock cell after all rules are placed.

Why walkable and not solid: `mundus.c` already lets a body land on
a solid top, but walking there is a chain of micro-falls and needs
every footprint cell within 0.1 of the feet, which a tilted or
rounded rock top fails. As walkable ground the step rule
(0.75 + 1.5 x distance) does everything: a 2-unit sheet is a wall,
a groove between two blocks is not.

The steep rule took two tries. First: "solid if a rock neighbour is
more than 0.45 higher". That made the foot of every rock-on-rock
wall solid (the row of ledge cells next to a taller block), found
by the test with two blocks side by side. Now: solid only if one
neighbour is rock and more than 0.45 higher AND the opposite
neighbour is more than 0.45 lower, per axis. A vertical wall has no
in-between cells, so only leaning faces get solid cells. Without
this a face leaning 12 degrees gives one or two in-between cells
and the step rule (which allows 1.125 per cell, for stairs) walks
straight up it.

Known gaps: one height per cell, so no overhangs; a cell on a
leaning face whose rise to the top is under 0.45 stays walkable (a
small sunk ledge reachable from above); thin gaps between skewed
blocks are not filled (not seen to block walking in my one run);
things placed with a spin are handled by the placement matrix but
no test spins one; the obstacle radius in a recipe is silently
ignored for these generators.

Seen on Windows in my own run (keys posted to my own window): the
mushroom character walked to the worn outcrop, jumped, and stood on
the first ledge.

## 2026-12-21 - climbable flags

The per-cell rock mask is now the table's own `scandibilia` (see
lib/mundus.worklog.md, climbing): every cell a walkable thing was
written into is climbable, and `genitor_scaena_solum_transcribere`
copies it. New preview world genitores/scopulus/mundi/rupes.stml: an
unworn wall four sheets high, because the default outcrop's sheets
are low enough to jump.
