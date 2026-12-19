<!-- issue 00035 | source: tabularium 01KXPRZE2NEZ058X65DYVC208A | written 2026-12-15 -->
# Branches: speculative processes running inside branches

slug: branches-speculative-processes
tabularium id: 01KXPRZE2NEZ058X65DYVC208A
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-17   last event: 2026-07-17 (no later event)
tags: gesta, k4, rami, machinula
within: storage layer (a region)

## Description
K4 §X: the engine is trunk-only (writes on branches never fire it;
merged work advances a process by a probe sweep — a single
re-entry). Evidence of need for processes running INSIDE a branch =
zero. To be pulled if such a case ever appears.

## Notes
(none)

## Original (Latin)
titulus: Rami: processus speculativi in ramis

corpus: K4 §X: motor trunco-solus (scripturae ramorum numquam excitant; opus fusum processum provehit per verrere sondae - re-ingressus unicus). Processus IN ramo currentes = evidentia necessitatis zephyrum. Trahenda si umquam species emergat.

## Audit (2026-12-15)
verdict: still valid
evidence: not checked line by line; nothing found that runs processes
  on a branch (the parked item is a "pull only if a case appears"
  marker and no such case is recorded in gesta/phase-log.md headings).
suggest: keep
