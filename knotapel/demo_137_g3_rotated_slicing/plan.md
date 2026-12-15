# Demo 137: the mechanism of the G3 answer - rotated slicing against plain slicing and the best tree (plan)

Status: v3 (2026-11-06) after two DESIGN REVIEWS before any data
(consiliarius-d137: not ready, four H; full report in
`consilium/consilium_d137.md`, summarised in "Design review" at the end).
v1 was approved by Fran (2026-11-06) with the defaults of its "Open for
Fran". After the review Fran chose the lean direction (2026-11-06,
"option 1"): register the floor and the join threshold as the analytic
claims, measure their ingredients on the families, and search tiny
networks exhaustively for a positive case; no large-λ enumeration where
the floor already decides. v2 approved in outline by Fran (2026-11-06)
with the defaults of its "Open for Fran"; second review of v2 done
(consiliarius-d137: ready once its M items are settled, no H; summarised
in "Second design review"). This is v3 with every M placed. T0 done (2026-11-06, section "T0"): sizes, M0,
M0* and tau only. T1 done (2026-11-16, sections "T1 conventions" and
"T1"): machinery, oracles, plants, grid timing, on gadgets and shadow
networks only. T2 done (2026-11-17, sections "T2 conventions" and
"T2"): the registered search; P3 and P6 hold, 32 strict wins below one
bit. T3 done (2026-11-24, sections "T3 conventions" and "T3"): the
families; all 99 instances negative, none unresolved; P1 and P2 hold;
P4 and P5 fail as stated (see "T3"). T4 done (2026-11-30, section
"T4"): `findings.md` and the G3 verdict in the spec, NEGATIVE in the
registered scope. T5 (review and freeze) done 2026-11-30: no H, seven M, nine L, all
applied; KC 62 opened in `claims.md`; `demo-snapshot.c` frozen.

Context: project-specs/crossings-contraction-counting-brainstorm.md §1
(definition of success, third clause), §8 phase 3 ("Write up the G3
verdict with measurements"), §11 "Singlet pieces in closed form" and "One
gadget and one level" items 1-5, §12.1.3. Precedent: D135 (the exact
singlet eigenvalues used here).

## Question

G3 asks whether a crossing decomposition in the style of ANT buys
anything on a network that can actually be run. §11 (2026-10-28)
answered no from a cost model whose scripts were later lost. The design
review then showed why the answer is close to forced, and in what
precise sense:

- **Floor.** Rotated slicing of λ crossing pairs costs at least the
  plain slicing of the same scheme minus Δ_s(λ) bits, a small and slowly
  growing number (3.35 bits at λ = 10, 8.59 at λ = 32). Plain slicing
  never costs fewer multiplications than its own unsliced tree. So
  rotation can beat the best tree only where plain slicing of the
  crossings is already within Δ_s bits of that tree.
- **Join price.** A rotated basis state that fixes no index value (a
  *join*) ties two quadrants together. If a join multiplies a half's
  cost by α, rotation beats plain slicing only if α < α*(λ) ≈ 1.3-1.5.
  A join can always be sliced into two fixings, so α ≤ 2.
- **Why ANT differs.** ANT brute-forces small groups; there a join is an
  equality constraint and costs nothing (α = 1). In a tensor network a
  join is a shared index on a dense table.

This demo turns that argument into measurements: it checks the floor
and the slicing identity exactly, measures the two ingredients
(plain-slicing gap and join price) on four families, and searches a
registered grid of tiny networks exhaustively, with *optimal* trees, for
any network where rotation wins. The verdict rule is registered before
any of it is computed.

**Scope (the verdict covers only this).** One level, g = 2 (one
rectangle), singlet pieces, dense binary tensors, rotated basis states
enumerated as slices. Not covered: g ≥ 3 grids, recursion, brute-forced
groups (ANT's own mechanism, where joins are free), the sector-sparse
tensors of §4.7, and nesting the decomposition inside a tree.

Two comparisons are kept apart:

- **Central (AKK, §12.1.3):** rotated slicing against the best single
  tree, in exact multiplications with unlimited memory (AKK's measure,
  = `contractio_sumptus.multiplicationes`). The verdict rests on it.
- **Literal (§1):** rotated slicing against plain slicing of the same
  scheme. Reported, labelled as the weak baseline it is: with no memory
  cap the best plain slicing slices nothing.

## Definitions

- **Network:** a closed `contractio` network of dense tensors over
  binary indices. Tensor entries are integers drawn in [0, 2^16) per
  seed and reduced mod each prime, so both primes see one instance.
- **Quadrants, cuts:** every tensor is in TL, TR, BL or BR. Edges are
  *top* (TL–TR), *bottom* (BL–BR), *left* (TL–BL), *right* (TR–BR),
  *diagonal* (TL–BR, TR–BL). Rows cut separates {TL, TR} from {BL, BR}
  (crosses left, right, diagonals); columns cut separates {TL, BL} from
  {TR, BR} (crosses top, bottom, diagonals).
- **Crossing pair:** one TL–BR edge (endpoints x in TL, v in BR) paired
  with one TR–BL edge (u in TR, y in BL): the crossing [x = v][y = u].
  λ = number of pairs. Pairing rule per family below; in the search,
  best of the registered pairings.
- **Per-bit states** (checked exactly by the reviewer on random 2×2
  gadgets, λ ≤ 3, every h; bit-pair vectors indexed 2·first + second):
  - *Rows.* Value = Σ_b [μ_h(d) / Π‖b_j‖²] · ⟨Top, (s⊗s)^⊗λ b⟩ ·
    ⟨b, Bottom⟩; Top on (x, u), Bottom on (y, v), s = [0 1; −1 0];
    μ_h(d) = Σ_{i=d..h} (−1)^i C(λ−d, i−d) 2^(λ−i), d = number of
    positions in a⊥. Per bit, bottom state → top state:
    a = |00⟩+|11⟩ → a (join); Z = |00⟩−|11⟩ → −Z (join);
    |01⟩ → −|10⟩, |10⟩ → −|01⟩ (fixings, values swapped between top and
    bottom). ‖b‖² = 2, 2, 1, 1.
  - *Columns.* Value = Σ_b [μ'_h(d) / Π‖b_j‖²] · ⟨Left, b⟩ · ⟨b, Right⟩;
    Left on (x, y), Right on (u, v), no s factor;
    μ'_h(d) = Σ_{i=h+1..λ, d≤λ−i} (−1)^i C(λ−d, i) 2^i. Special state
    σ = |01⟩−|10⟩ (join with y = ¬x, sign; ‖σ‖² = 2); in σ⊥, |00⟩ and
    |11⟩ are fixings (‖‖² = 1) and X = |01⟩+|10⟩ is a join (2).
  - h ranges −1 … λ. Survival (μ ≠ 0) is decided over Z; the weights
    1/‖b‖² are applied mod p (odd primes only).
- **Slice mechanics (review H2).** A fixing removes the index: the
  tensor on each side receives the sub-table at that value (no
  unit-vector tensor). A join identifies the two sides' indices into
  one new index shared by the two quadrants of a half; Z's sign and the
  columns' ¬x relabel and sign are folded into sub-table values (no 2×2
  tensor node). "Entries prepared" is reported separately and is not a
  multiplication.
- **Shape:** the set of fixing positions of a slice (a and Z joins give
  the same shape). Number of rows slices of shape F, |F| = f:
  Σ_{d=f..h, μ_h(d)≠0} C(λ−f, d−f)·2^f; columns analogously. One network
  and one ordo per shape; slices of a shape differ only in values.
- **Methods** (log₂ of exact multiplications, summed exactly in
  `magnus`, never from saturated sums):
  - **M0:** whole network, CONTRACTIO_OPTIMUS, limen 0, conatus 16, semen
    = the default. **M0\*:** the best of M0 at conatus 1000 over 4 semen
    values and the tree induced by the quadrant partition. The partition
    tree is costed by the demo's own order evaluator (it costs a given
    order, product of union dimensions per step, and runs nothing): the
    OPTIMUS order of each half with its cut legs fixed, re-costed with
    the cut legs open, then the final join of the two halves (review II
    M3). **M0opt** (search only, ≤ 12 tensors): the optimal pairwise tree
    by exact dynamic programming over tensor subsets, outer products
    allowed (open(S) = XOR of the leg masks of S; step cost
    2^|open(A) ∪ open(B)|), in u64/u128 with an overflow guard.
  - **M1:** plain slicing of the rows (or columns, the cheaper) cut;
    every slice contracts two halves; labelled "plain slicing of the
    same cut".
  - **M1w:** plain slicing of the 2λ paired diagonal edges only; the
    rest of each slice contracted as one network.
  - **M2:** rotated slicing, halves form: the crossing pairs rotated,
    non-crossing cut edges sliced plainly, best h.
  - **M2w:** rotated slicing of the crossing pairs only; each slice
    contracted as one network; best h. Each pair takes one of three
    states: *kept* (left unsliced, an ordinary pair of diagonal edges),
    *plain* (both diagonals sliced plainly) or *rotated* (in the rotated
    set R). With every pair kept, M2w is the unsliced tree itself, so
    "does some R ≠ ∅ beat R = ∅" is the cleanest form of the AKK test
    (review II M5b).
  - M2 (halves) rotates a subset R of pairs, the rest sliced plainly
    (R = ∅ is M1).
  - **Join choice.** A rotated position's joins are either kept or each
    sliced into two fixings (α_eff ≤ 2). Halves form: per side (top and
    bottom joins chosen independently; each half is costed alone, so
    this is cheap). Whole form: tied (one choice per position for both
    sides), 2^|R| shapes per group (review II M5a; per-side would be
    4^λ and is out of budget).
  - Every contraction inside every method uses the same OPTIMUS options
    as M0 (review M7), or the DP in the search.

