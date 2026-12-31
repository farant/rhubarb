# harena_furtum worklog

## 2026-12-31 First playable version

Fran's idea: an Untitled Goose Game level where you play the turnip pet.

- pugna_gradi is not called at all. Guards are plain PugnaCreatura records so
  that harena_pictura draws them, but this module moves them. pugna's own
  creature behaviour (rings around the player, attacks) fought every attempt
  to give guards a daily round.
- A guard chases only a turnip that it sees CARRYING something. Without a
  thing the turnip may walk anywhere. That keeps scouting relaxed and puts all
  the tension in the walk back.
- Getting caught costs the thing (carried home) and half a second. No hearts.
- Patrols decide the difficulty. The first patrol table sent all owners past
  the crow's gate, and the self-playing test never finished the last thing.
  Each owner now walks away from the straight line between its thing and the
  rug, so there is always a window. Test any new map with the "automaton"
  section: every seed must finish.
- Tables: turnip passes under, guards walk around, and under one it is hidden
  even while moving (not while dragging).

## 2026-12-31 After Fran's first try; the dungeon floor

- Fran: very good; sight half as wide, no dots on the floor, something like
  sprinklers that a monster has to come and turn off. Aim: not frustrating for
  small children, a sandbox first, harder scenarios later. FURTI_VISUS is 3.5.
- Machines (FurtiMachina): sprinkler, kettle, music box. Two per level, kind and
  place from the seed. The nearest idle guard is called; if it is diverted (it
  sees a thief) the machine calls again, so none stays on forever. After use it
  rests 4 seconds. A new kind = one enum line, one title, two shapes in
  _machinas_struere, and its spray and sound in the picture module.
- SEDES (places) are chosen far from the things, else the lure would bring the
  guard to what it guards. The test checks that every place is free and reachable.
- A machine cell blocks bodies but not sight.
- Dungeon floor (harena_furtum_in_descensum_incipere): pugna_incipere clears the
  athlete, so the old one is kept and only its place and state are changed;
  hearts and amulets survive. Two players get the ordinary floor; a second
  player who joins during the level appears on the next floor.

## 2026-12-31 The song

- Fran: a button that pulls up a kind of theremin played with the stick; singing
  slowly draws all monsters in the room to the singer. Dash (B, K or C) held.
- CUSTOS_AUSCULTAT stands after CUSTOS_QUAERIT in the enum on purpose: the
  suspicion code returns early there, so charmed guards neither see nor touch. A
  guard carrying a thing home finishes first. FURTI_SOMNII = 4 s of dreaming.
- Singing from the crow's corner: guards cannot enter it, so they gather at the
  nearest open cell towards the middle of the room.
- The sound is cantus_virgae (library): pitch glides and leans 80 % towards the
  five-note scale. The picture moves its own VirgaeManus for the note ladder. The
  name aetherophonum was taken: that is the theremin pane of vicus.
- Self-play sings 400 steps every minute it still has a thing to steal; it sings
  next to the thing it wants, which is silly, so some seeds take longer.

- Floors moved from 11, 20, 29 to 14, 32, 50 (`harena.furtum.per` 18): Fran fixed
  the minecarts to 5, 11, 17 and the test now asks for them. By the defaults 2 and
  14 are the only early floors with neither cart, race, hole, war nor boss.
- Then the default became 0 (no floor): one thread plans the floors of all new level
  kinds (rhubarb-nuntii.md). Whoever places it asks for one player and
  `mores.asseclae > 0`, then calls harena_descensus_in_furtum.
