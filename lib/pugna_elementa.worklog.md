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

## 2026-12-29 - fire, electric, reactions

- `PugnaCreatura.affectus` says what an enemy suffers; the picture reads it.
  `tarditas` alone could not tell a stunned enemy from a frozen one.
- Rules compute lightning in one step: first the whole path, then the damage,
  so an enemy that dies from the first hit does not cut the chain. Damage and
  floor patches only ever happen in `pugna_elementa_gradi`, not in `tangere`:
  a steam burst is marked (`vapor`) and bursts in the next step.
- Fire runs before lightning in the step on purpose: an acorn with both
  explodes on its first hit, so both switches are visible at once. Same
  reason for steam when one hit brings frost and fire. A mere fire patch
  (small load per step) only warms a chilled enemy, no burst.
- Every reaction starts an immunity (`ustus`, `immunis`, `tactus`), else fire
  and lightning in one crowd feed each other for ever.
- Pictures: 24 big flames in one patch became a solid orange blob. Now every
  third plate carries a flame and each flame has three tongues in three
  colours.
