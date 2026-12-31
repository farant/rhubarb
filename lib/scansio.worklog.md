# scansio worklog

## 2026-12-30

First version: `membrum_flexum` (two-bone limb), `scansio_ansae` (holds read from triangles), `scansio` (the climber), shown by `bin/scansor` (`-fabula`, `-domus`, `-ansae`). Not used by the walker.

- One climber for rock and houses. The only difference is the `liberae` flag per material: rock can be gripped anywhere, plaster only at holds. Feet may press on any wall.
- Limbs lead, the body follows: a limb that holds never moves; the chest is pulled towards where the limbs want it and then pushed back until every bone reaches (`_corpus_retinere`).
- Hold test for solid models built of overlapping boxes: a ray outward from just in front of the edge must not hit a back face first. The ray has to be long (`INTUS_PROCUL` 12). With 3 the ends of a beam sunk into a wall counted as holds inside the wall.
- Feet must stay `PEDES_INFRA_MANUS` below the hands. Without that the feet kept walking up while the hands could not move, and the figure hung in a ball under the sill.
- `StatuaOculus.gyrus`: a camera at angle g around its target sits at `(-sin g, cos g)`.
- Not covered: corners, ceilings, walking, stamina, moving bodies, cost in a big level.

## 2026-12-30 - the climber finds the way itself

Fran: aim is Assassin's Creed, not a puzzle. Holding a direction is
enough: when creeping stops (`haesio`), the climber tries in order a
corner, a drop (down), a leap straight that way, a leap roughly that way.

- **Inside of walls.** Real houses are nested solids (a belt course is a
  slab through the whole building). Its top inside the wall looked like
  ground, and the climber pulled itself into the wall. `_emergere` now
  asks for a free line from outside (`_via_patet`) at two heights.
- **Corner or beam end?** The side of a rafter end faces sideways like a
  corner. A corner counts only if there is wall under the new hold at
  chest and at hip height.
- **Reach error in the crouch.** Feet and hands can demand different
  bodies. After five passes a foot that cannot follow lets go, after
  eight the further hand; never both hands.
- A leap ends with half the waiting time already used, so chained leaps
  do not pause.
