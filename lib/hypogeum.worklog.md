# hypogeum worklog

## 2026-12-28 - first version (step 1 of the first dungeon floor)

- **Structure is law, creatures are settings.** Room count, rooms beyond
  the gate and loops are constants in the header: as settings they would
  change floors that players have already seen. Everything about creatures
  is in `HypogeumMores`.
- **Try again, bounded.** An attempt grows a tree of rooms, picks a gate
  that leaves exactly the wanted number beyond it, places stair and key,
  then adds loops. If a step has no choice left, the next attempt starts
  from its own seed. Of 1,000,000 seeds 53% passed at once, the worst
  needed 69 attempts, none failed; the limit is 256, then
  `HYPOGEUM_VITIUM_CONATUS`.
- **Room counts are drawn once, before the attempts.** Drawn inside, small
  floors came out too rarely (178 of 1,000 instead of a third), because
  they fail more often: four rooms before the gate have a loop only as a
  2 x 2 block.
- **Loops never appear beyond the gate.** Two or three rooms on a grid
  cannot form a ring. A floor of 7 rooms always has exactly one loop.
- **One random draw per statement**, and one stream per purpose and room:
  changing the spacing does not change the drops, and one room's numbers
  do not move another room's creatures.
- The visit's seed is a digest of the finished structure, field by field,
  never of raw memory.
- Creatures of the ordinary rooms are a small deck: with n such rooms the
  first n portions are dealt, shuffled anew each visit. So the total
  depends on the floor, not on luck.
- Planted faults, each caught by the test's own walk over the doorways:
  loop across the gate, key on a shortest way, hoist not farthest,
  creature in a doorway, visit ignored.
