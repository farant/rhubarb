
## 2026-12-31 - the town can face 16 directions

- `OppidumLocus` is the only place that turns anything: walls, roof
  standing height, walkway map, rooms' doors, bells, villagers, smoke and
  the fading houses all go through `oppidum_loci_in_mundum`,
  `oppidum_loci_in_oppidum`, `oppidum_loci_directionem`,
  `oppidum_loci_matrix`. The plan itself never changes with the direction.
- The sun is turned INTO the town's axes (`Oppidum.soles`) before the prop
  rules run, so laundry, ivy, benches and awnings are chosen for the real
  sun. That is why triangle counts differ by direction.
- `locatio.libra` stays 0: the water height of a region is not a multiple of
  1/64, so the exact f32 `libra` is kept beside it.
- Measured on the mini (town 1): direction 0 gives the same five pictures,
  byte for byte, as 392f04a2d. 4, 12 and 2 looked at.
- A start position is moved to the nearest free cell of the WORLD grid, so
  the same start in another direction can end on a different spot (roof
  instead of lane). Not a fault of the turn.
- Found with it, older: the fading polygon reaches 0.25 past a house's sides
  and also removes the side wall of a house that touches it.
