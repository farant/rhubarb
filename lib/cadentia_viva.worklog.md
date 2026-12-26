# cadentia_viva, pulvis - worklog

## 2026-12-26 - out of the walker (main-loop split, slice 7)

`pulvis` (dust, snow puffs and splashes under feet) and
`cadentia_viva` (falling snow, rain, leaves) came out of
`tools/ambulator.c`. The bodies were moved by script, not retyped.
`cadentia` (numbers only) and `cadentia_constitutio` (the same numbers
as settings) are from the same day.

- The libraries do not read the terrain. The game passes the kind of
  ground, and for leaves a function that finds a tree in a nearby cell.
- Order of random draws matters for identical pictures: cell a, cell b,
  height in the crown, then the leaf colour. Keep it.
- An all-zero `Pulvis` or `CadentiaViva` is valid and does nothing.
- Going indoors resets `nix_cadit` but not `pluvia_cadit`: snow refills
  the whole box at once on leaving, rain is topped up. Copied as it was.

Comparing pictures: at 1920 x 1080 one pixel can differ by one step
between two runs of the SAME program (seen in the autumn scene, old
walker against itself). Repeat a scene before suspecting a change.
