# harena_fauces worklog

## 2026-12-29 - a player becomes a hole on a dungeon floor

- Own physics world, filled at opening: a flat floor with the hole and the
  floor's boxes as fixed bodies. The dungeon's own boxes never change, so
  walking, paths and replays of floors without a hole stay as they were.
- The circle never touches a wall, a tall box, a gap or stairs. That rule
  alone answers "where may the player climb out": always at the middle.
- SACELLUM and CASTRA are closed to it, at opening and on the way. What is
  sacred is therefore never a candidate, instead of being filtered later.
- A swallowed creature dies through pugna_creaturam_percutere at the rim
  (events with floor height), with slime splitting switched off for that
  one blow, then leaves. Loot, hearts and cleared rooms follow as usual.
- One hole per world: a second request is refused and costs nothing.
- Stairs, the exit or a player leaving end it first, in the old floor.
- The button is an edge: two uses need a released step between them. A
  test that pressed twice in a row failed on exactly this.
- Test of "never stuck after climbing out" must remove the creatures: a
  slime pushes the player a metre in 40 steps and looked like a failure.
- The first pictures showed the sea in the shaft: the water plane under
  the floor has to be opened with the floor (PARS_AQUA).

## 2026-12-29 - the "Hungry hole" item

- Uses are counted per player and floor (`usus`), set back by
  harena_fauces_vacare. How many are allowed is an argument
  (`licita`), read from peculium.res[PECULIUM_FAUCES] in
  harena_descensus; owning it is never used up.
- maxima[PECULIUM_FAUCES] is II now, so shops sell it and bosses leave
  it. The wares a given seed shows moved with that.
- probatio_harena_fauces_res goes the whole way: buy in a real shop,
  find after a boss, the real key table (H, left stick press), limit 2,
  save file and back. It needs the window layer to link; on Linux it was
  linked with unresolved window symbols, which it never calls.
- The -fauces N start option now simply owns N items (N uses a floor).

## 2026-12-29 - joined with the dungeon round (warzone floors); held presses

- The hole runs on ordinary floors only. On the special floors (hole
  house, minecart, side-scroller, warzone) `harena_fauces_recusare`
  answers a press with the refusal sound and costs nothing.
- The left stick means earth surfing outside and the hole inside.
  `ligamina_liberare` forgets what is held, so a button held through the
  cave gate looked like a new press on the first notice inside.
  `ligamina_bullam_tacere` marks it as held until it is seen released.
  Price: a stick pressed as the very first notice after entering counts
  as held. In practice a stick sends many notices before that.
- A held key was the same trap: the system repeats it, and the first
  repeat after `ligamina_liberare` was a press. A repeat
  (EVENTUS_ACTIO_ITERATA) now only means "held", for every action.
- A press during a pause, the character table or the skill panel is
  thrown away, for both players.

## 2026-12-29 - two faults only the memory check sees

- `_sequi` took `&p->creaturae[k]` before asking whether the place was in
  use. Places from PUGNA_CREATURAE on belong to barrels, so the address
  lay past the array (never read: those places are empty or barrels).
  The address is now taken after the check.
- The suite gave `CREDO_GRADUS` a buffer on the stack; credo keeps the
  pointer, not the text. The buffer is static now.
