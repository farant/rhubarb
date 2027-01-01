# introitus_ios / fenestra_ios worklog

## 2026-12-31: a game with its own loop on iOS

- iOS never returns from UIApplicationMain, but our games own their
  loop. `introitus_currere` starts the game function on the main
  thread, from a delayed selector after the scene is first active, and
  `fenestra_perscrutari_eventus` runs the run loop briefly (the way
  SDL does it). The run loop gets 2 microseconds, not 0: with 0 the
  observers UIKit needs are skipped.
- While the app is in the background the event pump does not return.
  Drawing there is refused by the system and would look like a lost
  graphics device. The game sees DEFOCUS first and gets one frame.
- HOME is set to Library/Application Support and the working directory
  to Library/Caches: the app's own folder is read-only, and the game
  writes saves under HOME and shader caches under `build/`.
- Simulator with Xcode 27.1: injected touches do NOT arrive on the iOS
  17.0 runtime (not even on the home screen); they do on 18.1. Not our
  bug. Simulator sound plays on the Mac: launch with `-sine-sono`, or
  `-sonus 0` to open the device silently.
- Wifi install: `tools/ios/app.sh tools/vorago.c -tabula`, then
  `xcrun devicectl device install app`. The first try can fail with
  "connection reset by peer" while the phone wakes; try again.

## 2026-12-31 The app folder is read only on a phone, not in the simulator

The overworld trial ended at once on Fran's phone, with no crash report: the
walker opens mundus.volumen (SQLite, WAL) read-write, and the bundle cannot be
written there. Reproduced in the simulator with `chmod -R a-w` on the installed
app; do that before any first install on a phone. New kind `copia` in
tools/ios/ludi: copied to Caches/res at every start. When the app is started by
a tap, stderr goes to nuntii.txt in Application Support.
