# harena_lumen

## 2026-12-30 - experiment: radiance cascades in the dungeon

- Lamps are not listed anywhere: `statua_lucens` finds emissive
  triangles in whatever is about to be drawn. Flames, crystals, wall
  lamps, explosions and even the white sword arc become lamps.
- Dungeon walls are drawn only 1.5 high and the near ones sink. The
  cells get upright walls, a hidden wall from 1.5 to 3.0 and a ceiling,
  else all light would leave upwards.
- The run with `-fixus` has the same signature with and without light:
  the fight does not know about it.
- The scene shader lights at most 8 lamps directly, 4 with shadows. A
  room with its neighbours holds 20-28 glowing things, so some lamps on
  screen do not shine on their wall. This is the main limit found.

## 2026-12-30, measurements and weak spots

`-lumen 2`, seed 7, graphics time per frame (sum of passes on the RTX card at
1920x1080; on the Mac the passes overlap, so only single passes are given,
at 1600x900). `harena: machina ms:` prints this at the end of a run.

- Alienware: cellar 3.9 -> 6.6 ms, large hall 4.2 -> 9.3, fire fight
  4.1 -> 9.4. The cascades are 0.2-0.7 (1.3 in the hall), lamp shadows
  1.0-1.5 (figures move near the lamps, so faces are redrawn), the rest is
  the scene pass, which now shades eight lamps.
- Mac mini: cascades 0.45 (hall 0.67), lamp shadows 0.8-1.8, scene pass
  2.7 -> 4.1 (cellar), 3.0 -> 5.4 (hall).
- The game thread waits for the card with the light on; frame time equals the
  graphics time at every size, so there is no hidden processor cost.

Weak spots: only eight lamps shine (a flame can glow and give no light); the
figure is dark between lamps; thin light lines through the gaps between wall
blocks; lamps 5-8 cast no shadow; upper floors of other kinds (2,4,5,7,8)
keep the old light.

The long frame when a new room's light arrived (28 ms on the Mac, 95 ms on
the Alienware) was `lux_reticulum_proximos`: every probe inside a wall
searched all probes. It now searches outward in shells and gives the same
answer (section `proximi` of probatio_lux_resultans compares with a full
search). Mac: 28 -> 1 ms for the step.

A second long frame (about 90 ms, once per run, only at 1920x1080 on the
Alienware) belongs to the hidden test window: it starts a frame every 4 ms
while the card needs 6 to 7, so frames pile up until the driver waits for all
of them. With 15 ms between frames the longest is the first one (32 ms).
