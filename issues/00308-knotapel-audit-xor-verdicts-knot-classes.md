<!-- issue 00308 | source: tabularium 01M4V05NJMSV565FVD9GS0E97V | written 2026-12-15 -->
# knotapel audit P3: are XOR verdicts constant on knot classes (and is D66's representation the TL one)?

slug: knotapel-audit-xor-verdicts-knot-classes
tabularium id: 01M4V05NJMSV565FVD9GS0E97V
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-13   last event: 2026-10-13
tags: knotapel, audit-proposal
within: knotapel research (a regio [region], no status)

## Description
(Written in English in the original.) Settles KC 47.1.1, 17.6.
Enumerate D66's braid words, group them by closure type (laqueus
[the knot library] Alexander + Jones) and by conjugacy class, and test
whether per-element XOR6 verdicts are constant on knot classes. KR note
40 predicts no (sigma1 and sigma2 are conjugate, same closure,
different axes/cells). Also check whether D66's hand-chosen B3
representation is projectively the Temperley-Lieb one at
A = e^(i5pi/4) (traces against the TL_3 standard module); KR note 34
says this is not established. Size: small. Rank 3 of 11.

## Notes
(none)

## Original (Latin)
titulus: knotapel audit P3: are XOR verdicts constant on knot classes? (and is D66's representation the TL one?)

corpus: Settles KC 47.1.1, 17.6. Enumerate D66's braid words, group them by closure type (laqueus Alexander + Jones) and by conjugacy class, and test whether per-element XOR6 verdicts are constant on knot classes. KR note 40 predicts no (sigma1 and sigma2 are conjugate, same closure, different axes/cells). Also check whether D66's hand-chosen B3 representation is projectively the Temperley-Lieb one at A = e^(i5pi/4) (traces against the TL_3 standard module) - KR note 34 says not established. Size: small. Rank 3 of 11.

## Audit (2026-12-15)
verdict: still valid
evidence: knotapel/claims.md still marks 53.6 'Proposed audit P3 ...
  [open]' and 47.1.1's line 'Proposed audit P3 ... KR 40 predicts no.
  [open]'. One detail has moved: the claims table now says P3 settles
  '47.1.1, 53.4', where the ticket says '47.1.1, 17.6'. No demo after
  D127 takes it up (D136 computes brackets of large braid closures
  through TL modules, a different question). Read at dd41b2c2e.
suggest: keep (correct the settled addresses to KC 47.1.1, 53.4)
