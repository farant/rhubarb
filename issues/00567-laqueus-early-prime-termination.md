<!-- issue 00567 | source: tabularium 01M6F2RT9NTRWE90NC894R06B5 | written 2026-12-15 -->
# laqueus: stop adding primes early; the coefficient bound is 3-5x looser than the truth (14x801: 662 against 195 bits)

slug: laqueus-early-prime-termination
tabularium id: 01M6F2RT9NTRWE90NC894R06B5
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-02   last event: 2026-11-03
tags: knotapel, laqueus, celeritas, interpolatio
followed by: laqueus: parallel TL points across workers (L3), about 2x
  wall-clock with 4 workers, then 16 x 801 (apertum, open)

## Description
The bracket (uncinus) interpolation counts primes by an a-priori bound
(laqueus_pd_fenestra), but the true coefficients are much smaller:
14 x 801 195/662 bits (23 primes where about 7 would do), 11 x 102
16/82, 12 x 101 19/86, 10 x 101 24/85, 9 x 102 17/88 (uncinus_mensura
-sectio V).

Proposal: add primes until the CRT reconstruction is stable (one prime
beyond), then VERIFY the candidate polynomial at random points modulo
a new prime against direct evaluation (one point costs about 1/276 of a
prime at 14 x 801; error per test <= degree/p). Probabilistic
certification (~2^-60 with 3 tests) instead of certification by the
bound - an option, not the default without Fran's decision. Estimated
gain: about 2.9x at 14 x 801, about 2x at c ~ 100; both paths (vertex
and TL). Origin: the Regina comparison 2026-11-02 (laqueus worklog).

## Notes
- 2026-11-03: 2026-11-02: plan project-specs/interpolatio-verificatio-
  plan.md v3 (principle 01M6FMVW; design review done). T0 DONE
  (2f5e081e): uncinus_mensura sections 13/14; exact registration 45 +
  14x801 (k_verus, true k, 7 against 23 + ADDED; estimates 13512 ->
  3941, 3.43x); N = 25348870 by sieve; m exact (the review's floor/ceil
  recipe gave m one too many); vertex 14x801 3.63 GiB > 2 GiB. Next T1
  (interpolation).
- 2026-11-03: 2026-11-02: T1 DONE (ef69986d): lib/interpolatio -
  InterpolatioVerificator, InterpolatioRelatio,
  interpolatio_polynomium_relatum (two degrees, DISCORDIA =
  disagreement), interpolatio_promovere (promote),
  interpolatio_probationes_necessariae (tests needed; m exact). Tests
  29/29 (12 new, adversarial calibration 18/800 against eps 0.089);
  plants 12/12 as stated. Next T2 (laqueus and the tool).
- 2026-11-03: 2026-11-02: T2 DONE (6058bbd8):
  laqueus_uncinus_ex_plexu_verificatum (options, automatic checker by
  the 5% rule: the other path only where the paths are nearly equal in
  cost - 9x102, 11x102; 8x101 its own), laqueus_uncinus_promovere,
  interpolatio_primi_probati; tool -modus verificatum, -verificator
  congelatus (frozen checker, 79e7fad9, its own point), -promovere.
  8x401: 3 of 11 primes, IDEM (identical) brackets.txt. laqueus_rete
  33/33, plants 4/4. Next T3 (acceptance, 14x801 VERIFIED).
- 2026-11-03: T3 done (b7eff67c): all acceptance criteria met. XI
  verified 45/45 IDEM + 45/45 RELATIO = T0; 14x801 verified with frozen
  79e7fad9 checker IDEM, 7 of 23 primes, 3262 s CPU. P2t median 3.875x
  (3 ABBA pairs 12x801, threshold 2.5x). P3 < 2% carried by component
  estimate 0.90%; residual method's noise floor ~3% under load 7-21.
  Next: T4 independent review (Fran's approval).
- 2026-11-03: T4 done (624f407c): independent review approve after
  fixes, no H; 4 M + 12 L folded in. M2: returning rejected candidate
  now DISCORDIA. M1: promotion prefix residues inherited - documented
  (decretum filed). New tests: discors acceptatus, limes in stadio,
  inutilia certificantis, mendax ad limitem; 8x51 cost-rule braid;
  -tractus flag. Plants 11/11 + T1 12/12 + T2 4/4 red. Plan T0-T4
  complete; next per agreed order: parallel points (L3), then 16x801 -
  Fran's call.

## Original (Latin)
titulus: laqueus: terminatio praecox primorum - limes coefficientium 3-5x laxior quam verum (14x801: 662 contra 195 bita)

corpus: Interpolatio uncini primos per limitem a priori numerat (laqueus_pd_fenestra), sed coefficientes veri multo minores sunt: 14 x 801 195/662 bita (23 primi ubi ~7 sufficerent), 11 x 102 16/82, 12 x 101 19/86, 10 x 101 24/85, 9 x 102 17/88 (uncinus_mensura -sectio V). Propositum: primos addere donec restitutio CRT stabilis (primus unus ultra), deinde VERIFICARE polynomium candidatum in punctis fortuitis modulo primi novi contra aestimationem directam (punctum unum ~ 1/276 primi ad 14 x 801; error per probationem <= gradus/p). Certificatio probabilistica (~2^-60 cum III probationibus) pro certificatione per limitem - optio, non ordinarium sine decreto Frani. Lucrum aestimatum: ~2.9x ad 14 x 801, ~2x ad c ~ 100; utraque via (vertex et TL). Ortum: comparatio Reginae 2026-11-02 (worklog laqueus).

## Audit (2026-12-15)
verdict: already done
evidence: the ticket's own notes record plan T0-T4 done (last
  624f407c); lib/interpolatio.c exists; include/laqueus.h declares
  laqueus_uncinus_ex_plexu_verificatum. The decision "Exactum aut
  recusatum; auctoritas effectus PROBATUM aut VERIFICATUM est, et dicit
  utra" (2026-11-03) settles the option question. The next step (L3,
  parallel points) has its own ticket.
suggest: close
