<!-- issue 00332 | source: tabularium 01M4ZVX63JVJ2K2Q9AJFA71WQK | written 2026-12-15 -->
# D127 follow-up: why do small-height point sets lose to generic ones, and why does D94's 2I prefix stand out?

slug: d127-small-height-sets-lose-why
tabularium id: 01M4ZVX63JVJ2K2Q9AJFA71WQK
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-15   last event: 2026-10-15
tags: knotapel, D127, P1
within: knotapel research (region)
blocked by / blocks / follows / relates to:
  - arose from: "knotapel audit P1: group catalogs vs knot-free point
    sets under one exact activation" (wanted; impletum, fulfilled)

## Description
From D127 (P1 done, see ...E72XG3): under one exact activation,
small-height sets (the group catalogs and the height-5/6 spheres
alike) pass robust XOR in far fewer subsets than generic rational
points, and they are dense with exact ties (H6: about 300k of 346,104
subsets tied at N = 7; G: 0).

Two open mechanisms:
1. Which ties bind - sector boundaries cos(m pi/k) against the
   small-height angles, or axis ties against the table? A per-tie-kind
   count would say.
2. D94's first 24 of 2I pass 754 at N = 7, while 20 random 24-subsets
   of 2I pass 51-283 and the braid-correct first 24 pass 257: what
   property of that particular prefix (angle mix, axis spread,
   coincidence structure) carries it?

Neither bears on knots (KC 53.4). Claims KC 47.1.5.2, 19.10.

## Notes
(none)

## Original (Latin)
titulus: D127 follow-up: why do small-height point sets lose to
generic ones, and why does D94's 2I prefix stand out?

corpus: From D127 (P1 done, see …E72XG3): under one exact activation,
small-height sets (the group catalogs and the height-5/6 spheres
alike) pass robust XOR in far fewer subsets than generic rational
points, and they are dense with exact ties (H6: ~300k of 346,104
subsets tied at N = 7; G: 0). Two open mechanisms: (1) which ties
bind — sector boundaries cos(m pi/k) against the small-height angles,
or axis ties against the table; a per-tie-kind count would say; (2)
D94's first 24 of 2I pass 754 at N = 7 while 20 random 24-subsets of
2I pass 51-283 and the braid-correct first 24 pass 257: what property
of that particular prefix (angle mix, axis spread, coincidence
structure) carries it? Neither bears on knots (KC 53.4). Claims KC
47.1.5.2, 19.10.

## Audit (2026-12-15)
verdict: still valid
evidence: knotapel/claims.md 19.10 (line 557) and 47.1.5.2 (line 1012)
  still state the observations without a mechanism. No later demo
  (D128-D137) takes up tie kinds or the 2I prefix: grep for "tie kind"
  and "2I prefix" finds only D119, D127 and claims.md.
suggest: keep
