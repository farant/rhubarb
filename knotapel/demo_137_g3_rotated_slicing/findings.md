# Demo 137: Rotated Slicing against Plain Slicing and the Best Tree (the G3 Verdict) — Findings

Plan: `plan.md` (v3, 2026-11-06, after two DESIGN REVIEWS before any
data, consiliarius-d137; conventions C1–C21 registered before each
task's data, by the plan's dated sections: git shows the plan, the
predictions and the verdict rule in 7638de70a before T0's data, but
C1–C11 were committed together with the T1 and T2 outputs and C12–C21
together with the T3 output). Reviewed after the data: `## Review (T5)`
below. Context:
project-specs/crossings-contraction-counting-brainstorm.md §1 (definition
of success, third clause), §8 phase 3 (last box), §11 "One gadget and one
level" items 1–5, §12.1.3. Precedent: D135 (the exact singlet
eigenvalues used here).

G3 asks whether a crossing decomposition in the style of ANT buys
anything on a network that can actually be run. A crossing pair (one
TL–BR edge with one TR–BL edge of a 2 × 2 quadrant split) can be sliced
plainly, 4 slices per pair, or in ANT's rotated singlet basis, where
most terms cancel and fewer slices survive. The price is that some
surviving slices are *joins*: they reconnect the quadrants instead of
deleting the two edges. The demo counts exact multiplications for
rotated slicing, plain slicing and the best single contraction tree, on
a registered grid of 3,600 tiny networks with provably optimal trees
(2,759 of them distinct) and on 99 instances of four families.

**Verdict (G3, in the scope below): NEGATIVE.** No search network and no
family instance meets the registered POSITIVE test, and no family
instance is unresolved. With optimal trees the largest gain of any
rotated scheme over the best tree on the registered grid is 0.671 bits,
against a registered bar of 1 bit.

**The exception, which the verdict rule registered in advance (P7):**
rotation does strictly beat the optimal tree on 32 of the 3,600 search
networks. On every one the cheapest scheme is the same move, one
crossing pair replaced by its two uncrossed reconnections, and that
move gains strictly less than 1 bit on any network (proved in the
review). So "the optimal tree is never beaten" is false at these sizes,
and "never beaten by a bit" is what was measured. The wins sit at the
grid's largest side bundles, so 0.671 is the grid's maximum and not a
bound: the reviewer's unregistered runs with larger bundles found wins
on 191 of 1,000 networks, up to 0.808 bits, none at 1 bit.

**Scope (the verdict covers only this).** One level, g = 2 (one
rectangle), singlet pieces, dense binary tensors, rotated basis states
enumerated as slices, cost = exact multiplications with unlimited
memory. Not covered: g ≥ 3 grids, recursion, brute-forced groups (ANT's
own mechanism, where a join is a free equality constraint), the
sector-sparse tensors of §4.7, and nesting the decomposition inside a
tree.

## Result

1. **With optimal trees, no rotated scheme beats the best tree by one
   bit** [checked: exhaustive within each network, independent oracle].
   3,600 grid entries of at most 12 tensors, λ = 2 … 6 crossing pairs,
   34,560 pairings (2,759 distinct networks: with one tensor per
   quadrant the generator has nothing to draw, so those 900 entries are
   75 networks counted 12 times each; counts below are grid entries); every contraction costed by an exact subset dynamic
   programme (M0opt), every subset of rotated pairs in the halves form
   (M2), every kept / plain / rotated assignment in the whole form
   (M2w), every h. 0 networks have min(M2, M2w) ≤ M0opt − 1 bit (P6).
   Mean margin over the grid: 0.0016 bits.
