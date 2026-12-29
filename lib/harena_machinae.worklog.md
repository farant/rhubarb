# harena_machinae worklog

## 2026-12-29 - doors and lanterns on joints

- They live in the barrels' world (harena_dolia), not in one of their
  own: walls exist once, a barrel's blast pushes doors without extra code,
  and doors and barrels push each other. `harena_dolia_structa` counts
  rebuilt floors; the machines notice a new number and build themselves
  again, so no caller has to announce a new floor.
- Only stage 1 joints are used (hinge, ball). Closing is a soft spring
  written here: each step the hinge speed is changed and the speed of the
  middle is set to match it, so the joint has nothing to correct. When the
  joints' own springs are in the trunk, `_valvam_claudere` can shrink.
- Tearing off is a rule, not a force limit. Someone running into a door
  and a blast give the hinge about the same force in one step, so a
  breaking force cannot tell them apart.
- Players and creatures are moved (DUCTUM) capsules, thinner than their
  collision radius. A door opened fully lies between body and wall; with
  the full radius it would be squeezed there and pull at its hinge.
- Nothing is pushed back: walking, creature paths and the fight are the
  same with and without doors until a door or lantern hits somebody
  (dungeon seed 7, 720 steps: same signature ba357c9a).
- Closed doors and still lanterns are put exactly on their place and then
  left alone, so the world can sleep.
- compile_tests_fontes_generare.sh on Windows cannot work out the macOS
  list, so a new library lands in the Linux and Windows parts instead of
  the common one, and macOS would not link it. Run it on the Mac, or move
  the line to the common list by hand.

## 2026-12-29 - lifts and mills on motors

- Lift: the joint and its motor decide the height, the fight only sees a
  floor box (`harena_hypogeum_rem_addere`, `_rem_movere`) whose top is the
  board. The box and the people on it move in `harena_machinae_ante`,
  before anybody walks, so nobody is ever inside the box. Going down,
  people stop at whatever else holds them (the platform's edge).
- The floor box is added after the barrel world was built, so the barrels'
  world does not know it: the board itself is the body there.
- A resting lift gets motor speed 0. With the old speed the motor kept
  pressing against the limit and the world never slept.
- The heart appears when the first ride starts, not when it ends: people
  step off a moment before the top and would get nothing.
- Mill: the post is a box that also blocks the automaton's cells; the beam
  shoves by a rule through the fight's own movement (walls and pits count),
  not through contacts. Friction only (speed 0) when nobody is near, so
  the world sleeps.
- A slime could be born in the crossing's middle, where the post now
  stands; it is moved one unit aside before the fight reads the floor.
- Events are now cleared in `ante`, because lifts speak there.
- 60 floors by the automaton, without and with machines everywhere: all
  finished, 2067 and 2075 steps on average, 1 and 2 falls into a pit.
- Hearts were drawn at floor height whatever their own height was, so one
  on a platform was hidden in the stone. `harena_pictura` now adds `d->y`;
  that also shows hearts dropped by creatures up there.
