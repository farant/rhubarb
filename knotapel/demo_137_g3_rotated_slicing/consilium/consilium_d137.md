# Design review of D137 (consiliarius-d137, 2026-11-06, before any data)

Saved by the parent session from the reviewer's four messages (the first
was cut in delivery and resumed in part 2; nothing omitted on purpose).
Reviewer scratch scripts beside this file: formula.py (Δ_s, α* tables),
gadget.py (exact rows/columns slicing identity, λ ≤ 3), r3lam.py and
r3big.py (λ on synthetic cubic graphs; own Python generator and KL, own
seeds - not sors, not the registered instances). No M0, M1 or M2 value
was computed on any registered family, size or seed.

## Summary

**Not ready for T0.** Four H findings:

1. As registered, no family can return POSITIVE. The NEGATIVE verdict
   is fixed by the definitions and sizes, not by measurement.
   - On B and C, M2 must pay a whole balanced cut, so it can never get
     near the tree.
   - On A, dense quadrants make every join cost exactly ×2, so
     M2 > M1 = M0 by algebra.
   - On R3, KL quadranting at n ≤ 40 gives only λ ≈ 1–2 crossing pairs.
2. Two slicing mechanics would inflate M1 and M2 by up to ~14 bits if
   implemented through the engine as worded: unit vectors for fixed
   indices, and joins as 2×2 tensors.
3. Costing M2 by "pattern class" is valid only on family A; exact
   enumeration on B and C at λ = 32 is impossible.
4. A POSITIVE could come from OPTIMUS being a weak search on the whole
   network, not from the rotation. The rule has no control for that.

All four have concrete fixes (§9).

## 0. Two tools derived for this review (formula only)

**Rotated floor.** Take any scheme that slices a set of λ crossing
pairs. Each rotated slice's network is the fully fixed slice network
plus extra indices (the joins), and adding an index can never lower a
tree's cost. So:

> M2 ≥ (plain slicing of the same scheme) − Δ_s(λ), where
> Δ_s(λ) = 2λ − log₂ min_h (N_rows(h) + N_cols(h)),

with N the surviving slices, eigenvalue cancellation included
(λ = 3, h = 2 gives 28, matching §11). Exact for optimal trees and a
heuristic floor for OPTIMUS. **So M2 < M0 needs M1 − M0 < Δ_s(λ).**

**Join price α.** If keeping a join multiplies a half's cost by α and a
fixing by 1, rotated slicing beats plain slicing only if α < α*(λ):

| λ | 1 | 2 | 4 | 6 | 8 | 10 | 12 | 16 | 20 | 24 | 32 | 40 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Δ_s (bits) | 1.00 | 1.19 | 1.68 | 2.27 | 2.83 | 3.35 | 3.86 | 4.85 | 5.81 | 6.75 | 8.59 | 10.39 |
| α* | 2.00 | 1.74 | 1.47 | 1.43 | 1.40 | 1.38 | 1.37 | 1.35 | 1.33 | 1.32 | 1.31 | 1.30 |

A join can always be sliced into two fixings instead, so effective
α ≤ 2. Rotation pays only where joins are nearly free.

## 1. M2: definition, implementability, fairness

**H1 — the central comparison has no power on any registered family.**

- **B and C.** M2 slices every non-crossing rows-cut edge plainly, so it
  inherits plain slicing's balanced-cut penalty, which the tree never
  pays. §11's gaps are M1 − M0 = 33–86 bits against Δ_s ≤ 8.6 bits at
  λ = m ≤ 32: M2 < M0 is impossible whatever joins cost. P4's "≥ 20
  bits" restates the M1 − M0 gap. These families measure "slicing a
  balanced cut is bad", not "one tree against many".
- **A.** Each half of a slice is two dense tensors contracted to a
  scalar; a join adds one shared leg to that single step, so α = 2
  exactly. α* < 2 for λ ≥ 2, so M2 > M1 = M0 = 2^(5m+1) at every
  registered m. P3-A and P4-A are implementation checks, not
  predictions.
