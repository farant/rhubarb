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

## 2026-12-31: a whole town

- Up to 128 lamps are known, at most 32 burn at once (the shadow atlas).
  The nearest win, without popping: the sight range is the smaller of 90
  units and the distance of the 33rd nearest lamp, and lamps fade over
  the last 28 % of it. That distance changes smoothly while walking, so a
  lamp has already faded to nothing when it loses its place. Lamps that
  are out are counted too, or lighting one would move the range for all.
- Each lamp has its own moment at dusk (`mora`), and a strength set from
  outside (`lumen_campi_vim_ponere`) for the forge and the oven.
- Cost on the Mac mini, lane, 2880x1864, whole graphics frame, median:
  none 10.3 ms, direct and shadows 11.7, with bounce 12.3. Before
  `statua_pictrix` let houses under the open sky use the lean dungeon
  shader it was 15.3 and 16.6. The pictures are bit-identical.
