# harena_hypogeum worklog

## 2026-12-28 first playable floor

- pugna holds 24 creatures and 32 boxes; a floor has up to 9 rooms. So
  only the player's room and its open neighbours are in the fight, and
  collinear walls are merged into one box (at most 27 of 32 over 1000
  seeds; without merging 114 of 1000 floors overflowed silently).
- Creatures sleep with `PugnaCreatura.dormit` and find a doorway with
  `ducitur`: first to a point before the doorway on its axis, then to one
  behind it.
- `undae_mora` is set to a huge value each step instead of `sine_undis`,
  because `sine_undis` also stops pugna from reporting that all players
  are down.
- `spora_timida` is switched off here: the last awake creature flees, and
  on a floor that would be nearly every lone sporeling.
- The key, gate and stairs put events into pugna's list (SANAT, IMPRIMIT,
  VICTORIA), so the existing sounds and effects play.

## 2026-12-28 hoist and second player

- The stairs down start under rubble. Touching the hoist, in the last room
  beyond the gate, removes the rubble box the same way the gate goes: the
  box is moved under the floor so the other box indices stay valid.
- A second player is added to a running fight by hand-filling
  `athletae[I]`. Creatures marked `duorum` in rooms already seen are
  counted as beaten, or they would appear out of nowhere beside you.
- `_coniungere` takes back only the outward part of a step, so at the
  limit you can still walk around the other player and nobody is dragged.
- Which gamepad is whose lives in `harena_sedes`, without any device, so it
  is tested. A lone gamepad never becomes player 2 of its own player:
  Start joins only when the first player already plays on something else.
- Recordings of one player keep two axes; a second player adds two more
  axes and `ictus_ii` etc. The reader tries both forms.

## 2026-12-28 heights, falls and rewards

- The floor has its own collision boxes, given to pugna by `Pugna.terra`;
  pugna's limit of 32 boxes no longer matters here (at most 81 used).
- A fall below y = -4 costs a heart and returns to the last safe place.
  Creatures never walk into a chasm.
- Narrow rooms cannot hold the largest groups of deep floors, so
  `_incolas_ponere` lowers the growth step by step until they fit.
- Measured jump: 2.32 high, 4.75 long. The jumping room asks for at most
  2.5 long and 0.75 high.
- The low masses in narrow rooms are drawn 1.0 high but block fully;
  drawn at full height they hid the way behind them.

## 2026-12-28 barrels

- A barrel is a room piece (`HYPOGEUM_PARS_DOLIUM`), so creature places,
  collision and the walk test know it. Its state is in `h->dolia`.
- `explosio_tangere` only lists who is reached; walls are judged here,
  since pugna does not know the dungeon's boxes.
- Aiming turns a strike towards the nearest creature, so a barrel you
  touch is lit whichever way you strike (`DOLII_IUXTA`).
- `pugna_athletam_ferire` and `pugna_creaturam_percutere` are copied word
  for word from the golem thread, so that the merge is clean.

## 2026-12-28 caverns, side floors and the golem in one program

- `h->gigantis` (set by the caller after `harena_hypogeum_incipere`) turns
  the golem on; NIHIL keeps the old sporelings, as most tests want.
- The golem's own sleep rule measures distance through walls, so
  `_gigantem_curare` sets `visus` by hand: awake while someone stands in the
  hall. Waking needs 1 unit from the wall, staying awake does not, or a
  player hugging a wall would send it to sleep.
- Its waves reach 26 units and ignore walls: players outside the hall are
  made untouchable for the length of `gigas_curare` only.
- The arena square has no door of its own (the wide opening leads to the
  hoist square), so a start "in the arena" uses the hoist square's door.

## 2026-12-29 - Swimming on the flooded floors

Fran asked for surface swimming instead of a fall on the cistern floors.
- `_in_cisterna_movere` is the whole rule: feet are held at
  HARENA_HYPOGEUM_NATANS, and a swimmer who keeps pushing against a low
  edge is lifted until the feet reach floor height. The lift must go on
  after the feet pass the water surface, so "swimming" is tested against
  ORA_LIMEN (just below the floor), not against the water level.
- Which floors are flooded is now decided here
  (`harena_hypogeum_pallium`), not in the picture file.
- Swimmers cannot strike, dash or throw. Bridge creatures do not reach
  them: `terra.solum` still answers "no ground" over water, so pugna.c
  treats them as separated by height.
- Gates hold because `_muros_fundare` carries walls and the gate far
  below the floor. The test "natatio" floods 150 floors and fails if
  that is removed.
- Feet are 0.85 under the surface; the open world's 1.3 hid the figure
  from this camera.

2026-12-29, later: swimmers are now untouchable (`tutum` is topped up each
step) and keep one second of it after climbing out. The note above about
bridge creatures not reaching them was true only at depth 1.3: at 0.85
the contact checks (`a->y` against `c->y`, limit 1.6) do reach. The
robot now swims to the nearest free cell of its room (`_ripa`).
