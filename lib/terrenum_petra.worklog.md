# terrenum_petra worklog

## 2026-12-30: schist on the terrain cliffs

- `terrenum_petra.h` answers "which rock is here" as a pure function of
  the world position. It knows nothing about cliffs, so vegetation and
  wetness can call `terrenum_petrae_confinium` directly (above 0 is
  schist, below 0 is granite, the size is roughly the distance).
- One tilt for the whole region. A cliff looks smooth, stepped or
  striped because of the way it faces; nothing decides it per cliff.
- First try: tilted cells in the same world-aligned grid as the
  granite. Failed twice. The support rule assumes flat sheets, so
  tilted blocks floated or vanished, and thin sheets came out with
  ragged saw edges because their faces cut the grid obliquely.
- What works: schist has its own solid in the ROCK's axes, so sheet
  faces and joints follow the grid. A slab is kept when its middle is
  under the DILATED ground (highest ground within a small distance).
  That is a height field, so nothing kept can float.
- A 32-unit tile is a big box once it is rotated into rock axes and
  went over SOLIDUM_PUNCTA_MAXIMA, so it is sculpted in 3 x 3 parts.
- The rock axes (ascent, normal, strike) are LEFT-handed. Without
  swapping two corners every schist face pointed inwards: the picture
  tool did not show it, the walker did (shadows without rock).
- Contact: both solids reach a little past the line and run into each
  other, so there is no gap and the line is sharp. Veins are cut into
  the schist triangles, which are divided near a vein first; without
  that, thin veins came out as dotted lines.
- The walker gives the structor one-pixel stand-ins and puts the real
  512-pixel images in afterwards, since the structor copies images and
  the painter recognises a texture by its pixel pointer.
- Cost: a schist tile takes 0.5 to 0.9 s on average and up to 2.4 s,
  against about 0.1 s for granite. It is built by the workers.
