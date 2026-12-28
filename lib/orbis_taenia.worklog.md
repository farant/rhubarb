# orbis_taenia worklog

## 2026-12-28 river water as ribbons

- The flat water pass knows one level per 16 unit cell, so it can show
  neither slope nor fall. Rivers are a mesh instead: two vertices per
  river point, drawn after the flat water in the same pass.
- First version left out the parts already covered by flat water, by
  whole quads. A wide river is only partly in such a cell, so there
  were holes and doubled water. Now the ribbon is whole and the shader
  gives way per pixel, with the same test the flat water uses.
- The end of a stream inside its receiving river is left out by
  geometry (blended twice it would be darker).
- Known: where the flat level is more than 0.1 under the river both are
  drawn and a seam shows.

## 2026-12-28 - orbis_lapsus_legere

- Lists the falls (foot, flow direction, width, height, throw) for the
  spray in `aspergo`. Same count and order as the drops in the river
  points.
