# horologium_ludi worklog

## 2026-12-26 - moved out of tools/ambulator.c

Third slice of the walker's main-loop split. `_nunc`, the pacing at the
top of the loop in `_vivere`, the fake clock of `-fumus` and the frame
totals of `_quadrum` were spread over the walker; they are one clock now.

- The game keeps its loop. The library answers four questions (what time
  is it, is the run over, how long may I sleep, does a frame start) and
  never calls back.
- The real clock is a function pointer, so the test drives pacing with a
  clock it sets itself and does not sleep.
- With a real clock the first frame starts at once, because `incipere`
  puts the previous frame one delay into the past. The end of `-secundae`
  counts from that same moment, as before.
- One difference from the old loop: it read the clock once for "is the
  run over" and "how long to sleep"; now each question reads it. The
  sleep can only get shorter, by the time between the two reads.
- `ludi_initium` stays the real time under `-fumus`, as before. Only the
  graphics-card light uses it and `-fumus` has no graphics card.

GPU pass timings stayed in the walker: which passes exist is its affair.
