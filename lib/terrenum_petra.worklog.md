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

## 2026-12-30: build time, and loose slabs

- Four changes took a schist tile (Windows, busy machine) from about
  1050 ms to about 190 ms on average, picture unchanged: slabs that are
  wholly under the lowest ground nearby, or cannot reach their part of
  the tile, still count as neighbours but are not carved; the vein
  distance is computed once per corner instead of once per triangle
  per level; triangles are written once into a growing buffer instead
  of counted first and copied nine times; the normal at a crossing
  reads straight strides when it is inside the grid (solidum, same
  bits).
- Measured with all cliffs schist, seven workers, moving in a straight
  line: at 9 and 18 units/s every cliff arrives over 150 units away,
  at 40 units/s the nearest arrives 99 units away. Before, at 40, one
  arrived 1 unit away.
- Loose stones on schist ground are flat slabs. terrenum_tesserae
  makes the shapes itself when it gets the rock rule, so a caller does
  nothing. They lie along the slope, unlike boulders.
- The workshop cliff has a default strike of 25 degrees. A test that
  compares normals with the sheet must set "directio" to 0.

## 2026-12-30: fins, and schistus_moles

- The cliff's slab cutting moved to lib/schistus_moles.c: the caller
  gives a function that says how far a point is outside the body, and
  optional planes that trim a slab. The cliff output is byte-identical
  (mundi_vestigia).
- Fins (genitor_pinnae_schisti) are whole packets, chosen by index.
  "acumen" runs from a stepped crest (whole slabs) to a slanted one.
  Bevelling the crest across the thickness as well was tried and
  dropped: the thin wedge gave saw marks one mesh cell wide.

## 2026-12-30: ridge, waterfall, and the hidden legs

- Lopsided ridge (`genitor_iugum_schisti`): the ramp must be ONE sheet, so
  the ramp distance is weighted (`CLIVI_VIS`) against the random fall-out of
  slabs; without it the ramp turns into steps.
- Stepped waterfall (`genitor_cataracta_schisti`): the sheets dip UPSTREAM,
  so ledges have hard lips and hold pools. Water is not designed, it is
  computed from the finished rock: height grid, fill to the lowest outlet,
  thin film on top. So it splits around blocks by itself. The pool on the
  ground is a separate ellipse, because the grid cannot see under overhangs.
  The water is a still stand-in; terrain rivers have their own.
- Legs hidden at the schist start spot: the character does NOT sink. Drawn
  rock versus walk height under the body centre is off by more than 0.25
  units at 0.41 % of points on schist cliffs (granite 0.77 %) and 1.34 % on
  loose slabs (granite 1.35 %). The camera looked across a raised edge.

## 2026-12-30: the waterfall's water is river water

- A material can be flowing water (`StatuaMateria.fluens`). Its texture
  coordinates are units: s across the stream, t along it. When the scene
  has river ribbons the lit renderer skips such parts, and they never cast
  a shadow. Without ribbons they keep their flat colour, so the dithered
  view still shows water.
- `statua_fluentum` turns those triangles into the river vertex layout and
  finds the falls by joining steep triangles that lie close together.
  Falls under 1.6 units give no mist, and mist is thinned
  (`AspergoFons.raritas`), because a staircase of falls hid the rock.
- The workshop hands this to the renderer with the flat sea plane far
  below everything.
