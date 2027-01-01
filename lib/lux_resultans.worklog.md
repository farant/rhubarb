# lux_resultans worklog

## 2026-12-30 - bounced light two ways, over one scene

Question from Fran: could radiance cascades be realistic for small finite
places (rooms)? Built both ways over the same cells and the same output
volume, so they can be compared (`bin/lumen -resultus memoria|cascadae`).

- Read before building: the first part of Sannikov's paper and several 2D
  tutorials, the overview of "Split Radiance Cascades", and only the
  ABSTRACT of the Chalmers thesis. The variant here is a dense world-space
  probe grid (0.5 spacing), rays through 0.2 cells, 4 cascades, 16 * 4^n
  directions, trilinear merge.
- Output: per probe and channel (mean light, mean light by direction).
  Reading it as plain first-order harmonics loses about 40 % of a light
  that comes from one side; the non-linear form in `ordo.umbrator`
  (Geomerics) gives 0.25 where the exact answer is 0.239 (test: open box).
- LIGHT LEAK 1, cascades: rays that START at the beginning of their
  interval may already be behind a wall and then see the sky (bright by
  day, dark by night). Cure: march from the probe itself; a wall met
  before the interval is the wall the lower cascade should have met.
- LIGHT LEAK 2, both ways: probes inside solids. They copy the nearest
  valid probe but weigh 0.02; the weight is a fourth slab of the texture,
  so the hardware filter mixes "valid probes only" for two extra fetches.
- Surfaces outside the grid get nothing (fades over half a probe).
- Dollhouse view: the cut walls and the roof exist as `umbra_sola` parts.
  They must be in the cells, or nearly all light escapes; `LuxArca.cortex`
  gives them a plaster colour.
- `bin/lumen` shows bounced light at strength 2 and keeps 40 % of the old
  invisible fill light. Physical strength is 1; 2 is a taste choice.
- Metal pass times overlap (tile-based card), so their sum is too high.
- Cell surfaces: an area threshold of 0.75 left holes in walls that lie
  exactly on a cell border; 0.4 with samples every 0.25 cell is closed.

Not done: the walker does not use any of this yet; moving things (people)
are not in the cells, so they cast lamp shadows but do not block bounce.

### Timings, night bakery, four shadowing lamps

Alienware (Direct3D 11, 1920x1080): cascades 0.22 to 0.34 ms graphics in
three runs, 0.03 ms processor. Worked-out-once: 0.01 ms graphics, 0.2 to
0.3 ms processor; with a moving torch 3.5 ms processor. Mini (1600x900):
about 1.9 ms graphics for cascades (upper estimate), 2.9 ms processor for
the moving torch. Lamp shadows on the Alienware were noisy, 0.06 to 1.9 ms
(135,000 triangles redrawn each frame; fixed lamps could keep theirs).
Two of nine runs returned no graphics times (all zeros or -1); not looked
into. A door that moves changes the CELLS, so BOTH ways must rebuild them
(about 45 ms on the mini); only moving lamps are free in the cascades.

## 2027-01-01 - LuxParatum: the nearest probes are computed by the caller's worker

`lux_paratum_facere` is pure (no graphics calls) and `lux_resultantis_paratum_ponere` only uploads. `lux_resultantis_locum_ponere` still does both, for rooms. Why and the numbers: lib/lumen_campi.worklog.md, same date.
