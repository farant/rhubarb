<!-- issue 00378 | source: tabularium 01M5AJA8SNNQYZBF5HVCK82MXG | written 2026-12-15 -->
# piscina: ASan red zones (poisoning) between allocations in sanitizer builds - an over-read inside an arena buffer is now invisible to ASan

slug: piscina-asan-red-zones-between-allocations
tabularium id: 01M5AJA8SNNQYZBF5HVCK82MXG
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: piscina, asan, sanitatores, audit
anchored to: lib/piscina.c
within: none
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
Audit 2026-10-18: almost all of the house's memory comes from piscina
[the arena/pool allocator] buffers; a read past an allocation that
stays inside the buffer is not reported by ASan as an overflow (the
probe chorda_ut_cstr with a lying size inside the arena shows only
'memcpy-param-overlap'; the capsula index overrun is 'ASan-blind'
because it is inside the arena). Proposal: under
__has_feature(address_sanitizer) (or a build flag) piscina_allocare
leaves red zones (e.g. 16 bytes) between allocations and poisons them
with ASAN_POISON_MEMORY_REGION (sanitizer/asan_interface.h);
piscina_vacare/reficere [empty/reset] re-poison. Without sanitizers
nothing changes (no cost). Then tegmen_probationum -sanitare and
tools/sonda.sh will see defects inside the arena. A change to a
fundamental library - Fran decides.

## Notes
(none)

## Original (Latin)
titulus: piscina: zonae rubrae (ASan poisoning) inter allocationes in structuris sanitatis - overread intra alveum arenae nunc ASan invisibilis

corpus: Audit 2026-10-18: memoria domus fere tota ex alveis piscinae venit; lectio ultra allocationem quae intra alveum manet ab ASan non nuntiatur ut overflow (sonda chorda_ut_cstr cum mensura mendaci intra arenam solum 'memcpy-param-overlap' ostendit; capsula index ultra 'ASan caecus' quia intra arenam). Propositum: sub __has_feature(address_sanitizer) (aut vexillo structurae) piscina_allocare zonas rubras (e.g. XVI octeti) inter allocationes relinquit et per ASAN_POISON_MEMORY_REGION (sanitizer/asan_interface.h) venenat; piscina_vacare/reficere revenenat. Sine sanitatoribus nihil mutatur (nulla impensa). Tum tegmen_probationum -sanitare et tools/sonda.sh vitia intra arenam videbunt. Mutatio bibliothecae fundamentalis - Franus decernit.

## Audit (2026-12-15)
verdict: still valid
evidence: rhubarb dd41b2c2e: no ASAN_POISON, __has_feature(address_
  sanitizer) or red-zone code in lib/piscina.c or include/piscina.h
  (the only ASan mention, lib/piscina.c:254, is a comment about
  malloc); no other lib/ or include/ file uses ASAN_POISON. Not built.
suggest: keep (still awaits Fran's decision)
