# conclave worklog

## 2026-12-30

- A room is its own world: own axes (x along the door wall, z = 0 at the
  door wall, room at negative z), own walk table, own light. The adapter
  (`oppidum_conclave`) is the only place that knows the town.
- Near walls and roof are cut away for the eye but still have to stop the
  sun, so they are drawn a second time with a material that only casts a
  shadow (`umbra_sola`). Light therefore enters through real openings.
- Camera kind is `ConclavePetitio.oculus`. The door code never asks for it.
- The room is prepared in five steps, one per frame (plan and models, then
  one model per frame to the graphics card). All at once was one long
  frame while walking up.
- While inside, hour, season, weather and sound of the town go on; only
  its picture and its creatures stand still.
- The body outside is put before the door at the moment of entering, so a
  save made inside starts there.
- `-conclavia 2` walks in and out three times without a player.