## Analytic claims (registered; checked, not assumed)

- **A1, slicing identity.** The per-bit state tables give the network's
  value for every h. Checked exactly against brute force on every
  executed instance and on 2×2 gadgets at λ ≤ 4.
- **A2, survivors.** N_rows(h), N_cols(h) and the per-shape counts equal
  direct enumeration over Z for λ ≤ 12; Σ over shapes = N_surv.
- **A3, floor.** M2 ≥ M1 − Δ_s(λ), M2w (no pair kept) ≥ M1w − Δ_s(λ),
  and M2w (kept pairs allowed) ≥ M0opt − Δ_s(λ), with
  Δ_s(λ) = 2λ − log₂ min_h (N_rows(h) + N_cols(h)). A theorem for optimal
  trees on both sides of the same scheme, in every variant: subsets
  (Δ_s grows with λ), pairings (M1, M1w do not depend on them), join
  splitting (a split join doubles the fixed networks) - review II §2.
  Checked in the search with DP trees on both sides (an implementation
  check: it can fail only through a bug); with OPTIMUS on the families
  any violation is reported as a heuristic-order finding.
- **A3b, slicing never beats its tree.** M0opt ≤ M1 and M0opt ≤ M1w
  (DP everywhere). Free sanity checks in the search.
- **A4, join threshold.** α*(λ) from the review's table (formula.py,
  with cancellation). Used to classify, not tested.

## Families (measurement)

Seeds via `sors` PCG32 (SplitMix64-seeded), stream = hash of (family,
size, seed index); seed indices 0, 1, 2.

| family | network | sizes | executed (brute force) |
| --- | --- | --- | --- |
| A | four dense quadrant tensors, m edges between every pair of quadrants; pairs by index k | m = 2 … 12 | m ≤ 5 (6m edges, 2^30) |
| B | each quadrant a path Q_1 … Q_m; aligned sides TL_k–TR_k, BL_k–BR_k, TL_k–BL_k, TR_k–BR_k; diagonals TL_k–BR_π(k), TR_k–BL_σ(k), π, σ uniform; pairs by k | m = 2, 3, 8, 12, 16, 24, 32 | m ≤ 3 (10m − 4 edges) |
| C | as B, every side matching a uniform random permutation | as B | m ≤ 3 |
| R3 | #independent sets on a random cubic graph (pairing model, simple and connected by rejection); one rank-3 tensor per vertex with each edge's [1 1; 1 0] absorbed into its lower-id endpoint; quadrants by recursive KL bisection (seeded start, passes to no gain, ties to lower vertex id); second-level halves ⌊n/4⌋/⌈n/4⌉ where n/2 is odd; orientation of the second level chosen to maximise λ, ties to the smaller columns cut, then the lower vertex id (registered), the other orientation reported too; diagonal pairs by a minimum-cost matching on dist(x, u) + dist(y, v), BFS distances inside each half (exact assignment, λ ≤ 9), unmatched diagonals of the larger side stay unpaired | n = 16, 20, 24, 30, 40, 60, 100, 160 | n ≤ 30 |

Edge creation order (B, C): path edges, then top, bottom, left, right
(k ascending), then diagonals (k ascending, TL–BR before TR–BL). B and C
node tensors have at most 5 legs.

Per instance: λ, cut sizes, M0, M0\*, M1, M1w, Δ_s(λ), the join price
α per group = (all-join cost / all-fixed cost)^(1/λ) of each half or
whole network (M2: halves; M2w: whole), apex and slab of every method,
and M2 / M2w exactly where λ ≤ 14 and the floor does not already decide
(else the floor and the all-join upper bound, which is itself a valid
algorithm). In the families the M2w kept/plain/rotated states are
chosen greedily (add to R, or move to plain, the pair with the best
exact marginal gain, until none gains), registered as such; 3^λ is out
of reach at λ = 14.

## Positive-control search (registered grid)

The only place a positive case is plausible: tiny networks where the
optimal tree must pay the crossings and joins might be cheap. Exhaustive
within each network, every contraction by the subset DP: M0opt, M1, M1w;
M2 over every subset R with per-side join choice; M2w over every
kept/plain/rotated assignment (3^λ) with tied join choice; best h; for
every pairing where λ! ≤ 24 (λ ≤ 4) and for 8 registered pairings at
λ = 5, 6 (index order plus 7 seeded; 8 of 720 at λ = 6 is sparse, and
the findings say so).

With DP trees any win is at most Δ_s(λ) bits (A3 and A3b): 1.19 at
λ = 2, 1.68 at 4, 2.27 at 6. So the search reports the whole
distribution of M0opt − min(M2, M2w), not only the POSITIVE test
(review II M7).

Grid (review II M4, M6):

- q ∈ {1, 2, 3} tensors per quadrant (≤ 12 in all); λ ∈ {2, … , 6};
- side bundles asymmetric: (s_tb, s_lr) ∈ {0, 1, 2, 4}² without (0, 0),
  where s_tb edges join TL–TR and BL–BR each, s_lr edges TL–BL and
  TR–BR each;
- intra-quadrant edges: q = 1 none, q = 2 the one edge, q = 3 a random
  spanning tree plus the third pair with probability p ∈ {0, 0.5} (p
  only at q = 3);
- endpoints: uniform within their quadrant (c = 0), or correlated
  (c = 1: every side edge placed between endpoints of crossing pairs -
  top edges between a pair's x and u, bottom between y and v, left
  between x and y, right between u and v - cycling over pairs, before
  falling back to uniform);
- 6 networks per cell: 150 cells at q = 1 and at q = 2, 300 at q = 3,
  3,600 networks;
- legs per tensor capped at 16 (a draw over the cap is resampled; the
  bias against high-degree tensors is declared); parallel edges between
  two tensors allowed.

