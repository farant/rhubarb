# asseclae_effectus

## 2026-12-29: showing what the pets do

Fran: the puffling's area attack and the bloomling's heal did not register.
The rules never said where anything happened (only `sanati`, for the sound).

- `Asseclae` now keeps its last 24 events for two seconds (hit, cloud,
  heal). The picture is a pure function of event and age, with no particle
  state: both games draw from the same record, no per-step picture hook is
  needed, and the walker interpolates with `priores`.
- The cloud's ring runs to `boleti_radius` exactly, so it shows the real
  reach. Eight floor heights are measured when the cloud bursts, so the ring
  follows a slope. First version had big puffs over the whole area and hid
  the enemies for a second; now they are small and mostly at the edge.
- The heal event follows its leader, so the crosses rise around a running
  player.

Found by logging the pictures: a pet that leapt back to its leader kept the
speed of the leap (18 per second) as walking speed. Next to a leader standing
still it braked too slowly, ran 9 units past, leapt back, and so on forever.
`asseclae_gradi` now clears the speed in `grex` while a pet is in an arc.