- **R3.** 2λ ≤ rows cut. Synthetic graphs (pairing-model random cubic,
  reviewer's KL, 15 graphs per n):

  | n | 16 | 20 | 24 | 30 | 36 | 40 |
  | --- | --- | --- | --- | --- | --- | --- |
  | rows cut, mean | 5.3 | 5.6 | 6.4 | 6.7 | 8.7 | 9.1 |
  | λ mean (max), best orientation | 1.2 (2) | 1.4 (2) | 1.5 (2) | 1.4 (2) | 2.2 (4) | 2.4 (4) |
  | λ mean, worst orientation | 0.6 | 0.3 | 0.6 | 0.7 | 0.8 | 1.0 |

  λ grows roughly as 0.05n: 4–6 at n = 100, 7–9 at n = 160 (3 graphs
  each). At n ≤ 40, Δ_s ≤ 1.2–1.7 bits; a POSITIVE would need M1
  within ~0.7 bit of M0 and α below ~1.5. Θ(n) cuts but O(1) crossings:
  not ANT's setting.

**Cheaper realisations the plan ignores** (without them a NEGATIVE is
partly a straw man):

- (a) **M2w**, rotated slicing of the crossing pairs only: enumerate the
  surviving rotated states of the paired bits, leave every other edge
  unsliced, contract the rest with OPTIMUS. Plain analogue **M1w**
  slices only the 2λ paired diagonal edges. Drops the balanced-cut
  penalty; floor still applies (M2w ≥ M1w − Δ_s). M1w itself can beat
  M0 when the diagonals are the bottleneck - why attribution (H4)
  matters.
- (b) Rotate a subset λ' ≤ λ of pairs, slice the rest plainly. λ' = 0 is
  M1, so M2 is never worse than M1; the test becomes "does any λ' > 0
  strictly help?".
- (c) Per shape, keep a join or slice it into two fixings (×2),
  whichever is cheaper: caps α at 2.
- (d) Optimise the pairing. Irrelevant on A; on B, C, R3 the pairing
  decides which tensors a join connects. In B with creation-order
  pairing, rows joins TL_k–TR_k run along the aligned ladder (α ≈ 1);
  bottom joins and both columns joins are random rungs (expensive). P3's
  sign on B depends on an unspecified generator detail.
- (e) R3 copy tensors: a slice fixing two legs of one copy tensor to
  different values is identically zero; a smart M2 skips it (L6).
- Checked and rejected: summing one shape's slices with a
  generating-function weight (a + tZ joins, interpolate in t) does not
  work - the a/Z choice must match across the cut, so the sum is rank 2
  across the cut. Slice count = rank across the cut; enumeration is
  right for the halves form.
- Nesting the decomposition inside M0's tree: out of scope; say so.

**Steelmanning ANT.** ANT collects the rank saving because its groups
are brute-forced: there a join is an equality constraint, α = 1, and
the full F-count saving is collected. ANT also uses many rectangles
(g ≥ 3), a merge direction per term, and recursion. M2 is a fair test of
the one-bit identity applied once at g = 2 with dense tensors - not of
ANT. Findings must scope the verdict to that (M8). A brute-forced-halves
M2 is pointless here (2^(n/2) per slice on R3 against a tree near
2^(n/6)); it explains ANT's accounting, it is not a competitor.

**L1 — M2 not fully specified; the columns joins are wrong.**
"|00⟩ ± |11⟩" holds for rows only. Checked exactly against brute force
on random 2×2 gadgets, λ ≤ 3, every h from −1 to λ (slice counts 2/7/7
at λ = 2, 29/20/29 at λ = 3). Bit-pair vectors indexed 2·first + second.

- Rows: value = Σ_b [μ_h(d) / Π‖b_j‖²] · ⟨Top, (s⊗s)^⊗λ b⟩ · ⟨b, Bottom⟩,
  Top on (x_TL, u_TR), Bottom on (y_BL, v_BR), s = [0 1; −1 0];
  μ_h(d) = Σ_{i=d..h} (−1)^i C(λ−d, i−d) 2^(λ−i). Per bit, bottom state
  b ↔ top state (s⊗s)b: a = |00⟩+|11⟩ → a; Z = |00⟩−|11⟩ → −Z;
  |01⟩ → −|10⟩; |10⟩ → −|01⟩ (top and bottom fixings swap values - add
  a plant). ‖b‖² = 2, 2, 1, 1.
- Columns: value = Σ_b [μ'_h(d) / Π‖b_j‖²] · ⟨Left, b⟩ · ⟨b, Right⟩,
  Left on (x_TL, y_BL), Right on (u_TR, v_BR), no s factor;
  μ'_h(d) = Σ_{i=h+1..λ} (−1)^i C(λ−d, i) 2^i over d ≤ λ−i. Special
  state σ = |01⟩−|10⟩: a join with y = ¬x and a sign (‖σ‖² = 2). In σ⊥,
  |00⟩ and |11⟩ are fixings (‖‖² = 1), X = |01⟩+|10⟩ is a join (2).
- h ranges −1…λ; h = −1 and h = λ both cost 4^λ, never optimal (L7).

**H3 — "same pattern → same shape → same cost" fails outside A.**

- On B, C, R3 a rows slice's shape is the SET of fixing positions (a and
  Z joins have the same shape): up to 2^λ distinct networks with
  different costs (random-rung joins can raise treewidth). One
  representative per count class is wrong; 2^32 shapes on B/C at m = 32
  is infeasible.
- Even on A, OPTIMUS is not renumbering-invariant (min-fill ties by
  index id): "same cost" holds only if every slice in a class reuses ONE
  network and ONE ordo with permuted values.
- Fix: on A, count classes with one shared network per class. On B, C,
  R3, exact position-level enumeration up to λ ≈ 14–16; rows slices of
  shape F (|F| = f) number Σ_{d=f..h, μ_h(d)≠0} C(λ−f, d−f)·2^f (shapes
  shared across h, counts change with h). Above that, bracket M2 between
  the floor and an all-join upper bound (every position a join,
  fixings realised as rank-1 2×2 values: one shape, one ordo, an exact
  valid algorithm); decide P3 only where both agree. For the central
  verdict on B and C the floor alone suffices.

## 2. M0 fairness and apples-to-apples

- Total multiplications with unlimited memory is AKK's cost measure
  (sum over steps of the product of union dimensions =
  contractio_sumptus.multiplicationes). The central comparison is right
  to use it.
- Plain slicing never lowers the multiplications of the corresponding
  unsliced tree: if M1 < M0, OPTIMUS is the weak link. Treat as an alarm
  (H4).
- M8 (AKK nuance). AKK bounds single trees over ALL networks for a map;
  M0 searches orders for one given network. A POSITIVE means "beats this
  engine on this network", not a refutation of AKK. A NEGATIVE is robust
  in that direction.
- M2 (memory). Record apex and slab for every method, per slice (the
  plan records M0's only). M0 on A at m = 12 has a 2^48 intermediate,
  not executable; slices are tiny. A memory cap belongs to the literal
  comparison (§3), not the central one. octeti_maximi is soft (if every
  candidate exceeds it OPTIMUS returns the smallest-slab order); a
  capped M0 would have to be sliced.
- M7 (OPTIMUS parity). Default limen 2^20 makes OPTIMUS return AVIDUS on
  small networks, so M1/M2 halves would get greedy orders while M0 gets
  the full search. Set limen = 0; same conatus and semen policy in every
  call.

## 3. M1 is a straw man for plain slicing (M1)

- Practitioners slice a few indices chosen by a slicer to fit memory;
  with no cap the best plain slicing slices nothing (= M0).
- "Plain slicing of the same balanced cut" is a legitimate but weak
  reading of §1; P3 "satisfied" must not be written up as "a crossing
  decomposition beats plain slicing".
- Fix: keep M1 labelled "plain slicing of the same cut"; add M1p(W),
  greedy index slicing (repeatedly slice the index with the smallest
  increase in total cost) plus OPTIMUS, with W = M2's per-slice slab
  (matched memory). Report the literal clause against both.
- Expectation, not computed: M1p ≥ M0 always and M2 ≥ M1 − Δ_s, so
  against M1p the literal clause comes out negative wherever the central
  one does.

## 4. Verdict rule, thresholds, power

- Power: H1 - registered sizes cannot show a positive except through M0
  heuristic failure.
- §11's λ ≈ 18–20 break-even does not transfer (ANT's one-level grid
  accounting: g = 3–4, |R| = 9–36, cut bits only, group evaluation
  excluded). For the g = 2 gadget the ceiling is Δ_s(λ), and only with
  free joins. Registered families reach λ ≤ 12 (A), ≤ 32 (B/C), ≤ 4
  (R3).
- **H4 — attribution.** Cheapest explanation of a POSITIVE: halves +
  OPTIMUS is a better ordering heuristic than OPTIMUS on the whole
  network ("partition as search"), not rotation. Fix:
  - POSITIVE requires M2* ≤ min(M0*, M1, M1w) − τ;
  - M0* = M0 re-run with conatus = 1000 (CONTRACTIO_CONATUS_MAXIMI) over
    ≥ 4 semen values, also taking the tree induced by the KL partition
    (halves contracted with cut legs open, then joined);
  - τ = max(1 bit, 2 × the M0 spread at T0 over 8 OPTIMUS seeds) (T0 may
    print this; M0 alone decides nothing);
  - a positive must hold on ≥ 2 of 3 seeds at its size.
- "Any instance" over ~100+ instances with an uncalibrated 1-bit
  threshold invites a spurious POSITIVE; τ and replication handle it.
- Classify NEGATIVE by mechanism, per family: (i) floor-decided,
  M1 − Δ_s > M0* + τ; (ii) join-decided, measured α ≥ α*; (iii) close
  call, with numbers.

## 5. Predictions

- P1 fine, but on B/C at registered sizes it is cross-method agreement
  only (no brute force, §7).
- **M4 — P2.** contractio_exsequi_modulo is opaque. A demo counter
  multiplying union dimensions from contractio_ordo_gradus/_indices is
  the same formula as sumptus - a tautology; forbid it. Counting through
  contractio_exsequi_anulo with a counting multiplica is genuine but for
  M0 repeats library test contractio-plan T5b M3b. P2's real content is
  the demo's aggregation (slice counts per shape, survivors, "same shape
  same cost", M1's 2^cut × shape). Fix: count through the anulus; build
  every executed slice from its own basis tuple and its own network,
  never from the class network; assert Σ_shapes(count) = N_surv(λ, h) in
  closed form. Otherwise the "miscounted class" plant passes.
- P3: P3-A is algebraic (α = 2), an implementation check. P3-B/C comes
  from the first model (joins ignored); with α* ≈ 1.35 at λ = 16–32 and
  random-rung joins it may fail; its sign depends on pairing and
  creation order, so (b)–(d) must be in M2 first. P3 needs matched
  memory too.
- L4: P5 redundant with P4; P4-B/C restates the M1 − M0 gap.
- L2: decide slice survival (μ ≠ 0) over Z, not mod p; 1/‖b‖² weights
  mod p.
- L3: "unpaired diagonal edges are sliced plainly in every method" is
  wrong for M0 (slices nothing). Reword.

## 6. Families: precision and bias (M5, M3)

- A: fix integers per seed (say in [0, 2^16)), reduce mod each prime,
  so both primes see one instance.
- B and C: unspecified node values and degree (≤ 5 legs), the m steps,
  how π and σ are drawn, edge-creation order (decides pairing and α),
  which endpoint is x, u, y, v; C's four random side matchings.
- R3: unspecified cubic generator (pairing model with rejection? simple?
  connected?), which even n; KL details (seeded start, passes,
  tie-breaks), recursive vs two global bisections. **Orientation rule
  matters most**: with recursive bisection the second-level KL never
  sees cross-half edges, so matching bottom left/right to top left/right
  is a free binary choice; flipping trades left/right edges for
  diagonals, λ roughly doubled at the λ-maximising orientation (mean
  1.2–2.4 vs 0.3–1.0 at n = 16–40). Register: maximise λ (favours M2),
  minimise the columns cut, or report both. KL minimises cuts and so λ;
  a better quadranting for M2 minimises (non-crossing cut edges) +
  log₂ N_surv - optional, but declare the bias. Also unspecified: which
  quadrant holds each [1 1; 1 0] edge tensor, and whether edge tensors
  are absorbed into vertex tensors.
- Seeds (L): register the sors generator and how seeds 137–139 map to
  each family's and size's streams.

## 7. Feasibility (M6, L5, L10, H2)

- A has 6m binary edges: the 2^30 cap reaches m ≤ 5; m = 6 needs 2^36
  (minutes in C). Raise the cap for A explicitly or execute to m = 5;
  the Python oracle must chunk at m = 5.
- B/C have 10m − 4 edges: brute force only at m ≤ 3 (2^26). Add
  m = 2–3 for P1.
- R3: brute force n ≤ 30 fine; M0 execution trivial.
- M0 slab on A: m = 6 TL·TR intermediate 24 legs, 64 MB; m = 7 1 GB.
- Enumeration: 2^λ shapes per group; λ ≤ 16 ≈ 65k OPTIMUS calls per
  group per half on ~32-node halves, minutes per instance; λ = 20
  borderline; λ = 32 impossible (brackets, H3).
- L5: M1, M2 on B/C reach ~2^139, past i64 saturation. Sum in magnus or
  log₂ with a stated error bound; never sum saturated sumptus.
- **H2 — slicing mechanics.** "Replaced on each side by a unit vector"
  through the engine: absorbing k unit vectors into a dense r-leg tensor
  costs ≈ 2^(r+1); on A ≈ 2^(3m+1) per quadrant per slice, so
  M1 ≈ 2^(7m+3) instead of 2^(5m+1) (+14 bits at m = 6); M2's fixings
  overcharged the same way. "A join paid as a 2×2 tensor" adds an
  absorption step of the order of the main TL·TR step per join: on A
  ≈ +log₂(number of joins) ≈ 2.6–3.6 bits, larger than τ and comparable
  to §11's "0.6–5 bits worse". Both can flip P3 and shift P4. Fix:
  remove fixed indices (supply sub-tables as values; one network and one
  ordo per shape); a join is index identification (one new index shared
  by TL and TR), with Z's sign and the columns ¬x relabel and sign
  folded into sub-table values. Report "entries prepared" separately.
  Plant: a join realised as a tensor node.

## 8. Cheapest explanations and the most likely failure

- NEGATIVE (predicted): the design (B/C pay the balanced cut, A has
  α = 2, R3 has λ ≈ 1–2). Controls: floor and α diagnostics, M2w, a
  positive-control search.
- POSITIVE: M0 heuristic failure, or an accounting bug (dropped join,
  miscounted shape, |01⟩/|10⟩ swap). Controls: attribution rule (beat M1
  and M1w), M0* with the partition tree, per-slice independent P2.
- P3 holds on B/C: possible unit-vector artefact (hits M1's all-fixed
  slices hardest; control: H2 fix), or aligned top joins by accident of
  creation order (control: register the pairing).
- P3 fails on B/C: creation-order pairing makes joins random rungs
  (controls: (b)–(d)).
- **Most likely way the demo misleads:** it reports "G3 NEGATIVE,
  measured" and the brainstorm closes phase 3 on it, when the outcome
  was fixed by the design - a measured restatement of §11's model, not
  evidence beyond it. Second: "literal clause satisfied" read as
  "decomposition beats plain slicing" when M1 is the weak baseline.
- **No positive control.** Neither plan nor reviewer can name any
  instance where any M2 form beats M0. Structural tension (conjecture,
  not theorem): the tree must pay the cut only when quadrants are dense,
  and dense quadrants put joins in the bottleneck step (α = 2); sparse
  quadrants let the tree avoid the cut. Either T1 runs a small
  descriptive search over random tiny quadrant networks (λ ≤ 4–6, exact
  shape enumeration) for any M2 < min(M0, M1) instance, or the plan
  registers that the demo can only return NEGATIVE and reframes the
  deliverable as the MECHANISM of the negative.

## 9. Recommended registration (v2)

1. Metric and floor: exact multiplications, unlimited memory, as the
   central (AKK) metric. Register the floor (M2 ≥ plain analogue −
   Δ_s(λ)) and α*(λ) as analytical statements (tables in §0). Measure
   per instance: M1 − M0, M1w − M0, and α per group = (all-join cost /
   all-fixed cost)^(1/λ).
2. Realisations: M2 (halves) and M2w (crossing-only), each with subset
   choice λ', per-shape join slicing (α_eff ≤ 2), and a registered
   pairing rule (minimum-distance matching, or best of K registered
   pairings). Plain analogues: M1 (same cut, labelled honestly), M1w
   (diagonals only), M1p(W) at M2's per-slice slab.
3. Verdict: POSITIVE iff some instance has M2* ≤ min(M0*, M1, M1w) − τ,
   τ = max(1 bit, 2 × M0 seed spread at T0), M0* at conatus 1000 over
   ≥ 4 seeds plus the partition tree, win on 2 of 3 seeds at its size.
   Otherwise NEGATIVE, classified floor-decided / join-decided / close
   call. P3 reported against M1 and M1p separately.
4. Mechanics: index removal and identification, no unit-vector or 2×2
   nodes; limen = 0 and identical OPTIMUS options everywhere; costs in
   magnus; survival over Z; the per-bit state table (L1) in Definitions,
   with the columns joins σ and X.
5. Costing: position-level shapes (shape = fixing set) with closed-form
   counts; exact up to λ ≈ 14–16; above, floor and all-join upper bound;
   on A, count classes with one shared network each.
6. P2: counting anulus on independently built slices, plus the
   closed-form total of slice counts. Plants: dropped join index,
   |01⟩/|10⟩ swap, join as a tensor node, miscounted shape, wrong
   eigenvalue sign.
7. Families: full generator specs (§6); B/C add m = 2–3 for brute force;
   A brute force at m ≤ 5 or an explicitly raised cap; R3 orientation
   rule registered (λ-maximising recommended, or both), executed at
   n ≤ 30, costed up to n ≈ 100–160 (λ ≈ 4–9) through the brackets. P5
   folded into P4.
8. Scope sentence in Question and findings: "one level, g = 2 (one
   rectangle), singlet pieces, dense binary tensors, sector states
   enumerated as slices". Not covered: g ≥ 3 grids, recursion,
   brute-forced groups (where joins are free, ANT's actual mechanism),
   §4.7 sector-sparse tensors.
9. Positive control: the T1 search, or a registered statement that the
   demo can only return NEGATIVE.
10. Disclosure: add this review's computations to "seen before
    registration" - the Δ_s and α* tables; R3 λ and rows-cut counts on
    synthetic graphs (own Python generator and KL, own seeds), n = 16–160;
    the rows/columns slicing identity, exact on random gadgets at λ ≤ 3;
    the qualitative A-family algebra (α = 2, so M2 > M1 = M0 for λ ≥ 2).
