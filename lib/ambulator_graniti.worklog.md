# ambulator_graniti worklog

## 2026-12-31 - places in tools/ambulator.c

For the split of that file. All follow the slate forms (see
lib/ambulator_schisti.worklog.md), a second and third set beside them:

- includes, field `graniti` (sets `formae` = domes and spires, `strues` =
  tors, each with its own worker), ALIENA_MAXIMA;
- _graniti_parare (called where _schisti_parare is) and the curare
  function, which now asks all three sets;
- the list of foreign works (aliena): two more loops;
- world start: sedes and ambulator_schisti_omnia for both sets;
- each frame: ambulator_schisti_procul_curare for both sets;
- summary: _formas_notare "graniti" and "struum";
- scene: _formas_procul_addere for both sets;
- end: ambulator_schisti_finire for both sets.

## 2026-12-31 - tors

Crests come from the small hill they stand on, but the ground under the
footprint can rise above that hill. A tor now rises with its ground (9
units above the highest point under it); only a footprint that falls more
than 16 units, or a tor over 50, is refused. The highest stack is up to a
third lower than asked, because blocks have random thickness.

Fallen blocks that would lie lower than the foot of the tor are left out:
the figure is cut flat there and they would hang in the air (found by the
gap test at -680 -88).

The reference file probationes/fixa/mundi_vestigia.txt was written anew:
only 12 lines of `res/acus_graniti` differ, because that generator got
its groups of spires in 49116a846. Nothing of the old island changed.

## 2026-12-31 - tors: the foot

On a slope some stacks stood on a narrow stub: 10 of the 24 tors on seed
1. Cause: blocks left out at random ("fallen") and soft courses that step
back, both also close to the ground. Now every course below the highest
ground under a stack has the full width, and within 6 units above it
(PES_LIBER) nothing is left out, steps back or is wider than the course
below. The balancing stones were suspected first; they were not it.

Test: area of faces that look down with open space under them, 0.6 to 5
units above the ground. Old version up to 127 square units, now at most
8; limit 12. Faces at the thin joints between blocks must not be counted
(_apertum_infra), or old and new look the same.

The ground table of a tor has full resolution in the far figure too.

Cliff cladding is left out only where the stacks stand, no longer in the
whole ring of fallen blocks: a cliff step beside the tor at 1208 -2424
stood bare with its lawn cut off. Grass still avoids the whole ring.

## 2026-12-31 - mountain bowls

The generator made a bowl on flat ground. In the island it stands in a
real slope, so `in_solo` changes four things: the walls carry short,
broken ledges and upright joints (continuous ledges looked like a wedding
cake, and `lenitas 1` melted the facets away); the rim has larger,
irregular steps; the outer side is steep only near the rim and then runs
out into the slope, far beyond it (footprint up to 2.1 rim radii); the
lip on the open side is gentle and the gap where the lake drains is wide
enough to walk through.

AmbulatorSedes reserves that whole footprint, not only the rim, so no
camp or cave ends up on the outer side with another seed. Seed 1 has
nothing within 200 units of a bowl but one carved stone at 199.

White dots in the walls: near and far figure were mixed pixel by pixel
along the edge of the near ground, and that edge runs across a bowl 300
units wide for as long as the player stands there. Drawing both in part of
the edge helped a little only. Now the near figure is drawn whole
(`ubique`) as soon as it is there, and the far one is left out meanwhile.

Flocks do not choose a home next to rock shapes.

The test looks at the highest rock per 4-unit cell: it must cover the
ground inside the rim and must leave the lake free; a walker starts at 16
bearings and must reach the lake from more than one.

The far figure is tinted towards the far rock with distance; the near
bowl now gets the same tint, or the wall would turn lighter at the swap.
Mean colour of one piece of wall, same camera: far 47 53 65, near 52 59 72
before and 49 56 68 now.

## 2027-01-01 - one set of rock textures, made once

Granite cost 170 to 250 MB of peak memory and 2 to 6 s at the start on
Windows. Each shape generated its three 512 x 512 textures, and then
ambulator_graniti_struere replaced them by the shared ones. Now the shared
ones go in with the request (GenitorPetitio.texturae, GranitumMoles) and
nothing is generated; the spires-and-domes set and the tor set share them
as well. The shapes are the same, byte for byte (test: loca).

Mac, walker standing still, 25 s, two runs each, against the version
without granite:
  domes          before +170 +190 MB, +1.2 +2.2 s   now +97 +129 MB, +0.2 +0.9 s
  spires, tors   before +166 +175 MB, +3.0 +2.9 s   now +85  +90 MB, +1.6 +1.3 s
  bowl           before +171 +177 MB, +3.3 +3.3 s   now +95  +64 MB, +2.0 +2.0 s

What is left is the shapes themselves: a near one has 70 000 to 160 000
triangles (7 to 16 MB) and keeps its woven copy for the renderer beside
the original, which the collision reads.
