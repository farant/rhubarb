<!-- issue 00027 | source: tabularium 01KXP1BKNXFSHTE538S1PT5N9S | written 2026-12-15 -->
# The world pool under heavy agere (act) traffic

slug: world-pool-growth-under-load
tabularium id: 01KXP1BKNXFSHTE538S1PT5N9S
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-16   last event: 2026-07-16
tags: gesta, k3, perf
within: storage layer
blocked by / blocks / follows / relates to: none

## Description
E2 par 2 caution: the world pool [the resident's long-lived memory
arena, 256MB] grows monotonically with every batch/drain, so a
long-lived resident plus heavy agere [the act/do operation] traffic
will exhaust it. Measure first (a pool census?), then: a message pool
for transient data, or periodic compaction.

## Notes
(none)

## Original (Latin)
Piscina mundi sub agere copioso

E2 par 2 cautio: piscina mundi (256MB residentis) monotonice crescit
per fascem/exhaustum - residens diuturnus + agere copiosum eam
exhauriet. Metiri primum (census piscinae?), deinde: piscina nuntii
pro transitoriis aut compactio periodica.

## Audit (2026-12-15)
verdict: still valid (more pressing)
evidence: tabulariumd now runs as a long-lived TCP daemon with a
  256MB world pool (gesta/instrumenta/tabulariumd_principale.c:145,
  268435456), and gesta writes still allocate from mundus->piscina
  (gesta/fontes/gesta.c ~2842-2861, 3060, 3939-4002). No pool census,
  message pool or compaction found. It exits on renewal
  (tabulariumd_principale.c ~275), which resets the pool.
suggest: keep; merge with "The resident's memory pool needs a scratch
  discipline"
