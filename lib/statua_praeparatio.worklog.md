# statua_praeparatio - worklog

## 2026-12-30 - why it exists

On the quiet trip over the new island, handing new models to the
graphics card was the largest cause of slow frames: 2.1 s of main
thread in 80 s, 65 frames over 8 ms, up to 61 ms. Everything new was
uploaded in the frame in which it appeared in the scene index, seen or
not.

- What the frame needs goes at once, outside the limit: anything in
  view, and anything whose shadow can fall into the shadow map. So
  nothing appears later than before.
- The rest waits, nearest first, at most 1 MB per frame (one larger
  model passes alone).
- The renderer counts models it was asked to draw but does not have
  (`imparatae`); the walker takes away `dilatae` before it raises its
  defect notice.
- The shadow box here is a copy of the one in statua_pictrix.c
  (`_umbras_parare`), a little larger. Change both together.
