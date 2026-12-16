<!-- issue 00345 | source: tabularium 01M517X4GVDP2D5W1M0VFF141H | written 2026-12-15 -->
# plexus: exact dilatation via the stabilized activation pattern (Hall-Yurttas train-track matrices)

slug: plexus-exact-dilatation-stabilized-pattern
tabularium id: 01M517X4GVDP2D5W1M0VFF141H
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-16   last event: 2026-10-16
tags: plexus, dilatatio, hall-yurttas, entropia
within: "plexus v1: house braid library (words, Artin, Dynnikov, Burau,
  entropy)" (parked work; clausum, closed)
blocked by / blocks / follows / relates to: (none)

## Description
Deferred from plexus T4 (Fran). For a pseudo-Anosov braid the
Dynnikov max/min branch pattern becomes periodic; the composed integer
matrix on that region gives the dilatation exactly as an algebraic
number (radices [the house algebraic-roots library]). This turns
D128's 'measured' entropy class into an exact one.

Ref: Hall & Yurttas, arXiv:1402.4378. D128 Part D reports whether
stabilization happens in the census.

General code: belongs in plexus [the house braid library], not in a
demo.

## Notes
- 2026-10-16: D128 Part D (e17f7f6c) answers the precondition: every
  orbit of B_3 <= 8 and B_4 <= 6 (all loops E_k) settled within 5
  passes; on the tail the network is one integer matrix M per period
  q, built from the forced pattern and checked exactly
  (v_{s+jq} = M^j v_s). The demo's pattern_orbit is the prototype for
  the plexus code. Caveats for the design: (1) q = 2 occurs (384 B_4 E
  braids, mostly those Burau certifies only at a cube root of unity),
  so take M over q passes; (2) M's largest eigenvalue need not be the
  dilatation off the invariant cone - Hall-Yurttas restrict to the
  cone; (3) D128's 'measured' class is already empty (every E
  certified via plexus_burau_radius_maior), so this item is now about
  exact VALUES, not classification. The parent parked item plexus v1
  is closed (T1-T6 done); this wanted item stays open as plexus v2
  material.
- 2026-10-16: From D129 Part C (fc53f746): on each settled tail of a
  growing loop, mu = the largest real root of the tail's minimal
  polynomial (Krylov kernel over the braid's period Q; radices) -
  exact, and = lambda^Q if mu dominates the complex roots (assumed,
  not proved). E.g. phi^2 per pass, phi^4 per two passes on
  [1 2 -3 2]. A route to exact dilatations without train tracks, once
  dominance is certified; 52 reducible E braids (an invariant loop,
  tail polynomial t - 1) show the loop must be chosen among those that
  grow.

## Original (Latin)
titulus: plexus: exact dilatation via the stabilized activation
pattern (Hall-Yurttas train-track matrices)

corpus: Deferred from plexus T4 (Fran). For a pseudo-Anosov braid the
Dynnikov max/min branch pattern becomes periodic; the composed integer
matrix on that region gives the dilatation exactly as an algebraic
number (radices). Turns D128's 'measured' entropy class into exact.
Ref: Hall & Yurttas, arXiv:1402.4378. D128 Part D reports whether
stabilization happens in the census. General code: belongs in plexus,
not a demo.

## Audit (2026-12-15)
verdict: still valid
evidence: include/plexus.h:515-517 still says "Dilatatio exacta
  (matrices viarum, Hall et Yurttas) hic non computatur (consilium:
  dilata)" [exact dilatation is not computed here; deferred]; no
  exact-dilatation function among plexus.h's declarations.
suggest: keep (as plexus v2 material, as its own note says)
