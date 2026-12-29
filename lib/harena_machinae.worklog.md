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
