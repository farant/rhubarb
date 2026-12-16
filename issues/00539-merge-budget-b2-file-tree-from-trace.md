<!-- issue 00539 | source: tabularium 01M5ZW1GV59X60PVYBX0EDSCHY | written 2026-12-15 -->
# Merge budget B2: file tree from the trace (fabrica-8 stage III, liber), about 0.55 s per member that runs

slug: merge-budget-b2-file-tree-from-trace
tabularium id: 01M5ZW1GV59X60PVYBX0EDSCHY
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: budget-fusionis, fabrica-8
within: merge budget: cut merge time on main through many small
  interventions (single thread first) (parcum, parcatum = parked)

## Description
project-specs/fabrica-plan-8.md (T4 liber [free mode], T5 umbra plena
[full shadow]) then stage III (prediction). Measured: ambulatio [walk]
602 ms median per member, secuta [followed] 50 ms. Estimate: merge
commit ~1.3 min (radix 128/440 members run); fusio [merge] 0 by
decision Q2 (the merge stage keeps full snapshots); daily commits
~25%; radix -vis [forced] ~4 min.

## Notes
(none)

## Original (Latin)
titulus: budget B2: arbor plagularum ex vestigio (fabrica-8 gradus III, liber) - ~0.55 s per membrum quod currit

corpus: project-specs/fabrica-plan-8.md (T4 liber, T5 umbra plena) deinde gradus III (praedictio). Mensum: ambulatio 602 ms mediana per membrum, secuta 50 ms. Aestimatio: commissio fusionis ~1.3 min (radix 128/440 membra cursa); fusio 0 per decretum Q2 (gradus fusionis photographias plenas servat); commissiones cotidianae ~25%; radix -vis ~4 min.

## Audit (2026-12-15)
verdict: partly done
evidence: project-specs/fabrica-plan-8.md: T4 'liber' DONE 2026-11-10,
  T5 DONE 2026-11-10 (644 members, walks 345.3 s vs tracked 28.9 s),
  and "Default switched 2026-11-10 (Fran): unset = liber" with radix
  forced 789 s -> 570 s (lines 81-102); include/fabrica.h:509 documents
  LIBER. The "stage III (prediction)" the ticket names is listed in the
  plan's head (lines 6-8) as a later plan; I found no sign it was
  built. Note: the "budget B2 in main (ff 33c0ba18)" child of the
  umbrella refers to round-2 analyst items (budget-fusionis.md VI), a
  different "B2" from this ticket.
suggest: rewrite: mark the liber gain as landed and keep only stage
  III (prediction), or close if prediction is no longer wanted
