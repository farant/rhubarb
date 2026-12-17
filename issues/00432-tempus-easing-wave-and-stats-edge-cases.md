<!-- issue 00432 | source: tabularium 01M5AJV43VMZ58Y10618J4WS0F | written 2026-12-15 -->
# tempus: four medium and four low-severity findings, thirteen proposed tests (library audit of 2026-10-18)

slug: tempus-easing-wave-and-stats-edge-cases
tabularium id: 01M5AJV43VMZ58Y10618J4WS0F
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, tempus, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
tempus is the house time, frame-clock and animation-helper library.

Medium-severity findings (4):

- elastrum_ad [spring toward a target]: reproduced: x=-3.97e33 at dt
  0.25; inf then NaN at dt 0.5; x=-9.19e10 in the overdamped case,
  where the velocity factor 1 - damnum*dt [1 - damping*dt] = -2. At 60
  fps it behaves (max 1.146). Explicit Eule[r; the text breaks off
  here in the original] (lib/tempus.c:577-580)
- unda_triangulus / unda_dens_serrae / unda_quadratus [triangle /
  sawtooth / square wave]: reproduced: tri=-2, saw=-1.5, sq=+1;
  tri(-0.75)=-4, saw(-0.75)=-2.5; f=-1 gives tri=-2. The output leaves
  [-A,A], and sq stays +A for all negative [breaks off]
  (lib/tempus.c:692, 709, 718)
- oscillare [oscillate]: reproduced: -0.5, -1.5. oscillare(0.5,-1) =
  -2.5 and oscillare(1,0) = NaN (fmod by 0). (lib/tempus.c:787)
- tempus_quadrum (statisticae) [per-frame tick, statistics]:
  reproduced: delta==0 in 12693/20000 tries, and each such try has
  media [mean] = inf. Lines 117-118 guard numerus > 0 but not summa
  [sum] > 0; lines 119-121 do guard delta > 0. (lib/tempus.c:117-118)

Low-severity findings (4):

- interpolare [interpolate]: reproduced: 0, 0.0999999046, 0. The a +
  (b-a)*t form loses b at t=1. t=0 gives a exactly. (lib/tempus.c:594)
- gradus_lenis [smoothstep]: reproduced: NaN. 0/0 in the ratio, and
  cohibere [clamp] lets NaN through (its comparisons are false).
  (lib/tempus.c:628)
- animare_ad [animate toward]: reproduced: -10 after 5 steps (it moves
  away from the target without bound), and -0.1 for a negative delta.
  A negative gradus [step] can never pass |diff| <= gradus, and the
  step sign flips. (lib/tempus.c:550-558)
- tempus_creare [create]: reproduced: prints 'ALLOCATIO PISCINAE
  FRACTA: certa (indigentia 56)' [pool allocation failed: fixed
  (shortfall 56)] and the child exits with status 1. piscina.h
  documents piscina_allocare as 'fatalis si fallit' [fatal if it
  fails], so the NIHIL branch [breaks off] (lib/tempus.c:235-239)

Proposed tests [probationes propositae] (13; cases that behave
correctly but are not tested):

- (whole suite) probationes/probatio_tempus.c: a headless credo v2
  [the house test framework] suite
- lenire_* [easing functions] (all 22): endpoints t=0 and t=1 exact
- lenire_*_ingressus_egressus [ease in-out]: continuity at 0.5 and
  symmetry io(t)+io(1-t)=1, out(t)=1-in(1-t)
- tempus_quadrum / tempus_obtinere_statisticas [get statistics]: more
  than CXX [120] frames (ring wrap)
- tempus_obtinere_statisticas: stats before any frame
- tempus_initiare [initialize]: re-init after
  tempus_ponere_quadra_destinata [set target frame rate]
- tempus_exspectare_quadrum [wait for frame]: rate 0, negative, NaN,
  +inf, a frame that already overran; 60 fps waits about 1/60
- tempus_restituere [reset]: the global clock passed in (aliasing)
- tempus_actualizare [update]: sum of deltas == tempus_totale [total
  time]; the accumulator is never written
- unda_tumultus [noise wave]: determinism, range [-1,1), NaN/inf/huge
  t
