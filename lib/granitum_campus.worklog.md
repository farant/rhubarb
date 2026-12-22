# granitum_campus worklog

## 2026-12-21 - the 3D mineral field and the per-boulder bake

Granite step 3, second half. `granitum_campus` is the 2D tile of
`granitum_superficies` moved into space: same three layers (minerals,
large crystals, broad tone), sampled at a rock position in 1/256 inch,
integer maths only after `granitum_campus_parare`. No repetition. The
2D tile stays as it was (its digest is pinned; the granite block
generator still uses it); the logic is duplicated, not shared.

`genitor_saxum` bakes one texture atlas per boulder: one island per
face (bounding rectangle in the face's own basis, shelf packed, 2
texels of margin, one texel density for the whole boulder). Each texel
maps to a point on the face plane, the rounding (`_mollire`) moves it
onto the real surface, the cell centre is added, and the field is read
there. So a boulder cut next to another continues its grain: the test
`_pars_congrua` checks that the texture equals the field at the rock
position of random surface points (about 0.9 match; under 0.35 with a
wrong origin).

Things that were not obvious:

- **Volume shares are not area shares.** The 2D constants (area of a
  crystal tablet or a hornblende prism in its cell) do not carry over.
  Measured by counting random points: prism 0.24 of its minor cell,
  tablet 0.14 of its cell (three orders; at the top share 0.40 the
  orders overlap and 0.38 comes out).
- **Resolution is the real limit.** One atlas for a whole 6 x 8 x 4 ft
  cell gives about 1.2 texels per inch at 256 and 2.5 at 512; the tile
  had 10.7. Grains smaller than 2 texels are drawn at 2 texels and
  their contrast is scaled down by true size / drawn size (same rule
  as the tile), but never below 0.4 (`DISCRIMEN_MINIMUM`): without
  that floor a full-size boulder of fine granite came out one flat
  colour, like plaster. So on a full-size boulder fine granites
  (Barre, the default) show speckles LARGER than life; half-size
  boulders and coarse granites (Conway) show real grain. Parameter `tabula` (0..3 = 64..512 px,
  default 256) trades memory for detail; tests use 64.
- **Four samples per texel.** A single point sample per texel made the
  picture tool's output look like pixel art (2-texel cells snapped to
  the grid). Averaging the four quadrant samples fixed it and cost
  nothing measurable: the bake time is dominated elsewhere (rounding
  and mesh), about 0.2 s at 256 and 1.3 s at 512 for one boulder.
- **The picture tool exaggerates blockiness** (it magnifies texels
  with hard edges). The game's sampler is linear with mips; judge
  grain in the walker, not in `bin/genitor pingere`.
- **Speckle contrast** is capped at 0.8 of the pure mineral colours
  (`DISCRIMEN_PLENUM`; Fran's list 5.1). Field only; the tile is
  unchanged.
- `_mollire_celeriter`: a texel farther than two radii from every
  other soft plane (and off every hard plane) is not moved by the
  rounding, so the Dykstra projection is skipped for most texels.
- Atlas background is the mean rock colour so mips do not pull in a
  foreign colour between islands.

Not done: relief detail beyond the mineral height table (list 4.x),
weathering masks and the "young face" flag (6.x), cracks in the maps
(3.3, 4.7), dikes (5.5), mottling stronger than the +-3.5% tone layer
(5.3). The granite block generator (`genitor_granitum`) still wraps
the 2D tile.
