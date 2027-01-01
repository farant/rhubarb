# manus_lusoris

## 2027-01-01

- Left hand only: the right one holds the staff, sword or tool.
- Door handles sit 0.5 to the left of the middle as you walk in, so the hand does
  not cross the body. `oppidum_conclave.h` has the numbers; the town mesh and the
  reach both read them.
- The door opens at 0.85 from the sill, before the arm is long enough to touch the
  handle. The hand arrives while the screen fades (0.16 s). No waiting was added:
  going in takes as long as before.
- Acorns already fly to the player, so nothing lies there to be picked up. The
  hand goes to the nearest flying one instead. Not while fighting.
- Nothing here bends the knees. Picking a thing up from the ground would need that
  (`artus_pedes_ponere` with a lower body).
