<!-- issue 00037 | source: tabularium 01KXPRZMBPVJWEYNV93T7X7XG2 | written 2026-12-15 -->
# Sync: replication between machines built on branch_id

slug: sync-machine-replication-on-branch-id
tabularium id: 01KXPRZMBPVJWEYNV93T7X7XG2
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-17   last event: 2026-07-17 (no later event)
tags: gesta, k4, fundamentum
within: multi-user or worktree usage (a region)

## Description
The seam of the new internet (the oracle's Demo 1/8): branch_id was
born for replication across machines / clients. K4 woke the column up
and owns its semantics (per-link hidden chain, atomic merge,
interleaved logs) — sync later stands on top of it. BIG, named, not
soon.

## Notes
(none)

## Original (Latin)
titulus: Sync: replicatio machinarum super branch_id

corpus: Sutura interretis novi (Demo 1/8 oraculi): branch_id natum est pro replicatione machinarum/clientium. K4 columnam expergefecit semanticamque possidet (catena tecta per-nexum, fusio atomica, annales interpositae) - sync posterius super eam stat. MAGNUM, nominatum, non mox.

## Audit (2026-12-15)
verdict: still valid
evidence: branch_id exists as a column with an index
  (gesta/fontes/annales_sedes.c line 33 and 80); no machine-to-machine
  sync or replication code found in gesta/fontes/*.c (the
  "replicatio" hits in gesta.c 1799 and 3785 are local event replay).
suggest: keep
