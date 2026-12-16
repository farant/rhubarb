<!-- issue 00541 | source: tabularium 01M5ZW235FX82V667QQ6VRPKWR | written 2026-12-15 -->
# Merge budget B4: probatio_cellae takes about 5 minutes under ASan; make its exact-arithmetic allocations cheaper or give it a lighter load under ASan

slug: speed-up-cell-test-under-asan
tabularium id: 01M5ZW235FX82V667QQ6VRPKWR
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: budget-fusionis, cellae, venenum
within: Merge budget: cut the time a merge to main takes through many small interventions (single-threaded first) (parcatum, parked)

## Description
probatio_cellae (the cell test): about 61 s in the radix gate (the
root gate) and about 297 s in the venenum gate (the "poison" gate, the
AddressSanitizer build) per run; the section 'iudicium contra D119
lentum' (the verdict against slow D119) takes about 24 s of that. The
cell machine (knotapel D82/D84/D119) builds an exact quaternion
catalogue (a BFS closure, 4096 entries) and exact rings. Under ASan
every small allocation is instrumented.

Ways forward:
(a) sample it to find where the time goes (pool allocation? ring
    multiplication?);
(b) reduce churn in extensio/surdus (the field-extension and surd
    arithmetic; see B1, the mathematics batch);
(c) under CREDO_SUB_ASAN (the "assert under ASan" switch) use a
    truncated catalogue, if the verdict still proves the same thing.

Estimate: saves 2-3 minutes of merge time.

## Notes
(none)

## Original (Latin)
titulus: budget B4: probatio_cellae sub ASan (~5 min in venenum) - allocationes arithmeticae exactae (surdus/extensio) aut onus minus sub ASan

corpus: probatio_cellae: radix ~61 s, veneni ~297 s per cursum (sectio 'iudicium contra D119 lentum' ~24 s). Machina cellarum (knotapel D82/D84/D119): catalogus quaternionum exactus (clausura BFS, MMMMXCVI), annuli exacti. Sub ASan omnis allocatio parva instrumentata. Viae: (a) sample - ubi tempus (allocatio piscinae? multiplicatio annuli?); (b) churn minuere in extensio/surdus (B1 fasciculus mathematicus); (c) CREDO_SUB_ASAN catalogum truncatum (si iudicium idem probat). Aestimatio 2-3 min fusionis.

## Audit (2026-12-15)
verdict: partly done
evidence: project-specs/budget-fusionis.md section V records the
  landed cuts: D5 1272c226 "ASan cellae 212-318 -> 120-133 s (D1-D5)";
  D3 e8be2b15 extensio normalisation shortcuts (way b); D8 cb5547a7
  moved the slow 'iudicium contra D119 lentum' section into its own
  suite, probationes/probatio_cellae_lenta.c, run in parallel. Way (c)
  is not done: probationes/probatio_cellae.c has no CREDO_SUB_ASAN
  truncated catalogue. Time after D8 not re-measured in the spec.
suggest: rewrite (record D1-D5 and D8 as landed; keep only way (c) if
  still wanted) or close as its 2-3 minute target is met
