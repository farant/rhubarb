# captura worklog

## 2026-12-26 - moved out of tools/ambulator.c

Second slice of the walker's main-loop split. Reading the frame back,
answering `DIR/petitio`, the fixed-step picture index and the name check
for pictures asked through the query port all lived in the walker.

- The caller supplies `CapturaScriptor`, because only the game knows
  whether a frame is drawn by the graphics card (`captura_quadrum_scribere`)
  or lies in a pixel table (`ludus_fenestra_imaginem_scribere`, which is
  application code this layer may not include).
- The library prints nothing. It returns NULLA / SCRIPTA / FRACTA and the
  walker keeps its own messages, so its output did not change.
- A petition is deleted even when the picture failed, as before: the
  alternative is a retry on every frame.
- `captura_quadrum_scribere` is not covered by the unit test, which has no
  window. The 32 walker pictures go through it.
