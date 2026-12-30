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
