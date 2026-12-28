# orbis_alveus worklog

## 2026-12-28 beds and banks

- Everything is a function of the signed distance to the nearest bank.
  Inside: a parabola under the water level. Outside: the ground may
  rise or fall from the water level only as fast as a quadratic slope
  allows, and that slope reaches any ground within 12 units.
- `aperta` = flat water (lake, pond, sea) is really drawn in the cell at
  the river's level; there no bank is raised. The first rule asked the
  water DEPTH of the cell instead and left ponds without a bank.
- Dry cells next to a lake also carry the lake's flat level. Where a
  lower river cuts through one, that level is removed, or the lake
  would be drawn hanging over the gorge.
- The fine terrain adds its own detail on top. orbis_terrenum lifts the
  smooth level by 2.5 at the bank (fading over 4 units) so that the
  detail is zero there; before that 190 of 2902 bank points of the seed
  7 island (256 cells) were under water, after it 81, by at most 2.3
  (cliff steps, and banks beside a fall where the lower stretch is the
  nearer one). The test island (64 cells) has none.
- Narrow streams are widened to 1.6 units: the terrain mesh has faces of
  one unit and cannot show less.
