<!-- issue 00338 | source: tabularium 01M50PQ9CY5W8XHTMWQZPRDMSM | written 2026-12-15 -->
# knotapel N4: compile a logical graph into exact weights (deep unfolding of constraint propagation)

slug: knotapel-n4-compile-logic-to-weights
tabularium id: 01M50PQ9CY5W8XHTMWQZPRDMSM
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-15   last event: 2026-10-15
tags: knotapel, propositum, compilatio, syllogismus, deep-unfolding
within: knotapel research (region)
blocked by / blocks / follows / relates to:
  - followed by: "oratio: vector relaxation of a sentence's
    constraints against partitio's forced cells (from knotapel N5)"
    (wanted; apertum, open)

## Description
Fran 2026-10-15: statistics are shadows of logical relationships, so
weights can be derived from the relationships.

Deep unfolding: each propagation round of a discrete solver is one
exact layer (affine + ReLU on exact bits, handwired-style), every
weight with a provenance (constraint id). Small systems with the plain
solver as oracle (4x4 sudoku, syllogisms per notes.md, one oratio
sentence); verify state equality per round; measure irreducible depth
(rounds needed) and where search forces recurrence (repeat until a
settled bit).

A logic-to-layers compiler is general code: a house library; ask Fran
first.

Argument: knotapel/demo-proposals.md section N4.

## Notes
(none)

## Original (Latin)
titulus: knotapel N4: compile a logical graph into exact weights (deep
unfolding of constraint propagation)

corpus: Fran 2026-10-15: statistics are shadows of logical
relationships, so weights can be derived from the relationships. Deep
unfolding: each propagation round of a discrete solver = one exact
layer (affine + ReLU on exact bits, handwired-style), every weight
with a provenance (constraint id). Small systems with the plain solver
as oracle (4x4 sudoku, syllogisms per notes.md, one oratio sentence);
verify state equality per round; measure irreducible depth (rounds
needed) and where search forces recurrence (repeat until a settled
bit). A logic-to-layers compiler is general code: house library, ask
Fran first. Argument: knotapel/demo-proposals.md section N4.

## Audit (2026-12-15)
verdict: still valid
evidence: knotapel/demo-proposals.md:203 (section N4) carries no status
  line; no demo among D130-D137 takes it up; no decision in
  decreta.json on a logic-to-layers house library (the ticket says
  to ask Fran first).
suggest: keep