2. **One rotated pair can beat the optimal tree, by less than a bit**
   [checked; refutes the "forced" conjecture at these sizes]. On 32
   networks (0.9%) min(M2, M2w) < M0opt on the exact integers. Largest
   margin 0.671 bits: network 2879 (3 tensors per quadrant, λ = 4, side
   bundles 4 and 4, correlated endpoints), M0opt 501,540 against
   314,952 multiplications.
   - Every win is the whole form with exactly one pair rotated, every
     other pair kept, none plain, h = 0. At one rotated pair and h = 0
     two slices survive: the network with the pair's edges reconnected
     as x–u and y–v, and the one reconnected as x–y and u–v. The two
     reconnected networks together cost less than the best tree of the
     crossed one.
   - This move gains strictly less than 1 bit against an optimal tree,
     on any network [proved, T5 review]: deleting the pair's two edges
     gives a network D with opt(N) ≤ 4·opt(D), and each reconnection
     costs more than opt(D), so the two together cost more than
     opt(N) / 2. That is why no win reaches the POSITIVE line. For two
     or more rotated pairs the same argument gives only Δ_s(r) > 1 bit,
     so there the bar is held by the search alone.
   - The halves form never beats the tree (0 networks; an observation,
     no proof). The "one pair, rest kept, h = 0" description is of the
     cheapest scheme on each network (37 minimisers, five ties). In all
     57 schemes are below the tree on the 32 networks: 50 of that kind,
     6 that also slice one pair plainly, 1 that rotates two pairs
     (network 2877, 0.064 bits).
   - Where the wins are: none with one tensor per quadrant (0 of 900
     entries, 75 distinct networks);
     15 of 900 at two; 17 of 1,800 at three. By λ = 2 … 6: 6, 11, 9, 1,
     5. 22 of 32 at the largest side bundles (4, 4) and none with a
     bundle of 0. 24 with correlated endpoints, 8 with uniform. The
     grid does not bracket the effect: where bundles are large and
     aligned with the pairs wins are regular (7 of the 30 entries at
     two tensors per quadrant, bundles (4, 4), correlated endpoints).
   - Margins: 11 at most 0.1 bit, 14 in (0.1, 0.25], 6 in (0.25, 0.5],
     1 in (0.5, 1).
3. **The floor holds on every search network** [checked; a theorem for
   optimal trees, so an implementation check]. Rotated slicing costs at
   least plain slicing of the same scheme minus Δ_s(λ) bits (1.00,
   1.19, 1.68, 1.68, 2.27, 2.27 at λ = 1 … 6; 3.35 at 10; 8.59 at 32),
   and plain slicing never costs less than its own tree. 3,600 of
   3,600 (P3). With optimal trees, slicing a join into two fixings
   never wins (a join at most doubles each step, which is what slicing
   it costs).
4. **All 99 family instances are NEGATIVE; none is UNRESOLVED**
   [measured; trees by the library's order search, so heuristic]. On
   the 69 instances where M2 and M2w were computed (M2 exactly; M2w
   exhaustively on 49 and by the greedy on 20: A at m = 7 … 12 and two
   R3 instances at λ = 7), no rotated scheme as costed is below
   min(M0\*, M1, M1w) at all (difference never above 0.000), so the
   POSITIVE line (below by τ ≥ 1 bit) is missed by at least 1 bit
   everywhere. The other 30 are floor-decided. Three limits on what
   this says (T5 review M1–M3):
   - *The floor test covers only schemes that slice every pair.* A
     scheme that keeps some pairs, the only kind that won in the
     search, is not bounded by M1 − Δ_s or M1w − Δ_s, and none was
     computed on the 30 floor-decided instances at T3. The reviewer ran
     the greedy from "every pair kept" on all 30 (scratch copy, review
     data): it ends at most 0.42 bits below M0\* (B 24 s0) and stays
     at least 0.63 bits short of the POSITIVE line. So the 30 remain
     NEGATIVE with those schemes computed.
   - *Unequal effort.* M0\* is the best of 4,000 order attempts; every
     slice network was ordered with 16 (C13). "Not below M0\*" is true
     of the schemes as costed. With 1,000 attempts × 4 on the slice
     networks too (review data, 18 instances), R3 160 s0 has one plain
     pair at 31.87 and one rotated pair at 32.28 against M0\* 32.68. A
     plain-sliced scheme below the tree is impossible for an optimal
     tree, so this measures M0\*'s own distance from optimal (at least
     0.81 bits there). The other 17 are within 0.06 bits or above.
   - *On 29 instances the POSITIVE test could not have been met by a
     true gain.* A scheme with r rotated pairs gains at most Δ_s(r) on
     an optimal tree, and τ ≥ Δ_s(λ) on R3 at n = 60, 100, 160 (9
     instances), on C at m = 12 … 32 (12), and λ = 1 on 8 R3 instances.
     There NEGATIVE says only that order noise did not fake a win. This
     is why the search carries the verdict.

   Family A has no random structure: its three seeds are one network
   (only the executed values differ), so its 33 instances are 11 sizes
   and the 99 instances are 77 distinct networks.

   | family | instances | decided by the floor | by exact M2 / M2w | positive | unresolved |
   | --- | ---: | ---: | ---: | ---: | ---: |
   | A: four dense quadrant tensors, m = 2 … 12 | 33 | 0 | 33 | 0 | 0 |
   | B: paths with aligned sides, m = 2 … 32 | 21 | 15 (m ≥ 8) | 6 (m = 2, 3) | 0 | 0 |
   | C: paths with random sides, m = 2 … 32 | 21 | 15 (m ≥ 8) | 6 (m = 2, 3) | 0 | 0 |
   | R3: independent sets on random cubic graphs, n = 16 … 160 | 24 | 0 | 24 | 0 | 0 |

