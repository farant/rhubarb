# harena_hypogeum worklog

## 2026-12-28 first playable floor

- pugna holds 24 creatures and 32 boxes; a floor has up to 9 rooms. So
  only the player's room and its open neighbours are in the fight, and
  collinear walls are merged into one box (at most 27 of 32 over 1000
  seeds; without merging 114 of 1000 floors overflowed silently).
- Creatures sleep with `PugnaCreatura.dormit` and find a doorway with
  `ducitur`: first to a point before the doorway on its axis, then to one
  behind it.
- `undae_mora` is set to a huge value each step instead of `sine_undis`,
  because `sine_undis` also stops pugna from reporting that all players
  are down.
- `spora_timida` is switched off here: the last awake creature flees, and
  on a floor that would be nearly every lone sporeling.
- The key, gate and stairs put events into pugna's list (SANAT, IMPRIMIT,
  VICTORIA), so the existing sounds and effects play.
