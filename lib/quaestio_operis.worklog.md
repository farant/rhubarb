# quaestio_operis - worklog

## 2026-12-31 - searches off the game's thread

The searches for caves, camps, carved stones and raven nests ran in
small steps on the game's thread. A step is cheap on average but one
candidate can cost up to 79 ms (castle walls near it, many forms).
Now the whole search of a cell is one job.

- The status struct is copied to the job and compared with the
  caller's status when the answer comes. If the caller has moved on
  (new cell, new rules, another save) the answer is dropped and a new
  job is sent. There is no cancel path to get wrong.
- Castle ground: castella_loca hands out forms that point into its
  arenas. castella_loca_tenere keeps the castles of the last region
  from being evicted until the job is collected. Stones use the
  walker's own region instead, so AmbulatorCastella.tenentur delays
  the purge of far castles while a stone job runs.
- With 0 workers (fixed step, tests) the old stepwise path runs, so
  picture comparisons still see each answer in the same frame.
- probatio_quaestio_operis searches four places both ways and compares
  every cell.

## 2026-12-31 - the walker never used it (f98e91c76)

- tools/ambulator.c handed the workers to the searches BEFORE
  terrenum_vivum_operarios_parare had made them, so `terra.opifices` was
  still NIHIL and every search stayed on the main thread. The suites were
  green because they set the workers themselves.
- Found by the recorder: "quaerere: antra" and "nidi corvorum" were still
  the cause of late frames in a series that was meant to compare the two.
  That series compared equal programs and says nothing about this change.
- The connection now sits right after the workers are made, and the start
  line says so: "operarii: N, loca in eis quaeruntur".
- The walker now shouts on stderr ("VITIUM: operarii adsunt, sed loca in
  filo ludi quaeruntur") if workers exist and the searches are not on them.
