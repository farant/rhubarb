<!-- issue 00574 | source: tabularium 01M6HMZG0TXHG0X2VZS0XW1CVB | written 2026-12-15 -->
# laqueus: compute Temperley points in parallel across workers (L3) - about 2x on the wall clock with four workers, then 16 x 801

slug: laqueus-parallel-points-across-workers
tabularium id: 01M6HMZG0TXHG0X2VZS0XW1CVB
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-03   last event: 2026-11-04
tags: laqueus, interpolatio, temperley, parallela, L3
within: -
blocked by / blocks / follows / relates to: follows (sequitur)
  "laqueus: early termination of primes - the coefficient bound is
  3-5x looser than the true one (14x801: 662 against 195 bits)"
  (desideratum, apertum = open)
other fields: signed Opus 5.5

## Description

Plan: project-specs/puncta-parallela-plan.md (DRAFT v1, 2026-11-03,
rhubarb-tertia). A batch evaluator in interpolatio (pure in (p,
index), consumed in index order, requests only the deficit, so
byte-identical to serial), a fasciculus_temperley hook in the
laqueus [knot-polynomial unit] verified options, and workers as
exec'd copies of uncinus_mensura through processus_incipere (the
library never spawns). T0 concurrency experiment
(build/verificatio/concurrentia_praedictio.md): memory bandwidth is
not the limit (16 strands +10% at 4 copies, +18% at 8, beyond the
control); the size-independent slowdown on this fanless M2 dominates
(control ~1.7x at 6-8 copies); throughput at 16 strands ~2.1x with 4
workers. So default W = 4, target ~2x, column blocks deferred. Next:
design review of the draft.

## Notes
- 2026-11-03: Design review (consiliarius-parallela, 2026-11-03):
  rework H1+H2, then approve after fixes; all folded into plan v2.
  H1: an eager single-point adapter would call past a failing index
  (existing call-count tests red) -> evaluator sources declare a
  capacity, adapter = 1. H2: with in-process small batches
  (self-checks) and worker main values, a systematic worker
  divergence ends as a WRONG PROBATUM AD_LIMITEM [proved up to the
  bound] (self-checks reject every stage, certifiers never run;
  k_max = 1 compares nothing) -> no in-process main values, module
  fingerprint from every worker, laqueus spot-checks one index per
  batch on its own module. Start-up measured (creare 12 ms at 16 x
  801), top-ups zero in T3. Open for Fran: Q1 scope, Q2 timeout, Q3
  (changed: drop in-process batches).
- 2026-11-03: T1 DONE (0c219bfc, rhubarb-tertia):
  interpolatio_polynomium_relatum_fasciculis + one internal loop over
  an evaluator source with capacity (single-point API = capacity 1,
  exact serial calls). 38/38 sections, 20,074 checks; laqueus_rete
  33/33 unchanged; plants 8/8 red (plant A first missed
  batch=serial: consumption order is invisible without an index-pure
  refusal; test strengthened, rerun red). Q1-Q3 decided by Fran as
  recommended. Next: T2 (laqueus batch evaluator + fingerprint + spot
  check; tool workers).
- 2026-11-04: L3 T2 committed (a0c98416). laqueus:
  laqueus_modulus_temperley_fasciculus, signum (module + word-only
  twin), hook members in LaqueusOptionesVerificandi, per-batch spot
  check on own module, vertex route refuses. uncinus_mensura
  -opifices [N]: frozen binary copy, strict -opus worker mode, LC_UUID
  build id read from memory, strict output parse + coverage,
  abrumpere on failure, OPIFICES timing line, UNCINUS_OPUS_VITIUM
  fault injection for T3. Plants 8/8; L1 (spot check removed) first
  stayed green because a sign-flipped worker is refused by the
  coefficient bound anyway - a worker returning a VALID wrong
  polynomial (bracket + A^e) at k_max = 1 reproduced H2 (VERUM, wrong
  bracket) without the spot check. Commit needed: Latin lint
  (murale0/cpu0), examen does not read mach-o headers (own dyld
  declaration + macho.h constants), nanosleep + postulata_posix.
  Next: T3 (full P1 detached, P2-P5, ABBA timing) on Fran's word.

## Original (Latin)
titulus: laqueus: puncta TL parallela per opifices (L3) - ~2x muralis cum IV opificibus, deinde 16 x 801

corpus:
Plan: project-specs/puncta-parallela-plan.md (DRAFT v1, 2026-11-03, rhubarb-tertia). Batch evaluator in interpolatio (pure in (p, index), consumed in index order, requests only the deficit, so byte-identical to serial), a fasciculus_temperley hook in the laqueus verified options, and workers as exec'd copies of uncinus_mensura through processus_incipere (the library never spawns). T0 concurrency experiment (build/verificatio/concurrentia_praedictio.md): memory bandwidth is not the limit (16 strands +10% at 4 copies, +18% at 8, beyond the control); the size-independent slowdown on this fanless M2 dominates (control ~1.7x at 6-8 copies); throughput at 16 strands ~2.1x with 4 workers. So default W = 4, target ~2x, column blocks deferred. Next: design review of the draft.

## Audit (2026-12-15)
verdict: already done
evidence: project-specs/puncta-parallela-plan.md:10-14 says T1, T2,
  T3 (2026-11-04) and T4 DONE and "16 × 801 DONE 2026-11-05:
  VERIFICATUM ACCEPTUM in 3 h 38 min". Commits in HEAD: 0c219bfc2
  (T1), a0c98416a (T2), 37b7428cf (T3), 0032ed6d7 (T4 review),
  e97facda0 ("16 x 801 VERIFICATUM ACCEPTUM (W = 4, 3 h 38 min)"),
  merged to main by f3f4c6f81.
suggest: close
