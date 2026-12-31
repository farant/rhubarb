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
