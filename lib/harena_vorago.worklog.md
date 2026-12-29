# harena_vorago worklog

## 2026-12-28

- Two physics worlds. Table things are computed four times larger than
  drawn, because `corpora` is tuned for things of 0.1 to 10 units and a coin
  at real size would be too small. Only `harena_vorago_rei_situs` and
  `harena_vorago_foramen` convert to world units.
- A perforable material is cut inside the hole circle at every height. So
  the table has a perforable twin that is drawn only while the hole is in
  the table; the floor under it is cut too, but the cloth hides it.
- The hole on the table is clamped against eight half planes, so its circle
  never cuts the edge of the cloth. In the room only a third of the radius
  is kept inside, otherwise things in the corners could not be reached.
- Monsters are ordinary `pugna` creatures until the floor under them is
  gone; then a body takes over and their position is copied from it.
- It cannot be lost. The automatic player finishes 12 of 12 seeds in 40 to
  48 seconds; final radius about 2 on the table (table units) and 3 to 4 in
  the room. The big table needs about 2.6 in the room.
- `v0` pictures: the shaft must be black below about 3.4 radii, because
  sunlight outside the range of the shadow map showed as a grey patch.
- No sacred objects or signs among the things the hole eats: no crosses, no
  chalices, no altar things. The books carry a plain gold ring.

## 2026-12-29

- Stage 2: the room opens into three (golem hall right, stair room left).
  `harena_vorago_scaena` now holds what table, room and hall share;
  `harena_vorago_aula` holds the hall's own rule. A later level type with
  its own rule should be a module like `_aula`.
- In the hall growth is a number per kind (`_cibus`), not volume, and is
  capped: 4.2 while the golem stands, 5.4 after. The rubble is 4.5 wide, so
  the order golem, then rubble cannot be broken.
- The golem is the ordinary `gigas`. It aims at athletes, so for the length
  of `gigas_curare` athlete 0 stands at the hole, and is then put back.
  Just before a boulder lands it is taken from `gigas` and becomes a body.
  When the golem falls, `gigas_curare` must not be called any more: it
  resets the height to the floor.
- The stairs go down through a gap in the floor (three floor pieces around
  it). The steps are perforable, or they would float in the hole.
- The dark planes outside the walls lie just above floor height, otherwise
  the rim of a large hole shows outside the wall.

- Voices (`harena_vorago_voces`): Fran's wish that creatures react with
  speech bubbles as the hole grows and run away a little. The module only
  watches; the start (a small hop) and the distance kept (1.9 plus 0.45 of
  the radius) are in `_fugere`. Twelve floors of the automatic player take
  as long as before (853 s against 854 s).
- Holding the hole still near a creature for 1.7 s makes it curious instead
  of afraid: other lines, for players who explore.
- A new bubble never starts over another one nearby (5 x 2.2 units); the
  heavier cause wins. Speakers up to 70 pixels outside the picture are
  drawn at its edge, so that the slimes comment on the table.

- Second setting (Fran's wish): the alchemist's lab, `HarenaCameraGenus`.
  Dining room and lab alternate (floors 4, 16 ... and 10, 22 ...);
  `harena -alchemista` starts in the lab. Nine new things, all modelled in
  code. The layout tables stand side by side in `harena_vorago_campus.c`.
- The lab's hall is guarded by two trolls through `gigantes.h`. They throw
  nothing, so what stands in the hall must be enough to grow on: they fall
  at radius 3.5 instead of the golem's 4.0. Eight automatic games: 61-78 s,
  as long as the dining room.
- Bug found on the way: a giant whose fall had begun stood frozen on the rim
  when the hole moved off. Now the rim pulls it in (4.5 units/s), and if the
  hole gets away it finds its feet again (`_cadentem_ducere`).
- A swallowed troll keeps its place in the array, far below: the picture code
  draws both brothers for as long as one of them stands.
