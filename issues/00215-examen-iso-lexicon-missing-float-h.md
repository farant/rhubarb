<!-- issue 00215 | source: tabularium 01M35ZSFX0EYH69X0MG9VXX8G5 | written 2026-12-15 -->
# examen: the ISO lexicon lacks float.h (DBL_MAX, FLT_EPSILON are rejected as unknown identifiers)

slug: examen-iso-lexicon-missing-float-h
tabularium id: 01M35ZSFX0EYH69X0MG9VXX8G5
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-23   last event: 2026-09-23
tags: examen, lexicon, silva, float.h
within: none
blocked by / blocks / follows / relates to: none

## Description
Found 2026-09-22 in json audit step III: lib/json.c using DBL_MAX from
float.h was REJECTED by examen [the C checker] (identificator ignotus =
unknown identifier). silva/fontes/systema_c89.h (the ISO lexicon, read
at runtime, no rebuild) has sections for stddef / stdarg / errno /
limits / ctype / string / stdio / stdlib / math / time / setjmp /
signal / locale / assert, but NOT float.h. json switched to HUGE_VAL
(more precise anyway).

Fran 2026-09-22: skip for now; add when a real need appears or similar
gaps recur - and when added, WITH A REAL GATE: a probatio_silva_examen.c
case composing the real lexicon (silva_lexicon_componere, modelled on
probatio_silva_exemplaria_obsoleta.c:263) that judges
'#include <float.h>' + DBL_MAX / FLT_EPSILON as ACCIPE [accept], born
red.

Note: no existing gate turns red for a missing ISO macro - the lexicon
tests check symbols only, the examen fixtures are all invalid-code
cases, and the ISO lexicon has no certifier (auspex_posix covers POSIX
only; HUGE_VAL there is 1e308, parse-only). Values if added: exact
arm64 (LDBL = double).

## Notes
(none)

## Original (Latin)
titulus: examen: lexicon ISO sine float.h (DBL_MAX, FLT_EPSILON ... = identificator ignotus, REICE)

corpus: Found 2026-09-22 in json audit step III: lib/json.c using DBL_MAX from float.h was REJECTED by examen (identificator ignotus) - silva/fontes/systema_c89.h (ISO lexicon, read at runtime, no rebuild) has sections for stddef/stdarg/errno/limits/ctype/string/stdio/stdlib/math/time/setjmp/signal/locale/assert but NOT float.h. json switched to HUGE_VAL (more precise anyway). Fran 2026-09-22: skip for now, add when a real need appears or similar gaps recur - and when added, WITH A REAL GATE: a probatio_silva_examen.c case composing the real lexicon (silva_lexicon_componere, model probatio_silva_exemplaria_obsoleta.c:263) that judges '#include <float.h>' + DBL_MAX/FLT_EPSILON ACCIPE, born red. Note: no existing gate turns red for a missing ISO macro - lexicon tests check symbols only, examen fixtures are all invalid-code cases, and the ISO lexicon has no certifier (auspex_posix covers POSIX only; HUGE_VAL there is 1e308, parse-only). Values if added: exact arm64 (LDBL = double).

## Audit (2026-12-15)
verdict: still valid
evidence: silva/fontes/systema_c89.h (777 lines) still has no float.h
  section; grep for 'float', DBL_MAX and FLT_EPSILON there finds
  nothing (HUGE_VAL is at :553 as (1e300 * 1e300), not 1e308 as the
  ticket says). No probatio_silva_examen case for float.h found.
suggest: keep (deferred by Fran until a real need; correct the
  HUGE_VAL detail)
