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
