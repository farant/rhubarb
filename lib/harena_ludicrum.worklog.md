# harena_ludicrum worklog

## 2026-12-31 - the toy castle on the monsters' table

- The castle is about 105 loose blocks, not `vorago_murus`: they rest on
  each other and fall when the hole takes the floor away. They must stand
  by themselves; `probatio_harena_vorago` (sectio castellum) checks that
  nothing moves more than 0.25 before the hole arrives.
- The hole is kept inside the walls until at most ONE thing is left in the
  courtyard. Waiting for all of them could stall: a tree or a die sometimes
  balances on the rim (20 s in one castle). Whatever is left is eaten later.
- The hole's volume is capped on the table (VOLUMEN_LUDI, radius 2.75) so it
  never gets wider than the table. Slowing the growth instead made the
  level 20 s longer.
- The gate wall must stay low, or it hides the courtyard from the camera.
- SIGILLUM_LUDI in the test is one number for every machine. It changes when
  the layout or the tuning changes, never with the computer.