Budget 4 h detached (estimate from the review: ~6 s per q = 3 network
averaged over λ, ~3 h). T1 times cell extremes; if the grid exceeds 4 h
it is cut uniformly (fewer networks per cell), recorded here before any
M2 value is computed.

## Registered predictions

- **P1 (exact).** Every executed method value equals brute force mod two
  primes (A1 on every executed instance). A mismatch stops the demo.
- **P2 (accounting).** On executed instances, multiplications counted by
  executing each slice through `contractio_exsequi_anulo` with a counting
  ring, every slice built independently from its own basis tuple (never
  from the shape network), equal the demo's aggregated cost; and A2's
  closed-form slice totals hold. (A counter that multiplies union
  dimensions from the ordo would be the sumptus formula again and is
  forbidden.)
- **P3 (floor; implementation check).** A3 and A3b hold on every search
  network.
- **P4 (family A; implementation check).** M2 restricted to R = all
  pairs exceeds M1 for every m ≥ 2 (algebra: α = 2 on dense quadrants),
  so no R ≠ ∅ beats R = ∅; and |M1 − M0| < 0.1 bit.
- **P5 (families B, C, R3).** Every instance is floor-decided:
  M1w − Δ_s > M0\* + τ + 3 bits (and the same for M1), the 3 bits
  covering OPTIMUS overestimating the plain analogue (review II M2).
  "Join-decided" (measured α ≥ α*) is a descriptive label only.
- **P6 (search).** No search network has min(M2, M2w) ≤ M0opt − 1 bit
  (with DP trees this equals the min(M0opt, M1, M1w) test, A3b).
  Expected, not certain: the review's conjecture (dense quadrants put
  joins in the bottleneck step, sparse quadrants let the tree avoid the
  cut) is not a theorem.
- **P7 (search; strict wins).** Reported, not predicted: the
  distribution of M0opt − min(M2, M2w) per cell, and every network where
  it is > 0, labelled "rotation strictly wins" with its structure. A
  strict win below 1 bit is not a POSITIVE but refutes the "forced"
  conjecture at its size, and the findings say so.

**Verdict rule (G3, scoped as above), fixed now.**

- **POSITIVE** if any search network has min(M2, M2w) ≤
  min(M0opt, M1, M1w) − 1 bit (exact trees: no heuristic noise), or any
  family instance has an exact min(M2, M2w) ≤ min(M0\*, M1, M1w) − τ on
  at least 2 of 3 seeds at its size. τ = max(1 bit, twice the largest
  spread of M0 over 8 OPTIMUS semen values among that size's 3 seeds,
  measured at T0 per family and size) - per size since T0 (Fran
  2026-11-06; was per family, see "T0").
- **UNRESOLVED** for any family instance the rule cannot decide (λ > 14,
  not floor-decided, all-join upper bound not below the POSITIVE
  threshold); each is listed by name. A verdict with UNRESOLVED
  instances is reported as "NEGATIVE except for: ...".
- **NEGATIVE** otherwise, each family classified by mechanism:
  floor-decided, or decided by exact M2/M2w (with the descriptive
  join-decided label where α ≥ α*).
- A positive search network is reported with its full structure and
  rerun by an independent oracle before it is called positive.
- The literal clause of §1 is reported separately against M1: since M2
  contains R = ∅, "M2 < M1" means "rotating some pairs helps against
  plain slicing of the same cut", and is written exactly so (review II
  L8).

## Disclosure: what was seen before registration

- §11 item 5's table and the corrected family-A statement (different
  implementation, lost).
- The design review's computations (all in `consilium/`): the Δ_s and
  α* tables (formula, with cancellation); R3 λ and rows-cut counts on
  synthetic cubic graphs (reviewer's own Python generator and KL, own
  seeds, n = 16-160: λ mean 1.2-2.4 at n ≤ 40, ~0.05n beyond); the
  rows/columns slicing identity, exact on random gadgets at λ ≤ 3; the
  family-A algebra (α = 2, so M2 > M1 = M0 for λ ≥ 2).
- The second review (`consilium/consilium_d137_ii.md`): algebra only
  (A3 in every variant, the Δ_s cap on search wins) and rough timings.
- No M0, M1 or M2 value has been computed on any registered family,
  size, seed or search network.

## Method

1. Generators (A, B, C, R3, search grid); every network closed.
2. Slicing machinery: per-bit state tables, survivors over Z, shapes and
   counts, sub-table preparation, index identification for joins.
3. Trees: OPTIMUS (M0, M0\*, halves), the order evaluator (partition
   tree), and the subset DP (search). The DP is checked against brute
   force over all pairwise trees at n ≤ 6 (945 trees at n = 6) and
   DP ≤ OPTIMUS on every search network (review II L5).
4. Execution where brute force fits: values mod two primes (P1),
   counting ring (P2).
5. Costs exactly in `magnus`; one line per instance with every quantity
   listed under Families.

C89 `main.c` with house headers (latina.h; Roman-numeral hazard noted
in knotapel-demo-workflow), plus an independent Python oracle
(`oracle_d137.py`) for brute-force values at the smallest sizes and for
rerunning any positive search network.

## Tasks

- **T0. Generators and sizes.** All families and the grid built; print
  sizes, λ, cut sizes, M0 and M0\* only (they decide nothing alone) and
  the M0 semen spread → τ per family. Fran sees the table.
- **T1. Machinery and oracles.** State tables, survivors, shapes, slice
  mechanics, counting ring, DP trees, brute force, Python oracle; A1/A2
  on gadgets. Plants (each must turn P1, P2 or A2 red): wrong eigenvalue
  sign, |01⟩/|10⟩ swap, dropped join index, join realised as a tensor
  node, miscounted shape. DP checks (Method 3). Grid timing → any
  registered cut.
- **T2. Positive-control search.** The registered grid; P3, P6, P7.
- **T3. Family measurements.** P1, P2, P4, P5; classification.
- **T4. Findings and the G3 verdict.** `findings.md`; a "G3 verdict"
  section in the brainstorm spec closing phase 3's last box, with the
  scope sentence; KC entry if the reviewer agrees it is a claim.
- **T5. Review and freeze.** Independent reviewer (recensor-d137, not
  building in the live tree); `knotapel/archive.sh` freeze.

## T0 (2026-11-06): generators, sizes, M0, M0\*, tau

Output: `t0_output.txt` (main.c T0; 10 min wall, custos peak 17 MB).
Only M0, M0\* and the M0 spread were computed; no slicing cost.

Registered at T0 (choices the plan left open, made before any slicing
cost exists):

- Streams: `sors_seminare(137, FNV-1a 64 of (family, parameters...,
  seed index))`; structure from `sors_derivare(base, 1)`, values (T1)
  from `sors_derivare(base, 2)`.
- M0 = semen 2026, conatus 16; spread over semen 2026..2033; M0\* =
  conatus 1000 at semen 2026..2029 plus both partition trees (rows and
  columns; the cheaper counts).
- B, C edge order: all TL-BR diagonals, then all TR-BL. Search, c = 1:
  side edge j uses pair j mod lambda. The 16-leg cap cannot bind
  (lambda + s_tb + s_lr + 2 <= 16); 0 resamples.
- R3 orientation labels: top = the part holding vertex 0, TL = the top
  part holding the lowest top vertex, O1 = BL holds the lowest bottom
  vertex.

