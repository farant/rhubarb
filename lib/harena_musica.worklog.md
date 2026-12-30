# harena_musica worklog

## 2026-12-29 - music for every place seen from above

- The theme follows `harena_hypogeum_pallium % 3`, the same number that picks
  the look of the walls. Floors 1, 2, 3 do NOT show three looks: 1 is the
  cellar, 2-3 the cistern, 4 the cavern.
- The module only reads the descent and names a piece. No state, no sound, so
  the test needs no audio output.
- When a boss kills the player, the floor starts again with the boss asleep:
  the floor's piece comes back in the usual 0.8 s. When the boss falls the
  fade takes 2.6 s.
- Checked in the running game with a temporary print of every change (hidden,
  `-fixus -automaton -cubiculum boss`): floors 1 to 11, both bosses, victory
  and defeat, warzone and minecart.
- Later the same day: side-on floors, the hole level and karts got pieces.
  The countdown of a race and the walk to the stairs after the hole closes
  stay silent on purpose.
