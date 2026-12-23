# genitor_acer worklog

## 2026-12-22 - sugar maple, first version

Fran: "maybe work on a sugar maple asset as well"; on size: "yes we
can keep a scale relative to beech although i think at some point in
the future we will do a more realistic scale and end up with taller
trees plus possibly cliffs/rocks" (I read "beech" as the birch we had
been comparing against).

References (looked at, nothing downloaded): USDA Silvics, Natural
Resources Canada factsheet, UConn plant database, Iowa State and UNH
extension, Maine Forest Service, Nova Scotia woodlot guide. What they
gave: forest-grown = straight trunk branch-free for up to two-thirds
of its height, narrow round-topped crown; open-grown = short trunk,
dense round crown, oval young and "gumdrop" when mature; opposite
branching; bark smooth grey young, long irregular plates curling at
one edge when old; autumn mostly orange and yellow-gold with
red-orange trees, varying tree to tree. No sourced calendar window
for the colour change.

Design. Two numbers carry most of the shape: `aetas` (age) and
`apertura` (forest 0 .. field 1). `genitor_acer_mensurae` turns them
into height, trunk radius, crown start and crown radius, and is
public so a caller can size collision and spacing without building
the model. The other parameters are scales on top.

Shape rules that differ from the birch:
- branches in opposite pairs, each pair a quarter turn from the last;
  one of a pair is occasionally missing (6% each side)
- a branch's length is found by marching outward until it meets the
  CROWN OUTLINE (`_lineae_radius`: oval for forma 0, widest low with
  round shoulders for forma 1), so the crown has a shape instead of
  being whatever the branches happen to reach
- each branch forks once at two thirds of its length
- low branches of an open-grown tree run nearly flat, upper ones
  steep; without this the crown read as a vase (first pictures)
- leaf clumps along the trunk ("nucleus") fill the crown's middle;
  without them the crown was see-through like the birch's
- outer clumps and inner clumps are two materials: in autumn the
  outer ones are redder (hue + 0.22), the inner more gold (- 0.15)

Bark: 64 x 256 texture repeated every 6 units of trunk. Smooth grey
base; plates (columns 5 - 9 pixels wide cut into lengths of 30 - 90)
with a dark furrow at the left and a light edge beside it, blended in
by `laminae` x age. First try had furrows too dark and a two-pixel
horizontal break: it read as brickwork.

Sizes at default scales: sapling 5 - 6 units, age 0.6 about 14, old
forest tree 21, old field tree 16 with a crown 12 across. Birch for
comparison: 5 to 15.5.

Triangles: 1150 (young) to about 2600 (old, default density).

Known gaps: the trunk helpers (`Truncus`, `_trunci_punctum`, tube
branch) are copied from the birch generator; when the third tree
arrives they should move to a shared module (not done now because it
would risk changing the birch's bytes). Opposite branching itself is
not asserted by a test (only branch counts). The maple is not in the
terrain yet. Crowns are above the frame of the walker's default
camera when standing near a mature tree.

## 2026-12-22 (night) - in the terrain

The walker builds 16 maples for the endless terrain: see
lib/terrenum.worklog.md of the same date. The word lint refused the
local `ovalis`; renamed.
