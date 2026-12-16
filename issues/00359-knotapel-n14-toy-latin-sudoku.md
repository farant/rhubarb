<!-- issue 00359 | source: tabularium 01M53Y6110YBRYWZ50P49XK1EA | written 2026-12-15 -->
# knotapel N14: toy Latin Sudoku - slot library, exact propagation and settling

slug: knotapel-n14-toy-latin-sudoku
tabularium id: 01M53Y6110YBRYWZ50P49XK1EA
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-17   last event: 2026-10-19
tags: knotapel, oratio, proposal, sudoku
within: oratio - prose parser (region)
blocked by / blocks / follows / relates to:
  - followed by: "oratio: vector relaxation of a sentence's constraints
    against partitio's forced cells (from knotapel N5)" (wanted;
    apertum, open)
  - gave rise to: "knotapel N15: real Latin and the displaced genitive"
    (wanted; impletum, fulfilled)
  - gave rise to: "knotapel N16: train against the compiled ideal (toy
    Latin)" (wanted; apertum, open)
  - gave rise to: "knotapel N17: umbra width of the toy Latin world"
    (wanted; impletum, fulfilled)
  - gave rise to: "knotapel N18: umbra nodes - pro-drop in the toy Latin
    slot library" (wanted; apertum, open)

## Description
A toy-Latin world: a small slot library (verbs with case valency,
agreeing adjectives, nouns with ambiguous endings); every sentence up
to 5-6 words in all orders, with a hyperbaton dial; an exact oracle
(propagation = forced cells, enumeration = solution set); an exact
settler (relaxation or belief propagation in rationals) ordering the
open cells; measures: the forced/ordered/open profile, settling depth,
autoregressive vs parallel settling (Mercury-style), and a rule-change
knob (add one valency frame).

The laboratory version of oratio's sudoku doctrine; the clean
precursor of N5.

Argument: knotapel/demo-proposals.md N14;
knotapel/brainstorm-skeleton-settling.md XI.

## Notes
- 2026-10-19: Slice 1 = D131, plan approved by Fran 2026-10-19
  (tertia f7b76ffd, knotapel/demo_131_latin_sudoku/plan.md). The
  question is whether morphology pays for crossing. The world is a toy
  Latin with real endings (Allen & Greenough, cross-checked against
  INFLECTS.LAT), shown at four morphology levels: ideal, Latin,
  case-stripped, bare. Readers F/P/M/R_P are compared on licensing
  cost A and garden paths B; Q1 and Q2 are registered. Slice 2, the
  exact settler at three temperatures (brainstorm XIV), remains open,
  so this desideratum stays open.
- 2026-10-19: D131 (slice 1) is complete through T3 (KC 58;
  knotapel/demo_131_latin_sudoku/findings.md). Both registered
  predictions failed, and the cause was measure design. Q1 used A, a
  difference measure, and syncretism opens the nested reading too, so
  A(L1) > A(L0). Q2 split by the displaced word's form, and displaced
  genitives dominate the unambiguous side. Descriptively (after the
  run), endings pay for displaced adjectives: garden paths are 0% /
  6.49% / 35.70% / 78.86% for ideal / Latin / case-stripped / bare.
  They do not pay for displaced genitives, which run 68-99% at every
  level, because a genitive can attach to any noun. Slice 2's settler
  (brainstorm XIV) should take the genitive as its target. This
  desideratum stays open until slice 2. T4 review pending.
- 2026-10-19: D131 T4 review applied (tertia 74a50b88). The reviewer's
  oracle reproduced every number, with zero mismatches. Two readings
  changed. Q1's failure is a near-tie that flips with length; Q1 holds
  up to four words. Q2's failure is a Simpson's paradox: within each
  kind (adjectives only / genitives only / both) a syncretic displaced
  word gives MORE garden paths, as predicted, and only the pooled
  split reverses. The adjective/genitive contrast stands: genitives
  only run 72.99% at L1 and 100% at L2/L3. Slice 1 is complete. Slice
  2 (the settler) stays open, with the displaced genitive as its
  target.

## Original (Latin)
titulus: knotapel N14: toy Latin Sudoku - slot library, exact
propagation and settling

corpus: A toy-Latin world: a small slot library (verbs with case
valency, agreeing adjectives, nouns with ambiguous endings); every
sentence up to 5-6 words in all orders with a hyperbaton dial; exact
oracle (propagation = forced cells, enumeration = solution set); exact
settler (relaxation or belief propagation in rationals) ordering open
cells; measures forced/ordered/open profile, settling depth,
autoregressive vs parallel settling (Mercury-style), and a rule-change
knob (add one valency frame). Laboratory version of oratio's sudoku
doctrine; the clean precursor of N5. Argument:
knotapel/demo-proposals.md N14;
knotapel/brainstorm-skeleton-settling.md XI.

## Audit (2026-12-15)
verdict: partly done
evidence: slice 1 is knotapel/demo_131_latin_sudoku (complete, per the
  notes and the N14 section of knotapel/demo-proposals.md:587). No
  settler demo among D132-D137 (D132 is N15, the displaced genitive;
  D134 is N17, umbra width); slice 2 remains, as the ticket itself
  says.
suggest: keep (it already records what remains)
