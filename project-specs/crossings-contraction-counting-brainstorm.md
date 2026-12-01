# Crossings, Contraction, and Counting

An experimental program in rhubarb, following the October 2026 ETH papers · Oct 27, 2026 · @Fran Arant

*Revised Oct 27, 2026 (Claude) after reading both papers in full at their core, both Lean statement files, and the README of Anthropic's formalization. Changes are marked* (rev. 10-27); *§11 records what was measured and what was not.*

## 1. Purpose and scope

This program tests whether the techniques behind the two October 2026 refutations of the Exponential Time Hypothesis give real speedups on real problems, built in rhubarb in C89. The first concrete target is an exact tensor-network contraction library, validated on knot invariants, then used to test the papers' tricks on non-planar networks.

Sigla used below:

| Siglum | Work |
| --- | --- |
| ANT | Anthropic, *A 2^o(n) Time Algorithm for 3-SAT* (Oct 26, 2026) |
| OAI | OpenAI, *The Exponential Time Hypothesis is False* (Oct 17, rev. Oct 25, 2026) |
| ANT-L | ANT's Lean 4 formalization and README, `../formal-math/eth/` (clone of github.com/anthropics/formal-math, 16a5ce4) *(rev. 10-27)* |
| OAI-L | OAI's Lean 4 formalization, `../math/lean/OAI/Algorithms/SubexponentialSAT/` (clone of github.com/openai/math, 7ef5c0cc5) *(rev. 10-27)* |
| AVW | Alman and Vassilevska Williams, *Truly Subquadratic 3SUM and Truly Subcubic APSP via Triangles in Sparse Lopsided Graphs* (arXiv:2610.06783), formalized in `../formal-math/3sum-apsp/` *(rev. 10-27)* |
| FTS | OpenAI, *Finite tensor savings and exact Fourier circuits* (Sep 25, 2026), `../math/preprints/` *(rev. 10-27)* |

Both clones are read-only research data: nothing in them is built or run from inside rhubarb.

**In scope**

- Exact counting and sum-product evaluation: model counting, partition functions, knot polynomials, graph polynomials.
- Contraction-order search, slicing, and crossing decompositions in the style of ANT.
- Evaluate-then-interpolate arithmetic in the style of OAI, used as an engineering tool.

**Out of scope**

- Implementing either paper's full recursion. Both are galactic: ANT's bound beats brute force only past n > 10^10000 for 3-CNFs with 5n clauses.
- Optimization problems in the max-plus sense (shortest paths, MAP inference), except by encoding them as counting (see 3).
- Approximate or floating-point inference.

**Definition of success:** a contraction engine that reproduces every tabulated Jones polynomial, breaks `laqueus`'s 24-crossing ceiling, and gives a measured answer, positive or negative, on whether a crossing decomposition beats plain slicing on at least one non-planar benchmark.

## 2. Background: the two techniques

Both papers break the same working assumption: that a sum over a structured problem costs about 2^(width of the best cut). Each rewrites the problem as a **signed combination** of related problems that decompose better than the original, and lets cancellation do the work.

### 2.1 ANT: crossing decomposition with a per-term contraction order

1. The formula becomes a network: nodes hold local variables, edges are equality tests, and the count is a sum of products over the network (ANT eq. 2, Definition 2).
2. A function **factors through c bits** if it is a sum over 2^c products of a row-side function and a column-side function (Definition 1). Merging and cutting nodes only rearrange the sum; the cost is set by bits crossing between groups.
3. Nodes are placed on a grid. The two diagonals of each rectangle form a **crossing** \[x = v\]\[y = u\], which costs full price whichever way the grid is merged.
4. The **eight-square identity** (Degen 1818, Graves 1843; octonion sign table σ) rewrites 2·\[crossing\] = R + C, where R is cheap with rows merged and C is cheap with columns merged (ANT eq. 31).
5. Per 3-bit block, both directions together cost 11 bits instead of 12. Grouping terms by how many blocks take C gives polynomially many pieces A\_0 … A\_t (Lemma 2).
6. Each expansion term merges rows or columns, whichever is cheaper, then recurses. Exponents shrink by ρ = 11/12 per level (Proposition 3).
7. This escapes the Austrin–Kaski–Kubjas lower bound for single-contraction-tree algorithms because different terms are contracted in different orders (ANT Appendix G).
8. Appendix B improves ρ to 1/√2 using operators on Q\[t1, t2, …\] (the Heisenberg vertex algebra); bit costs become logarithms of partition numbers.
9. *(rev. 10-27)* **The one-bit form (ANT-L README, ANT Appendix H).** Per bit, the crossing is a SWAP, and SWAP = I − 2·P, where P projects onto the singlet (|01⟩ − |10⟩)/√2; 2P has integer entries 0, ±1. In indicator form: \[x = v\]\[y = u\] = \[x = u\]\[y = v\] − \[x ≠ y\](−1)^x · \[u ≠ v\](−1)^u. Grouping the 2^λ terms by the number i of singlet factors gives λ+1 pieces, each with (row rank)·(column rank) ≤ 12^λ, against 16^λ for the crossing: about log₂ 12 ≈ 3.58 bits per bit instead of 4. Counted by ranks this beats the eight-square route (3 + 6 + 2 = 11 of 12, about 3.67 per bit). Counted naively by bits it gains nothing (Appendix H, "for N = 2 … no gain"); the gain lives in the singlet/triplet eigenbasis. The README offers this paragraph as the whole key idea, from which a model can rederive the refutation of ETH. Measured in §11.

### 2.2 OAI: deform, separate, interpolate back

1. Each variable occurrence is replaced by a linear form depending on a parameter T, equal to the original variable at T = 0 (OAI §2.3).
2. At chosen points T = 1 … Q, each clause depends only on its own group plus a few shared integer "measurements"; enumerating measurement values and per-group assignments evaluates the sum there (§2.4).
3. The value at T = 0 is recovered by Hermite interpolation from Taylor coefficients at those points (§2.5).
4. Keeping the deformation's degree R much smaller than Q uses commuting swap permutations and binomial concentration (§2.7, §4).
5. General formulas use sparsification, expander-code parity tests, and the Beigel–Tarui polynomial for counting mod 2^(n+1) (§5, §6).
6. Appendix D gets the sharper bound by Boolean tensor contraction with 2-adic tapered Hermite recovery.

### 2.3 Side by side

|  | ANT | OAI |
| --- | --- | --- |
| Core move | Exact identity splits crossings; each term picks its own merge direction | One-parameter deformation; evaluate at easy points; interpolate to T = 0 |
| Key algebra | Octonions (eight-square identity), or per bit the singlet projector *(rev. 10-27)*; Heisenberg operators | Low-degree polynomials in commuting permutations; Beigel–Tarui |
| Arithmetic | Exact integers | Exact rationals and residues mod 2^p |
| Bound | 2^O(min{km/√log m, k²n log log n/√log n}) | 2^O(n log log n/√log n), or 2^O(n/√log n) at fixed density |
| Portability | Local gadget; slots into tensor contraction | Heavier machinery; likelier to feed theory first |
| Lean statement *(rev. 10-27)* | `MainResults.lean`, 182 lines, Mathlib only, on Mathlib's `Turing.FinTM2` | `SqrtLog/StatementCanonical.lean` on its own `PrimitiveMachine` (multi-tape, {0, 1, blank}, one cell per step; about 30 lines in `Computation.lean`) |
| Lean proof *(rev. 10-27)* | 1,047 files, about 152k lines; Comparator with the `nanoda` kernel on | 3,977 files, about 710k lines; Comparator config has `nanoda` off |

Both papers state Lean checks of their main theorems, and both note that AI models wrote and reviewed the formalizations. Treat the results as strongly supported but not yet human-reviewed. *(rev. 10-27)* What a machine cannot check is whether each statement file says what the paper says; both are short enough for a person to read, and that reading is the highest-value review either result can get. An independent group led by Impagliazzo, Paturi and Williams is examining OAI (`../math/history.md`, Oct 26).

### 2.4 Lineage *(rev. 10-27)*

Where ANT's move sits among older ideas (a conversation with Fran, 2026-10-27):

