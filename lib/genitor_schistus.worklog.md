# genitor_schistus worklog

## 2026-12-29 - first step: one plain outcrop, tilt decides the form

- The rock is carved in its own axes (x = up the slope, y = across the
  sheets, z = along the strike) and the finished mesh is turned into
  the world. Carving in world axes gave saw-tooth steps along every
  sheet, because the grid cut the tilted planes at an angle.
- Because of that, "ground" is a tilted plane inside the grid. Loose
  pieces are removed with `solidum_purgare_ad_planum`; the old
  `solidum_purgare` runs the same code with a flat plane, so granite
  comes out the same.
- Packets of sheets are geometry. Thin partings inside a packet are
  left for the texture step. No texture and one gray material for now.
- Each packet has its own joints: a crack stops at the packet edge.
- Waviness is applied to the vertices after carving, so it bends sheets
  without softening their edges.
- `reliquiae` (slabs left lying on the bare slope) only shows at middle
  tilts.

## 2026-12-29 - own grid limit

- 60 x 40 x 40 ft at the finest detail needed 432 MiB while carving
  (credo limit 256). `PUNCTA_MAXIMA` is now below the limit of
  `solidum`: such a rock gets a coarser grid. Ordinary sizes are far
  below it and do not change.

## 2026-12-29 - surface: two faces, stripes in the rock's own axes

- The projected granite material blends by world axes, so it cannot
  follow a tilt. No renderer change was needed: each corner's place in
  the rock's axes is known before the mesh is turned, so every triangle
  gets real texture coordinates. On a broken edge t is the distance
  across the sheets. Waviness then bends stripes and shape together.
- A triangle is a sheet face or a broken edge by its normal in rock
  axes (`PLANUM_LAMINAE`). Two textures, three tints each; the tint and
  the texture shift belong to one slab, so stripes break at joints.
- First edge darkness (0.6) was nearly black in shade; 0.3 is enough
  because the edges are mostly in shade already.
- Long streaks inside a stripe read as wood grain. Weaker, shorter
  streaks and stripes that fade out along their length help.
- Changing the schist changes `probationes/fixa/mundi_vestigia.txt`.
  A queued Windows run builds the tree as it is when its turn comes,
  not as it was when queued: do not edit while one waits.
- Fran liked the direction but not the wood look. `striae` now varies in
  strength over the face (strong patches, nearly bare patches), default
  0.6, and shiny patches of the sheet faces carry a few mica flecks.
- Shared parts moved to `schistus_petra` (rock axes, joints, waves,
  textures). Outcrop pictures before and after are byte-identical.
