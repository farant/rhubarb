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

## 2026-12-28 the switch

tools/harena.c now runs on harena_descensus, harena_descensus_pictura and
harena_scriptura (2856 lines before, about 2200 after). Checked against
the old program: 24 pictures from eight kinds of runs and the end
signatures of four robot runs of 9000 steps were identical.

- `merces` lasts a whole run. `harena_descensus_incipere` empties the
  purse; a caller whose player comes back puts the old `d.merces` back.
- The picture must be told of a new place (LOCUS_NOVUS) before the next
  step is drawn, because the side-scrolling scene owns its own shapes.