- **Kron, tensor analysis of networks (1939) and diakoptics.** Treat a circuit as a tensor with a connection tensor between reference frames; *tear* it along a few branches, solve the pieces, reconnect with a correction whose size depends only on the torn interface (in modern terms a low-rank, Woodbury-type update). The shape is ANT's: cut at the expensive interface, pay only for the interface, and choose the frame in which the interface is cheap.
- **What changes for counting.** Kron's algebra is linear: tearing k links costs a rank-k correction, polynomial. Counting is multilinear: cutting k indices means summing over all 2^k values on the cut. That is *slicing* in tensor-network practice (the T5 follow-on "min-fill and slicing").
- **ANT = slicing with a better basis on the cut.** A crossing does not need full rank across the cut if expanded in the right terms (eight-square identity; SWAP = I − 2·singlet per bit), so each cut bit costs less than a factor 2: 16 → 12 per bit pair, ρ = 11/12, then 2^o(n) by recursion.
- **Closest relatives.** Valiant's holographic algorithms (2004; Cai and others): change the basis on every edge so the problem becomes a planar perfect-matching count (FKT). "Change basis so the hard part factors" and "planarity is what is cheap" are both ANT's themes. The vertex model's turning numbers (5) are a small cousin: local edge phases turn the global loop count into a product of local weights.
- **The Kauffman bracket as a model of both papers.** Its skein relation (crossing = A·smoothing + A⁻¹·smoothing) is a crossing decomposition into planar pieces, ANT's move; the state sum expands every crossing, the vertex model expands none and contracts, and ANT sits between. Computing it by evaluation at chosen points and interpolating back is OAI's move. Phase 1 built both halves exactly, with an answer key at every step.

## 3. Target domains

The techniques apply wherever a problem is a large sum of products over structured variables and the cost is set by cut width or treewidth. Rows are ordered by how directly the ideas plug in; the fit column is a judgment, not a result from either paper.

| Domain | Example algorithms and tools | Fit |
| --- | --- | --- |
| Tensor-network contraction | Quantum-circuit simulation (cotengra-style path search, slicing); Ising/Potts partition functions; LDPC weight enumerators and ML decoding | Direct: same cut and slicing vocabulary as ANT |
| Model counting | #SAT and weighted model counting (sharpSAT, d4, ADDMC, DPMC, TensorOrder); probabilistic programming (ProbLog, Dice); reliability analysis; quantitative information flow | Direct |
| Exact probabilistic inference | Variable elimination, junction tree, Bayesian-network and MRF marginals; pedigree likelihood (Lander–Green, Elston–Stewart) | Strong: ETH-based optimality of treewidth DP is gone |
| Database queries | Counting query answers; functional aggregate queries (FAQ); Marx's ETH-based submodular-width hardness | Theoretical opening; practical engines differ |
| Combinatorial counting | Chromatic and Tutte polynomials, network reliability, independent sets, matchings, colorings, the permanent | Strong; OAI already gets subexponential colorings and matchings |
| Parameterized algorithms | Treewidth DP (Dominating Set, Steiner Tree, Hamiltonian Cycle); 2^O(√n) planar-separator algorithms | Worth revisiting; many were ETH-optimal |
| Algebraic complexity | Matrix-multiplication tensor rank; sum-of-squares (Hurwitz) problems; decomposition search | Design principle from ANT Appendix H |
| Cryptanalysis | Goldreich-style local one-way functions | Narrow (OAI Cor. C.2); deployed crypto unaffected |

**Where the techniques do not help**

1. **Optimization in max-plus form.** The identities need subtraction, which max-plus arithmetic lacks. Viterbi, shortest paths, MAP inference and side-chain packing must first be encoded as counting (weights as exponents of a polynomial), at a cost.
2. **Low-treewidth structure.** HMMs, phylogenetic trees and other near-tree problems are already cheap; there is nothing to save.
3. **Orthogonal-Vectors-based bounds.** Lower bounds for edit distance and longest common subsequence mostly also follow from the OV conjecture, which neither paper refutes. *(rev. 10-27)* The other two pillars of fine-grained complexity fell the same month: AVW gives 3SUM in O(n^1.9992) and APSP in O(n^2.99942) on a word RAM (Lean statements in `../formal-math/3sum-apsp/EndStatement.lean`). So lower bounds resting on 3SUM or APSP alone are also gone; OV is the hypothesis left standing.
4. **Deployed cryptography.** AES, RSA, elliptic curves and lattice schemes never rested on ETH.

## 4. Companion techniques

Six techniques share the papers' grain: exact identities, signed cancellation, factorization across cuts, and bit-level group structure. They are ordered by expected payoff; all are hypotheses to test, not established results.

| # | Technique | Pairs with | Expected payoff | Risk |
| --- | --- | --- | --- | --- |
| 4.1 | Walsh–Hadamard transform, including an octonion-twisted variant | ANT's parity hyperedge \[x ⊕ y ⊕ u ⊕ v = 0\]; the octonions are a twisted group algebra of Z₂³ | Local group sums in O(N log N) instead of O(N²); branch-free XOR/add/subtract inner loops | *(rev. 10-27)* Associativity is not needed: σ acts block by block, so the transform on 2^(3t) entries is a Kronecker product of t 8×8 matrices and is fast by that structure alone (FTS shows even the axis-by-axis algorithm is not optimal, but only existentially). With the singlet route (4.7) the twisted variant may not be needed at all |
| 4.2 | Wrapping arithmetic mod 2^64, and multimodular CRT | Both papers' exact arithmetic; OAI works mod 2^(n+1) natively | Exact signed cancellation at machine speed; C89 unsigned overflow is defined | Counts above 64 bits need several primes plus reconstruction. *(rev. 10-27)* Incompatible with crossing decompositions as stated: they compute 2^(t\|R\|)·Z (or 2^λ·\[crossing\] per singlet expansion) and divide at the end, and mod 2^64 that division destroys the low bits. Mod 2^64 serves plain contraction (C1–C4); C5 needs odd primes, or t\|R\| extra bits of 2-adic precision |
| 4.3 | Holographic algorithms and planar Pfaffians (FKT) | ANT crossing gadgets; precedent Curticapean–Xia | Handle a few crossings in near-planar graphs cheaper than the 4^g Pfaffians of genus g | Most speculative; needs a Pfaffian |
| 4.4 | Component caching and hash-consing across terms | ANT's (t+1)^\|R\| expansion terms, which share most of their structure | Large practical cut in distinct terms, as in sharpSAT's component cache | Hashing overhead; unclear hit rates |
| 4.5 | Contraction-order search extended to choose decompositions | ANT's single row/column choice per term | A finer optimizer picks which crossings to expand and how each term contracts | Search cost; needs good heuristics |
| 4.6 | Monte Carlo over expansion terms | ANT's term sum | Sample terms instead of summing all | The sign problem from quantum Monte Carlo; long shot |
| 4.7 *(rev. 10-27)* | Block-sparse tensors with sector labels | The one-bit form (2.1, item 9): after a per-bit-pair change to the singlet/triplet basis, each piece A\_i is block-diagonal by the number of singlet positions | The rank saving becomes real index-space saving; this is how DMRG and ITensor handle conserved quantum numbers | Sector bookkeeping overhead; the sectors are Hamming-weight classes, not products of bits, so C1 cannot stay purely dense-binary |

**Main bet:** 4.1 + 4.2 + 4.4 together, inside a small C89 contraction engine, are the cheapest path to a measured answer (see 8). *(rev. 10-27)* Revised: 4.7 + 4.4 with multimodular arithmetic (4.2, odd primes) for the decomposition experiments; 4.1 only if the eight-square route is pursued as a comparison.

## 5. Existing rhubarb libraries

rhubarb already has an exact-arithmetic stack that covers the reference path and most of the reconstruction path. Surveyed from `include/` on 2026-10-27.

