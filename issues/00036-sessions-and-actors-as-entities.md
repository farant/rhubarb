<!-- issue 00036 | source: tabularium 01KXPRZGGA7KFDRXPS3Z95G24F | written 2026-12-15 -->
# Sessions and actors as entities

slug: sessions-and-actors-as-entities
tabularium id: 01KXPRZGGA7KFDRXPS3Z95G24F
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-17   last event: 2026-07-17 (no later event)
tags: gesta, k4
within: multi-user or worktree usage (a region)
relates to (cognatum-cum, this is side b): "Programming model: actors
  as pure steps + effects through servants + a 'run tree' (runtime
  AST) — an exploratory library" (wanted, apertum / open)

## Description
Priority #1 on the oracle's roadmap [the earlier TypeScript
implementation]: sessions / actors as first-class entities. E3: the
oracle's sessions.db has ZERO rows — our single-agent stdio resident
[the long-running server process] has no client for it. K4 laid the
parametric-everywhere foundation (never resident state). To be pulled
when there are really several sessions.

## Notes
(none)

## Original (Latin)
titulus: Sessio et actor ut entia

corpus: Prioritas #1 roadmap oraculi: sessiones/actores ut entia prima. E3: sessions.db oraculi ZEPHYRUM ordines - residens noster stdio unius agentis clientem non habet. K4 parametricum-ubique fundamentum posuit (numquam status residentis). Trahenda cum sessiones plures reales sint.

## Audit (2026-12-15)
verdict: still valid
evidence: no session or actor entity kind found in gesta/fontes/*.c.
  One premise has aged: there is now a daemon, tabulariumd
  (gesta/instrumenta/tabulariumd_principale.c, lines 5-6: per-request
  client connections), with several clients (forum, villa via
  lib/cliens_tabularii.c), so "our single-agent stdio resident has no
  client" is no longer the whole picture and the pull condition
  ("when there are really several sessions") may be near.
suggest: keep (re-read the pull condition against tabulariumd)
