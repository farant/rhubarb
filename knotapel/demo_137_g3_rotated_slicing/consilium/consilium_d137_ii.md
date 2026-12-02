# Second design review of D137 v2 (consiliarius-d137, 2026-11-06, before any data)

Saved by the parent session from the reviewer's three messages (the
first was cut in delivery at the start of M2 and resumed in part 2). No
registered measure was computed; new work = algebra and rough timing.

**Verdict: ready for T0 once the M items are settled. No H.** All four H
fixes landed; the state table and shape counts are transcribed exactly.
Remaining: three well-posedness points (M1–M3), search-grid weaknesses
(M4–M7), R3 pairing (M8).

## 1. Did H1–H4 land?

- State table matches: rows a→a, Z→−Z, |01⟩→−|10⟩, |10⟩→−|01⟩,
  ‖b‖² = 2, 2, 1, 1; columns σ special (‖σ‖² = 2), |00⟩/|11⟩ fixings, X
  a join (‖X‖² = 2); both μ formulas; h range −1…λ.
- Shape counts: rows slices with fixing set F number
  Σ_{d=f..h, μ≠0} C(λ−f, d−f)·2^f - correct; "columns analogously" holds
  (|00⟩/|11⟩ give 2^f, X plays Z's role). Survival over Z, weights mod p:
  correct.
- H1: taken as the finding; reframing honest; Scope sentence right.
- H2: correct; side effect - joins add no tensors, so search networks
  stay ≤ 12 tensors for the DP.
- H3: correct. L1: per-side join choices unspecified (see M5). L2: on A,
  2^12 shapes cost the same as count classes - harmless.
- H4: rule correct. **M3:** the M0\* "tree induced by the quadrant
  partition (halves with cut legs open)" cannot be built with
  `contractio_ordinare` (closed networks only). Specify the costing,
  e.g. take the OPTIMUS order of the half with cut legs fixed and re-cost
  that order with the legs open in the demo's own evaluator (costs an
  order only; not P2's forbidden counter).

## 2. Verdict rule and predictions

**A3 is a theorem in every variant.** A join network is the all-fixed
network plus one index shared by two different tensors (x and u always
in different quadrants); a sliced join doubles the count of fixed
networks; for any pairwise tree every step's union only grows when an
index is added.

- M2 halves vs M1: M2 ≥ N_r·2^{o_r}X_r + N_c·2^{o_c}X_c ≥
  (N_r + N_c)/4^λ · min(M1_r, M1_c) = M1·2^(−Δ_s) (N = surviving slices,
  o = plainly sliced non-crossing cut edges, X = per-slice cost of the
  fully fixed halves).
- M2w vs M1w: rows and columns groups share the same fixed whole
  network; exact.
- Subsets λ': bound M1 − Δ_s(λ') ≥ M1 − Δ_s(λ) (Δ_s grows with λ).
- Pairings: M1, M1w do not depend on the pairing.
- The products term (one multiply per slice) is on both sides.

**L3:** A3 needs DP-optimal trees on both sides of the same scheme, not
M0opt. Reword to "every contraction in M1, M1w, M2, M2w by DP"; P3 is
then an implementation check (fails only through a bug).

**L4:** with DP everywhere, M0opt ≤ M1 and M0opt ≤ M1w are theorems; in
the search POSITIVE reduces to min(M2, M2w) ≤ M0opt − 1. Register
M0opt ≤ M1, M0opt ≤ M1w as free sanity checks.

**M1 — P4 false by construction.** M2 includes λ' = 0 (= M1), so
M2 ≤ M1 always. Restate as "no λ' > 0 beats λ' = 0", or "M2 restricted
to λ' = λ > M1". "M1 = M0" cannot be exact (products and final steps
differ): give a tolerance (e.g. |M1 − M0| < 0.1 bit) or the exact
relation. P5 and the verdict unaffected.

**M2 — "join-decided" and undecided instances.**
- α ≥ α* is a heuristic label (assumes equal join prices); with subsets
  and per-shape join slicing it does not imply M2 > M1, nor M2 > M0\*
  unless M1 ≥ M0\* + τ. Keep it descriptive; decide on exact M2
  (λ ≤ 14) or the floor.
- "NEGATIVE otherwise" absorbs instances the bounds cannot decide
  (λ > 14, not floor-decided, all-join bound not below threshold). Add
  an "unresolved" state, or require NEGATIVE to list them by name.
- The floor uses OPTIMUS M1 to skip M2; if OPTIMUS overestimates M1 a
  positive could hide. Require τ plus a few bits for "floor-decided", or
  note the B/C margins are tens of bits.

**M7 — the search detects only a narrow band.** With DP trees any win is
≤ Δ_s(λ) (M2 ≥ M1 − Δ_s, M1 ≥ M0opt): 1.19 bits at λ = 2, 1.68 at 4,
2.27 at 6. The 1-bit POSITIVE threshold catches only 1–2.27-bit wins;
λ = 2–3 cells nearly powerless. A 0.3-bit strict win would matter
(refutes the "forced" conjecture at small scale). Fix: register and
report the distribution of M0opt − min(M2, M2w), flag any value > 0 as
"rotation strictly wins" under its own label; keep 1 bit for POSITIVE.

## 3. The positive-control search

