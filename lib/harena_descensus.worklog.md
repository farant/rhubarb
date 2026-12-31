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

## 2026-12-29 - the cart never came

- Fran saw only holes and side-scrollers. The next floor was chosen only at
  the foot of a dungeon staircase; after a hole, cart or side-scroller an
  ordinary floor was built without asking. By default every cart floor
  (5, 11, 17) follows a hole floor (4, 10, 16): 0 carts in 400 dungeons.
- One function now chooses, `_locum_proprium_incipere`, and both ways down call
  it. A new kind of floor belongs there and nowhere else.
- Why the tests missed it: each section switched on one kind of floor. The
  section "ordo" uses all defaults together, floors 1 to 18.
- The hole leaves `alienus` set on the player who walked down its stairs;
  it is cleared before another special floor starts.
- Joined with the warzone (floors 7, 13): `harena_descensus_locus` says which
  kind a floor is, `_locum_proprium_incipere` starts it, and "ordo" covers the
  warzone and the side-scroller right after it (8, 14).

## 2026-12-31 - the floor plan is a table and a draw

- Six kinds of floor claimed the same numbers. `harena_ordo` now decides:
  bosses and minecarts are fixed, every other floor ("vicis") is drawn with
  the seed. New kinds: one line in its TABULA, one in `_mores_ordinis`.
- `d->ordo` remembers what was really played. The draw could be made from
  the seed alone, but a player who finds the first seedling on floor 9 would
  then get a different past, and the same kind could come twice in a row.
- Starting on floor N (`-solum N`) fills in floors 2 to N-1 as if played.
- Old recordings of whole descents meet other floors now.
- A kind whose interval is 0 never comes: TURBA and BELLUM_ALTUM are in the
  table but nobody gives them an interval yet.
