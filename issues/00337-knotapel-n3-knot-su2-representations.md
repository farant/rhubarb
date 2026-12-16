<!-- issue 00337 | source: tabularium 01M50PQ7MK1DY6WW928YRF7DKP | written 2026-12-15 -->
# knotapel N3: the knot as a constraint system - SU(2) representations of knot groups, exactly

slug: knotapel-n3-knot-su2-representations
tabularium id: 01M50PQ7MK1DY6WW928YRF7DKP
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-15   last event: 2026-10-15
tags: knotapel, propositum, su2, repraesentatio, wirtinger, alexander
within: knotapel research (region)
blocked by / blocks / follows / relates to: (none besides the region)

## Description
The Wirtinger presentation is a logical graph (one generator per arc,
one relation per crossing); a unit quaternion per arc satisfying every
relation is solving the graph for angles (Fran 2026-10-15). The SU(2)
representation variety is a knot invariant (Casson;
Kronheimer-Mrowka). This would be the first knotapel demo with the
knot itself as input.

Knots: 3_1, 4_1, 5_1, 5_2; exact solutions in algebraic extensions
(extensio [the house algebraic-extension library]).

Oracle, recalled from memory - verify: nonabelian representations
with meridian angle alpha branch from abelian ones where
Delta(e^{2i alpha}) = 0 (Burde, de Rham), with Delta from laqueus
[the house knot library].

Argument: knotapel/demo-proposals.md section N3.

## Notes
(none)

## Original (Latin)
titulus: knotapel N3: the knot as a constraint system - SU(2)
representations of knot groups, exactly

corpus: Wirtinger presentation = a logical graph (one generator per
arc, one relation per crossing); a unit quaternion per arc satisfying
every relation = solving the graph for angles (Fran 2026-10-15). The
SU(2) representation variety is a knot invariant (Casson;
Kronheimer-Mrowka). First knotapel demo with the knot itself as input.
Knots: 3_1, 4_1, 5_1, 5_2; exact solutions in algebraic extensions
(extensio). Oracle, recalled from memory - verify: nonabelian reps
with meridian angle alpha branch from abelian ones where
Delta(e^{2i alpha}) = 0 (Burde, de Rham), Delta from laqueus.
Argument: knotapel/demo-proposals.md section N3.

## Audit (2026-12-15)
verdict: still valid
evidence: knotapel/demo-proposals.md:165 (section N3) carries no status
  line; no demo among D130-D137 takes it up. include/extensio.h and
  include/laqueus.h, the libraries it would use, exist.
suggest: keep
