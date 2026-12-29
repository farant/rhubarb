# telum, arcus: worklog

## 2026-12-29 - the bow

- Fran wants a ranged attack that is a straight line skill shot, with its own
  skill tree: some skills bow specific, some like the acorn's elements.
- `telum` is the shared part for the dungeon and the open world: what is in
  hand and when it shoots. `telum_forma` returns the attack BY VALUE.
- The arrow is an `IactusForma` too, so ricochet, split, elements and barrels
  are the acorn's code. New are only the fields from `IACTUS_RECTA` on.
- A quick tap shoots a weak arrow; only a full draw gives reach, speed and
  double damage. The aim line turns from thin cream to thick gold at full.
- Points: every point counts in BOTH trees (not shared out between them), so
  trying the bow costs no acorn skills. To share them instead, subtract the
  other tree's price in `artes_residua`; nothing in the saved line changes.
- `Artes.nodi` has four rows: 0 and 1 are the players' acorn trees, 2 and 3
  (`ARTES_ARCUS(player)`) their bow trees. So functions that take a player
  kept their shape. The saved line is version 3; 1 and 2 are still read.
