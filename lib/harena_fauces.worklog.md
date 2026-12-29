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
