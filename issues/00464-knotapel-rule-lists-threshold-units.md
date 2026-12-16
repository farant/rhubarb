<!-- issue 00464 | source: tabularium 01M5BP34QEDYSPZT2YAFDXTVZX | written 2026-12-15 -->
# knotapel N21: priority costs precision - rule lists into threshold units

slug: knotapel-rule-lists-threshold-units
tabularium id: 01M5BP34QEDYSPZT2YAFDXTVZX
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-20   last event: 2026-10-20
tags: knotapel, proposal
within: knotapel research (region)

## Description

From Fran's question, 2026-10-20 (brainstorm XVII): how does a set of
discrete rules (general rule, exceptions, exceptions to exceptions)
become a dense classifier? A decision list is one threshold unit with
geometrically shrinking weights, so rule ORDER becomes weight SIZE.
Exact, no trainer: a real Bennett third-declension exception chain
(gen. pl. -um / i-stem -ium / canis-type -um; to check against the
text and Whitaker) of nesting depth k, plus a flat tail of equal length
as control. Measure exactly the minimal integer weight magnitude of one
threshold unit, and with weights in {-1,0,+1} the minimal width and
depth. Prediction to register: precision tracks NESTING DEPTH, not tail
length; ternary pays nesting in width or depth. A design review comes
before registering. Argument: knotapel/demo-proposals.md N21.

## Notes

(none)

## Original (Latin)

titulus: knotapel N21: priority costs precision - rule lists into threshold units

corpus: From Fran's question, 2026-10-20 (brainstorm XVII): how does a set of discrete rules (general rule, exceptions, exceptions to exceptions) become a dense classifier? A decision list is one threshold unit with geometrically shrinking weights, so rule ORDER becomes weight SIZE. Exact, no trainer: a real Bennett third-declension exception chain (gen. pl. -um / i-stem -ium / canis-type -um; to check against the text and Whitaker) of nesting depth k, plus a flat tail of equal length as control. Measure exactly the minimal integer weight magnitude of one threshold unit, and with weights in {-1,0,+1} the minimal width and depth. Prediction to register: precision tracks NESTING DEPTH, not tail length; ternary pays nesting in width or depth. A design review comes before registering. Argument: knotapel/demo-proposals.md N21.

## Audit (2026-12-15)
verdict: still valid
evidence: knotapel/demo-proposals.md:883 '### N21. Priority costs
  precision' and row 867 still a proposal; no demo built for it (demos
  end at D137).
suggest: keep
