<!-- issue 00339 | source: tabularium 01M50PQB3TRZTN7PVAJNZ4ASHS | written 2026-12-15 -->
# oratio: vector relaxation of a sentence's constraints against partitio's forced cells (from knotapel N5)

slug: oratio-vector-relaxation-forced-cells
tabularium id: 01M50PQB3TRZTN7PVAJNZ4ASHS
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-15   last event: 2026-10-15
tags: oratio, propositum, relaxatio, partitio, sudoku
within: oratio - prose parser (region)
blocked by / blocks / follows / relates to:
  - follows: "knotapel N4: compile a logical graph into exact weights
    (deep unfolding of constraint propagation)" (wanted; apertum, open)
  - follows: "knotapel N14: toy Latin Sudoku - slot library, exact
    propagation and settling" (wanted; apertum, open)

## Description
A continuous relaxation of the SAME sound constraints (relaxation
labeling in exact rationals, or a certified vector relaxation):
predicted rigid directions = forced cells, flat directions = open
cells, frustrated cycles (curl) = contradictions or wrong rules.

If it holds, it gives a principled ORDERING of open cells for the
sudoku doctrine's last tier (ordering only, never elimination).
Compare with Oratio.partitio() on oracle sentences.

Oratio [the prose parser] has been paused since 2026-09-15.

Argument: knotapel/demo-proposals.md section N5 (2026-10-15).

## Notes
(none)

## Original (Latin)
titulus: oratio: vector relaxation of a sentence's constraints against
partitio's forced cells (from knotapel N5)

corpus: Continuous relaxation of the SAME sound constraints
(relaxation labeling in exact rationals, or a certified vector
relaxation): predicted rigid directions = forced cells, flat
directions = open cells, frustrated cycles (curl) = contradictions or
wrong rules. If it holds, a principled ORDERING of open cells for the
sudoku doctrine's last tier (ordering only, never elimination).
Compare with Oratio.partitio() on oracle sentences. Oratio paused
since 2026-09-15. Argument: knotapel/demo-proposals.md section N5
(2026-10-15).

## Audit (2026-12-15)
verdict: still valid
evidence: knotapel/demo-proposals.md:231 (section N5) still reads
  "Status. Oratio is paused (since 2026-09-15)"; the decision "Ordo
  post orationem (Fran 2026-09-15): oratio PAUSATA..." stands and no
  later decision in decreta.json lifts it. Both tickets it follows
  are unfinished: N4 (open, not built) and N14 (slice 2 open).
suggest: keep
