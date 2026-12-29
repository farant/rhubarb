# genitor_tentorium worklog

## 2026-12-28 first version

- A tent is a handful of SHEETS (`VelumGenus`). Each sheet is a function
  (u, v) -> point, v from the top down to the hem; `_velum` turns it into
  a grid of triangles. The rolled door edge, patches and hanging trim ask
  the same function for points, so they always sit on the cloth. To add a
  shape: add a sheet or two to `_punctum` and `_intus`, and a `_X_struere`.
- Every cloth triangle is emitted twice, facing out and facing in, with a
  darker material inside. No double-sided materials.
- Doors: the front is two flaps whose free edge follows `_hiatus`.
  Round tents leave out the front face (three faces when there are more
  than 10 sides) and fill it with the same flaps.
- No libm sine: `statua_structor_tubus` uses the C library, so poles and
  ropes have their own `_fustis` with a fixed hexagon. The section
  `machinae` of the test holds a digest that must be the same on Windows
  and macOS. If you change a shape on purpose, take the new number, and
  check it on BOTH machines.
- `bin/genitor varia tentorium -o x.png -columnae 6` paints one row per
  shape; `tabula` is useless here, because the season changes nothing.
- First dirt looked like random square pixels. Dirt now climbs from the
  hem, one height per column.
