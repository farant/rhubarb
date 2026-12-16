<!-- issue 00357 | source: tabularium 01M53WM491GE4D01WMCDNSR9XG | written 2026-12-15 -->
# knotapel N12: braid networks under FP32 contracts

slug: knotapel-n12-braid-networks-fp32
tabularium id: 01M53WM491GE4D01WMCDNSR9XG
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-17   last event: 2026-10-17
tags: knotapel, proposal, handwired
within: knotapel research (region)
blocked by / blocks / follows / relates to: (none besides the region)

## Description
Evaluate D128/D129 braid networks w^m in FP32 (handwired's per-term
rounding rule, reimplemented from its docs) against exact Magnus;
record the first pass where values, activation patterns, or D129's
period/tie verdicts diverge, against log_lambda(2^24/|x0|) and the
distance to walls.

A bridge to chenglou/handwired.

Argument: knotapel/demo-proposals.md N12; brainstorm II.

## Notes
(none)

## Original (Latin)
titulus: knotapel N12: braid networks under FP32 contracts

corpus: Evaluate D128/D129 braid networks w^m in FP32 (handwired's
per-term rounding rule, reimplemented from its docs) against exact
Magnus; record the first pass where values, activation patterns, or
D129's period/tie verdicts diverge, against log_lambda(2^24/|x0|) and
distance to walls. Bridge to chenglou/handwired. Argument:
knotapel/demo-proposals.md N12; brainstorm II.

## Audit (2026-12-15)
verdict: still valid
evidence: knotapel/demo-proposals.md:538 (section N12) carries no
  status line; no demo among D130-D137 takes it up.
suggest: keep