5. **The two mechanisms split the families as the design review said,
   with one correction** [measured]. Log₂ multiplications; ranges over
   the three seeds.

   | instance | λ | M0\* (best tree) | M1 (plain, halves) | M1w (plain, whole) | best sliced or rotated | smallest join price / threshold α\* |
   | --- | ---: | ---: | ---: | ---: | ---: | --- |
   | A, m = 2 | 2 | 11.04 | 11.17 | 11.17 | 11.04 (nothing sliced) | 1.92 / 1.74 |
   | A, m = 6 | 6 | 31.00 | 31.01 | 31.01 | 31.00 (nothing sliced) | 2.00 / 1.43 |
   | A, m = 12 | 12 | 61.00 | 61.00 | 61.00 | 61.00 (nothing sliced) | 2.00 / 1.37 |
   | B, m = 3 | 3 | 11.97–13.53 | 18.71 | 16.02 | = M0\* (nothing sliced) | 1.11–1.24 / 1.60 |
   | B, m = 16 | 16 | 25.77–30.63 | 73.87 | 45.43 | floor: ≥ 40.6 | 1.04 / 1.35 |
   | B, m = 32 | 32 | 38.71–48.32 | 138.94 | 79.51 | floor: ≥ 70.9 | 1.02 / 1.31 |
   | C, m = 3 | 3 | 12.22–13.14 | 18.71–18.92 | 16.07–16.70 | = M0\* (nothing sliced) | 1.19–1.36 / 1.60 |
   | C, m = 16 | 16 | 42.74–45.06 | 75.83–76.23 | 61.03–64.12 | floor: ≥ 56.2 | 1.11–1.20 / 1.35 |
   | C, m = 32 | 32 | 82.17–88.17 | 144.60–145.61 | 121.25–128.01 | floor: ≥ 112.7 | 1.09–1.22 / 1.31 |
   | R3, n = 40 | 1–3 | 11.79–13.04 | 17.76–21.17 | 13.74–17.34 | 12.26–13.31 | 1.18–1.22 / 1.60–2.00 |
   | R3, n = 160 | 6–7 | 32.68–35.18 | 43.74–50.62 | 38.48–44.35 | 34.84–36.49 | 1.03–1.15 / 1.43–1.45 |

   ("floor: ≥" is min(M1, M1w) − Δ_s(λ), the least any scheme that
   slices every pair can cost; a scheme that keeps pairs can be below
   it, as on R3 160 s0: M1w − Δ_s 35.65, greedy M2w 34.84. On R3 at
   n = 160 two of the three "best" schemes rotate nothing. The full
   lines are in `t3_output.txt`.)

   - **A is join-decided.** Dense quadrants make every join cost
     exactly a factor 2 in each half, above the threshold at every m.
     Rotating every pair costs 0.21 bits more than plain slicing at
     m = 2, rising to 4.99 at m = 12. Plain slicing of the cut equals
     the tree to within 0.13 bit, so there is nothing to gain and the
     join price takes it away.
   - **B and C are gap-decided for schemes that slice every pair.** A
     good tree never pays the whole cut: plain slicing is 7–46 bits
     (M1w) above the tree from m = 8, far more than Δ_s can give back.
     Join prices there are mixed, not cheap: the registered label takes
     the smallest of six prices (1.02–1.36, below the threshold on all
     42 instances), but the largest of the six is 1.34–2.20, at or
     above the threshold on 37 of 42, and a rotated scheme slices rows
     and columns, so it pays the dear groups too (T5 review M5). So the
     gap alone suffices from m = 8; that the join price would not also
     have ruled rotation out is not shown. For schemes that keep pairs
     neither mechanism applies (Result 4, first limit).
   - **R3 has too few crossing pairs for either mechanism to bite**
     (λ = 1 … 7), so every instance needed the computation. No rotated
     or sliced scheme as costed (16 attempts) is below M0\* (4,000) on
     any of the 24; at equal effort one instance has (Result 4, second
     limit).
