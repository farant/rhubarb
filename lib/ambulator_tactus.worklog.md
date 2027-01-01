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
