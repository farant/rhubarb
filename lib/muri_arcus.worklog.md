# muri_arcus worklog

## 2026-12-30: first version

Wedges are extra cells after the grid cells, so rules that walk the grid
are untouched and old walls keep their bytes. A wall with arches has
`sections`: per place, what the ring and the opening leave of the cell.

- One shape for drawing and for solids (`muri_lapidis_partes`). The test
  sums the areas of all parts: no gaps, nothing covered twice.
- Remnants under about a third of a cell go to the neighbour or to the
  wedge below; thin slivers would be bad bodies and look wrong.
- An arch at the end of an open wall first stood on hidden jambs of its
  own even after the house beside it was gone. `fultus` therefore removes
  all wall under that foot, foundation included, but only cells that lie
  wholly under the arch.
- Jamb sides are drawn as cut stone when the caller gives a block tile;
  with the castle materials they stay rubble core.

In the hole game's kit (`vorago_murus`, attribute `arcus`) each cut stone
is a body of its own shape, made of convex pieces. Seen in pictures: with
one pillar undermined the ring breaks up wedge by wedge and the other
pillar stands. No level uses it yet.
