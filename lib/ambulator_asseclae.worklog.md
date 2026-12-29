# ambulator_asseclae worklog

## 2026-12-29

Pets in the overworld reuse the dungeon rules (`asseclae.c`) inside the
overworld's own `Pugna`, so they follow, fight slimes and heal exactly as in
the dungeon. Only three things are added here:

- While the hero swims, climbs or flies, `in_solo` of the hero is hidden from
  `asseclae_gradi` for the call. Pets leap back only to a hero standing on the
  ground, so this alone keeps them ashore.
- Farther than 30 units away (cannon, teleport): they are started afresh
  beside the hero instead of flying across the map.
- Positions are interpolated between fight steps (60 per second), or they
  would stutter against the camera on faster screens.

`asseclae_pictura` was split out of `harena_merces_pictura`; dungeon pictures
compared byte for byte before and after (camp and flock, 6 frames): equal.
