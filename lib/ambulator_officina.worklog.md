# ambulator_officina - worklog

## 2026-12-26 - moved out of the walker (main-loop split, slice 10)

The parameter panel, the project menu, preview worlds and favourites.
About 1,000 lines from `tools/ambulator.c`, unchanged apart from where
the state lives.

- The walker is reached only through `AmbulatorOfficinaHospes`: clock,
  log, freeing a statue on the graphics card, going back to the terrain.
- `status_via` is new: tests write their own status file, so they never
  overwrite the one that `-resumere` reads.
- `claudere` does not call `dimittere`: at exit the graphics device is
  already gone.
- Testing: the 32 reference pictures never open the panel. It was driven
  key by key in the old and the new build, comparing the status file
  after each key. Give each key about 5 seconds on a busy machine: the
  status is written after the world is rebuilt, and a script that looks
  too early sees the state before.
- XInput answers every program at once. If somebody is playing a game
  with a controller, it steers a test walker too.
