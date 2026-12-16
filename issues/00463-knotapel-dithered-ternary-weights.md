<!-- issue 00463 | source: tabularium 01M5BH762QG62T3SJ729AH87TG | written 2026-12-15 -->
# knotapel N20: dithered weights - error diffusion into ternary

slug: knotapel-dithered-ternary-weights
tabularium id: 01M5BH762QG62T3SJ729AH87TG
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-20   last event: 2026-10-20
tags: knotapel, proposal
within: knotapel research (region)

## Description

Fran's idea, 2026-10-20 (brainstorm XVI): dither a network's weights
into {-1, 0, +1} by error diffusion, so that each synapse carries part
of its neighbours' graded values, as an Atkinson-dithered pixel carries
its neighbourhood; a neuron's fan-in plays the eye's viewing distance.
First slice, exact and without a trainer: a graded layer with an exact
target (e.g. toy Latin features to exact reading probabilities).
Ternarise it by nearest rounding, stochastic rounding, 1-D and 2-D
error diffusion, Atkinson (6/8), and covariance-guided (GPTQ-like).
Measure output error, sparsity and the fan-in dependence exactly. Prior
art (recalled): GPTQ, GPFQ / sigma-delta, stochastic rounding. Open:
which neighbourhood; Atkinson's partial diffusion as a skeleton /
settling knob. A design review comes before registering. Argument:
knotapel/demo-proposals.md N20.

## Notes

(none)

## Original (Latin)

titulus: knotapel N20: dithered weights - error diffusion into ternary

corpus: Fran's idea, 2026-10-20 (brainstorm XVI): dither a network's weights into {-1, 0, +1} by error diffusion, so that each synapse carries part of its neighbours' graded values, as an Atkinson-dithered pixel carries its neighbourhood; a neuron's fan-in plays the eye's viewing distance. First slice, exact and without a trainer: a graded layer with an exact target (e.g. toy Latin features to exact reading probabilities). Ternarise it by nearest rounding, stochastic rounding, 1-D and 2-D error diffusion, Atkinson (6/8), and covariance-guided (GPTQ-like). Measure output error, sparsity and the fan-in dependence exactly. Prior art (recalled): GPTQ, GPFQ / sigma-delta, stochastic rounding. Open: which neighbourhood; Atkinson's partial diffusion as a skeleton / settling knob. A design review comes before registering. Argument: knotapel/demo-proposals.md N20.

## Audit (2026-12-15)
verdict: still valid
evidence: knotapel/demo-proposals.md:819 '### N20. Dithered weights'
  and its table row (817) still a proposal; the latest demos are
  D134-D137 (knotapel/demo_134..137), none of them N20; file last
  changed 2026-10-20.
suggest: keep
