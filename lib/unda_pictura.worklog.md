# unda_pictura worklog

## 2026-12-29: the crest hid the character from the shoulder camera

With the weapon out the camera stands 3.5 units behind. After a ride it went
through the crest (`_cristam_addere`), and the picture was fully dark (seed 7,
start 67 32) or covered for two thirds by what looked like a boulder (start
181 1466). `_apertura` in `unda_pictura` now makes a crest slab smaller, down
to nothing, when the line from the eye to the character passes near it; a slab
is taken as an egg of 1.9 x 1.3 x 1.1. A slab beyond the character hides
nothing and stays, so the crest still rises. The first version pushed the slab
down instead: after a jump the crest hangs in the air over a cliff, and it sank
right into the view. That the crest can hang in the air is not changed.

Checked from the surfing side the same day (seed 7, start 129 1386, the wave
left with its button while running on): before, the camera ended inside the
crest; now the slabs in the line vanish and the ones beside it stay, so the
burst is still there. A second fix (crest open in the middle) was written and
thrown away: one mechanism is enough.
