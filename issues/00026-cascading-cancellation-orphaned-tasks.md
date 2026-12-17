<!-- issue 00026 | source: tabularium 01KXP1B2VTEMW0EMFJK97SPB1V | written 2026-12-15 -->
# Cascading cancellation (orphaned tasks)

slug: cascading-cancellation-orphaned-tasks
tabularium id: 01KXP1B2VTEMW0EMFJK97SPB1V
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-16   last event: 2026-07-16
tags: gesta, k3
within: facilitating development
blocked by / blocks / follows / relates to: none

## Description
D13: cancelling (omissus) a process instance does NOT cascade to the
tasks it generated (parity with the oracle: orphaned tasks stay
pending). If the orphaning hurts: on omission, move the instance's
pending tasks to omitted. E3: cancellation is rare in the live system.

## Notes
(none)

## Original (Latin)
Cancellatio cascadens (opera orba)

D13: omissus instantiae opera generata NON cascadat (paritas oraculi -
opera orba manent pendentia). Si orbitas dolet: omissus -> opera
pendentia instantiae ad omissum. E3: cancellatio rara in systemate
vivo.

## Audit (2026-12-15)
verdict: still valid
evidence: no cascade found: gesta.c treats an omitted task as a
  failed step (gesta.c:6511-6524, "opus omissum" ->
  gradus-defectus) but nothing omits an instance's pending tasks when
  the instance is omitted (grep for cascad/orba found nothing).
  Absence found by reading, not run.
suggest: keep
