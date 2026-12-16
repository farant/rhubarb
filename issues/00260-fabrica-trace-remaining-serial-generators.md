<!-- issue 00260 | source: tabularium 01M408HTEKJ5AS0J3N3Y5VFF5D | written 2026-12-15 -->
# fabrica: trace the remaining serial generators (corpus_silicis, excludenda_silva, cocti, tabulae, numeri) - lectiones="verum"

slug: fabrica-trace-remaining-serial-generators
tabularium id: 01M408HTEKJ5AS0J3N3Y5VFF5D
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-03   last event: 2026-10-03
tags: fabrica, lectiones, iudicium
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
After T6b the -plenus [full] judge (96 s with all snippet traces cold)
is dominated by NON-traced generators regenerating serially:
corpus_silicis 19 s, excludenda_silva 17 s, lectores_cocti 4.5,
tabulae_silvae 3.3, canones_cocti 1.6, numeri_latinae 1.2 (~47 s).
Converting them to lectiones="verum" [reads = true, i.e. traced reads]
(the T2 move for the 19 snippets) would let traces skip them when
nothing they read changed and make them eligible for parallel
prefetch. Needs per-generator: reads go through filum (lint pilot path
extended to their closures), writes known, real plants (input change,
shadow, new file) as in T2.

## Notes
(none)

## Original (Latin)
titulus: fabrica: trace the remaining serial generators (corpus_silicis, excludenda_silva, cocti, tabulae, numeri) - lectiones="verum"

corpus: After T6b the -plenus judge (96 s with all snippet traces cold) is dominated by NON-traced generators regenerating serially: corpus_silicis 19 s, excludenda_silva 17 s, lectores_cocti 4.5, tabulae_silvae 3.3, canones_cocti 1.6, numeri_latinae 1.2 (~47 s). Converting them to lectiones="verum" (the T2 move for the 19 snippets) would let traces skip them when nothing they read changed and make them eligible for parallel prefetch. Needs per-generator: reads go through filum (lint pilot path extended to their closures), writes known, real plants (input change, shadow, new file) as in T2.

## Audit (2026-12-15)
verdict: still valid
evidence: The generators are declared without lectiones="verum": aedificatio.stml:459 (corpus_silicis), 616 (numeri_latinae), 1268 (canones_cocti), 1325 (lectores_cocti); silva/aedificatio.stml:64 (excludenda_silva), 141 (tabulae_silvae). Timings not re-measured.
suggest: keep
