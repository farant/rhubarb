## 2026-12-28 why this exists

The rules for going from floor to floor lived in tools/harena.c, mixed
with the window. The walker shall later open a dungeon behind a cavern
door, so they moved here, without window or picture.

- The place only changes the seed (`harena_descensus_semen`); the
  generator itself still gets the position (0, 0).
- The way out is the staircase the players arrive by, on floor 1 only,
  and only if the caller sets `exitus_licet`. One has to PUSH against it
  for 45 steps: standing beside it (every run begins there) must not
  leave the dungeon.
- If a side-scrolling floor cannot be built, the two hearts given for the
  stairs are taken back, because the ordinary stairs give them again.
  tools/harena.c gave them twice; it never happened in play.
