<!-- issue 00351 | source: tabularium 01M534K917342FEWV163XQK7A9 | written 2026-12-15 -->
# nervus: exact activation regions in d >= 3 (exact LP over rationals) for B_4 region counts

slug: nervus-exact-regions-higher-dimension
tabularium id: 01M534K917342FEWV163XQK7A9
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-16   last event: 2026-10-16
tags: nervus, knotapel, D129, N6
within: (none)
blocked by / blocks / follows / relates to:
  - arose from: "knotapel N6: linear-region census - is braid entropy
    expressive capacity?" (wanted; impletum, fulfilled)

## Description
D129 T5a/T5b showed that the lattice lower bound (interior integer
points on shells) cannot measure the region growth of pseudo-Anosov
braid networks: on B_3, shells R <= 256 recover 13 of the 88 exact
regions of E braids at m = 12 (new regions thin by about lambda per
pass), and on B_4 the floor stops growing after m = 4.

Exact counts in d = 2n - 4 >= 4 need an exact cone enumerator for
bias-free networks (an incremental arrangement per ReLU with exact LP
feasibility over fractio [the house rational-number library]) - a
general nervus [the house neural-network library] algorithm (house
tier, knotapel rule). It would answer D129's question on B_4 (H_lin vs
H_exp, are the pieces bounded?) exactly.

Context: knotapel/demo_129_braid_regions/plan.md (T5a, T5b notes);
nervus_regiones_plani is the d = 2 case.

## Notes
(none)

## Original (Latin)
titulus: nervus: exact activation regions in d >= 3 (exact LP over
rationals) for B_4 region counts

corpus: D129 T5a/T5b showed the lattice lower bound (interior integer
points on shells) cannot measure region growth of pseudo-Anosov braid
networks: on B_3 shells R <= 256 recover 13 of the 88 exact regions of
E braids at m = 12 (new regions thin by ~lambda per pass), and on B_4
the floor stops growing after m = 4. Exact counts in d = 2n - 4 >= 4
need an exact cone enumerator for bias-free networks (incremental
arrangement per ReLU with exact LP feasibility over fractio), a
general nervus algorithm (house tier, knotapel rule). Would answer
D129's question on B_4 (H_lin vs H_exp, pieces bounded?) exactly.
Context: knotapel/demo_129_braid_regions/plan.md (T5a, T5b notes);
nervus_regiones_plani is the d = 2 case.

## Audit (2026-12-15)
verdict: still valid
evidence: include/nervus.h's public functions end with
  nervus_regiones_plani (line 341), the d = 2 case; no exact cone
  enumerator or LP over fractio is declared.
suggest: keep
