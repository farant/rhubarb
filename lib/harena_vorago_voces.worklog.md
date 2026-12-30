2026-12-29

- Fran liked the lines and wanted many more, for replays. The lines moved out
  into `harena_vorago_sermones.c`: one table, one row per line (about 490),
  with speaker, cause, condition (room, hole size, last one standing) and
  thing. Picking and memory are in `sermones.c`, which knows nothing about
  holes, so other rooms can use it with their own table.
- A line that was heard stays silent until 120 others were heard (about
  three hole floors). If a cause has nothing fresh left, the creature says
  nothing. The memory lives in `HarenaVorago` and survives a new floor and a
  new run, not a restart of the program (no change to the save format).
- Six floors in a row speak about 260 times. Slimes comment most on
  swallowed things and falls: add lines there first if repeats show.
- Exchanges count as grave while they last, otherwise fleeing neighbours cut
  off most answers. Replies are placed after the bubble loop, so a reply is
  seen from its first step.
- The opening of the hole no longer counts as growth: it has to eat first.
