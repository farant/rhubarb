<!-- issue 00032 | source: tabularium 01KXPRZ2Z6V1B8B4GTDFBBHQ0W | written 2026-12-15 -->
# Branches: per-item conflict resolution on merge

slug: branches-per-item-conflict-resolution
tabularium id: 01KXPRZ2Z6V1B8B4GTDFBBHQ0W
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-17   last event: 2026-07-17 (no later event)
tags: gesta, k4, rami
within: multi-user or worktree usage (a region)

## Description
K4 §X: merge v1 = all-or-nothing (force overrides everything).
Granular resolution (this item from trunk, that one from the branch)
is parked — the oracle [the earlier TypeScript implementation used as
reference] never built it, and E3 detected zero conflicts. To be
pulled when real merges produce real conflicts.

## Notes
(none)

## Original (Latin)
titulus: Rami: resolutio confligentiae per-res

corpus: K4 §X: fusio v1 = totum-aut-nihil (vis cogit omnia). Resolutio granularis (res hanc ex trunco, illam ex ramo) parcata - oraculum eam numquam aedificavit, E3 confligentiae zephyrum detectae. Trahenda cum fusiones reales confligentias reales pariant.

## Audit (2026-12-15)
verdict: still valid
evidence: the branch (ramus) verb in gesta/fontes/tabularium.c still
  takes actus creare|enumerare|comparare|fundere|abicere with a single
  'vis' (force) argument (lines ~11455-11475); I found no per-item
  resolution argument or code.
suggest: keep
