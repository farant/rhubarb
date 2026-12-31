# genitor_rupes_schisti

## 2026-12-29 - first version, plain gray

- Blocks come from the rock's own planes: packet x strike joint x cross
  joint. A block stays if its jittered middle is inside an ideal cliff
  body. So every face is a sheet or a joint, and one angle (`nutus`)
  gives all three kinds of cliff.
- Leaning out AND steep enough to slide (about 25 to 32 degrees up): the
  body itself flattens to the tilt, so the wall is one sheet plane.
- Blocks falling out at random punched windows through the wall ends.
  `_foramina_claudere` puts back any block held between two opposite
  pairs of neighbours.
- The grid box needs a margin of more than half a block, or edge blocks
  are cut open.
- At a 45 degree tilt the broken ends of sheets leaning IN face the same
  way as the sheet faces of sheets leaning OUT. Tests must use another
  angle to tell the kinds apart.
- `vestis` (texture) starts at 0 on purpose: shape first.
- Workshop limits: world at most 128 units, obstacle radius at most 8.