6. **The literal clause of §1 is positive, against a weak baseline**
   [measured]. "Rotating some pairs beats plain slicing of the same
   cut" is true often: in the search on 840 grid entries in the halves
   form (largest gap 0.828 bits) and on 2,549 in the whole form with no
   pair kept (largest 1.280); in the families on 24 of 33 A instances
   at the printed precision (0.082 bits at m = 2, shrinking below 0.001
   by m = 10), on all 12 small B and C instances (up to 0.795) and on 7
   of 24 R3 instances (up to 0.686). (A's 24 of 33 are 8 of 11 sizes.)
   None of it is a gain over the
   tree: with no memory cap the best plain slicing slices nothing, and
   plain slicing of the cut sits on average 3.96 bits (M1) and 3.29
   bits (M1w) above the optimal tree in the search.
7. **What slicing does buy is memory** [measured; descriptive]. On A
   the slices are single tensors or 2^(2m) elements against 2^(4m) for
   the tree; on R3 at n = 160 the largest intermediate drops from
   2^25–2^27 (M0\*) to 2^9–2^10 (M1). The verdict's measure is
   multiplications with unlimited memory, so this does not enter it.
8. **The library's default order search is weak on the larger cubic
   graphs** [observed]. Against M0 (16 attempts, the default) a sliced
   scheme is cheaper on 8 R3 instances (n ≥ 60), by up to 3.13 bits
   (n = 160, seed 1: plainly slicing four pairs, 36.49 against 39.62).
   M0\* (1,000 attempts over 4 seeds) is 0.7–3.0 bits below every one
   of them as costed with 16 attempts; ordered with the same effort,
   the sliced schemes come back to within order noise of M0\* and on
   one instance below it (Result 4, second limit). Four of the eight
   are again "one pair rotated, the rest kept"; the other four slice
   pairs plainly and rotate none. The clearest single case: on R3 160
   s1 one rotated pair is 2.02 bits below M0, twice what the theorem
   of Result 2 allows against an optimal tree, so M0 is at least 1.02
   bits from optimal there. So on a
   network whose tree is only heuristically ordered, a sliced scheme
   coming out cheaper is first of all evidence about the order search.
   In the search grid the same default equals the optimal tree on 1,119
   of 3,600 networks and is at most 1.58 bits above it on the rest.
9. **OPTIMUS compared saturated costs above 2^64** [found at T0, fixed
   in the library]. When every candidate order cost at least 2^64 − 1
   it kept the first, not the cheapest (family C at m = 24, 32: up to
   41.83 bits). Fixed in contractio T5c; the T0 rerun differs in that
   one line.

## Registered predictions

| | Prediction | Verdict |
| --- | --- | --- |
| P1 | every executed method value equals the reference mod two primes | HOLDS (1,570 on 20 gadgets at T1; 504 on 36 family instances at T3, 432 of them distinct: there the greedy M2w is "every pair kept", a repeat of the tree; 0 red) |
| P2 | multiplications counted by a counting ring on independently built slices = the aggregated cost; closed-form slice totals | HOLDS (1,570 + 504, 0 red; 212,988 shape counts and 204 totals, λ ≤ 12) |
| P3 | floor (A3) and "slicing never beats its tree" (A3b) on every search network | HOLDS (3,600 of 3,600) |
| P4 | family A: every pair rotated costs more than M1, so no R ≠ ∅ beats R = ∅; and \|M1 − M0\| < 0.1 bit | **FAILS AS STATED.** The main inequality holds at every m (0.21 … 4.99 bits). \|M1 − M0\| = 0.126 at m = 2 (then 0.076, 0.042, …). The "so" is false: one rotated pair beats M1 at every m, by 0.082 bits at m = 2 down to under 0.001 from m = 10; it never beats M0 |
| P5 | B, C, R3: every instance floor-decided | **FAILS AS STATED.** B 15 of 21, C 15 of 21, R3 0 of 24. The 36 others were decided by exact M2 / M2w, all negative |
| P6 | no search network with min(M2, M2w) ≤ M0opt − 1 bit | HOLDS (0 of 3,600) |
| P7 | reported, not predicted: the margin distribution and every strict win | 32 strict wins, largest 0.671 bits (Result 2) |

P4 fails on a tolerance and a side clause. P5 fails in substance: the
floor decides 30 of 66 instances and no R3 instance, and only for
schemes that slice every pair. Neither failure moves an instance out
of NEGATIVE. P4's side claim confused "rotating every pair" with
"rotating some pair": the second review's M1 restated P4 around the
first and the "so" survived. P5 assumed the plain-slicing gap would
exceed τ + 3 + Δ_s everywhere outside A; it does not where the network
is small (B, C at m = 2, 3: M1w is 1.7–4.5 bits above M0\*) or where λ
is small (all of R3: M1w is 1.0–9.2 bits above M0\*, the test asks for
4–10.7 plus Δ_s).

**The verdict rule, applied as registered.**

- Search: POSITIVE needs 2·min(M2, M2w) ≤ min(M0opt, M1, M1w) on the
  exact integers. Met on 0 networks.
- Families: POSITIVE needs an exact min(M2, M2w) ≤ min(M0\*, M1, M1w) −
  τ on at least 2 of 3 seeds at a size. Met on 0 instances, so on no
  size.
- UNRESOLVED (λ > 14, not floor-decided, bound not below the line): no
  instance. Every instance with λ > 14 is floor-decided.
- Hence NEGATIVE, by mechanism: A by exact M2 and exhaustive or greedy
  M2w (and join-decided), B and C by the floor from m = 8 (schemes that
  slice every pair; schemes that keep pairs by the review's greedy,
  Result 4) and by exact M2 / M2w below, R3 by exact M2 and exhaustive
  or greedy M2w.
- Literal clause, reported separately: Result 6.

## What was seen before each registration

- Before the plan: §11 item 5's cost-model table (a different, lost
  implementation); the design reviews' algebra and tables (Δ_s, α\*,
  the slicing identity on random gadgets at λ ≤ 3, R3 λ counts on the
  reviewer's own synthetic graphs). No M0, M1 or M2 of a registered
  network.
