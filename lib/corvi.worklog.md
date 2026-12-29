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

## 2026-12-29, later: visible with the normal camera

The normal camera looks down, so the horizon sits at the very top of the
picture: whatever flies higher than the camera is out of frame. Three
changes followed.

- The column starts 5 above the treetops instead of 14, is wider, and
  holds more birds low than high.
- corvi_duces: three crows come from behind the player, pass at 2.7
  above the ground and fly on to the NEAREST entrance. They keep the
  player's level where the ground falls away. Higher than about 4 they
  were only seen as shadows on the grass.
- A calling animal is silent beyond 70 units (sonus_ambiens.c), so a
  distant flock's caw is placed 30 units from the player on the line to
  the real entrance.

## 2026-12-29: keeping out of the camera

A leading crow flew between the player and the camera and filled the
screen. corvi_oculum_vitare keeps every flying crow at least
CORVI_AB_OCULO (5) from the eye: it steers aside in advance, and a hard
push does the rest, also when the camera swings into a bird
(ambulator_corvi_oculum_ponere, once per picture, before drawing). The
leading crows also aim 3.5 beyond the player as seen from the camera, so
they pass in view and not behind it.
