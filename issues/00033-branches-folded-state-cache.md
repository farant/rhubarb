<!-- issue 00033 | source: tabularium 01KXPRZ6JG0T3BXQ23PF0RNB59 | written 2026-12-15 -->
# Branches: a cache for folded branch state

slug: branches-folded-state-cache
tabularium id: 01KXPRZ6JG0T3BXQ23PF0RNB59
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-17   last event: 2026-07-17 (no later event)
tags: gesta, k4, rami, perf
within: storage layer (a region)

## Description
K4 §X: reading a branch = replaying the event chain in memory ON EACH
REQUEST (no cache is kept). The TypeScript cold-cache trap
(_processCache) is documented in exploratio-1. To be pulled if
long-lived branches and frequent reads show a cost — a measurement
point before building.

## Notes
(none)

## Original (Latin)
titulus: Rami: copia plicaturae ramalis

corpus: K4 §X: lectio rami = replicatio catenae in memoria PER PETITIONEM (nulla copia conservata). Decipula copiae frigidae TS (_processCache) documentata in exploratio-1. Trahenda si rami longaevi lectionesque frequentes pretium monstrant - punctum mensurae ante aedificationem.

## Audit (2026-12-15)
verdict: still valid
evidence: the legere verb's 'ramus' argument is still described as
  "titulus rami - lectio plicaturae ramalis" (gesta/fontes/tabularium.c
  ~13826); I found no branch-fold cache in tabularium.c (searched for
  cache / copia).
suggest: keep