- T0: sizes, M0, M0\* and the spread only. One disclosure: a first
  families run with the saturated OPTIMUS choice was seen (M0, M0\*,
  spread only). τ was changed from per family to per size by Fran
  before any slicing cost existed.
- T1: gadgets and shadow networks only (not registered data); for
  shadow networks seconds and pass/fail only.
- T2 conventions (C7–C11) before any M2 or M2w of a search network.
- T3 conventions (C12–C21) after T2's result was known, before any
  family slicing cost. The code ran once on the registered instances,
  then once more for the record after a self-check was added; no number
  changed.

## Checks

| check | size | red |
| --- | --- | --- |
| A2: per-shape counts against all 4^λ tuples, λ = 1 … 12 | 212,988 counts, 204 totals | 0 |
| subset DP against every pairwise tree, 3–6 tensors | 400 networks | 0 |
| DP ≤ OPTIMUS on the search networks | 3,600 | 0 |
| P1 / P2 on gadgets (260,256 slice networks executed) | 1,570 each | 0 |
| independent oracle on the T1 dump | 1,223 checks, 68 blocks | 0 |
| P3 on the search (floor, containment, joins never sliced) | 3,600 | 0 |
| independent oracle on the 32 wins and 60 sample networks | 1,540 checks, 92 blocks (1,459, then the 81 skipped) | 0 |
| T2 headline counts recounted from the records by a separate script | all | 0 |
| T3 base costs and τ reprint T0 | 99 instances | 0 |
| P1 / P2 on executed family instances | 504 each, 36 instances | 0 |
| enumeration = sweep (reference values) | 30 instances | 0 |
| T3 classification recounted from the output by a separate script | 99 instances | 0 |
| single-process run = the run split by family | every line | 0 |