| Library | What it provides | Role in this program |
| --- | --- | --- |
| `congruentia` | Z/n for n < 2^32, 64-bit products, inverses, deterministic Miller–Rabin, prime search, CRT (`congruentia_restitue`) | Hot-path arithmetic; multimodular reconstruction |
| `magnus` | Exact big integers, s64 fast path, Euclidean division | Reconstructed counts; reference values |
| `fractio` | Exact rationals in canonical form | Interpolation weights on the reference path |
| `polynomium` | Exact Laurent polynomials Z\[t, t⁻¹\] | Knot polynomials, generating functions. *(rev. 10-27)* Has evaluation (`polynomium_valor`) but no interpolation |
| `anulus` | Ring vtable: Z, Q, Z\[t, t⁻¹\], Z/n (`anulus_residuorum`) | Ring-generic reference algorithms |
| `matrix` | Exact matrices over any `anulus`: Bareiss determinant, rank, nullspace, Hermite and Smith forms | Interpolation systems; FKT determinants; *(rev. 10-27)* exact ranks of decomposition pieces (§11) |
| `cyclotomia` | Exact Z\[ζₙ\] with big-integer coefficients | Knot invariants at roots of unity (knotapel uses ζ₈) |
| `quaternio` | Quaternions over any commutative ring | Template for an octonion sibling |
| `reticulum` | Exact Gram–Schmidt, LLL, short vectors | Not needed initially |
| `sors` | Seeded deterministic PRNG (PCG32, SplitMix64) | Reproducible random instances and fuzzing |
| `mensura` | Nested measurements bound to runs, machine and commit | Benchmark recording across phases |
| `laqueus` | Exact polygonal knots in Q³; Kauffman bracket, Jones, Alexander. Bracket by 2^c state sum, capped at 24 crossings | First consumer and first oracle. *(rev. 10-27)* Its PD readers already build a rotation system to check planarity (V − E + F = 2, `include/laqueus.h:229-236`), so faces of the diagram are available to the vertex-model builder (C9) |
| `tabula_nodorum` | 12,966 prime knots up to 13 crossings (KnotInfo PD codes), Jones and Alexander computed via `laqueus` and matched to KnotInfo | Correctness oracle |
| `plexus` | Exact braid groups B\_n | Braid-closure test networks |

**Why knot invariants come first.** The Kauffman bracket is a tensor-network contraction: each crossing is a small tensor and the diagram is the network. Knot diagrams are planar, so a good contraction order drops the cost from 2^c to roughly 2^O(√c). Correct answers are already tabulated, and breaking the 24-crossing cap pays off for knotapel whatever the research outcome.

*(rev. 10-27)* **The bracket is not local as a state sum.** Each crossing's two smoothings are local, but the factor d^(number of loops) counts loops globally, so "each crossing is a small tensor" needs one of two formulations:

1. **Vertex model (recommended).** Binary index per arc, the U_q(sl₂) R-matrix at each crossing, and a turning factor (−A²)^(±1/4 per quarter turn) along each arc. Every smoothing loop is a simple closed curve with turning number ±1, so summing the label over each loop gives −A² − A⁻² = d from purely local factors. This needs turning numbers, which a PD code does not carry directly: either derive an orthogonal drawing from the rotation system (Tamassia-style flow: angles of 90° at crossings, face sums of ±360°), or start from braid words (`plexus`), whose closures have a natural height function and give the quantum trace.
2. **Temperley–Lieb contraction.** Indices are crossingless matchings of tangle boundaries, with Laurent-polynomial coefficients; the classical fast method, but not binary-indexed.

Option 1 keeps C1's binary indices, which is ANT's setting, so the same engine serves the knot phase and the decomposition phase.

*(rev. 10-27)* **The skein relation is ANT's move in miniature.** Kauffman's crossing = A·(one smoothing) + A⁻¹·(the other) writes a crossing as a signed sum of two terms, each cheap in a different direction, and the bracket sums over per-crossing choices: the same shape as ANT's row/column choice. In knot diagrams the crossings are vertices of a planar network, so no trick is needed to contract them; G3 asks whether the generalized move (singlet or octonion pieces) buys anything on non-planar graphs.

## 6. New components

Eight components are needed; C1 and C2 are the core, and the rest arrive by phase (see 8). Names are working names, unsealed. *(rev. 10-27)* Nine with C9. General algorithms (C1–C4, C6, C8) belong in the house tier (`include/` + `lib/`), as `magnus` → `fractio` → `polynomium` did; knotapel consumes them.

