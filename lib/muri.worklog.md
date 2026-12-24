# muri worklog

## 2026-12-24 - step 1 of the castle plan: the decay

Spec: `project-specs/castella-spec.md` (sequence IX step 1), general
method `project-specs/aedificia-spec.md`. Reference material lives in
`exemplaria/castella/` (the JavaScript workbench Fran approved, a
plain C reference `decay.c.txt`, 50 test walls in `aurea/`, pictures).
When the spec and the JavaScript disagree, the JavaScript wins.

What exists: `muri_creare`, `muri_incipere`, `muri_aetatem_agere`,
`muri_sustinere`, `muri_numerare`, `muri_digestum`. The caller hands
over FINISHED cells (kinds, first states, resistances, the two places
each place rests on). The plan, the path and the building of cells
(`raise` in `muri.js`) are step 2 and use floating point; the test
walls begin where the decay begins.

Port notes:

- `decay.c` uses `double` as its wide type; here the products are
  `s64` (and `fixus_duc`). Both truncate toward zero, and all values
  in question are non-negative, so they agree. All 50 walls matched
  on the first run on Windows.
- The slow line's node count is round(places / step), written in
  integers as `(2n + step) / (2 step)`.
- The half shift of odd courses appears in two places: in the data
  (`MuriLocus.sub`, from the caller) and in the weather step, which
  asks which two cells lie ABOVE a cell. The second is in this
  library and must change with the first if the bond ever changes.
- `muri_incipere` does not run support. Per the spec (C10) what could
  never have stood is removed from the plan by the builder, before
  round 1; the test walls' `first` states already have that applied.
- A buried cell (`MURI_SEPULTA`) carries load and never changes.

Tests (`probationes/probatio_muri.c`): the 50 walls, every round
(counts, digest, and the full states the files give for rounds 8 and
16); the properties of spec X; hand-built cases for the three support
rules. 18 deliberate breakages, all caught (one only after a test was
added: a wall started a second time must forget its old damage).

Not done here: rubble counts per place (spec C12; they are derived
from fallen cells and belong with the drawing step), leaning (C11,
drawn only), plan and path.

The reference `decay.c` from the bundle is stored as
`exemplaria/castella/decay.c.txt`: as a `.c` file its English
identifiers were 29 new words to the Latin word check (which blocks
commits) and the formatter rewrote it. The content is unchanged.