The oracle (`oracle_d137.py`) was written by a separate agent from the
plan alone, told not to read `main.c`. It recomputes brute-force
values, the slicing identity in exact arithmetic for every h, M0opt,
M1, M1w, M2, M2w, and M2 / M2w with every pair rotated at each h. It
skipped 81 checks on nine 12-tensor λ = 6 blocks under its own work
budget; those nine were rerun with the budget raised from a wrapper
(the oracle file untouched): 189 checks, 0 mismatches. Of those 189,
108 repeat checks of the first run, so the block set has 1,540
distinct checks. A second oracle, the T5 reviewer's own, is under
Review.

One bug was found by a check rather than by a result: a cache of the
join-free whole networks keyed by the kept set, shared across the
pairings of a network (which edges a kept pair keeps depends on the
pairing). The join check went red on 5 of 30 shadow networks at T1,
before any registered network was costed. The cache is gone and the
multi-pairing path has its own fixtures.

## Plants (each on a copy of `main.c`, the tree file untouched)

T1, ten: eigenvalue sign in μ′ (P1 red, 840 of 1,570); top Z not
negated (P1, 646); |01⟩ / |10⟩ not swapped (P1, 646); dropped join index
(P2, 774; oracle, 154); join realised as a tensor node (P2, every
gadget); miscounted shape (A2, 106,314 counts; P2; oracle); DP step
exponent wrong (DP against all trees, 389 of 400); join slicing costed
4× per side (P2, 122; not the oracle, since the DP never slices);
search path ignores the pairing (fixtures); kept pair's edges deleted
(P2, 302).

T3, seven: sweep reads a wrong entry (reference disagreement, 6 of 6 B
instances); enumeration with a reversed leg order (P1, 84 of 84); exact
M2 with plain pairs counted 2× (refusal: M1 from the tables differs);
greedy M2w with plain pairs counted 2× (refusal: greedy below the
exhaustive minimum); M1 rows-cut exponent short (refusal); whole-network
memo ignores rows / columns (refusal); survivor total drops 3^d
(refusal: total differs from the shape counts).

A first version of the sweep plant (flip the last leg's value) survived,
correctly: in B every tensor's last leg is a diagonal that is also last
at its other end, so the flip cancels. It was replaced by a corruption
that cannot cancel.

## Not covered

- Everything outside the scope sentence: finer grids, recursion,
  brute-forced groups, sector-sparse tensors, a decomposition nested
  inside a tree. The verdict says nothing about them. In particular it
  does not test ANT's own mechanism, where a join costs nothing.
- **Pairings at λ = 5, 6:** 8 of 120 and 8 of 720 per network (index
  order plus 7 seeded). A network there may have a better pairing that
  was not tried. Any win is still capped by Δ_s(λ) ≤ 2.27 bits, and all
  pairings were tried at λ ≤ 4, where 26 of the 32 wins are. The
  reviewer ran the single rotation over all λ² edge combinations on
  all 1,440 networks there: nothing new wins and no win improves. What
  stays open is schemes with two or more rotated pairs under untried
  pairings.
- **The grid's edge.** The wins grow with the side bundles and the
  largest registered bundle is 4. Larger bundles were tried only in the
  review (one stream, index pairing, not registered): up to 0.808 bits
  at bundles of 12, four cheapest schemes rotating two pairs.
- **A memory-matched baseline.** The design review's M1p (plain
  slicing chosen to fit the same memory) was dropped. So rotated
  against plain slicing under a memory cap, the only setting where
  either is used, was not measured; Result 6 compares against plain
  slicing of the whole cut only.