- Subset DP = optimal pairwise tree under contractio's measure
  (2^|open(A) ∪ open(B)| per step, open(S) = XOR of leg masks). It
  allows outer products (OPTIMUS prefers connected pairs) - only makes
  M0opt stronger. Fine if M1, M1w, M2, M2w in the search use the same
  DP; state that outer products are allowed.
- **L5:** DP in u64/u128 with an overflow guard, magnus only for
  aggregation (~100× slower inside). Check DP against brute force over
  all pairwise trees at n ≤ 6 (945 trees), and DP ≤ OPTIMUS on every
  network - not "against OPTIMUS where optimal by exhaustion" (circular).
- Runtime (C, rough): one 12-tensor DP ≈ 531k splits, 1–2 ms. M2w: one
  DP per kept-join set, per group, per pairing (8 × 2 × 2^λ; ~400 DPs
  per network averaged over λ = 2–6). q = 3 cells (~800 networks)
  ≈ 10 min; q ≤ 2 negligible; halves ≤ 6 tensors trivial. Subsets and h
  reuse one table of c(K). 2 h plausible except M5(a).

**Coverage gaps:**
- **M4 — symmetric side bundles; s = 0 degenerate.** s = 0 splits the
  network into TL∪BR and TR∪BL; the tree contracts them separately; a
  quarter of the grid wasted. Most promising regime is asymmetric (few
  left/right edges with dense top/bottom or the reverse: the rows cut is
  almost only diagonals, M0 may sit near M1). Fix: (s_top/bottom,
  s_left/right) ∈ {0, 1, 2, 4}² minus (0, 0). p matters only at q = 3
  (q = 1 no intra edges; q = 2 one forced edge): ~800 networks duplicate
  other cells; spend them on asymmetric cells.
- **M5 — per-side join choice; pairs kept as edges.**
  (a) Top and bottom joins can be sliced independently: natural and
  cheap in the halves form; in the whole form exhaustive per-side choice
  is 4^λ networks per group per pairing (λ = 6: ~65k DPs, ~6 h for q = 3)
  - breaks the budget. Register one option: tied (2^λ), per-side (4^λ
  with a grid cut), or greedy per-side. Same in the families (4^14
  infeasible).
  (b) Missing realisation: in the whole form leave unrotated pairs
  unsliced as ordinary diagonal edges; λ' = 0 is then M0opt (M0 in the
  families) and "does any λ' > 0 beat λ' = 0" is the cleanest AKK test.
  Floor holds: M2w-kept ≥ (plain slicing of R, rest kept) − Δ_s(|R|) ≥
  M0opt − Δ_s(λ). Three states per position (kept / fixed / joins kept,
  joins tied): 3^λ = 729 at λ = 6, ~8 × 2 × 729 DPs ≈ 12 s per
  worst-case network.
- **M6 — favourable endpoint structure is rare at random.** Joins are
  cheap when each pair's x and u sit on tensors already joined by a top
  edge and y, v by a bottom edge (left/right for columns). Fix: a
  registered "correlated endpoints" knob, side edges placed at pair
  endpoints with probability c ∈ {0, 1}.
- **L6:** all pairings where λ! ≤ 24 (λ ≤ 4); 8 registered at λ = 5, 6
  (8 of 720 at λ = 6 is sparse; say so).
- **L7:** what happens when a draw exceeds the 16-leg cap (resample;
  declare the bias); are parallel edges between two tensors allowed?

## 4. Dropping M1p

Acceptable with the literal clause reported against M1 under its label.
**L8:** since M2 contains λ' = 0, "M2 < M1" means some λ' > 0 helps;
report exactly that, never "the literal clause is satisfied" without
the label.

## 5. Family specs

- R3 edge-tensor absorption into the lower-id endpoint changes no cost
  (each vertex keeps 3 legs, each edge one index); only values, seen by
  P1. The plan's "L6 moot" is half true: a vertex tensor stays a copy
  only on legs it does not own; inconsistent fixings there still give
  zero slices (minor, descriptive).
- **M8 — pairing by minimum id distance ≈ random** (ids carry no
  geometry), handicapping M2 on R3 where pairing decides α. Fix:
  minimum-cost matching on dist(x, u) + dist(y, v) by BFS inside each
  half (Hungarian, or exact since λ ≤ 9), or best of 8 registered
  pairings. State which leftover diagonals stay unpaired when
  #TL–BR ≠ #TR–BL (e.g. highest cost after matching).
- **L9:** "maximise λ" needs a tie-break (smaller columns cut, then
  lower vertex id).
- **L10:** n = 30 gives halves of 15; state the split as ⌊·⌋/⌈·⌉ and
  check every registered n.
- B and C precise enough. Findings note: with pairing by k, B's rows
  top joins run along the aligned rungs (cheap), bottom joins and both
  columns joins are random rungs - expected, not a bug.

## Must fix before T0 (all M; no H)

- M1: P4 restated (λ' = 0 makes M2 ≤ M1; "M1 = M0" with a tolerance).
- M2: "unresolved" verdict state, join-decided caveat, floor-decided
  margin.
- M4: asymmetric side bundles; drop s = 0 and the vacuous p cells.
- M5: register the per-side join option; add "unrotated pairs kept as
  edges" to M2w.
- M8: R3 pairing by graph distance.
- M7: report the margin distribution, flag any strict win.

Can follow in T1: M3 (partition-tree costing), M6 (correlated-endpoints
knob, ideally before the search runs), L1–L10.
