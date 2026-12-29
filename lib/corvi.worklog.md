# corvi worklog

## 2026-12-29

- Circling crows were simulated correctly but invisible beyond the near
  terrain. The scene shader discards every ordinary pixel outside the
  FORAMEN (the square where near things live, `foraminis_ora` above 0);
  only `longinqua`, `horizontis` and emissive materials survive there.
  New material flag `StatuaMateria.ubique` exempts a thing from it.
- The default depth of field (ACIES_EXEMPLAR) then smeared a bird of 15
  pixels into nothing. `ubique` pixels write alpha 3 into the light
  target, and acies.umbrator leaves pixels with alpha above 1.5 sharp.
- When judging a flock by a picture, do not aim the camera straight at
  it: the player figure stands exactly in the middle.
- Crows only ever stand over real entrances: near cells are copied from
  the gate index itself, farther ones use the same seeded search.