- **Schemes that keep pairs on the 30 floor-decided instances** were
  not computed by the registered code (review data only, Result 4).
- **Equal order effort.** The registered comparison gives the tree
  4,000 attempts and each slice network 16 (Result 4).
- **Networks of more than 12 tensors with optimal trees.** The subset
  DP stops there. Above it every tree is heuristic, and Result 8 shows
  what that can do.
- **Family costs were not rerun by an independent oracle** (the Python
  oracle is too slow at these sizes; the reviewer reran `main.c`'s own
  code, 517 of 517 cost lines identical, which would share an error in
  the order evaluation). The links are P1 / P2 on the 36 executed
  instances (no family execution has rotated and kept pairs together;
  T1's gadgets and the review's 599 executions do), the refusals listed
  under Plants, and the recount. The all-join bounds are checked only through the survivor
  totals; they were never needed to decide an instance.
- **M2w in the families is greedy above λ = 6** (exhaustive at λ ≤ 6,
  where it is below the greedy on 2 instances). At λ = 7 (two R3
  instances at n = 160) a better assignment may exist; it would have to
  gain more than 2.16 and 1.04 bits to reach M0\*, and τ = 7.73 more to
  count.
- **Join prices under OPTIMUS are not clean.** With optimal trees a
  join costs between 1 and 2 per index. Measured with heuristic orders
  the whole-network price on R3 ranges from 0.91 to 3.39; the label
  "join-decided" is descriptive only, as registered.
- One A3 violation under OPTIMUS (R3 n = 160, seed 1), counted as a
  heuristic-order finding as registered, not as a failure of the floor.
- Timings are not results here; nothing was measured in seconds beyond
  budgets.

## Run

- T0: no `D137_PARS`, under `tools/custos.sh`; 10 min, peak 17 MB →
  `t0_output.txt`.
- T1: `D137_PARS=t1`, about 20 s → `t1_output.txt`.
- T2: three detached workers (`D137_PARS=t2`, `D137_T2_PARS="w 3"`,
  `D137_T2_ACTA=…`), 20 min each, 61 core-minutes against a 4 h
  budget; the report printed from the records → `t2_acta.txt` (3,600
  records), `t2_output.txt`. Oracle: `D137_ORACULUM=path`, then
  `oracle_d137.py`.
- T3: `D137_PARS=t3`, one process, about 20 min → `t3_output.txt`.
  `D137_T3_FAM=A|B|C|R3` runs one family.
- Scratch (plant scripts and logs, recount scripts, worker launchers):
  `build/d137_t1/`, `build/d137_t2/`, `build/d137_t3/`, not committed.
- T1 and T2 were committed in 54980ed0d; T3 and this file in
  c2afc8162; the review fixes and the frozen copy follow.

Frozen copy: `demo-snapshot.c` (`knotapel/archive.sh`, default mode =
T0; 24 library files; live build and snapshot gave byte-identical
output, 194 lines).

## Claim

`knotapel/claims.md` KC 62 (Part XII), split by strength as the
reviewer proposed: 62.1 the grid negative `[exact-search]`, 62.2 the 32
wins `[exact]`, 62.2.1 the one-pair bound `[proved]`, 62.3 the families
`[exact-search]` with their limits.

## Review (T5, 2026-11-30, recensor-d137)

Report: `consilium/recensio_d137.md`. Not building in the live tree
(scratch copies in `build/d137_t5/`); the existing oracle
`oracle_d137.py` neither read nor run.

