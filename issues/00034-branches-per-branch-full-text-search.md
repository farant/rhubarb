<!-- issue 00034 | source: tabularium 01KXPRZ9XRE31QKRCQ9ER8M897 | written 2026-12-15 -->
# Branches: the question of per-branch full-text search

slug: branches-per-branch-full-text-search
tabularium id: 01KXPRZ9XRE31QKRCQ9ER8M897
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-17   last event: 2026-07-17 (no later event)
tags: gesta, k4, rami, fts
within: storage layer (a region)

## Description
K4 §X: FTS [full-text search] is trunk-only (trunk indices are blind
to branches by construction). The TypeScript version built THREE
per-branch FTS indices — a family of eager indices where merge bugs
lived (D7). To be pulled when a branch lives long enough to deserve
the question.

## Notes
(none)

## Original (Latin)
titulus: Rami: quaestio FTS ramalis

corpus: K4 §X: FTS trunco-solum (indices trunci caeci ramis per constructionem). TS indices FTS per-ramum TRES aedificavit - familia indicum avidorum ubi insecta fusionum vivebant (D7). Trahenda cum ramus satis diu vivat ut quaestionem mereat.

## Audit (2026-12-15)
verdict: still valid
evidence: gesta/fontes/tabularium.c ~6633: "in ramo: scriptura
  iudicata in linea parallela - tabula/FTS trunci intacta (invisibilis
  usque ad fusionem)" — FTS is still trunk-only.
suggest: keep