**Finding: contractio's OPTIMUS is a tie-break above 2^64.** It
compares saturated sums, so when every candidate costs at least
2^64 - 1 it keeps the first, not the cheapest. M0 is defined as the
cheapest candidate by exact multiplications, so the demo now enforces
that: the library winner is kept when unsaturated (it is then exact);
otherwise every candidate is built alone (`candidatus = k`, the same
order as in the full run) and costed exactly. The forced path agreed
with the library on all 750 unsaturated conatus-16 family calls. Only
family C at m = 24, 32 saturates (61 calls); there the exact choice is
up to 41.83 bits cheaper (C 32 s0: 124.00 -> 89.17). Disclosure: a first
families run with the saturated choice was seen (only M0, M0\*, spread
- C's tau came out 36.80 there). Library fix filed (desideratum
01M6S3C1S4C7FWGQQ5FS0QG7J6; lib/contractio.worklog.md).

Results (log2 multiplications; full lines in `t0_output.txt`):

| family | lambda | M0 range | M0\* - M0 | largest spread | tau (family, superseded) |
| --- | --- | --- | --- | --- | --- |
| A | m (2-12) | 11.04-61.00 (= 5m + 1) | 0 | 0.00 | 1.00 |
| B | m | 10.0-48.6 | up to -1.31 | 1.62 (m = 32) | 3.25 |
| C | m | 10.3-94.6 | up to -7.0 | 7.49 (m = 24) | 14.98 |
| R3 | 1-3 at n <= 40, 2-5 at 60-100, 6-7 at 160 | 9.3-39.6 | up to -4.71 | 3.86 (n = 160) | 7.73 |

- The partition tree never wins on any family or search network (on A
  it is within 0.13 bit of M0; on B, C, R3 it is 0.73-92.5 bits above);
  M0\* is always the conatus-1000 run.
- R3 lambda is small, as the review's synthetic graphs said: 1-3 at
  n <= 40 (lambda = 1 on 8 of 15 instances there), 2-5 at n = 60-100,
  6-7 at n = 160.
- Search: 3,600 networks, 0 saturated, M0 5.2-23.0 bits; M0\* < M0 on
  32 networks (all q >= 2), by at most 0.60 bit.

**Tau per size (decided by Fran 2026-11-06, option 1).** The rule as
registered took the family's largest spread, so C's tau = 14.98 came
from m = 24, 32 alone (at m <= 16 C's spread is at most 2.87). A large
tau only makes a POSITIVE harder, so per-family tau biased small sizes
toward NEGATIVE. Now tau = max(1, 2 x the largest spread among the
size's 3 seeds), per (family, size); changed before any slicing cost
exists. Values (`t0_output.txt`, "tau" lines):

| family | tau by size (bits) |
| --- | --- |
| A | 1.00 at every m |
| B | 1.00 (m = 2-16), 1.05 (24), 3.25 (32) |
| C | 1.00 (m = 2-8), 5.41 (12), 5.75 (16), 14.98 (24), 11.36 (32) |
| R3 | 1.00 (n = 16-30), 1.06 (40), 2.81 (60), 4.38 (100), 7.73 (160) |

The rerun with per-size tau printed every M0, M0\* and search line
byte-identical to the first T0 output.

T0 rerun on the fixed OPTIMUS (contractio T5c, 2026-11-07 and again
2026-11-16 after two merges of main): every line identical except
family C's "largest saving 41.83 bits" -> "0.00 bits" (the library now
makes the exact choice itself). `t0_output.txt` stays as the dated
record.

## T1 conventions (2026-11-16; registered before any slicing cost on a registered network)

Choices the plan left open. Written before the T1 code, and before any
M1, M1w, M2 or M2w exists for any registered family instance or search
network. The independent oracle (`oracle_d137.py`) is written from this
section and the definitions above, not from `main.c`.

**C1. The network of a slice.** Pair k has the TL-BR edge (ends x in
TL, v in BR) and the TR-BL edge (ends u in TR, y in BL).

- A plainly sliced edge, and both edges of a pair in a fixing state,
  are deleted (each end tensor takes the sub-table at its value).
- A pair in a join state has its two edges *reconnected*: rows slices
  get the edges x-u (top join) and y-v (bottom join); columns slices
  get x-y (left join) and u-v (right join). A join edge is an ordinary
  binary index; signs and the columns' "y = not x" relabel are in the
  sub-table values.
- Tensors keep their order; a tensor left with no legs stays, as a
  scalar. Edges: the surviving edges in their original order, then the
  join edges by pair index (rows: top then bottom; columns: left then
  right). The network may be disconnected (outer products).
- The cost of a slice depends only on this network, so slices of one
  shape share one cost.

**C2. What is counted.** Multiplications of ring elements inside
contractions (2^|open(a) u open(b)| per pairwise step), plus one
multiplication per slice in the halves forms (the product of the two
half scalars; without it A3b is false for a half of one tensor).
Not counted: additions; the weight mu / prod ||b||^2 and all signs
(folded into prepared entries; the demo applies the weight to the slice
value outside the counting ring).

**C3. Formulas.** lambda pairs; R the rotated set, r = |R|; U the
unpaired diagonals; o_rows = left + right + U edges, o_cols = top +
bottom + U edges. Nr(r, h, f) = 2^f sum over d = f..h with mu_h(d) != 0
of C(r - f, d - f) is the number of rows slices of one shape with f
fixings (mu over r pairs); Nc(r, h, f) the same with mu'_h(d) (d from f
to r). For a set J of pairs, top(J) is the cost of the top half ({TL,
TR} tensors and their internal edges) plus the top joins of J;
bot(J), left(J), right(J) alike. Every other cut edge is deleted.

- Join slicing, per side: for a shape F (the fixing positions, F in R)
  T_side(F) = min over G with F in G in R of 2^|G - F| side(R - G).
  (G - F are the joins sliced into two fixings.) Ties: fewest sliced
  joins, then the smallest G as a bit mask.
- M2(R, h) = 2^(o_rows + 2(lambda - r)) sum_F Nr(r, h, |F|) (T_top(F)
  + T_bot(F) + 1) + 2^(o_cols + 2(lambda - r)) sum_F Nc(r, h, |F|)
  (T_left(F) + T_right(F) + 1). M2 = min over R and h = -1 .. r.
- M1 = M2 at R empty = min(2^(o_rows + 2 lambda) (top(0) + bot(0) + 1),
  2^(o_cols + 2 lambda) (left(0) + right(0) + 1)).
- Whole form. Pairs are kept (K), plain (P) or rotated (R). rows(K, J)
  is the cost of the whole network with the pairs of K intact, the
  pairs of J reconnected as rows joins, and every other pair deleted
  (side edges and unpaired diagonals stay); cols(K, J) alike. Tied join
  slicing: W_rows(F) = min over G with F in G in R of 4^|G - F|
  rows(K, R - G), same ties. M2w(K, P, R, h) = 4^|P| (sum_F Nr(r, h,
  |F|) W_rows(F) + sum_F Nc(r, h, |F|) W_cols(F)). M2w = min over the
  3^lambda assignments and h. All kept = the unsliced tree; all plain =
  M1w = 4^lambda rows(0, 0).
