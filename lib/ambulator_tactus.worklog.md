# ambulator_tactus worklog

## 2026-12-31 Overworld trial on the iPhone

- Question: does the walker run on a phone on the new island, and how well?
  tools/ios/ludi/ambulator.txt holds the defaults; the app is its own
  (earth.golden.ambulator) with its own save.
- Starts in simple mode every time (-editiones 0 -tuber 0), so a phone that
  cannot hold the full picture can still open the app again.
- Hidden on the Mac at 1398x645, standing still for 90 s: peak footprint
  2538 MB full, 1627 MB simple.
- fenestra_ios.m had no CPU pixel table (NIHIL), and the walker needs one: it
  ended with exit 1 and no message. It is allocated now, never presented.
- The app writes build/ambulator/mensura.txt in its container every 10 s: fps,
  slow frames, graphics time, footprint, peak, memory left before iOS kills
  the process, and heat (0 to 3).
- No sounds are packed; their memory is missing from every number.
- tools/ambulator.c is split on January 1. The hooks there: _notitiam_haurire,
  _tactum_pingere, _mensuram_notare, -tactus, and introitus_currere.

## 2027-01-01 Buttons per activity (layout approved by Fran)

Modes: on foot, surfing, flying, climbing, wheel, map, camp question, skills,
any other menu. `ambulator_tactus_modus` picks one from a status the walker
fills in; the order there says what wins.

- Swapping the button table releases every held button. So variants that change
  while a finger is down share one table and hide entries instead: "Get off"
  (pedalling through lift-off) and "Jump"/"Get on" (running past the flyer).
  Grabbing a wall does swap, on purpose: climbing does not need Jump held.
- While the map is open, a finger outside the buttons is NOT taken
  (`ambulator_tactus_eventum` says FALSUM) and the walker hands it to
  `charta_visus_eventum`, which now knows one-finger drag and pinch.
- Wheel: read `moderamen_tactile_ictum`, convert points to pixels of the 320x180
  table with `pictrix_tabulae_locus` (on iOS it is centred, not stretched), call
  `ambulator_rotam_tangere`; set `rota.per_digitum` after opening.

STILL TO WIRE in the walker, after the split of tools/ambulator.c: fill the
status each step, the wheel tap, and "Picture" -> `pictura_gradum_proximum`
(the walker still flips Potato only, by `tuber_petitum`).

Middle picture (`pictura.media`): at x 247 z 1570 heading 300, 2796x1290 on the
MacBook, mean frame 25 ms full, 14 without depth of field, 10 with scala 0.75
too, 7 Potato. Nothing else gave a clear gain there.
