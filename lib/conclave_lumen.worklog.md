# conclave_lumen

## 2026-12-30 - lamp light in the walk-in rooms

- Building the cells takes 125-140 ms on the Alienware (250-280 ms with
  the precomputed way), so it is a job in `opifices`. The game thread
  only uploads; the longest frame of light work was 1-3 ms.
- The old light stays until the new one is ready. When a door moves,
  size and grid are the same, so `lux_resultantis_cellas_mutare` swaps
  only the cells and the probes drift to the new light in a few frames.
- Lamps stand still in rooms and only their brightness flickers. If the
  position trembled, the shadow atlas faces could never be kept.
- `claritas` 0.25 is the look Fran chose: darker, warmer corners
  (2026-12-30).
- GPU clocks read -1 when frames run faster than the card returns its
  queries. `tools/lumen -mensura` therefore sleeps 15 ms per frame.
