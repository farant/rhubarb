# heros_draco worklog

## 2027-01-01 first version

Shape from Fran's turnarounds (with and without the jacket), lens colors from
Fran's painting. Not in any game yet.

- **The left arm hides under the jacket.** HEROIS_DRACONIS_VESTIS is the robe's
  half width, not the jacket's: the shared moves push hands outside the clothes
  by that number, and with the jacket's width the hand came out through the
  denim. The sheet pins `manus_sin` near 0.42 1.55 0 in idle, walk, run, dash,
  landing and the three attacks. Climbing, falling and swimming still use the
  shared arm and pass through the jacket.
- **Only the staff arm has a wide sleeve**; the left arm is bare.
- **Sleeve mouth**: incola_fabrica_anulos turns faces away from the middle of
  its rings, so a cap inside an opening is culled. The mouth is a cancellus
  with its centers far above.
- **Smile is geometry**, a thin tube on the skull rings; painted on the
  texture it came out jagged, like teeth.
- **Attacks**: the shared ones strike with the foot of the staff (-Y). Attacks
  1 and 2 here turn the staff round so the lantern leads; the third slams the
  foot down. Times and hit moments are the shared ones.
- The lantern is rigid on the staff; a swing joint would need the shared
  skeleton.
- Test stage: no worse than the meerkat and the salamander.

## 2027-01-01 - in the game, lantern light

- The open world asks for `statuae/<FIGURAE titulus>.glb`, the menu for the persona's `via`. With a hyphen in one and an underscore in the other the menu works and the world shows "data is missing". Section `viae` in `probatio_heros` now checks all of them.
- `lucerna_lusoris`: one shadowless light at the middle of whatever glows on the staff joint. Mean frame on the Mac mini, 1920x1080, night, three alternating runs: town 3.51 ms with, 3.49 without; open ground 2.66 with, 2.52 without. Runs differ by up to 0.25 ms, so the cost is at most small.
- Outdoors only. Caves, rooms and the harena have their own light lists.
