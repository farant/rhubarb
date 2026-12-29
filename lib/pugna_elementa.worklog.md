# pugna_elementa worklog

## 2026-12-28 - frost, the first element

- Name: `elementa` is the old GUI component library (pinacotheca), so the
  module lives in the `pugna_` family. `gelu` in pugna.h is hit-stop, not
  frost; the word here is `frigus`.
- One rule table row per element (`PugnaElementumForma`). A source never
  decides what frost does, only how much of it lands.
- pugna.c knows nothing of elements. It has one field, `tarditas`, that the
  caller writes: 0 is bit for bit the old behaviour, 1 stands still.
- "Shatter" is found by comparing `vita` with the value at the moment of
  freezing, so ANY damage shatters (sword, acorn, barrel, pet) without a hook
  in each. It must therefore run after everything that hurts.
- A full load in the air waits for the ground, else enemies hang.
- One second of immunity after freezing: without it a floor patch keeps an
  enemy frozen for ever.
- Bosses (`aliena`) collect the load but are neither slowed nor frozen;
  whoever moves them reads `pugna_elementa_onus` and decides.
- Patch plates are only laid where there is floor at the right height, so ice
  does not hang over a gap. The 24 places are written out as numbers because
  sine differs between machines.
- Not done: players are never chilled; water does not freeze yet (the cistern
  would suit it); fire and electric.
- Seen in the pictures and fixed the same evening: plates reached past walls.
  A plate is now laid only if a thin probe from the middle gets there
  (`terra->movere`, which knows walls and gaps in every kind of ground), and
  the patch chills exactly where a plate lies, never through a wall.