- cohibere / remappare [clamp / remap]: NaN passthrough, inverted
  range, degenerate source range
- interpolare_colorem [interpolate colour]: truncation vs rounding
  inside [0,1]
- animare_ad / elastrum_ad: a large step clamps to the target;
  velocitas NIHIL [null velocity]; dt=0 is a no-op

Probes [sondae]: build/sonda/tempus_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: tempus: 4 media, 4 humilia, 13 probationes propositae (audit 2026-10-18)

corpus:
MEDIA (4):
- elastrum_ad: Reproduced: x=-3.97e33 at dt 0.25; inf then NaN at dt 0.5; x=-9.19e10 in the overdamped case, where the velocity factor 1 - damnum*dt = -2. At 60 fps it behaves (max 1.146). Explicit Eule (lib/tempus.c:577-580)
- unda_triangulus / unda_dens_serrae / unda_quadratus: Reproduced: tri=-2, saw=-1.5, sq=+1; tri(-0.75)=-4, saw(-0.75)=-2.5; f=-1 gives tri=-2. The output leaves [-A,A], and sq stays +A for all negative  (lib/tempus.c:692, 709, 718)
- oscillare: Reproduced: -0.5, -1.5. oscillare(0.5,-1) = -2.5 and oscillare(1,0) = NaN (fmod by 0). (lib/tempus.c:787)
- tempus_quadrum (statisticae): Reproduced: delta==0 in 12693/20000 tries, and each such try has media = inf. Line 117-118 guards numerus > 0 but not summa > 0; line 119-121 does guard delta > 0. (lib/tempus.c:117-118)

HUMILIA (4):
- interpolare: Reproduced: 0, 0.0999999046, 0. The a + (b-a)*t form loses b at t=1. t=0 gives a exactly. (lib/tempus.c:594)
- gradus_lenis: Reproduced: NaN. 0/0 in the ratio, and cohibere lets NaN through (its comparisons are false). (lib/tempus.c:628)
- animare_ad: Reproduced: -10 after 5 steps (it moves away from the target without bound), and -0.1 for a negative delta. A negative gradus can never pass |diff| <= gradus, and the step sign flips. (lib/tempus.c:550-558)
- tempus_creare: Reproduced: prints 'ALLOCATIO PISCINAE FRACTA: certa (indigentia 56)' and the child exits with status 1. piscina.h documents piscina_allocare as 'fatalis si fallit', so the NIHIL branch (lib/tempus.c:235-239)

PROBATIONES PROPOSITAE (13; casus recte se gerentes sed non probati):
- (whole suite) probationes/probatio_tempus.c - headless credo v2 suite
- lenire_* (all 22) - endpoints t=0 and t=1 exact
- lenire_*_ingressus_egressus - continuity at 0.5 and symmetry io(t)+io(1-t)=1, out(t)=1-in(1-t)
- tempus_quadrum / tempus_obtinere_statisticas - more than CXX frames (ring wrap)
- tempus_obtinere_statisticas - stats before any frame
- tempus_initiare - re-init after tempus_ponere_quadra_destinata
- tempus_exspectare_quadrum - rate 0, negative, NaN, +inf, frame already overran; 60 fps waits about 1/60
- tempus_restituere - global clock passed in (aliasing)
- tempus_actualizare - sum of deltas == tempus_totale; accumulator never written
- unda_tumultus - determinism, range [-1,1), NaN/inf/huge t
- cohibere / remappare - NaN passthrough, inverted range, degenerate source range
- interpolare_colorem - truncation vs rounding inside [0,1]
- animare_ad / elastrum_ad - large step clamps to target; velocitas NIHIL; dt=0 no-op

Sondae: build/sonda/tempus_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/tempus.c:577-580 elastrum_ad is still explicit Euler
  (`*velocitas * (1.0f - damnum * delta_tempus) + vis *
  delta_tempus`); lines 692, 709, 718 still use fmod(t * frequentia,
  1.0), which is negative for negative t; line 787 still fmod(t,
  longitudo * 2.0); lines 117-118 still divide numerus by summa with
  only numerus > 0 guarded; line 594 interpolare is still a + (b-a)*t.
  gradus_lenis, animare_ad and tempus_creare not checked. Probes not
  re-run.
suggest: keep
