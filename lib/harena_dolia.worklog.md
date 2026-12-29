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
