# saltator - worklog

## 2026-12-26 - first playable piece

The second Ginger Ale game: a 3D world seen from the side. Its own main
and loop (`tools/saltator.c`), core libraries only; `tools/strata.sh`
checks that. What the engine lacked: project-specs/saltator-impedimenta.md.

- Rules (`saltator_ludus`, `_lusor`, `_oculus`, `_campus`, `_mores`) know
  nothing of windows or drawing. One step is always 1/60 s, so the same
  input gives the same bytes on one machine. Between machines the maths
  library may differ in the last bit.
- Moving pieces are a function of the step number, never added up.
- The jump is set by height and time to the top; gravity follows from
  both. Someone tuning thinks in heights, not in accelerations.
- The camera is part of the state. It uses a constant half-width of 10
  units, not the window's, or a resize would change a recorded run.
- `saltator_via` searches for a way to the goal by playing the real game
  step by step. It proves the level can be finished, and it made
  `campi/hortus_primus.acta`. After changing the level or the movement
  settings, write the run again: `bin/saltator -viam campi/hortus_primus.acta`.
- Drawing goes between the state before the last step and the state
  after it. A jump of more than 2 units in one step is a restart, not a
  movement, and is not smoothed.

## 2026-12-26 - live level editing

- The level file's TEXT is what an edit changes, not the structs. The
  strict reader then judges the whole result, the same reader that
  loads a level. So there is one set of rules, comments and order
  survive, saving is writing the text, and undo is the text before.
- An edit is taken between two steps. Pieces are matched by id, so a
  collected coin stays collected when others are added. A coin that was
  removed and put back is a new coin.
- Before the first step an edit starts the level again, as if the file
  had been like that. A recording restarted with R begins with the
  edits already made, and this rule makes both give the same state.
- An edited recording writes the starting level beside it (FILE.stml),
  because the level file itself may be saved in between.
- `serva` compares the file with what was read and refuses if someone
  else changed it.
- Editing is refused while a recorded run plays, and without -editio.
