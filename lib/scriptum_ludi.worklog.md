# scriptum_ludi - worklog

## 2026-12-29 - first game script (experiment, Fran agreed)

- Question: does a plain C file, interpreted while the game runs, feel
  good, and what does it cost? First case: the turning beams on the
  dungeon bridges (scripta/mola_insidians.c, `harena -hypogeum
  -cubiculum bridges -scriptum scripta/mola_insidians.c`).
- One gate, `porta(functio, argumenta, numerus, exitus)`, as in the
  engine spec. State lives in the game's memory table (key -> number,
  per beam), so a reload keeps it. An unknown function name halts the
  script by name and line.
- Reload: the new text is parsed and lowered while the old world still
  runs; only then is the old one dropped (the region has one fixed
  address, so two worlds cannot live at once). A file with a mistake
  leaves the old script running.
- Change check compares file contents (no mtime in filum.h), every 30
  steps.
- No system headers for scripts: nothing under silva/fontes is needed
  at run time, only the script and porta_ludi.h beside it.
- Measured on the MacBook (M-series), 200000 calls: 5.3 us per call
  with the game's own build flags (no optimisation), 1.6 us with -O2;
  about 90 instructions and 6 gate calls per call. Reload 2 to 3 ms.
  The check 0.04 ms, twice a second. Worst single call 0.1 ms.
- Same script compiled and interpreted: equal over 600 steps
  (probatio_scriptum_ludi, "mola").
- bin/harena grows from 2.8 to 5.7 MB (silva + officina linked in).
- Replays: a run repeats only with the same script file.