- Search: every cost above is the subset DP (M0opt's definition) of the
  slice's network; the minimum over the registered pairings is taken
  for M2 and M2w (M0opt, M1, M1w do not depend on the pairing).
  Families: OPTIMUS with M0's options.

**C4. Streams and constants.** Pairings: a pairing is a permutation pi
(pair k = TL-BR edge k with TR-BL edge pi(k)); the 7 seeded pairings at
lambda = 5, 6 come from `sors_derivare(base, 3)` of the network's
stream, each a shuffle redrawn while it equals the index order or an
earlier one. Primes: 4294967291 (2^32 - 5) and 2147483647 (2^31 - 1).
Values: [0, 2^16) per entry from `sors_derivare(base, 2)`, tensors in
order, entries in order (legs = incident edges ascending, last leg
fastest).

**C5. Gadgets and timing networks are not registered data.** T1's
gadgets (family id 6: small networks with a quadrant structure, lambda
<= 4) are test fixtures; their values and costs are printed freely.
Grid timing uses *shadow* networks: the search generator at registered
cells with rep = 6 (the registered reps are 0..5), so no registered
network is costed. For shadow networks T1 prints seconds and the
pass/fail of the implementation checks (A3, A3b) only - no M2 or M2w
value and no margin.

**C6. Oracle input.** `main.c` (D137_ORACULUM=path) writes blocks:
`NET name` / `T nt` / `Q` quadrant per tensor (0 TL, 1 TR, 2 BL, 3 BR)
/ `E ne` then ne lines `a b` / `PAIRS lambda` then lambda lines `d1
d2` (edge numbers) / `V t count v...` per tensor when values exist /
`EXPECT key ...` lines / `END`. Keys: `BRUTE p value`; `M0OPT n`, `M1
n`, `M1W n`, `M2 n`, `M2W n` (exact integers, DP trees, the block's
pairing); `M2ALL h n` and `M2WALL h n` (R = every pair, that h);
`SURV lambda h nrows ncols` (file level). The oracle recomputes each
from this plan and also checks, in exact arithmetic, that the sliced
sum equals the brute-force value for every h (A1).

## T1 (2026-11-16): machinery, oracles, plants, grid timing

Output: `t1_output.txt` (`D137_PARS=t1`; about 20 s, most of it the
timing section, whose seconds vary from run to run). Without
`D137_PARS` the binary still prints T0 (rerun with the T1 binary: the
same single known line differs from `t0_output.txt`, see "T0"). No M1,
M1w, M2 or M2w of a registered family instance or search network was
computed.

What was built (`main.c`, "T1: machinery"): state tables and
eigenvalues; survivors and shape counts; the network of a slice (C1);
cost tables of a network and a pairing by OPTIMUS or by the subset DP;
join slicing and the sums of C3; an executor that builds every slice
from its own basis tuple and runs it through `contractio_exsequi_anulo`
on a counting ring; brute force; the search evaluation of one network
over its registered pairings (T2 will call it on the grid); the oracle
dump. The family driver (greedy M2w, lambda up to 14, apex and slab,
alpha per group) is T3's.

Results:

| check | size | red |
| --- | --- | --- |
| A2: per-shape counts against all 4^lambda tuples, lambda 1-12 | 212,988 counts, 204 totals | 0 |
| Delta_s table against the plan (1.19, 1.68, 2.27, 3.35, 8.59) | 5 | 0 |
| DP against every pairwise tree, 3-6 tensors (3, 15, 105, 945 trees) | 400 networks | 0 |
| DP <= OPTIMUS on the 3,600 search networks | 3,600 | 0 |
| P1 / A1: sliced value = brute force mod both primes, every h | 1,570 on 20 gadgets | 0 |
| P2: counting ring = aggregated cost | 1,570 on 20 gadgets | 0 |
| search path: minimum over pairings, floor and join checks | 6 fixtures, 48 pairings | 0 |
| A3 / A3b / containment / joins on shadow networks | 30 | 0 |
| independent oracle (`oracle_d137.py`) on the dump | 1,223 checks, 68 blocks | 0 |

- Gadgets: 2x2 with only the pairs (lambda 1-4), 2x2 with side edges
  (1-3), two tensors per quadrant with an unpaired diagonal (2-3),
  twelve tensors (2); two seeds each; halves and whole form; every pair
  rotated, one pair plain, one pair kept; joins best, all kept, all
  sliced; 260,256 slice networks executed.
- DP against OPTIMUS (M0, conatus 16): equal on 1,119 search networks,
  below on 2,481, by at most 1.58 bits. OPTIMUS overestimates the
  optimal tree on small networks; P5's 3-bit allowance (review II M2)
  covers it there.
- The oracle was written by a separate agent from this plan alone (it
  was told not to read `main.c`). It agrees on every block: brute-force
  values, A1 in exact arithmetic, M0opt, M1, M1w, M2, M2w, and M2 / M2w
  with every pair rotated at each h, including one block per pairing of
  the search fixtures.

**Readings the oracle's author had to choose** (none suspected wrong;
all agree with `main.c`, since every number matches). Recorded so the
conventions read unambiguously:

- C3: mu and mu' are both over r = |R| pairs, h = -1 .. r; Nc's d runs
  f .. r (the "Shape" definition's "d = f..h" is the rows case).
- C6: `M2ALL` / `M2WALL` include the join-slicing minimum (they are not
  "all joins kept").
- C1: merging a tensor that has no legs costs one multiplication (2^0),
  so on a dense 2x2 gadget top(0) = 1.
- C3: the "+1" is once per slice even when join slicing splits a side
  into several networks; each side's scalars are added first, which
  works because a sliced join is a sum or difference of two fixings.
- Per-bit states: x = TL end and v = BR end of the TL-BR edge, u = TR
  end and y = BL end of the TR-BL edge.
- The oracle does not execute slices by the C1 mechanics; the link from
  a slice network to its value is `main.c`'s P1 and P2 alone.

**Finding: with optimal trees, slicing a join never wins.** A join
index at most doubles every step of a side's tree (4x for the two joins
of the whole form), which is exactly what slicing it costs, and ties
keep the join. So in the search the join choice of "Methods" is moot:
the best choice keeps every join. It stays in the code as a check
(`floor_checks`, "joins"), and it matters only under OPTIMUS (families).

**Bug found by that check.** A first version cached the join-free whole
networks by kept set across the pairings of a network. Which edges a
kept pair keeps depends on the pairing, so M2w was wrong for every
pairing but the first. The gadget checks and the first oracle run did
not see it (they evaluate one pairing); the join check went red on 5 of
30 shadow networks. The cache is gone, and the multi-pairing path now
has its own fixtures with one oracle block per pairing.

Plants (each on a copy of `main.c`, the tree file untouched; script and
log under `build/d137_t1/`):

| plant | red in |
| --- | --- |
| eigenvalue sign: (-1)^i dropped in mu' | P1 (840 of 1,570) |
| eigenvalue sign: top Z not negated | P1 (646) |
| \|01> / \|10> not swapped between top and bottom | P1 (646) |
| dropped join index (cost network) | P2 (774); oracle (154) |
| join realised as a tensor node | P2 (every gadget) |
| miscounted shape (2^(f-1)) | A2 (106,314 counts), P2 (1,202); oracle (180) |
| DP step exponent wrong (extra) | DP against all trees (389 of 400) |
| join slicing costed 4x per side (extra) | P2 (122); not the oracle (DP never slices) |
| search path ignores the pairing (extra) | fixtures (minimum over pairings) |
| kept pair's edges deleted (extra) | P2 (302) |

**Grid timing: no cut.** One shadow network per (q, lambda) at two
cells: 0.000-0.15 s at q <= 2; q = 3: 0.01 s (lambda 2), 0.1 (3), 1.5
(4, 24 pairings), 1.6 (5), 5 (6). Estimated grid 0.6-0.9 h over four
runs (the machine was shared) against the 4 h budget. The registered
grid of 3,600 networks stands.

## T2 conventions (2026-11-17; written before any M2 or M2w of a registered network)

**C7. Records.** One record per search network (`R idx ...`: number of
pairings, check mask, the exact integers M0opt, M1, M1w, min M2, min
M2w, min M2w with no pair kept, and where the two minima sit). Records
are deterministic. Workers take the networks with idx mod W = w
(`D137_T2_PARS="w W"`, `D137_T2_ACTA=path`); the report is printed from
the records (`D137_T2_ACTA` alone), and refuses unless all 3,600 are
present once. `D137_PARS=t2` with neither computes and reports in one
process. The records are kept as `t2_acta.txt`.

