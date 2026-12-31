# harena_dolia worklog

## 2026-12-29 - dungeon barrels as rigid bodies

- The floor's boxes stay the truth for walking and for the paths of
  creatures; the bodies follow them. After a step the barrel's box and the
  free cells around it are written back, so a pushed barrel blocks where
  it now lies.
- Who is hurt is still decided by explosio/pugna. Only the push and "does
  a wall stand between" come from the kit (corpora_vis). Old and new rule
  compared on 200 floors: 3,657 hits, 112 differ (3 %), all grazing past
  pillars. The new ray starts at mid-barrel height, so low things
  (platforms, altar, chest) stop a blast too.
- A barrel reached by a blast is lit and goes 12 steps later. One that is
  only bumped stays, and can still be lit.
- Only blasts push barrels; walking into one does not.
- Cost (Ubuntu, 20 floors of 4 barrels, 300 steps each): at rest within
  the noise (8.3 to 9.7 us per floor step), with every barrel blown up
  about 7 us more per step on average.
- The world's digest depends on what was reused before, so tests compare
  the states of the barrels, not the digest of the world.

## 2026-12-30 Barrels that roll farther

- Before, every barrel a blast reached was lit (threshold 0) and went 12
  steps later, wherever it was. In generated rooms no barrel ever outlived
  a blast that moved it, so nobody saw one roll.
- Rooms place barrels in pairs 1.25 or 2.1 m apart, meant to set each other
  off, some 3.5 m. A first try lit only near ones (1.7 m): barrels rolled,
  but pairs went off together half as often. Fixed by the fuse instead:
  a weakly hit barrel burns longer (IgnisMores.mora_remota) and rolls
  meanwhile. Fuse 28 steps at 1.25 m, 46 at 2.1 m, 80 at the edge.
- Lit up to 3.7 m now (4.0 before); beyond that thrown whole.
- 300 floors, each barrel set off once, before -> now: groups of 2:
  1.40 -> 1.40 barrels; groups of 3: 1.57 -> 1.56; creatures hit in
  groups of 2: 0.93 -> 0.97, of 3: 0.90 -> 0.98. Last bang after at most
  0.4 -> 1.6 s, at most 5.4 -> 4.9 m from the first.
- Open floor, fuse put out, before and now: lying at 2.0 / 2.8 / 3.5 m:
  3.9 / 2.5 / 2.0 -> 8.0 / 8.3 / 6.1 m. Standing: 2.1 / 1.4 / 1.2
  -> 2.4 / 2.4 / 2.1.
- Top speed 4.9 m/s on purpose: at 5.4 and more, barrels left the room
  through open archways. At 4.9: none on 300 floors.
- The barrel is lighter (56 kg) instead of the blast stronger, because
  doors, lanterns and carts feel the same blast.
