# moderamen_tactile

## 2026-12-31

On-screen gamepad for touch. It reports `ModeramenNotitia` like a real pad,
from its own seat, so games keep their bindings. Decisions:

- The stick appears where the thumb lands (left 45% of the width). Buttons
  win over the stick where they overlap.
- A button with `intendit` (Throw) also moves the right stick. The aim stays
  120 ms after the finger lifts, so "release to throw" still sees it.
- Short taps that hit no button are kept in `ictus`, so a game can let the
  player tap things in a menu (harena: skill tree).
- Dead zone lives in baculus_digiti only. Do not add a second one.
- Drawing is a separate module (`moderamen_tactile_pictura`), because one
  Lamina texture per text is needed and the input part stays testable.