**C8. Margins.** margin = log2 M0opt - log2 min(M2, M2w), never
negative (all kept is an M2w assignment). "Rotation strictly wins" is
min(M2, M2w) < M0opt on the exact integers. P6 / POSITIVE is
2 min(M2, M2w) <= min(M0opt, M1, M1w) on the exact integers. Bins for
the distribution: 0; (0, 0.1]; (0.1, 0.25]; (0.25, 0.5]; (0.5, 1);
>= 1 bit. Reported per (q, lambda), per side bundle, per c, per p, and
the six margins of every cell.

**C9. Where a minimum sits.** The first found: pairings in registered
order, then the lowest rotated mask (M2) or assignment code (M2w, base
3, digit k = pair k: 0 plain, 1 kept, 2 rotated), then the lowest h.
A win's structure = its cell and rep, sizes, cut sizes, the winning
form, pairing, assignment and h. Other minimisers may exist.

**C10. Literal clause.** Counted separately: networks with M2 < M1
(halves: rotating some pairs beats plain slicing of the same cut) and
with M2w (no pair kept) < M1w, each with its largest gap.

**C11. Oracle.** The report dumps one block per strict win (at the
pairing where the minimum sits) and one per sample network (idx mod 60
= 7, the index-order pairing; 60 networks). `oracle_d137.py` reruns
them. It is Python and a 12-tensor block at lambda 5-6 may take many
minutes, so if the q = 3 blocks do not fit an hour the findings say
which blocks were rerun; a network satisfying the POSITIVE test is
rerun regardless.

## T2 (2026-11-17): the positive-control search

Output: `t2_output.txt` (the report) and `t2_acta.txt` (the 3,600
records, C7). Three workers, 20 minutes each (61 core-minutes against
the 4 h budget); 34,560 pairings evaluated, every contraction by the
subset DP. The T1 output is unchanged with the T2 binary.

| prediction | result |
| --- | --- |
| P3 (A3, A3b, containment, joins never sliced) | holds on 3,600 of 3,600 |
| P6 (no network with min(M2, M2w) <= M0opt - 1 bit) | holds: 0 networks meet the POSITIVE test |
| P7 (reported) | rotation strictly wins on 32 networks; largest margin 0.671 bits |

**The search finds no positive case.** The largest margin is 0.671
bits (network 2879: q 3, lambda 4, bundles 4 and 4, p 0.5, c 1, rep 5;
M0opt 501,540 against M2w 314,952).

**P7: the 32 strict wins.** The "forced" conjecture (the optimal tree
is never beaten at all) is refuted at these sizes: 32 of 3,600 networks
(0.9%) have min(M2, M2w) < M0opt.

- Every win is the same move: the whole form, exactly one pair rotated,
  every other pair kept, no pair plain, h = 0. At one rotated pair and
  h = 0 there are two slices (N_min(1) = 2): one rows network (the
  pair's two edges reconnected as x-u and y-v) and one columns network
  (x-y and u-v). So the crossing is replaced by its two uncrossed
  reconnections, and the two reconnected networks together cost less
  than the best tree of the crossed one. The cap for this move is
  Delta_s(1) = 1 bit, which is why no win reaches the POSITIVE line;
  the best seen is 0.671.
- The halves form never wins against the tree (M2 < M0opt on 0
  networks), and no winner slices a pair plainly or rotates two.
- Where: none at q = 1 (0 of 900); q = 2: 15 of 900; q = 3: 17 of
  1,800. By lambda (2..6): 6, 11, 9, 1, 5. Side bundles: 22 of the 32
  at (4, 4), 8 more at (2, 4) or (4, 2), one each at (1, 4) and (2, 2);
  none with a bundle of 0 and none at (1, 1), (1, 2), (2, 1). Correlated
  endpoints (c = 1): 24, uniform: 8. q = 3 with the third edge
  (p = 0.5): 12, without: 5.
- Margins: 11 at most 0.1 bit, 14 in (0.1, 0.25], 6 in (0.25, 0.5], 1
  in (0.5, 1), none at 1 or above. Mean margin over the grid 0.0016
  bits.

**Literal clause (C10).** M2 < M1 on 840 networks (largest gap 0.828
bits): rotating some pairs beats plain slicing of the same cut, in the
halves form. M2w with no pair kept < M1w on 2,549 (largest gap 1.280
bits). Neither is a win against the tree: plain slicing is on average
3.96 bits (M1) and 3.29 bits (M1w) above M0opt, growing with lambda
(q = 3, lambda 6: 7.57 and 6.59).

**Checks on the report.** The headline counts (wins, POSITIVE test,
literal-clause counts and gaps, largest margin, pairings, the
containments) were recounted from `t2_acta.txt` by a separate Python
script: identical.

**Oracle (C11).** `oracle_d137.py` reran 92 blocks: the 32 wins at
the pairing where the minimum sits and the 60 sample networks at the
index-order pairing. M0opt, M1, M1w, M2, M2w and M2 / M2w with every
pair rotated at each h: 1,459 checks, 0 mismatches; 81 checks on the
nine 12-tensor lambda = 6 blocks (3 wins, 6 samples) were skipped by
the oracle's own work budget. Those nine were rerun with the budget
constant raised from a wrapper (the oracle file itself untouched): 189
checks, 0 mismatches, so every block is fully checked. What the oracle
does not cover: it sees one pairing per network, so "no other pairing
is lower" rests on `main.c` (checked on T1's fixtures and by the dump
itself, which refuses a pairing below the recorded minimum).

## T3 conventions (2026-11-24; written before any M1, M1w, M2 or M2w of a registered family instance)

Choices the plan left open for the families. T2's result was known
when these were written (one rotated pair can win by under a bit with
optimal trees); no family slicing cost was.

**C12. Base costs.** M0, the spread over 8 semen values, M0\* and tau
per size are recomputed as at T0 and must reprint T0's numbers.

**C13. Slice costs.** Every slice network (C1) is costed by OPTIMUS
with M0's options (conatus 16, semen 2026, limen 0), exactly as in
T1's gadgets. M1 and M1w as in C3.

**C14. M2 (halves), exact.** Every subset R, every h, per-side join
choice (C3), for lambda <= 14. Computed on every instance with
lambda <= 6 (cheap, and the executed instances need it); at
7 <= lambda <= 14 on family A always and on B, C, R3 only when the
instance is not floor-decided.

**C15. M2w, greedy (the registered rule made exact).** Start with
every pair kept (the M0 tree). A step tries, for every kept pair,
moving it to rotated and moving it to plain; the cost of an assignment
is its minimum over h with tied join choice (C3). The move with the
lowest cost is taken if it is strictly below the current cost (ties:
rotated before plain, then the lowest pair); stop when no move gains.
Same instances as C14. At lambda <= 6 the exhaustive minimum over all
3^lambda assignments is also computed (as in the search, with
OPTIMUS); both are printed, and an instance's M2w is the lower.

**C16. All-join upper bounds (every instance).** U2 = min over h of
2^o_rows N_rows(h) (top(all) + bot(all) + 1) + 2^o_cols N_cols(h)
(left(all) + right(all) + 1), and Uw = min over h of N_rows(h)
rows(0, all) + N_cols(h) cols(0, all): every pair rotated, every slice
charged the all-join network. Each is a valid algorithm (a slice with
fixings run on the all-join tree costs no more than that tree). N
exact (lambda up to 32).

**C17. Join price.** alpha of a group = (all-join cost / no-join
cost)^(1/lambda) for top, bottom, left, right (one join index per
pair) and for the whole network in rows and in columns (two per pair).
alpha\*(lambda) by the review's bisection (`consilium/formula.py`).
"Join-decided" = the smallest of the six is at least alpha\*;
descriptive only.

**C18. Apex and slab.** Of OPTIMUS's winning order: apex = log2
elements of the largest intermediate (`latitudo`), slab = log2 bytes
of the work table (`octeti_officinae`). Per method, the largest over
its slice networks (per slice): M0, M0\* (its winning run), M1 (the
two halves of its cut), M1w, M2 and M2w at the reported minimiser (the
greedy one for M2w), and the all-join networks.

