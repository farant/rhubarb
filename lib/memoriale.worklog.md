# memoriale - worklog

## 2027-01-01 - recorded play sessions, step 1 (why it is as it is)

Step 1 of "Gameplay recordings": every session is written down from the
moment a save loads. Replay (step 2) and a new camera on the old path
(step 3) come later; what they need is recorded from the first version,
because a session recorded without it can never be replayed.

### What exact replay will need, and what the code says

- Normal play has no fixed step. A step is as long as the whole
  milliseconds that really passed (horologium_ludi_quadrum). The length of
  every step is recorded, so this is no obstacle.
- Landscape built on background threads does reach the simulation:
  walkable ground, castle sites, caves, camps, climbing. Each result is
  always the same (opifices R8), but the step in which it arrives varies.
  Lines 'o' record it: "the n-th job OF THIS FUNCTION was taken over in
  this step". Not "the n-th job of the queue": commentarius_onus sends jobs
  into the terrain queue by wall clock.
- Input is recorded raw, before touch buttons, the stick filter, menus or
  the cave see it, so a recording outlives a change of the controls.

### Decisions

- Text lines with integers. About 2 MB for ten minutes; readable with grep.
- The path and the camera are their own lines, not derived from the input:
  a new camera works even when exact replay does not.
- The disk is written by one worker, one job at a time. This breaks the
  rule "no filum in a job" on purpose: the writers are open already
  (lectiones only notes openings) and the owner does not touch them while a
  job lives. filum's error text is shared, so at worst a wrong text.
- signa.txt always exists and is empty until the first bookmark; its size is
  the "keep" flag. So a bookmark needs no file opening in a frame.
- If the disk hangs, lines are dropped and counted (line 'a'); the game never
  waits. Only the end of a session waits for the disk.
- Limits: 40 unmarked sessions, 2 GB together, 256 MB for one session.
- Rocks and trees around the player are not listed: they follow from the
  seed and the place. Forest and schist share are there once a second.

### Not yet

- Inside caves and houses: input, steps, hash, spans, depth, but no path.
- Random state while playing is not written; the hash shows if it drifts.

### The bookmark after a hitch (Alienware tour, 2027-01-01)

Both sticks within 90 ms was not enough. One step of 202 ms between the
first and the second stick used up the whole delay, and the character
surfed instead. But a hitch is exactly when somebody wants to bookmark. A
single stick now also has to wait for three steps.

### The clock stands still inside a step (2027-01-01, found by "determinatio")

The length of every step alone was not enough: `ambulator_nunc` read the
computer's clock live, also in the middle of a step (doors, jump, defeat).
Two runs of the same step could read two times. The walker now holds its
clock between frames (`horologium_ludi_tenere`): the time in a step is the
time at the start plus the recorded milliseconds. Runs with -passus always
did this and are unchanged.

For step 2: replay must hold back a background result that is early and wait
for one that is late, also for callers that ask `opifices_status` first; and it
needs the same number of workers (line 'c operarii').