**No H: the registered NEGATIVE, none UNRESOLVED, and every headline
number stand.** Own oracle (Python standard library, written from the
plan's definitions and C1–C3 before reading `main.c`'s cost code): own
subset dynamic programme, survivors by direct enumeration of the 4^r
tuples, M1, M1w, M2 and M2w over every assignment and h, and a
contraction engine that runs the networks on random tensors mod
2^31 − 1 and counts one multiplication per inner step.

| check | agreed |
| --- | --- |
| T2 report regenerated from a copy of the records | 731 of 731 lines |
| recount of `t2_acta.txt`: wins, POSITIVE test, bins, by q / λ / bundle / c / p, literal-clause counts and gaps, means, pairings, minimiser structure | every figure |
| P3's inequalities from the recorded integers | 3,600 of 3,600 |
| oracle costs on the 92 dumped blocks | 1,540 of 1,540 |
| whole grid at one and two tensors per quadrant, every registered pairing: all six cost fields | 10,800 of 10,800 |
| whole grid at three tensors per quadrant: M0opt, M1, M1w | 5,400 of 5,400 |
| one pair rotated at h = 0, the rest kept, all λ² edge combinations, all 3,600 networks | wins = the 32 recorded, same costs; no win on the other 3,568 |
| sliced sum = network value, and counted multiplications = oracle formula = `main.c`'s number | 599 of 599 configurations (10,945 slice networks), including all 32 wins and network 2879 in full |
| N_min(λ) and Δ_s, λ = 1 … 7, by enumeration | 7 of 7 |
| own parser of `t3_output.txt`: classes, floor test, P1 / P2 / P4 / P5 counts | 99 of 99 |
| T0 against T3: T, E, λ, M0, M0\*, τ | 99 of 99 |
| T3 rerun in scratch (executions skipped): cost lines | 517 of 517 |

Code review of the T2 and T3 paths: no bug that changes a reported
number. P1 is independent of the cost code; P2 shares `mu_of`,
`is_fixing` and the order call with it, so it cannot see a convention
error common to both (the reviewer's executed counts share none of it).

New in the review: the proof that one rotated pair gains strictly less
than 1 bit (Result 2); the off-grid exploration (wins on 191 of 1,000
networks with bundles 4–16, largest 0.808 bits, none at 1 bit, 0
halves-form wins in 3,179 networks; review data, not registered).

Seven M, nine L, all applied in this file, the spec's verdict section,
the plan and `claims.md`:

- **M1** "decided by the floor" covers only schemes that slice every
  pair → Result 4 (first limit), Result 5's note, the verdict-rule
  list, Not covered.
- **M2** tree 4,000 order attempts, slices 16; "exact" M2w is greedy on
  20 of the 69 → Result 4 (second limit), Results 5 and 8, Not covered.
- **M3** on 29 instances τ ≥ Δ_s(λ) or λ = 1, so the family POSITIVE
  test could not be met by a true gain → Result 4 (third limit).
- **M4** 3,600 grid entries are 2,759 distinct networks; A's 33
  instances are 11 → intro, Results 1, 2, 4, 6.
- **M5** "joins are cheap on B and C" rested on the smallest of six
  prices → Result 5.
- **M6** P5 failed in substance, not on its wording → Registered
  predictions.
- **M7** 0.671 bits is the grid's maximum at the grid's edge → verdict
  paragraph, the exception, Result 2, Not covered.
- **L1** oracle check count (1,540 distinct) · **L2** 432 distinct
  family P1 / P2 checks · **L3** "one pair, rest kept" is the cheapest
  scheme, 7 of 57 winning schemes differ · **L4** C1–C21's order rests
  on the plan's dated sections, not on git · **L5** memory-matched
  baseline not measured · **L6** column head · **L7** Result 8's
  clearest case · **L8** single rotation over all edge combinations at
  λ = 5, 6 · **L9** claim split with `claims.md` grades.

Not checked by the reviewer: at three tensors per quadrant, min M2 and
min M2w only on the 47 dumped blocks (a win rotating two or more pairs
on the other 1,753 would be invisible to it; the literal-clause counts
there rest on `main.c`); the R3 generator, α\*, apex and slab figures,
Δ_s above λ = 7; T0, T1 and the plants were not rerun; family costs
have no second implementation.