**C19. Classification of an instance.**

- floor-decided (P5's test): M1w - Delta_s > M0\* + tau + 3 and
  M1 - Delta_s > M0\* + tau + 3;
- POSITIVE test (per instance): min(M2, M2w) <= min(M0\*, M1, M1w) -
  tau, on exact M2 / M2w; where they are not computed the same test on
  min(U2, Uw) ("bound below the threshold" - a valid algorithm, so it
  counts);
- UNRESOLVED: not floor-decided, lambda > 14, bound not below;
- otherwise NEGATIVE by the floor or by exact M2 / M2w.

The family verdict (2 of 3 seeds) is T4's. A3 under OPTIMUS (M2 >=
M1 - Delta_s and its whole-form versions) is checked where M2 / M2w
exist; a violation is counted as a heuristic-order finding, not a
failure.

**C20. P4, exactly.** On every family-A instance: the minimum over h
of M2 with R = every pair (best join choice) > M1, and |M1 - M0| < 0.1
bit.

**C21. Executed instances (P1, P2).** A m <= 5, B and C m <= 3, R3
n <= 30, values as C4. Reference value: enumeration of all edge
assignments up to 30 edges; above that (R3 n = 24, 30: 36 and 45
edges) the demo's own sweep - tensors absorbed in index order into one
table over the open edges, plain modular arithmetic, no `contractio` -
which is checked against enumeration on every executed instance where
both fit. Executed configurations, each mod both primes, value against
the reference (P1) and counting ring against aggregated cost (P2), as
in T1 (every slice from its own basis tuple):

1. the unsliced tree (whole form, every pair kept) = M0;
2. M1 (halves, every pair plain, its best h);
3. M1w (whole, every pair plain);
4. M2 at its minimiser (R, h);
5. M2w at the greedy minimiser, and at the exhaustive one if different;
6. every pair rotated, halves and whole, each at its best h.

A configuration above 2^34 multiplications is not executed and is
listed.

## T3 (2026-11-24): family measurements

Output: `t3_output.txt` (`D137_PARS=t3`, one process, about 20
minutes). The same run split by family in four processes printed the
same lines. Base costs and tau reprint T0 on all 99 instances (C12).
No rerun changed a number: the code ran once on the registered
instances, then once more for the record after a self-check was added.

| prediction | result |
| --- | --- |
| P1 (values against the reference, both primes) | 504 checks on 36 executed instances, 0 red |
| P2 (counting ring = aggregated cost) | 504 checks, 0 red; no configuration over the 2^34 cap |
| P4 (family A) | **fails as stated** at m = 2 only: \|M1 - M0\| = 0.126 bit (tolerance 0.1); and its side claim is false at every m (below) |
| P5 (B, C, R3: every instance floor-decided) | **fails as stated**: B 15 of 21, C 15 of 21, R3 0 of 24 |

**Classification (C19): every instance NEGATIVE, none UNRESOLVED, no
POSITIVE test met.**

| family | floor-decided | negative by exact M2 / M2w | positive | unresolved |
| --- | --- | --- | --- | --- |
| A (33) | 0 | 33 | 0 | 0 |
| B (21) | 15 (m >= 8) | 6 (m = 2, 3) | 0 | 0 |
| C (21) | 15 (m >= 8) | 6 (m = 2, 3) | 0 | 0 |
| R3 (24) | 0 | 24 | 0 | 0 |

- On the 69 instances with exact M2 / M2w, min(M0\*, M1, M1w) -
  min(M2, M2w) is never above 0.000: no rotated scheme beats M0\* at
  all, let alone by tau. The POSITIVE line is missed by at least 1 bit
  everywhere.
- Every instance with lambda > 14 (B, C at m = 16, 24, 32) is
  floor-decided, so the all-join bounds were never needed to decide
  (they sit 20-50 bits above M0\* there).

**Family A (P4).** Join price exactly 2 in every half, so A is
join-decided at every m (alpha\* 1.37-1.74). Rotating every pair costs
0.21 bits more than M1 at m = 2, rising to 4.99 at m = 12, as
predicted. Two things were not as registered:

- |M1 - M0| is 0.126 at m = 2 (then 0.076, 0.042, ... below 0.001 from
  m = 9): the 0.1 tolerance was too tight for the smallest size.
- "No R != 0 beats R = 0" is false: at every m the M2 minimiser
  rotates exactly one pair (h = 0) and beats M1 by a sliver - 0.082
  bits at m = 2, 0.043, 0.022, 0.011, ... under 0.001 from m = 10. It
  never beats M0 (M2 > M0 at every m); the greedy M2w never leaves
  "every pair kept".

**Families B and C (P5).** From m = 8 up plain slicing is so far above
the tree (M1w - M0\* from 7 to 46 bits, M1 far more) that the floor
decides. At m = 2, 3 it does not (M1w is 1.7-4.5 bits above M0\*, and
the test asks for tau + 3 + Delta_s), so P5 fails there; exact M2 /
M2w then say negative: the greedy and the exhaustive M2w both stay at
"every pair kept" on all 12. Joins are not expensive here: the
smallest join price is 1.02-1.36, below alpha\* on every instance. On
B and C it is the plain-slicing gap, not the join price, that rules
rotation out.

**Family R3 (P5).** No instance is floor-decided: lambda is small
(1-7), so Delta_s is small, but M1w is only 1.0-9.2 bits above M0\*
and tau + 3 is 4-10.7 bits. All 24 were decided by exact M2 / M2w
(lambda = 7 at n = 160 included). Nothing beats M0\*. Against the
weaker M0 (conatus 16) a sliced scheme is cheaper on 8 instances
(n >= 60), by up to 3.13 bits (R3 160 s1, where plainly slicing four
pairs beats the conatus-16 tree): OPTIMUS at conatus 16 is weak on
these graphs, as T0's spread already said, and M0\* (conatus 1000) is
below all of them. One A3 violation under OPTIMUS (the same instance),
counted as a heuristic-order finding. The exhaustive M2w is below the
greedy on 2 instances (the greedy takes one step and stops).

**Literal clause.** M2 < M1 (rotating some pairs beats plain slicing
of the same cut, halves form) on every family-A instance and on most
small B, C and larger R3 instances, by at most 0.79 bits. Never
against the tree.

**Memory (C18).** Printed per instance. On A the slices are tiny (M1
and M2 halves: single tensors; M1w: 2^(2m) elements) against 2^(4m)
for the tree, which is the only thing slicing buys there.

**Reference values (C21).** Enumeration on 30 instances (up to 30
edges), equal to the sweep on all 30; the sweep alone on R3 n = 24, 30
(6 instances, 36 and 45 edges).

**Checks on the code.** At lambda <= 6 the new subset path for M2 must
equal T1's oracle-checked tables (it refuses otherwise), the greedy
may not go below the exhaustive minimum, every executed
configuration's cost must equal the reported one, and the survivor
totals must equal the sums of shape counts for lambda <= 14. The
classification (floor tests, margins, classes) was recounted from
`t3_output.txt` by a separate Python script: 99 of 99 agree. Plants,
each on a copy (script and log under `build/d137_t3/`):

| plant | red in |
| --- | --- |
| sweep reads a wrong entry | reference disagreement (6 of 6 instances of B) |
| enumeration with a reversed leg order | P1 (84 of 84), reference disagreement |
| exact M2: plain pairs counted 2x, not 4x | refusal: M1 from the tables differs |
| greedy M2w: plain pairs counted 2x, not 4x | refusal: greedy below the exhaustive minimum |
| M1: rows-cut exponent short | refusal: M1 from the tables differs |
| whole-network memo ignores rows / columns | refusal: greedy below the exhaustive minimum |
| survivor total drops 3^d | refusal: total differs from the shape counts |

