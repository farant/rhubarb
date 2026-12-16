<!-- issue 00447 | source: tabularium 01M5AWDV3RG8GGTMZ9FKJCWDDF | written 2026-12-15 -->
# knotapel N16: train small transformers against the hand-compiled ideal network (toy Latin)

slug: knotapel-n16-train-against-compiled-ideal
tabularium id: 01M5AWDV3RG8GGTMZ9FKJCWDDF
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-20
tags: knotapel, proposal
within: knotapel research (status not given)
relates to [natum-de, born from]: "knotapel N14: toy Latin Sudoku -
  slot library, exact propagation and settling" (apertum, open)

## Description
Use D131's world, which has a known ideal: compile the grammar by hand
as a small exact network, then train small transformers on the same
task. Sweep heads (1/2/4/8) at fixed parameters, use 0 vs k register
tokens, and train on 10% of the world to watch for grokking. Measure
exact accuracy against the enumeration, probes for the candidate
sets, each trained head against the compiled heads, the
agreement-head QK rank (about 10?), where the genitive uncertainty
lives, and pieces vs regions (D129). This needs a house trainer
library (plain gradient descent in C89, deterministic float), which
would also serve N10. Argument: knotapel/demo-proposals.md N16;
brainstorm XV, VII.

## Notes
- 2026-10-20: Extended 2026-10-20 (brainstorm XVI): add a
  ternary-from-scratch run (BitNet b1.58-style). Prediction: the
  agreement head (skeleton) survives and the calibrated genitive
  uncertainty (settling) degrades first; measurable against the known
  compiled ideal.

## Original (Latin)
titulus: knotapel N16: train against the compiled ideal (toy Latin)

corpus:
Use D131's world, which has a known ideal: compile the grammar by hand as a small exact network, then train small transformers on the same task. Sweep heads (1/2/4/8) at fixed parameters, use 0 vs k register tokens, and train on 10% of the world to watch for grokking. Measure exact accuracy against the enumeration, probes for the candidate sets, each trained head against the compiled heads, the agreement-head QK rank (~10?), where genitive uncertainty lives, and pieces vs regions (D129). This needs a house trainer library (plain gradient descent in C89, deterministic float), which would also serve N10. Argument: knotapel/demo-proposals.md N16; brainstorm XV, VII.

## Audit (2026-12-15)
verdict: still valid
evidence: knotapel/demo-proposals.md still lists N16 (line 666, ### at
  707) as a proposal needing "a new house trainer library"; demos run
  to demo_137 with none for N16, and no trainer library appears in
  lib/ or include/. Line 846 still refers to "after N16's trainer".
suggest: keep
