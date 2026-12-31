# lumen_campi worklog

## 2026-12-31: outdoor lamps, first experiment

Fran's question: radiance cascades for campfires and lamps in the
overworld. The dungeon's light code is reused whole (`focus_electio`
flicker, the shadowed lamp grid of `statua_pictrix`, `lux_cellae`,
`lux_resultans`); this module only decides what is lit, where, and when.

- Lamps keep a fixed order and do not compete for places, so none can
  drop out because another came near. They fade by distance only (65 to
  90 units).
- Bounced light lives in one box, 40 x 20 x 40, that follows the player in
  steps of 4 units. A new box is asked for when the player is more than 3
  units from the middle. Between 3 and the next step there is slack, so
  walking to and fro on a border does not rebuild anything.
- Two bounce grids: the new one is built on a worker, warms up unseen for
  6 frames, then the two change places.
- The bounce fades out 9 to 17 units from the player, inside the box in
  every position of the slack.
- `lumen_campi_mutatum` compares a signature of what stands in the box,
  so terrain tiles arriving far away cost nothing.
- By day (`lumen_campi_nox` 0) the light is not touched and nothing is
  built.
- `lux_cellae` skips triangles that lie wholly outside the box before it
  samples them; the ground tiles are far larger than the box.
- Lamp-lit grass is its own shader (`herba_focorum`), made on first use,
  so daytime grass keeps its cheap one.