A first version of the sweep plant (flip the last leg's value)
survived, correctly: in B every tensor's last leg is a diagonal that
is also the last leg at its other end, so the flip cancels. Replaced
by a corruption that cannot cancel.

Not covered: no independent oracle reran the family costs (the Python
oracle is too slow at these sizes); the links are the cross-checks
above and P1 / P2 on the 36 executed instances. The all-join bounds
(C16) are checked only through the survivor totals.

## T4 (2026-11-30): findings and the G3 verdict

No new computation. Every number in `findings.md` comes from the T0-T3
sections above or was read again from `t2_output.txt` and
`t3_output.txt`.

- `findings.md`: the verdict rule applied as registered (search: 0
  networks meet the POSITIVE test; families: 0 instances, so no size
  has 2 of 3 seeds; no UNRESOLVED) -> NEGATIVE, with P7's 32 strict
  wins stated beside it and the scope sentence.
- Spec: section "G3 verdict (2026-11-30)" at the end of §11; phase 3's
  last box ticked; notes at §11 item 5 and §12.1.3.
- Read again from the outputs for the findings, and differing from a
  sentence above: the literal clause holds on 24 of 33 family-A
  instances at the printed precision (the gap is under 0.0005 from
  m = 10), not "every"; on R3 the heuristic join price of the whole
  network ranges 0.91-3.39 (outside the 1-2 an optimal tree allows);
  of the 8 R3 instances where a sliced scheme beats M0 (conatus 16),
  4 rotate one pair and keep the rest, 4 slice pairs plainly and
  rotate none, and M0\* is 0.7-3.0 bits below all 8.
- KC entry: a candidate text is in `findings.md`; `claims.md` is not
  touched until the T5 reviewer agrees it is a claim (as the task
  says).

## T5 (2026-11-30): post-data review and freeze

- Reviewer: recensor-d137, scratch only (`build/d137_t5/`), own Python
  oracle written from this plan before reading `main.c`'s cost code;
  `oracle_d137.py` neither read nor run. Report:
  `consilium/recensio_d137.md`.
- Outcome: no H. NEGATIVE, none UNRESOLVED, and every headline number
  stand. The oracle reproduces the 32 wins, network 2879, all six cost
  fields on the q ≤ 2 half of the grid (10,800 of 10,800), M0opt, M1,
  M1w on the q = 3 half (5,400 of 5,400), and 599 executed sliced
  configurations (value and counted multiplications). T3 rerun in
  scratch: 517 of 517 cost lines.
- Seven M, nine L, all wording and interpretation; applied to
  `findings.md` (list in its Review section), the spec's verdict
  section and `claims.md`. The three that limit what the family half
  says: the floor test covers only schemes that slice every pair (M1);
  tree and slices were ordered with unequal effort (M2); on 29
  instances τ ≥ Δ_s(λ), so no true gain could meet the test (M3).
  `main.c` was not changed.
- New: one rotated pair gains strictly less than 1 bit on any network
  (proof in the report). Off the grid (review data, not registered)
  wins are common at large bundles, up to 0.808 bits, none at 1 bit.
- `claims.md`: Part XII, KC 62 (62.1, 62.2, 62.2.1, 62.3).
- Freeze: `./knotapel/archive.sh
  knotapel/demo_137_g3_rotated_slicing/main.c` in the default mode
  (T0, deterministic); live and snapshot outputs byte-identical.

## Design review (2026-11-06, consiliarius-d137, before any data)

Verdict: not ready for T0; four H, eight M (M1-M8), and L items (L1-L7,
L10, seeds). Where each went:

- **H1 (no power: the design forces NEGATIVE).** Accepted as the
  finding it is: the plan now registers the floor (A3) and join
  threshold (A4) as the mechanism, measures their ingredients, and adds
  the exhaustive positive-control search (the only place a positive is
  plausible). Cheaper realisations added: M2w, subsets λ', per-shape
  join slicing, best of 8 pairings in the search.
- **H2 (unit vectors and 2×2 joins inflate costs by up to ~14 bits).**
  Fixed: index removal and identification ("Slice mechanics"); plant
  "join as a tensor node".
- **H3 (pattern classes valid only on A).** Fixed: shape = fixing set
  with closed-form counts; exact to λ ≤ 14, floor and all-join bound
  above; one network and ordo per shape.
- **H4 (attribution).** Fixed: positive must beat M0\*, M1 and M1w by
  τ, replicated on 2 of 3 seeds; in the search, optimal trees by DP.
- **M (fairness and wording):** OPTIMUS parity, limen 0 (M7); apex and
  slab for every method (M2); M1 labelled as the weak baseline (M1);
  AKK nuance and scope sentence (M8); P2 through a counting ring on
  independently built slices (M4); generator specs (M5); R3
  orientation rule registered and both reported (M3); brute-force caps
  per family (M6).
- **L:** columns joins σ and X and the full state table (L1); survival
  over Z (L2); "unpaired diagonals sliced in every method" removed (L3);
  P5 folded (L4); costs in magnus (L5); zero slices on copy tensors
  noted for R3 (L6; absorbed edge tensors make it moot for the copy
  legs); h range −1…λ (L7); seeds and generator registered (L);
  feasibility of enumeration bounded at λ ≤ 14 (L10).
- **Not taken:** M1p(W), a greedy slicing optimiser at matched memory
  (review §3). It bears only on the literal clause, which is reported
  against M1 with its label; the review itself expects the literal
  clause negative against M1p wherever the central one is.

## Second design review (2026-11-06, consiliarius-d137, v2, before any data)

Verdict: ready for T0 once its M items are settled; no H. All four H
fixes landed; state table and shape counts transcribed exactly. Where
each went (`consilium/consilium_d137_ii.md`):

- M1 (P4 false by construction, R = ∅ = M1): P4 restated, tolerance on
  M1 vs M0.
- M2 (join-decided is heuristic; undecided instances; floor margin):
  UNRESOLVED state, join-decided descriptive only, floor-decided needs
  τ + 3 bits.
- M3 (partition tree cannot be built by contractio): costed by the
  demo's order evaluator.
- M4 (symmetric bundles, s = 0 degenerate, p vacuous at q ≤ 2):
  asymmetric (s_tb, s_lr), (0, 0) dropped, p only at q = 3.
- M5 (per-side joins; kept pairs): per-side in halves, tied in whole;
  M2w gains the kept state (3^λ in the search, greedy in families).
- M6 (favourable endpoints rare at random): correlated-endpoints knob
  c ∈ {0, 1}.
- M7 (search detects only 1-2.27-bit wins): P7 reports the margin
  distribution and every strict win.
- M8 (R3 pairing ≈ random): minimum-cost matching on graph distance;
  unpaired leftovers stated.
- L3 (A3 needs DP on both sides): reworded; P3 an implementation
  check. L4: A3b sanity checks. L5: DP in u64/u128, checked against
  all-trees brute force and ≤ OPTIMUS. L6: all pairings at λ ≤ 4. L7:
  leg cap resampling declared, parallel edges allowed. L8: literal
  clause wording. L9: orientation tie-break. L10: ⌊·⌋/⌈·⌉ halves. L1
  (per-side choice) = M5; L2 (A shapes symmetric) harmless, no change.
- Grid now 3,600 networks; budget raised from 2 h to 4 h (the kept
  state and the c knob cost more DPs; the review's estimate ~3 h).

## Open for Fran

- **v2 questions, decided 2026-11-06:** grid as drafted (since revised
  by the second review, see above), M1p dropped, a second review done.
- **Q4. Start T0** on v3 (generators, sizes, M0 and M0\* only; the
  τ calibration). Recommend: yes; no third review - the second found no
  H and every M is placed above.
