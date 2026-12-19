# quadratum - worklog

## 2026-12-17 - the square moved by a pad (issue 00634, items 2 and 3)

Three layers: moderamen_intentum (reading to direction and named
actions, for any game; mundus_latus can take it later), quadratum (the
rules and the drawing, pure), tools/quadratum.c (window, pad, clock).

Decisions:

- Every seat is heard and the longest intent wins. The second XInput
  slot of this PC is often a shadow: connected, always silent.
- A button already held when the pad connects is not a press.
- A frame starts on its own time, not on events: moving the mouse wakes
  the wait but does not add frames.
- Table height 540 by default: on the 4K screen one of our pixels is 4
  real ones.
- -acta DIR is how a session without the screen sees the game: a log,
  and a PNG when DIR/petitio appears. petitio is deleted only after the
  PNG is written. The keeper of 00634 item 5 can use the same folder.

Measured on the PC (RTX 2070 SUPER, 3840x2160, 225 %): 62 frames a
second in a window and full screen; drawing and presenting take 0.7 ms
on average and 6 at most as our clock sees it (GDI may finish later).
The wait is 16 ms, not the screen's refresh, so a frame is now and then
shown twice or skipped; DwmFlush is the thing to try if it is visible.

## 2026-12-17 - the seats moved out

"Every pad is heard, the longest intent wins" became
`moderamen_lusor`, as `ambulator` needs the same. Behaviour unchanged.
