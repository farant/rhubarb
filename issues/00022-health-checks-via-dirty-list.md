<!-- issue 00022 | source: tabularium 01KXK33XWFYXP6NT2S5T70YR5M | written 2026-12-15 -->
# Health checks through a dirty list instead of a full scan

slug: health-checks-via-dirty-list
tabularium id: 01KXK33XWFYXP6NT2S5T70YR5M
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-15   last event: 2026-07-15
tags: gesta, perf, messis-2026-07
within: storage layer
blocked by / blocks / follows / relates to: none

## Description
gesta_insalubres_enumerare [list the unhealthy things] walks every
thing on every call: fine for the ~40 things of today, not for
thousands. A dirty-list path (as FTS does: changes go into a queue,
evaluation is lazy) is pulled in when census [the store's summary]
gets slow.

## Notes
(none)

## Original (Latin)
Salus per sordidas

gesta_insalubres_enumerare omnes res percurrit per vocationem - bene
ad ~40 res hodiernas, non ad milia. Via sordidarum (ut FTS: mutationes
in ordinem, aestimatio pigra) trahitur cum census tardescat.

## Audit (2026-12-15)
verdict: still valid
evidence: gesta_insalubres_enumerare (gesta/fontes/gesta.c:5183-5240)
  selects every res_id ("SELECT res_id FROM res ...") and calls
  gesta_salutem_aestimare on each. A sordidae table exists
  (gesta.c:56) but serves FTS, not health. The store now holds many
  more than ~40 things (the open tickets alone fill 22 chunks of
  about thirty), so the trigger may have arrived; not measured.
suggest: keep; re-measure census speed