| ID | Component | Requirements | Phase |
| --- | --- | --- | --- |
| C1 | Contraction core | Dense tensors with labeled binary or small-domain indices; pairwise contraction; slicing over chosen indices; element type = u32 residue mod p (hot) or `anulus` element (reference); deterministic output; peak-intermediate-size accounting. *(rev. 10-27)* Phase 3 adds block-sparse tensors with sector labels (4.7) | 1 (3 for sectors) |
| C2 | Contraction-order finder | Greedy (min size growth) and min-fill heuristics; cost model = peak intermediate size and total multiply-adds; emits a contraction tree consumed by C1; deterministic tie-breaking | 1 |
| C3 | Multimodular driver | Prime selection via `congruentia_primus_infra`; run C1 once per prime; reconstruct with `congruentia_restitue` into `magnus`; stop when reconstruction stabilizes across one extra prime | 1 |
| C4 | Interpolation mod p | Lagrange (and Hermite, if needed) interpolation over Z/p from evaluation points; feeds `polynomium` after CRT. *(rev. 10-27)* `polynomium` has no interpolation, so C4 starts from scratch, probably as a sibling of `polynomium` | 1 |
| C5 | Crossing decomposition | *(rev. 10-27)* First the one-bit singlet pieces of 2.1 item 9 (integer entries, no σ table), realized through C1's sectors; then the eight-square pieces of ANT Lemma 2 (σ table, R and C per block, A\_i coefficients) as a comparison; expand chosen crossings in a network into signed sub-networks, each with its own contraction order; later, the ρ = 1/√2 pieces of ANT Appendix B | 3 |
| C6 | Walsh–Hadamard transform | In-place FWHT over Z/p and mod 2^64; then an octonion-twisted variant using σ (*rev. 10-27*: as a Kronecker product of 8×8 blocks, see 4.1); used inside C1 for parity-structured local sums | 3 |
| C7 | DIMACS CNF reader | Parse standard `.cnf` files into C1 networks (clause tensors plus variable equality trees) for #SAT benchmarks | 2 |
| C8 | Pfaffian | Exact Pfaffian over an `anulus` (sign-correct, not √det) for the FKT route of 4.3 | 4, optional |
| C9 *(rev. 10-27)* | Vertex-model builder | PD code (via `laqueus`'s rotation system) or braid word (`plexus`) → binary-index network: R-matrix per crossing, turning factors per arc; checked against the `laqueus` state sum before anything else | 1 |

**Not needed:** a full ANT or OAI recursion, floating-point paths, or a general hypergraph partitioner in phase 1.

## 7. Architecture

Every result is computed twice, on a fast specialized path and a slow generic one, and accepted only when the two agree exactly.

&#91;embedded content: architecture · hot path and reference path\]

The hot path never touches big integers or polynomials in its inner loop; the reference path never needs to be fast.

1. **Hot path.** C1 kernels are specialized to u32 residues mod a prime p, with `congruentia` operations inlined: no function pointer and no pool allocation per element operation.
2. **Polynomials by evaluation.** For polynomial-valued answers such as the Kauffman bracket in Z\[A, A⁻¹\], evaluate at enough points mod each prime, contract scalars, then interpolate (C4) and reconstruct (C3) into `polynomium`. This is OAI's evaluate-then-interpolate idea used as an engineering tool. *(rev. 10-27)* The vertex model's quarter-turn factor is a fourth root of −A². Work mod primes p ≡ 1 (mod 4), so that i exists, evaluate at points ω ∈ Z/p and set A = i·ω²: then −A² = ω⁴, each quarter turn contributes ω^(±1), and C4 interpolates the result as a Laurent polynomial in ω. With a height function instead (cups and caps, as in braid closures) only half turns occur, each contributing (−A²)^(±1/2) = ±iA.
3. **Reference path.** The same network contracted with `anulus` elements. It is ring-generic and slow, and it is the oracle for the hot path.
4. **Mod 2^64 shortcut.** When the answer fits in 64 bits, one pass with wrapping unsigned arithmetic replaces the multimodular loop. C89 defines unsigned wraparound; a 64-bit `unsigned long` assumes LP64, which holds on macOS arm64 and Linux x86-64. *(rev. 10-27)* Not for decomposed networks: their final division by a power of two needs odd moduli (4.2).
5. **Determinism.** Fixed tie-breaking in C2 and seeded `sors` instances give the same output on every machine and optimization level, matching rhubarb's existing convention for `magnus` and `cyclotomia`.
6. **Measurement.** Every run records peak intermediate size, multiply-adds and wall time through `mensura`, tied to machine and commit.

## 8. Work plan

Four phases, each closed by a gate with an exact pass condition; phase 1 has value on its own even if every later gate fails.

&#91;embedded content: roadmap · 4 phases, 3 gates\]

G3 is the research question. A negative verdict is a valid outcome and ends the program at phase 3 (see 10).

### Phase 1: Core

- [ ] Verify the eight-square identity over all 4096 settings and emit the σ table as C89 data *(rev. 10-27: verified in Python, §11; the C89 table remains)*
- [ ] *(rev. 10-27)* Settle the vertex-model formulation (5): turning numbers from the rotation system, or braid words first
- [ ] Build C1 with u32-mod-p and `anulus` element types
- [ ] Build C2 with greedy and min-fill ordering
- [ ] Build C3 (multimodular driver) and C4 (interpolation mod p)
- [ ] *(rev. 10-27)* Build C9 and check it against the `laqueus` state sum on small knots
- [ ] Re-implement the Kauffman bracket from PD codes on C1–C4
- [ ] Run all 12,966 `tabula_nodorum` knots against existing Jones polynomials
- [ ] Run the single-crossing microbenchmark (see 9)
- [ ] Record timings against the `laqueus` state sum at 12, 16, 20 and 24 crossings

### Phase 2: Scale

- [ ] Generate test knots and braid closures above 24 crossings from `plexus` words
- [ ] Build C7 and check #SAT on random k-CNFs against brute force for n ≤ 30
- [ ] Count proper colorings of K5, K3,3 and the Petersen graph against chromatic polynomials
- [ ] Plot peak intermediate size against crossing count

### Phase 3: Papers' tricks

- [ ] *(rev. 10-27)* Add sector-labelled block-sparse tensors to C1 (4.7)
- [ ] Build C5 with the Lemma 2 pieces; expand bottleneck crossings one level deep *(rev. 10-27: singlet pieces first, Lemma 2 pieces as a comparison)*
- [ ] Build C6 (plain FWHT, then the twisted variant if 10, question 2 resolves)
- [ ] Add component caching across expansion terms (4.4)
- [ ] Run the J1–J2 Ising lattice for growing L: plain slicing versus decomposition *(rev. 10-27: as a control, see 9)*
- [ ] *(rev. 10-27)* Run random 3-regular graphs (#independent sets, Ising) and random 3-SAT at the threshold: plain contraction versus decomposition, against brute force
- [ ] *(rev. 10-27)* Try the ANT Appendix B pieces (ρ = 1/√2) if the singlet pieces show a measurable gain; they are where a gain at real sizes is likeliest
- [x] Write up the G3 verdict with measurements *(11-30: NEGATIVE in a stated scope; §11 "G3 verdict", D137)*

### Phase 4: Optional

- [ ] C8 Pfaffian and the FKT route for near-planar graphs (4.3)
- [ ] ANT Appendix B pieces (ρ = 1/√2) *(rev. 10-27: moved to phase 3, conditionally)*
- [ ] Comparison on standard model-counting or partition-function benchmark sets

## 9. Testbeds and oracles

Every testbed has an independent way to check answers; no result counts unless it matches its oracle exactly.

| Testbed | What it tests | Oracle | Phase |
| --- | --- | --- | --- |
| Eight-square identity, all 4096 settings of (x, y, u, v) | σ table and R + C = 2·\[crossing\] | Brute force | 1 |
| *(rev. 10-27)* Singlet pieces for λ = 1 … 6 | Pieces sum to the crossing; row rank × column rank of each piece | Brute force; exact ranks via `matrix` (§11 has λ ≤ 4) | 1 |
| `tabula_nodorum`: 12,966 prime knots up to 13 crossings | C1–C4 end to end on planar networks | Existing Jones and Alexander polynomials (matched to KnotInfo) | 1 |
| Knots and braid closures above 24 crossings (from `plexus` words) | Scaling past the `laqueus` cap | Agreement across primes and orders; invariance under Reidemeister moves via `laqueus` | 2 |
| Random small k-CNFs from `sors` | C7 + C1 on #SAT | Brute-force enumeration for n ≤ 30 | 2 |
| Proper q-colorings of small non-planar graphs (K5, K3,3, Petersen) | Non-planar contraction | Chromatic polynomial by deletion–contraction | 2 |
| Ising model with diagonal couplings (J1–J2) on L × L lattices | Crossing decomposition where crossings are the real bottleneck *(rev. 10-27: they are not; a row transfer matrix cuts through spins, not bonds, and costs 2^L per step with or without the diagonals, so this is a control where decomposition should not win)* | Transfer-matrix computation for small L | 3 |
| *(rev. 10-27)* Random 3-regular graphs, n ≤ 40: #independent sets and Ising partition functions | Decomposition where every balanced cut is crossed by Θ(n) edges, which is ANT's setting | Brute force | 3 |
| *(rev. 10-27)* Random 3-SAT at the satisfiability threshold, n ≤ 30 | Same, on #SAT | Brute force | 3 |
| *(rev. 10-27)* ANT's (K, λ)-clique instance with random node tables | The decomposition on exactly the instance the paper recurses on | Brute force for small K and λ | 3 |
| Standard model-counting and partition-function benchmark sets | Comparison against established tools | Published counts | 4, optional |

**Single-crossing microbenchmark.** Before C5 touches a full network, contract one 2×2 crossing naively and via the R + C split, and report intermediate table sizes. This shows whether the bit savings survive real constants.

*(rev. 10-27)* A single crossing cannot show a gain: the saving appears only when many crossing bits share one cut and the terms are grouped into pieces. Revised microbenchmark: one cut crossed by λ crossing bits, λ = 1 … 30, comparing (a) the naive cost 2^(4λ) against (b) the sum over the λ+1 pieces of each piece's cheaper direction. Measure **total work summed over all pieces**, not peak size per piece: per-piece size always falls while the number of pieces grows. Expected size of the effect: per level, the bound moves from 4λ toward about 3.58λ bits (§11); for the eight-square route at t = 10 (λ = 30) the bound is 2^60 against 11·2^55 ≈ 2^58.5, about 3×.

## 10. Risks, open questions, kill criteria

The main risk is that the papers' savings are real only asymptotically; the phase gates exist to find that out cheaply.

**Risks**

| Risk | Effect | Mitigation |
| --- | --- | --- |
| Savings vanish at real sizes | Per-crossing gain (11/12, or about 0.71 with Appendix B pieces) is eaten by term count and overhead | Single-crossing microbenchmark before any full network |
| Term explosion | (t+1)^\|R\| terms even when polynomial | Expand only bottleneck crossings, one level deep; component caching (4.4) |
| `anulus` dispatch dominates | Function pointer and pool allocation per element operation | Two-tier design (see 7): specialized u32 kernels on the hot path |
| Interpolation precision | Too few points or primes gives a wrong polynomial | Degree bounds from the diagram; one extra prime and point as a stability check |
| Papers contain an error | Background claims could be wrong | Engineering here does not depend on ETH being false; each phase stands on its oracles |
| *(rev. 10-27)* Rank savings need sectors | The singlet pieces save only in the singlet/triplet basis; dense binary tensors see no gain | C1 sectors (4.7) before C5; the microbenchmark measures ranks first, then real tables |
| *(rev. 10-27)* Turning numbers from PD codes | The vertex model needs a planar drawing the PD code does not carry | Braid words first if the orthogonal-drawing route stalls; `laqueus` state sum as oracle throughout |

**Open questions**

1. Does `polynomium` already provide interpolation, or does C4 start from scratch? *(rev. 10-27: answered, from scratch; it has evaluation only)*
2. Does a fast transform exist for the octonion-twisted Z₂³ algebra, given that σ is not associative? *(rev. 10-27: dissolved; the blockwise Kronecker structure is fast without associativity, see 4.1)*
3. What is the measured contraction width of the 13-crossing knots under greedy versus min-fill ordering?
4. Which gives a better pedigree or Bayesian-network testbed later: the J1–J2 lattice or a standard benchmark set?
5. *(rev. 10-27)* Vertex model from an orthogonal drawing of the PD rotation system, or from braid words: which reaches the 12,966-knot check first?
6. *(rev. 10-27)* How large is the sector overhead of block-sparse tensors against the rank saving, at λ ≤ 30?
7. *(rev. 10-27)* Do the Appendix B pieces have an integer, computable factorization of polynomial bit length that C5 can use? ANT says Appendix B constructs them explicitly; this has not been checked here.

**Kill criteria**

- If the single-crossing microbenchmark shows no reduction in peak intermediate size for λ up to 30 bits, drop C5 and C6 and ship C1–C4 as a contraction library for knotapel alone. *(rev. 10-27: read "the revised microbenchmark of 9 shows no reduction in total work summed over pieces")*
- If C1 with C2 does not beat the `laqueus` state sum at 20 crossings, revisit the contraction-order finder before anything else.

## 11. Review notes and AUDIENDA *(rev. 10-27)*

**Measured on 2026-10-27** (Python, brute force, scratch scripts not committed):

| Check | Result |
| --- | --- |
| Eight-square identity, ANT eq. 12, with ANT's φ(p, q) = Σ_{i≤j} p_i q_j + q₁p₂p₃ + p₁q₂p₃ + p₁p₂q₃ | 0 mismatches in 4,096 settings |
| ANT Appendix H one-bit identity \[x = v\]\[y = u\] = \[x = u\]\[y = v\] − \[x ≠ y\](−1)^x \[u ≠ v\](−1)^u | 0 mismatches in 16 settings |
| ANT §2.5 bit accounting: rows-merged plus columns-merged cost of A\_i | 11t for every i (t = 10: 110 against 12t = 120) |
| Singlet pieces: the λ+1 pieces sum to the crossing | Exact for λ = 1, 2, 3, 4 |
| Singlet pieces: largest (row rank)·(column rank) over the pieces, against 12^λ and the crossing's 16^λ | λ=1: 4 / 12 / 16 · λ=2: 49 / 144 / 256 · λ=3: 370 / 1,728 / 4,096 · λ=4: 4,489 / 20,736 / 65,536 |

At λ = 4 the worst piece costs about 3.03 bits per bit in the two directions together, against 4 for the crossing; the asymptotic figure is log₂ 12 ≈ 3.58, so small λ does better than the bound. Ranks were computed in floating point (numpy) on integer matrices; an exact recheck with `matrix` belongs to phase 1.

**Read on 2026-10-27:** ANT §1–2 and Appendices E–H; OAI §1–2; ANT-L `README.md`, `Challenge.lean`, `Solution.lean`, `MainResults.lean` (as printed in ANT Appendix E), `comparator.json`; OAI-L `Computation.lean` (`PrimitiveMachine`) and `SqrtLog/StatementCanonical.lean`, the Comparator config; the headers of `polynomium`, `laqueus`, `congruentia`. *(Later on 10-27: ANT §2–5, the recursion and its cost accounting; summarized in "One gadget and one level" below.)*

**AUDIENDA (not verified):**

- ANT §3–6 and Appendices A–D (the recursion, balancing, sparsification, the Appendix B pieces) and OAI §3–6 and Appendices A–D: not read in full; nothing here checks either proof. *(10-27: ANT §3–5 read for the cost structure, not checked as a proof; ANT §6–8 and Appendices A–D still unread.)*
- Neither Lean development was built; each needs elan and a downloaded Mathlib cache of several GB (ANT-L: about 8 minutes on 24 CPUs, 7 GB peak).
- That `MainResults.lean` and `StatementCanonical.lean` say what the papers say: read once by Claude, not by a person.
- The 12^λ bound beyond λ = 4, and whether the pieces' rank factorizations are computable with integer entries of polynomial size. *(Derived 10-27 for the singlet pieces: closed form, tight, explicit integer factorization; see "Singlet pieces in closed form" below. Exact check: D135.)*
- The turning-number construction for the vertex model (5): sketched, not tried. *(Done 10-27: contractio-plan T4, 62a02ef5; Jones of all 12,966 table knots, connected sums to c = 1,606 in review.)*
- That J1–J2 gives no decomposition gain: argued from the transfer matrix, not measured.
- AVW's results and the 3SUM/APSP claim in 3: taken from the README and statement file of `../formal-math/3sum-apsp/`, not from the paper.
- The rest of the OpenAI drop (721 manuscripts, three withdrawn on Oct 7): unread except for overview entries.

**Phase 1 engine measured (2026-10-27).** `tools/uncinus_mensura.c` (CPU time, this Mac; contractio/laqueus at 3dcabca8). Kauffman bracket by vertex model + `contractio` + `interpolatio`, against the 2^c state sum. Every network result below was equal to the state sum where that runs (c ≤ 24).

*I. Against the state sum* (connected sums of table knots; random 5-strand braid closures):

| c | state sum | network | ratio |
| --- | --- | --- | --- |
| 12 | 0.001 s | 0.0002 s | 5× |
| 16 | 0.011 s | 0.0003 s | 40× |
| 20 | 0.22 s | 0.0004 s | 550× |
| 24 | 4.2 s | 0.0009 s | 4,600× |

*II. Greedy width on the table* (all 12,966 knots): mean latitudo 4.0 (c ≤ 7) rising to 5.6 (c = 13), maximum 8 (apex 256). Building the network takes ~0.01 ms per knot.

*III. Connected sums, c = 50 → 800* (width stays 6–8): total 0.004, 0.02, 0.14, 1.1, 8.6 s; contractions counted 255, 800, 2,660, 10,368, 40,651 (≈ c²/16); 2.1 ns per multiplication throughout; arena 10 MB at c = 800; largest coefficient 429 bits at c = 800 (bound 2c = 1,600).

*IV. Random braid closures* (the shape T5 cares about; width grows with strands):

| strands × crossings | latitudo | per point | full bracket |
| --- | --- | --- | --- |
| 4 × 201 | 8 | 0.6 ms | 0.5 s |
| 6 × 201 | 12 | 2.2 ms | 4.8 s |
| 8 × 201 | 16 | 22 ms | 43 s |
| 12 × 201 | 18 | 98 ms | ~3.6 min (projected) |
| 10 × 201 | 20 | 2.1 s | ~77 min (projected) |

Largest coefficient at 201 crossings: 31–39 bits against a bound of 402.

*Kernel with offset tables* (T3 review prototype, same inputs, same answers): 1.3× on sums, 1.6–2.1× on braids up to apex 2^16, only 1.08–1.3× at apex 2^18–2^20, where the kernel is memory-bound.

**Cost model.** time ≈ (points × primes) × multiplications per contraction × ~1.5–2 ns. Points per prime ≈ window/4 ≈ c/2; primes ≈ 2c/31 + 2 from the 2c-bit bound; so ≈ c²/16 contractions, each costing ≈ apex × (a small factor) multiplications.

**Levers, largest first:**
1. *Width (contraction order).* Exponential: apex 2^16 → 2^20 cost 100× per point. Greedy gives ~2n on random n-strand braids. Min-fill or slicing is the T5 follow-on the plan anticipated.
2. *Fewer primes.* The 2c-bit bound is loose by 3.7× at c = 800 (sums) and ~10× on 201-crossing braids. A tighter *provable* bound, or 62-bit primes (two-word residues), cuts the c²/16 factor directly. Stopping when the answer looks stable is excluded by the exactness rule.
3. *Several points per sweep.* At large apex the kernel is memory-bound; reading each element once for B points amortizes the traffic that offset tables cannot.
4. *Offset-table kernel.* 1.1–2×: worth adopting, but it is the smallest lever.

Projection for the original T5 target (12 strands, ~800 crossings, greedy apex 2^26–2^28 per the design review): ~40,000 contractions at minutes each, i.e. weeks of CPU with today's engine. Not attempted. Levers 1–3 together are what would make it hours.

**Lever 2 taken (T5a, 2026-10-27).** The coefficient bound is now Σ|cₖ| ≤ τ(Tait graph) ≤ Π deg (signed Thistlethwaite expansion; contractio-plan §T5a), min over both colours. Same seeds: contractions and primes ~2.1–2.4× fewer (c = 800 sums 8.6 → 3.6 s like-for-like, arena 10 → 2.3 MB; braids 8 × 201 43 → 21 s; 10 × 201 projected 77 → 34 min). Remaining slack ~4× on braids (limes ~150 vs ~35 bits used): cancellation, invisible to any counting bound.

**Ordering experiment (2026-10-27, scratch Python).** Same networks; widths in index counts (apex = 2^width). *Result rank* = largest intermediate (memory); *step rank* = largest union of a contraction step (time per step ~ 2^step). Treewidth lower bounds (minor-min-width on the line graph) came out 7–9 on braids: too weak to say anything.

| network | greedy result / step | min-fill result / step |
| --- | --- | --- |
| table knots c = 13 (max of 8) | 6 / 9 | 8 / 9 |
| braid 8 × 101 | 14 / 19 | 13 / 14 |
| braid 10 × 201 | 20 / 27 | 21 / 22 |
| braid 12 × 201 | 20 / 27 | 20 / 21 |
| braid 6 × 201 | 14 / 19 | 17 / 18 |
| 3-regular n = 400 | 77 / 106 | 104 / 105 |
| 3-SAT n = 150, one copy tensor per variable | 498 / 652 | 661 / 662 |

Readings (corrected by the T5b design review, which converted min-fill orders into pairwise schedules and measured them): the min-fill "result" column above is its width |N(v)|, not the result rank — converted min-fill intermediates are usually *smaller* than greedy's (10 × 201 and 12 × 201: 16 vs 20), so "memory ~2n is structural" was wrong. Step rank of the converted schedule = width + 1 exactly. Over 20 braids at 5 seeds, greedy's total multiplications average 3.35 bits (~10×) above the best order found, maximum ~120×; single samples above overstate it (10 × 201 is 14×, not 32×), and at 12 × 801 the candidates were within 0.7 bits. Key variants (union-first, the classic size-reduction 2^r − 2^a − 2^b) each win somewhere and lose elsewhere; no single key matches min-fill. Table knots and sums: nothing to gain. 3-SAT: the encoding (one rank-k copy tensor per variable) dominates — chains of rank-3 copies first, ordering second (phase 2). Proposal (contractio-plan T5b, revised after review): AVIDUS, the size-reduction key, min-fill, and 16 min-fill runs with random tie-breaks, the cheapest by `sumptus.multiplicationes` (exact); best-of-all comes within 0.08 bits on average. The T2 id tie-break is where greedy goes wrong: random tie-breaks alone gain ~1.9 bits.

**Lever 1 taken (T5b, 2026-10-27).** `CONTRACTIO_OPTIMUS`: AVIDUS, the size-reduction key, min-fill and 16 seeded min-fill runs, the cheapest by exact multiplications; laqueus opts in above 2^20 multiplications per contraction. Same seeds: braids 8 × 201 20.9 → 6.9 s, 12 × 201 ~99 → 9.2 s, 10 × 201 ~34 min → 12.5 s (apex 2^20 → 2^16). Winners vary (size key, min-fill, randomized min-fill). Since the start of T5: 10 × 201 went from ~77 min to 12.5 s (T5a ×2.3, T5b ×160).

**Incident.** The first braid run asked for 4 strands × 50 crossings, which cannot close to one component (an n-cycle needs word length ≡ n − 1 mod 2). The generator retried forever, allocating each time, and reached ~120 GB before macOS killed it; an RSS-based watcher did not see it (compressed pages). Fixed (parity, arena reset per attempt, 1,000-attempt cap), and long runs now go through `tools/custos.sh`, which kills on phys_footprint (compressed included).

**Singlet pieces in closed form (2026-10-27).** Derived by hand after the four measured values above, then checked against every piece at λ ≤ 4 (floating-point ranks, scratch); the exact check is D135 (`knotapel/demo_135_singlet_ranks/`). *(D135, 10-27: every registered prediction holds exactly at λ ≤ 6 - diagonal form and eigenvalues on every basis tensor, ranks over Z and mod 2^31 − 1, and every predicted drop mod 3, 5, 7; three independent oracles agree; findings.md.)* Per bit the crossing is X = E − S with E = \[x = u\]\[y = v\] and S = \[x ≠ y\](−1)^x · \[u ≠ v\](−1)^u; the λ-bit crossing is Σ_i A_i with A_i = (−1)^i Σ_{\|T\|=i} S_T ⊗ E_{T^c} (T = the bits taking the singlet term).

1. **Rows cut** ((x, u) against (y, v)). Per bit E = a·aᵀ with a = \|00⟩ + \|11⟩ (rank 1), and S = s ⊗ s with s = \[0, 1; −1, 0\]; S² = I and S·a = a. So A_i = ±S^⊗λ · X_i with X_i = Σ_{\|T\|=i} I_T ⊗ (a·aᵀ)_{T^c}. In the orthogonal basis {a} ∪ a⊥ per bit (a⊥ = span{\|00⟩ − \|11⟩, \|01⟩, \|10⟩}), X_i is **diagonal**: a basis tensor with d positions in a⊥ has eigenvalue C(λ − d, i − d)·2^(λ−i), and 0 when d > i. Hence row rank(A_i) = F(λ, i), where **F(λ, k) = Σ_{d≤k} C(λ, d)·3^d**.
2. **Columns cut** ((x, y) against (u, v)). E becomes I and S becomes σ·σᵀ with σ = (0, 1, −1, 0); the same argument gives eigenvalue C(λ − d, i)·2^i on d positions in σ⊥, so column rank(A_i) = F(λ, λ − i).
3. **Tight.** F(λ, i)·F(λ, λ − i) is largest near i = λ/2, where F(λ, λ/2) ≈ C(λ, λ/2)·3^(λ/2) ≈ 12^(λ/2) up to polynomial factors. So the 12^λ bound is tight, approached slowly: 3.03 bits per bit at λ = 4, 3.43 at λ = 30, 3.52 at λ = 100.
4. **Explicit factorization.** A_i = ±S^⊗λ · B^⊗λ · D_i · (B⁻¹)^⊗λ, with B the integer basis matrix above (determinant ±2 per bit) and D_i diagonal. Integer up to powers of 2, which odd primes invert (as 4.2 requires).
5. **Mod p.** For odd p, B is invertible and rank counts eigenvalues not ≡ 0 (mod p). The binomials vanish mod p only when p ≤ λ (Lucas), so every prime above λ, which includes every prime the engine uses, sees the full rank. Small-prime drops (e.g. λ = 4, i = 2, p = 3: 54 instead of 67) are registered in D135 before any matrix is built. p = 2 is left descriptive: B is singular there.
6. **Cost curve (rank level, one gadget).** The crossing costs 4^λ in either direction; the pieces, each in its cheaper direction, cost Σ_i min(F(λ, i), F(λ, λ − i)): λ = 1: 2^2 vs 2^1 (2×) · λ = 10: 2^20 vs 2^17.0 (8×) · λ = 20: 2^40 vs 2^34.6 (42×) · λ = 30: 2^60 vs 2^52.3 (200×). The saving is positive at every λ, so the rank-level form of the kill criterion (10) cannot fire.
7. **What it does not settle.** Ranks are not table sizes. The surviving states (at most i positions in a⊥, after a per-bit rotation) are a sector of a rotated product space, not a product of indices; a dense tensor pays the full 4^λ. Realizing F(λ, i) needs the sector-labelled tensors of 4.7, with d as the label. The overhead of that is the next experiment (a λ-bit gadget with real tables, after D135); 12.1.1 now asks it, not whether savings exist. *(10-28: the single gadget is ill-posed; see "One gadget and one level" below.)*

**One gadget and one level (2026-10-28).** After D135, and after reading ANT §2–5. Scratch Python, not committed (`gadget/toy.py`, `gadget/nivellus.py`).

1. **Rotated slicing works.** Split the pieces into a rows group Σ_{i≤h} A_i and a columns group Σ_{i>h} A_i. Each group is diagonal in its own rotated product basis (a / a⊥ per bit for rows, σ / σ⊥ for columns; Gram matrices diag(2, 2, 1, 1) and diag(2, 1, 1, 2)). So the crossing can be sliced over the basis tensors whose summed eigenvalue is nonzero: F(λ, h) + F(λ, λ − h − 1) slices at the best h, against 4^λ for plain slicing (λ = 10: 2^16.65 vs 2^20, 10×; λ = 20: 56×; λ = 30: 280×). Exact against brute force on 2×2 gadgets with random tables mod 1,000,003, λ ≤ 3. At other h some summed eigenvalues cancel and fewer slices survive than the formula says (λ = 3, h = 2: 28 rows slices, not 37).
2. **A single gadget cannot show the saving.** Two costs fall outside the rank count. A rotated slice fixes no index value, so each slice contracts the rest of the network against a basis tensor, an overhead a plain slice does not pay. And building the interface tensor that gets sliced already costs 4^λ entries. With one crossing and nothing else, plain contraction is the cheapest route. The saving can only appear when many crossings share the same terms, which is ANT's setting (next item). 12.1.1's "λ-bit gadget with real tables" is withdrawn as posed.
3. **ANT, one level of the recursion (§2–5).** The instance is a (K, λ)-clique (Def. 3). One level places K = g² nodes on a g × g grid; the crossings are the rectangles R, \|R\| = C(g, 2)².
   - Lemma 2: t = ⌈λ/3⌉. Piece i of a rectangle costs c_row(i) = min(2λ, 4t + 3i) bits with rows merged and c_col(i) = min(2λ, 7t − 3i) with columns merged (sum 11t).
   - A term ι picks one piece per rectangle, so there are (t + 1)^\|R\| terms. The merge direction is chosen **once per term for the whole grid**: a term costs 2^min(Σ c_row, Σ c_col) on the diagonal bits. On top of that come the side edges, g·C(g, 2)·λ bits, which no expansion touches.
   - Inside a term, a piece is evaluated as the coefficient of τ^i in Π_j(R_j + τC_j): evaluate and interpolate, OAI's move inside ANT.
   - Each level also pays for evaluating every group's settings by brute force, 2^(2gP/K) in Lemma 1's notation. That cost is negligible only at huge K. The paper beats brute force only for n > 10^10000 (K₀ = 64, K₁ ≈ 9·2^96).
4. **One level at finite size.** The edge-bit factor of one level, in log₂, with bits counted once. Plain = e·(side + 2λ\|R\|). Expanded = e·side + log₂ Σ_ι 2^(e·min(Σ c_row, Σ c_col)), summed over all terms.
   - e is the weight of one cut bit: e = 1 is table size; e = 0.5 makes each bit cost √2 while terms are still paid in full.
   - Singlet pieces use D135's exact ranks, log₂ F(λ, i) and log₂ F(λ, λ − i), in place of c_row and c_col. No separate naming term is added, because the rank already contains it. Eight-square pieces use Lemma 2's bit counts; they were not built as tensors.
   - The sum over terms is a dynamic program over Σ c_row − Σ c_col, checked against enumeration (λ ∈ {3, 4}, \|R\| ≤ 3).
   - The brute-force table cost of item 3 is excluded, so these gains are an upper limit on what one level buys.

   | e | g | \|R\| | λ | plain | eight-square gain | singlet gain |
   | --- | --- | --- | --- | --- | --- | --- |
   | 1 | 2 | 1 | 30 | 120 | +4.6 | +7.7 |
   | 1 | 3 | 9 | 9 | 243 | +2.9 | +15.2 |
   | 1 | 3 | 9 | 30 | 810 | +27.2 | +54.5 |
   | 1 | 4 | 36 | 18 | 1,728 | +40.5 | +119.0 |
   | 1 | 4 | 36 | 30 | 2,880 | +99.4 | +208.4 |
   | 1 | 5 | 100 | 18 | 4,500 | +106.2 | +323.7 |
   | 0.5 | 3 | 9 | 9 | 121.5 | −6.6 | −4.8 |
   | 0.5 | 3 | 9 | 24 | 324 | −2.1 | +6.4 |
   | 0.5 | 4 | 36 | 18 | 864 | −25.2 | −1.4 |
   | 0.5 | 4 | 36 | 30 | 1,440 | −4.4 | +37.1 |
   | 0.5 | 5 | 100 | 18 | 2,250 | −75.2 | −10.1 |

   - At e = 1, expanding pays at every size tried, for both kinds of piece. The singlet pieces save 1.7–5× more bits (about 3× at λ = 18 for g ≥ 4; the ratio is smallest at g = 2). The eight-square pieces gain little at small λ, because the rounding in t and the 2λ cap eat their margin.
   - At e = 0.5, the term count decides. Expanding loses at g ≥ 3 and small λ. The singlet pieces break even near λ ≈ 18–20 (g = 3, 4). The eight-square pieces break even only at λ = 30 for g = 3, and not by λ = 30 for g = 4.
   - The saving is a small share of the total: about 5–7% of the plain bits at e = 1, because the side edges never get cheaper.
   - A cheap upper estimate is close. min(a, b) ≤ (a + b)/2 makes the term sum factor per rectangle, as \|R\|·log₂ Σ_i 2^(e·(c_row(i) + c_col(i))/2). It lands only 3–5 bits above the exact sum at every size tried, so it is good enough for sizing.
   - **Reading.** At finite size, ANT's pieces are far from the best available. The exact singlet ranks roughly triple the one-level saving, with nothing else changed. That improves the paper's own accounting; it does not make a practical algorithm, since the term count and the brute-force table cost dominate at any size that can be run. Practical crossing-heavy networks with cheap groups, where rotated slicing would compete against the best single tree, are the open follow-on (12.1.3). *(10-28: answered negatively, item 5.)*
5. **Rotated slicing against the best single tree (12.1.3, 2026-10-28).** Cost model only, in log₂ multiplications; nothing contracted (`optio2/mensura.py`, scratch). Binary edge indices; four quadrants TL, TR, BL, BR; crossing pairs are one TL–BR edge with one TR–BL edge. Best tree: greedy pairwise contraction, best of 24 random tie-breaks. Plain slicing: slice the rows cut, contract the halves. Rotated slicing: as in item 1, with the best h.
   - Three families, with m edges per quadrant pair. A: four dense quadrant tensors joined by m-edge bundles between every pair (ANT's g = 2 instance). B: cheap groups (each quadrant a path of m nodes; aligned ladders across rows and columns; random diagonal matchings). C: like B, but every inter-quadrant matching random.

   | family | m | best tree | plain rows slicing | rotated (first model) |
   | --- | --- | --- | --- | --- |
   | A | 6 | 31.0 | 31.0 | 28.7 |
   | A | 12 | 61.0 | 61.0 | 57.1 |
   | B | 16 | 30.9 | 73.9 | 69.0 |
   | B | 32 | 52.5 | 138.9 | 130.4 |
   | C | 16 | 43.5 | 76.7 | 71.6 |
   | C | 32 | 78.1 | 145.3 | 136.3 |

   - **Cheap groups (B, C): the single tree wins by 20–78 bits.** Rotated slicing beats plain slicing of the cut, but a good tree never pays a whole balanced cut at once.
   - **The first model was too kind to rotated slicing.** It treated a rotated slice like fixing index values. Two of the four basis states per bit pair, \|00⟩ ± \|11⟩, fix nothing: they join the two quadrants of a half like an extra edge. Paying for those joins in family A, slicing tuple by tuple costs Σ_{d≤h} C(λ, d)·2^(λ−d)·4^d per outer slice, and comes out 0.6–5 bits *worse* than the tree for m = 2 … 12. Building each half as a dense table and rotating it with the fast per-bit transform costs exactly what plain contraction costs: the single-gadget objection (item 2) again.
   - Both biases favour rotated slicing (greedy trees only improve; the first model is optimistic), so the negative result is robust for these families.
   - **Reading.** The rank saving is real, but collecting it needs each side of the merge to be cheap to sum internally. In a tensor network those sides are dense tables whose cost is the full 4^λ, for any choice of pieces. ANT escapes by brute-forcing small groups inside the recursion, at the overhead of item 3, which is negligible only at astronomical size. So G3 points to a negative verdict for practical networks; the formal write-up of phase 3 has not been done. No D136 demo: the cost model decides it. *(11-30: measured in D137 with exact counts; "G3 verdict" below. The model's direction stands; its reason is right for family A only, and "decides it" was too strong: one rotated pair can beat an optimal tree by under a bit.)*

**G3 verdict (2026-11-30).** Measured in D137 (`knotapel/demo_137_g3_rotated_slicing/`: `plan.md` registered before the data, `findings.md`, the outputs `t0`–`t3`; reviewed after the data by an independent reviewer with its own oracle, `consilium/recensio_d137.md`: no finding that moves the verdict, seven that changed wording here). This closes phase 3's last box and answers 12.1.3.

**Scope (the verdict covers only this).** One level, g = 2 (one rectangle), singlet pieces, dense binary tensors, rotated basis states enumerated as slices, cost = exact multiplications with unlimited memory. Not covered: g ≥ 3 grids, recursion, brute-forced groups (ANT's own mechanism, where a join is a free equality constraint), the sector-sparse tensors of 4.7, and nesting the decomposition inside a tree.

**Verdict: NEGATIVE.** In that scope a crossing decomposition does not beat the best single contraction tree by one bit on any network tried, and no instance is left undecided.

1. **Search with optimal trees.** A registered grid of 3,600 entries (2,759 distinct networks) of at most 12 tensors, λ = 2 … 6 crossing pairs, 34,560 pairings, every contraction by an exact dynamic programme over tensor subsets. No network has a rotated scheme one bit below the optimal tree. The largest gain on the grid is 0.671 bits.
2. **Families with heuristic trees.** 99 instances: A (four dense quadrants, m = 2 … 12), B and C (paths with diagonal matchings, m = 2 … 32), R3 (independent sets on random cubic graphs, n = 16 … 160). All negative: 30 by the floor (item 4), 69 by computing the rotated schemes (the halves form exactly, the whole form exhaustively or by a greedy), on which no rotated scheme as costed is below the best tree found at all. Three limits: the floor test covers only schemes that slice every pair (the review computed the others on those 30 by a greedy: at most 0.42 bits below the best tree found, at least 0.63 short of the line); the tree had 4,000 order attempts and each slice network 16; and on 29 instances the registered margin τ is at least Δ_s(λ), so no true gain could have met the test. The search (item 1) carries the verdict.
3. **The exception.** On 32 of the 3,600 search networks rotation strictly beats the optimal tree. On every one the cheapest scheme is the same move: exactly one crossing pair is replaced by its two uncrossed reconnections (\[x = u\]\[y = v\] and the singlet term, which is \[x ≠ y\]\[u ≠ v\] with signs), and the two reconnected networks together cost less than the best tree of the crossed one. That move gains strictly less than 1 bit on any network (proved in the review: with the pair's edges deleted the network costs at least a quarter of the original, and each reconnection costs more than that). So "an optimal tree is never beaten" is false, and "never by a bit" is what was measured. The wins sit at the grid's largest side bundles (22 of 32 at the largest), so 0.671 is not a bound: the reviewer's unregistered runs with bundles up to 16 found wins on 191 of 1,000 networks, up to 0.808 bits, four rotating two pairs, none at 1 bit.
4. **Why (two mechanisms, both checked).**
   - *Floor.* Rotated slicing of λ pairs costs at least plain slicing of the same scheme minus Δ_s(λ) bits: 1.00 at λ = 1, 2.27 at 6, 3.35 at 10, 8.59 at 32. Plain slicing never costs less than its own tree. Held on all 3,600 search networks. So rotation can win only where plain slicing of the crossings is already within Δ_s of the tree.
   - *Join price.* A rotated state that fixes no value (a join) ties two quadrants together. Rotation beats plain slicing only if a join multiplies a half's cost by less than about 1.3–1.7.
   - On A the join price is exactly 2, so rotating every pair costs 0.21–4.99 bits more than plain slicing (which equals the tree there). On B and C plain slicing is 7–46 bits above the tree from m = 8, far beyond Δ_s, which settles every scheme that slices every pair; join prices there are mixed (cheapest group 1.02–1.36, dearest 1.34–2.20). On R3 there are few crossing pairs (1–7) and nothing as costed beats the tree.
   - Item 5 above ("the sides are dense tables") is therefore the right reason for A only. On B and C the reason is that a good tree never pays the whole cut.
5. **The literal clause of §1** ("beats plain slicing on at least one non-planar benchmark") **is true, and worth little.** Rotating some pairs beats plain slicing of the same cut on 840 search networks (up to 0.83 bits), on small B and C instances (up to 0.80) and on 7 of 24 R3 instances (up to 0.69). Plain slicing of a whole cut is a weak baseline: with no memory cap the best plain slicing slices nothing. What slicing of either kind buys is memory, not multiplications. Not measured: rotated against plain slicing under a memory cap, the only setting where either is used.
6. **Two registered predictions failed.** P4 on its wording: a tolerance too tight at m = 2 and a side claim false by under 0.1 bit. P5 in substance: "every B, C, R3 instance is decided by the floor" is true only from m = 8 (30 of 66 instances), never on R3, and only for schemes that slice every pair. Neither moves an instance. Details in the findings.
7. **Side finding.** `CONTRACTIO_OPTIMUS` at its default 16 attempts is up to 3.13 bits above a sliced scheme on cubic graphs of 60–160 vertices; 1,000 attempts × 4 are 0.7–3.0 bits below those schemes as costed, and with the same effort on both sides the two are within order noise (one of 18 instances has a sliced scheme 0.8 bits below the tree, which only measures the tree's distance from optimal). A sliced scheme that looks cheaper than a heuristic tree is first of all evidence about the order search.

**What this means for the program.** By 8 ("a negative verdict is a valid outcome and ends the program at phase 3"), phase 3's question is answered for the one-level, dense-tensor form. The remaining phase 3 boxes that assumed a gain (C5 on real networks, C6, caching across terms, the Appendix B pieces "if the singlet pieces show a measurable gain") have no measured gain to build on. What stays open is outside the scope sentence, chiefly the sector-sparse tensors of 4.7 and decompositions nested inside a tree; neither has been tried, and the floor argument does not cover them. Whether to pursue either is Fran's decision.

## 12. Experiment families *(rev. 10-27)*

The phases of 8 build tools; these are the questions the tools serve. Four families, plus one meta-experiment. Order of work: the phase 1 engine first (every family needs it), the decomposition lab beside it (it needs only `matrix`), then the single-versus-many test on expanders (the G3 verdict), then the grammar experiment.

### 12.1 Does the cancellation survive at human scale?

1. **Finite-size cost curves.** For the singlet, eight-square and Appendix B pieces, exact ranks and real contraction work for λ = 1 … 30. Small λ already beats the asymptotic figure (§11: about 3.0 bits per bit at λ = 4 against 3.58); the λ at which a decomposition starts to pay is the most useful single number this program can produce. *(10-28: rank level done in D135; one level of ANT's recursion accounted in §11, "One gadget and one level"; the single-gadget table experiment is ill-posed, same place, item 2.)*
2. **Sign-problem meter.** For each decomposition, Σ\|terms\| against \|result\|: how much of the answer is cancellation. Decides whether 4.6 (sampling terms) is hopeless or plausible. Needs no engine.
3. **One tree versus many.** On expanders (§9), the best single contraction tree against a sum of networks each contracted in its own order. The Austrin–Kaski–Kubjas bound is about the single tree, so this is the most direct empirical test of the papers' central claim. *(10-28: cost model says no for the families tried, including ANT's g = 2 instance once rotated basis states are paid as bonds; §11, "One gadget and one level", item 5. 11-30: measured, D137; §11 "G3 verdict".)*

### 12.2 Better pieces than the papers'

ρ is set by how cheaply a crossing splits; ANT Appendix H shows the eight-square identity was found by searching for such splits, and the one-bit singlet form already beats it under rank counting.

1. **Decomposition lab.** Exact search for signed decompositions of the crossing on small N minimizing (row cost, column cost), with exact ranks over Q and Z/p via `matrix`. The underlying problem (the least M in Hurwitz's sums-of-squares problem for general N) is open; a negative result such as "the singlet form is optimal among decompositions of this shape" is also informative.
2. **Appendix B made concrete.** The Fock-space pieces built exactly for small h; watch the ratio approach 1/√2, and check whether the pieces factor with integer entries of polynomial size (open question 7).

These run as knotapel-style demos with the usual pre-data design review.

### 12.3 What the engine unlocks for knotapel

1. **Exact invariants of large knots.** Braid closures plus the vertex model make exact Jones polynomials at 50–150 crossings routine: coefficient distributions over random braids, growth rates, how often the polynomial degenerates.
2. **Beyond Jones.** Higher-representation R-matrices give colored Jones; sl(N) gives HOMFLY specializations. Same engine with larger index domains; the sectors of 4.7 serve these too.
3. **Roots of unity.** Exact quantum invariants via `cyclotomia` (knotapel already works at ζ₈).

### 12.4 Crossings as a common language: knots, grammar, weights

D134 measured umbra width as open state at a boundary, and non-projective dependency arcs are crossings; Latin hyperbaton is crossing structure that case endings make cheap to resolve. ANT turns a crossing that is expensive both ways into a signed sum of terms each cheap one way, each term choosing its own direction.

1. **Contraction over D131's toy world.** Count analyses as a tensor contraction with crossing arcs decomposed. Question: does the per-term direction choice align with what a reader does? D134's U1 found Latin endings work better as forward keys than as backward lookups; a match would make that asymmetry the grammar's own row/column choice. A mismatch is a clean negative.

### 12.5 Meta-experiment: seeds for ideas

ANT-L's README claims a model at Claude Opus 5.5's level rederives the ETH refutation from a ten-line description. How short can the seed get before the derivation fails, and does the order of its hints matter (context is not commutative)? Cheap to run; Claude is the subject.
