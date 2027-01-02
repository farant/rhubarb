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

## 2026-12-31: where the time of a whole town goes

Mac mini, 2880x1864, tavern lane, 15 lamps lit, median of the whole
graphics frame after the start-up second (variants of the shader built
only for measuring):

    no lamps                                     11.5 ms
    lanterns, windows, halos drawn, no light     11.5
    light on, lamp code cut out of the shader    12.0
    lamp code present, never entered             12.9
    lamps without shadows                        14.4
    lamps with shadows, reach 11                 15.5
    the same, reach 9 (now used)                 15.0
    with bounced light, reach 11                 16.7

- Storing lamp indices per cell instead of bit masks, with early ends:
  same picture, same time. Not kept.
- Do not trust a "no shadows" shader built from the old loop: Metal
  unrolled it and the frame took 26.8 ms.
- The first 80 or so frames after starting are 4 to 8 ms slower with or
  without lamps; leave them out.
- A lamp inside its lantern needs `lux.foci_prope`: otherwise the cage
  shades everything and only bounced light is left.
- The first lamp used to cost one frame of 658 to 745 ms (pipelines and
  the shadow atlas were created then). `statua_pictrix_focos_praeparare`
  makes them while loading. A fixed-step run (-passus) with bounced
  light still shows a long frame at dusk: there the walker WAITS for the
  job that fills the cells, which real play does not.

## 2026-12-31 - on by default, prepared during loading

`pictura.nox` is 3 by default (Potato still stops at 1). The lamp
shaders, shadow atlas and cells are now made in `_initiare`, while the
loading picture stands, not in the first frame. Mac mini, 1280x720, town
lane at 20:00, longest frame: 68 ms without lamps, 71 to 77 ms with
(858 to 1019 ms before). Whole start-up time did not change measurably.
At noon the picture differs only where an unlit lantern hangs.

## 2027-01-01 - the town at night froze whenever the light box moved

Measured with `tools/ambulator_loca.sh` (six places on the island, 30 s each, real time). Night in the town: 11 frames of 165 to 408 ms on the Alienware, 12 frames of 49 to 132 ms on the mini, all in the unmarked own time of "pictura". Every new box made the main thread search the nearest valid probe for every solid probe (cubic shells: slow when a hillside fills much of the box) and create its render targets anew.

- The search is now three passes, one per axis (`lux_reticulum_proximos`), exact, ties to the lowest index.
- It runs on the worker that already builds the cells (`CampiFructus.paratum`); the main thread only uploads.
- Render targets of the same size are kept.

After: no frame over 55 ms on the Alienware (1 over 50), none over 34 ms on the mini. 18 pictures of five fixed-step scenes (town day and night, house interior, island, camp) are byte-identical to the old build.

Marks for the flight recorder: "lumen campi: cellas ponere", "lumen campi: arcam petere".
