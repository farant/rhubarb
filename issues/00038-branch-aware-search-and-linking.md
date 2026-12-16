<!-- issue 00038 | source: tabularium 01KXPRZV25PZ0M3N7040WN0ZWE | written 2026-12-15 -->
# Branches: branch-aware search, and linking inside a branch

slug: branch-aware-search-and-linking
tabularium id: 01KXPRZV25PZ0M3N7040WN0ZWE
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-17   last event: 2026-07-17 (no later event)
tags: gesta, k4, rami
within: storage layer (a region)

## Description
K4 §X + piece C: (1) the quaerere [search] verb does not take a branch
parameter (FTS is trunk-only). (2) gerere nexus/denexus [the write
verb's link / unlink operations] on a branch is REFUSED — the link
sugar = several writes + resolving the other side on trunk (pitfall
E2-B1); a crude link-kind item on a branch is already possible via
addere + membrum-additum [add + member-added] (G5 proves it). To be
pulled together if rich branch reading is wanted.

## Notes
(none)

## Original (Latin)
titulus: Rami: quaerere conscium ramorum + nexus in ramo

corpus: K4 §X + frustum C: (1) quaerere parametrum ramus non fert (FTS truncale). (2) gerere nexus/denexus in ramo RECUSATUR - saccharum vinculi = scripturae plures + resolutio alterius truncalis (fovea E2-B1); res nexus-generis in ramo per addere+membrum-additum cruda iam possibilis (G5 probat). Trahenda una si lectio ramalis rica desideratur.

## Audit (2026-12-15)
verdict: still valid
evidence: _tab_quaerere (gesta/fontes/tabularium.c 7449) reads only
  textus, genus, status, tag, intra — no ramus; link/unlink on a
  branch is still refused: "nexus/denexus in ramo nondum sustentus
  (parcum)" (tabularium.c 2271 and 7084).
suggest: keep
