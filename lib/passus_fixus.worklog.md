# passus_fixus worklog

## 2026-12-26 - fixed step for the walker, and what still varied

Step 1 of the Ginger Ale engine plan: a mode of the walker in which
two runs give the same pictures, so later refactoring can be checked.
The library only counts frames. The walker keeps one clock, `_nunc`,
which returns `passus.nunc` in this mode.

Decisions:

- Game time starts at 1000 ms, not 0: several places use 0 for "not
  yet".
- The largest step is 100 ms, because `mundus_gradi` cuts a longer
  step and the world would fall behind the clock.
- No worker threads: the terrain and castle queues are created with 0
  threads, so a job finishes inside the call that submits it
  (opifices R7). This keeps the same code path and harvest order as a
  threaded run. Waiting for real threads before each step would also
  work, but then the order of finished jobs has to be proved too.

Clocks that were read in the frame loop besides `_nunc`: the note and
table panels, the tile centre of `-iter`, the easing of the far
terrain's hole, shader time (counted from program start), event
stamps, and `-secundae`. What is left of `fenestra_tempus_ms` in the
walker is statistics, plus the normal loop's own pacing.

### The rare 1/255 pixel

After the set matched twice, a planted change to the rain speed also
"changed" four pictures without rain: 1 to 3 pixels each, off by one
step of 255. Reruns did not show it again.

Measured with 60 pictures per run of the hand-made level:

- six walkers at once: 32 of 720 pictures deviate;
- one walker alone: 0 of 180;
- a hash of every byte sent to the card (buffers, textures, per-draw
  parameters), frame by frame, was the same in six concurrent runs
  for all 300 frames, while 24 of their 360 pictures deviated.

So the walker repeats exactly and the card (RTX 2070 SUPER, driver
32.0.16.1724) rounds differently when it is shared. The scene script
therefore runs one scene at a time by default.

Direct3D's software renderer (WARP) gave identical pictures even with
three copies at once, but at about 500 ms per frame. `PictrixOptiones.
mollis` already exists if that is ever wanted; the walker has no
option for it.
