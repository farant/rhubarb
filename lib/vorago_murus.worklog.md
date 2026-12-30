# vorago_murus

## 2026-12-30 - tower and castle

- A stone is a thing of the level like a crate: same drawing, same ghost,
  same judge. Until it loses its support it is a FIXED body. That costs
  nothing per step (a castle of 1871 stones stands with 0 bodies awake)
  and loosened stones do not pass through the wall that still stands. The
  plan spoke of one drawn model without physics; instances of 13 (tower)
  and 29 (castle) shared shapes gave the same picture with no rebuild of a
  model when a stone leaves it.
- At most 24 stones become moving bodies in one step (VORAGO_LAXATI). A
  tower that loses its foot at once then ripples down from the bottom.
- The first rule for the smallest hole (reach of two neighbouring
  foundations) was wrong for straight walls: drawn once along each layer
  it left 47 of 134 stones hanging on the core. It must take the whole
  thickness at once. Test: _sectio_minimi.
- Stones feed the hole with a fraction of their volume (incrementum=):
  with the whole volume the castle ended with a hole of 17.7 m radius.
- The pit takes at most 400 stones, chosen evenly. All 1871 kept 1464
  bodies awake for more than a minute at up to 21 ms a step.
