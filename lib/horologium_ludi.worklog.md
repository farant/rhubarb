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

## 2026-12-31 - late wake-ups no longer add up

On the Mac the walker ran at about 51 frames per second no matter how
little was drawn (19.5 ms per frame at a quarter of the pixels too).
`nextEventMatchingMask` wakes about 3 ms after the asked time, and the
next frame counted its 16 ms from that late moment. `debitum` keeps the
schedule: a frame less than one delay late leaves the next one due at its
old time; one delay or more late restarts the schedule. The reported
`transacta` is still the true time since the last frame.

Simulated in the suite (section `schirma`): 60 Hz screen, 600 frames per
10 s as the screen gives; 120 Hz screen, never faster than one frame per
16 ms on average; frames of 25 ms, no burst afterwards (at most one frame
comes early); an hour of sleep, one frame, then the normal delay. The
schedule can never be more than one delay behind, so there is at most one
early frame to catch up.

## 2027-01-01 horologium_ludi_tenere

Between two frames the real clock may now stand still for the game: nunc is
the start plus all milliseconds handed out. The walker uses it so that a
recorded session (memoriale.h) can be played again exactly. Opt-in, because
other programs read nunc live.
