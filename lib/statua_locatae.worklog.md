# statua_locatae - worklog

## 2026-12-26 - the scene list (Ginger Ale, step 4)

One list of placed models per frame. The game fills it, gives a camera
and a light, and draws. Taken out of the walker's `_scaenam_pingere`,
which kept a fixed array and counted by hand.

- The renderer already reads one list twice (camera, sun), so shadows
  need nothing from the game.
- `spatium` + `capere` exist because the kits (`terrenum_tesserae_*`,
  `pulvis_locare`, ...) write into an array with a capacity. They write
  straight into the list; their signatures did not change.
- A request through `spatium` that is cut short is NOT counted in
  `omissae`: the list cannot know how many the kit would have written.
- No per-pass flags (e.g. "casts no shadow"): nothing needs them yet.
