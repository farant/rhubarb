<!-- issue 00009 | source: tabularium 01KXJ2NQQ8TWVPQXTA88C6QN5X | written 2026-12-15 -->
# The resident's memory pool needs a scratch discipline

slug: resident-pool-scratch-discipline
tabularium id: 01KXJ2NQQ8TWVPQXTA88C6QN5X
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-15   last event: 2026-07-15
tags: gesta, perf, messis-2026-07
within: storage layer
blocked by / blocks / follows / relates to: none

## Description
gesta_scribere [the gesta store's write function] parses into the
world pool [the resident process's long-lived memory arena], so a
long-lived resident grows slowly. Today's volumes are harmless; adopt
a scratch-per-request discipline (piscina_vacare [empty the pool])
when it bites.

## Notes
(none)

## Original (Latin)
Piscina residentis: disciplina scratch

gesta_scribere in piscinam mundi analysat - residens diu vivens lente
crescit. Volumina hodierna innocua; disciplina scratch-per-petitionem
(piscina_vacare) cum mordet.

## Audit (2026-12-15)
verdict: still valid
evidence: gesta_scribere (gesta/fontes/gesta.c:3092) goes through
  _fascis_scribere, which allocates from mundus->piscina (gesta.c
  ~2842-2861, 3060); no piscina_vacare or per-request scratch pool in
  gesta.c or tabularium.c. The resident is now also a long-lived TCP
  daemon (gesta/instrumenta/tabulariumd_principale.c:145, world pool
  268435456 bytes = 256MB; per-connection pools of 64KB exist for
  the transport only).
suggest: keep; consider merging with "The world pool under heavy
  agere (act) traffic", which is the same growth
