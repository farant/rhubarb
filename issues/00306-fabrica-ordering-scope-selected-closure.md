<!-- issue 00306 | source: tabularium 01M4SZQZYZ47C9WV5JM78WMEC7 | written 2026-12-15 -->
# fabrica: per-place ordering runs over ALL (~600) actions even when few are selected (about 0.6 s warm, SHA-256 of every piece)

slug: fabrica-ordering-scope-selected-closure
tabularium id: 01M4SZQZYZ47C9WV5JM78WMEC7
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-13   last event: 2026-10-13
tags: fabrica, celeritas, cursores-ad-gradus
within: (none)

## Description
After T3b (indexes, single step, numeri_latinae made memoizable), a
warm css 'probare' [test] takes 1.2 s; the remainder of per-place
ordering is about 0.6 s: fabrica_dependentias_computare hashes the
pieces (manifests, plagulae [source files]) of every action in order to
find the edges.

Limiting the scope to the UPPER closure of the selected actions
(producers, preconditions, post-steps) would remove nearly all of it,
but the correction is delicate: an omitted edge means a heal that
skips a producer. It would have to be tested against the full ordering
on the live tree. Not worth the risk for 0.6 s now (Fran 2026-10-13:
T3b).

## Notes
(none)

## Original (Latin)
titulus: fabrica: ordo per locos super actiones OMNES (~600) etiam cum electa pauca - ~0.6 s calidus (SHA-256 particularum omnium)

corpus: Post T3b (indices, gradus solus, numeri_latinae memorabilis) 'probare' calidus css 1.2 s; residuum ordinis per locos ~0.6 s: fabrica_dependentias_computare sigillat particulas (manifesta, plagulas) omnium actionum ut margines inveniat. Ambitus ad clausuram SUPERIOREM electorum (producentes, praecondiciones, post) id fere tolleret, sed correctio delicata: margo omissus = sanatio quae producentem praeterit. Probandum contra ordinem plenum in arbore viva. Non dignum periculo pro 0.6 s nunc (Franus 2026-10-13: T3b).

## Audit (2026-12-15)
verdict: still valid
evidence: tools/fabrica.c:797-822 _ordinare_per_locos still calls
  fabrica_dependentias_computare (lib/fabrica_ordo.c:57) over all the
  declared actions it is given (tools/fabrica.c:881); no scoping to the
  selection's upper closure found. lib/fabrica.worklog.md:2839-2855
  records it as left on the table and parked. Not re-measured. Read at
  dd41b2c2e, not run.
suggest: keep
