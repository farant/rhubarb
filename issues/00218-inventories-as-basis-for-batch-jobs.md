<!-- issue 00218 | source: tabularium 01M37CFVS1KB60Q94KD6CE4S03 | written 2026-12-15 -->
# VISION: inventories (live or manual) as the foundation for batch jobs

slug: inventories-as-basis-for-batch-jobs
tabularium id: 01M37CFVS1KB60Q94KD6CE4S03
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-23   last event: 2026-09-23
tags: visio, inventarium, batch, tabularium, regio-tabularii
within: inventory management for batch processes (region)
blocked by / blocks / follows / relates to: none

## Description
Title as filed: VISION: inventories (live or manual) as the foundation
of batch jobs - operation x inventory = a queue of tasks, one per
member, done piecemeal across sessions, % progress visible;
'inventarium complere' [completing an inventory] = a new leading edge
of work.

Fran 2026-09-23 (ordering session). An INVENTORY = one kind of thing,
its members enumerated. LIVE if it can be fully automated (derived,
refreshed), MANUAL otherwise - both acceptable and useful. Examples:
bash scripts in the repo, platform-layer wrappers, consumers of the
utf8 library. Completing an inventory is itself a leading edge of work.
The payoff is BATCH JOBS: take an operation ('audit every utf8 consumer
for correctness tests'), apply it to an inventory, get a
task-per-member job queue that can be completed piecemeal across many
sessions with visible % done. Region: 'inventory management for batch
processes' (within Tabularii project management).

Nature: visio [vision]. Signed: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: VISIO: inventaria (viva aut manualia) ut fundamentum operum batch - operatio x inventarium = cauda operum per membrum, piecemeal trans sessiones, progressus % visibilis; 'inventarium complere' = frons laboris nova

corpus: Fran 2026-09-23 (ordering session). An INVENTORY = one kind of thing, its members enumerated. LIVE if it can be fully automated (derived, refreshed), MANUAL otherwise - both acceptable and useful. Examples: bash scripts in the repo, platform-layer wrappers, consumers of the utf8 library. Completing an inventory is itself a leading edge of work. The payoff is BATCH JOBS: take an operation ('audit every utf8 consumer for correctness tests'), apply it to an inventory, get a task-per-member job queue that can be completed piecemeal across many sessions with visible % done. Region: 'inventory management for batch processes' (intra Tabularii project management).

## Audit (2026-12-15)
verdict: partly done
evidence: gesta/fontes/tabularium.c:81-83 defines GENUS_INVENTARII
  'inventarium' and GENUS_EXPEDITIONIS ('opus batch super
  inventarium'), with an 'inventarium' argument at :12914; decisions
  in decreta.json build on it (e.g. 'batch jobs v1: tick records
  rubric version...' 2026-09-24; 'inventarium: TABULA ordinum x
  lentium...' 2026-09-24). Whether live (derived, refreshed)
  inventories exist was not checked.
suggest: keep as Fran's standing vision (visions are never 'parata'),
  or close if Fran counts it fulfilled by expeditio
