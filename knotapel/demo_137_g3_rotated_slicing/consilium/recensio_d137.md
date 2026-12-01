# Demo 137: post-data review (T5, recensor-d137, 2026-11-30)

Reviewed: `findings.md`, the spec's "G3 verdict (2026-11-30)" section,
`plan.md`, the outputs `t0`-`t3`, `t2_acta.txt`, `main.c` (T1 machinery,
T2, T3), commits 7638de70a .. c2afc8162. Scripts and logs:
`build/d137_t5/` (scratch, untracked). Nothing was built or run in the
live tree; no tracked file was edited. `oracle_d137.py` was neither
read nor run.

## Verdict

**No H. The registered verdict (NEGATIVE, none UNRESOLVED) and every
headline number stand.** The 32 strict wins, the 0.671-bit maximum
(network 2879: 501,540 against 314,952), "one pair rotated, the rest
kept, h = 0" at every cheapest scheme, 0 networks at the POSITIVE line
and 0 halves-form wins were re-derived by an oracle of my own (in full
on every win and on the q <= 2 half of the grid; the limits at q = 3
are under "What I did not check"), which also executed the sliced sums
with random tensors and counted the multiplications one by one. Every number in `findings.md` and in the
spec's verdict section that I recounted agrees with the evidence files
(one bookkeeping exception, L1). What must change is interpretation, in
seven places (M1-M7). The two that matter most: "decided by the floor"
does not cover schemes that keep some pairs, which is the only kind that
ever won (M1; I computed those schemes on the 30 instances concerned and
they stay negative); and every "nothing is below M0\*" sentence compares
slices ordered with 16 attempts against a tree ordered with 4,000 - at
equal effort one R3 instance has a sliced and a rotated scheme below
M0\* (M2). Neither reaches the registered POSITIVE line.

## What I built and ran

**Oracle** (`rec_oracle.py`, Python standard library, written from
plan.md's Definitions and C1-C3 before I read main.c's cost code): my
own subset dynamic programme for the optimal pairwise tree; slice
networks per C1; survivors by direct enumeration of the 4^r tuples (no
closed-form counts); M1, M1w, M2 over every R and h with per-side join
choice, M2w over all 3^lambda assignments and h with tied join choice;
and a contraction engine that runs a network along the DP's tree on
random integer tensors mod 2^31 - 1, one counted multiplication per
inner-loop step, with the per-bit states folded into sub-tables as C1
says (no extra tensor nodes).

**Inputs from scratch copies of main.c** (compiled with
`build/d137_t3/cc.sh` into `build/d137_t5/`): `main_t5` (unchanged
copy: the report mode and the 92-block dump); `main_all` (adds a dump of
the 3,600 generated networks and their registered pairings, no costs);
`main_mix`, `main_mix2` (add probes to T3, described under M1 and M2;
the registered code paths are untouched).

| check | agreed |
| --- | --- |
| T2 report regenerated from a copy of the records = `t2_output.txt` | 731 of 731 lines |
| own recount of `t2_acta.txt`: wins, POSITIVE test, M2 < M0opt, bins, by q / lambda / bundle / c / p, literal-clause counts and gaps, means, 34,560 pairings, minimiser structure | every figure of plan T2, findings Results 1-3, 6 and spec items 1, 3, 5 |
| P3's inequalities recomputed from the recorded integers | 3,600 of 3,600 |
| oracle costs on the 92 dumped blocks (32 wins at the winning pairing, 60 samples): M0opt, M1, M1w, min M2, min M2w, every-pair-rotated at each h | 1,540 of 1,540 |
| whole grid, q <= 2, every registered pairing (1,800 networks, 17,280 pairings): M0opt, M1, M1w, min M2, min M2w, min M2w with no pair kept | 10,800 of 10,800; where the two minima sit: 3,600 of 3,600 |
| whole grid, q = 3 (1,800 networks): M0opt, M1, M1w | 5,400 of 5,400 |
| one pair rotated at h = 0 with everything else kept, all lambda^2 edge combinations, all 3,600 networks: the networks it wins on, and its cost there | wins = the 32 recorded; cost = recorded min M2w on 32 of 32; no win on the other 3,568 |
| executed: tree of the unsliced network, multiplications = M0opt | 92 of 92 |
| contraction engine against enumeration of every edge assignment (<= 20 edges) | 32 of 32 |
| sliced sum = network value, and counted multiplications = my formula = main.c's number: 599 configurations, 10,945 slice networks | 599 of 599 (both) |
| N_min(lambda) and Delta_s, lambda 1-7, by enumeration against T1's table | 7 of 7 |
| own parser of `t3_output.txt`: classes, floor test recomputed from the printed costs, P1 / P2 / P4 / P5 counts | 99 of 99 |
| T0 against T3: T, E, lambda, M0, M0\*, tau | 99 of 99 |
| T3 rerun in scratch (one process, executions skipped): every cost line | 517 of 517 identical |

The 599 executed configurations: on each of the 32 wins the winning
assignment at h = 0 (two slice networks: value equal, multiplications
equal to the recorded M2w) and at h = -1 and 1; on network 2879 every
one of the 81 kept / plain / rotated assignments at its best h, every
pair rotated at each h, and the M2 minimiser in the halves form
(13,627,392 multiplications); on small samples every pair rotated at
each h in both forms, and M1 on both cuts.

What I redid of the registered computations: T2 not at all with main.c
(only the report from the records); with my oracle, half the grid in
full and the other half as the table says. T3 entirely (costs, not the
executions), with the scratch copy.

**Answers to the questions asked.**

- *Is min(M2, M2w) < M0opt really true on the 32?* Yes, 32 of 32, with
  the recorded integers; margins as printed.
- *Is it "one pair rotated, the rest kept, h = 0"?* Yes for every
  cheapest scheme (37 minimisers on the 32 networks; five lambda = 2
  networks have two tied minimisers, both of that kind). See L3 for
  non-minimal schemes that also beat the tree.
- *Is the two-slice sum the network's value?* Yes: the crossing
  [x = v][y = u] equals [x = u][y = v] - sigma(x, y) sigma(u, v)
  (checked by hand on the 16 index values and numerically on all 32
  wins with random tensors).
- *Network 2879 in full:* 90 whole-form configurations and the halves
  minimiser, all equal in value and count.
- *"The halves form never beats the tree":* true on every network I
  have: 0 of 3,600 in the records, 0 of 1,800 recomputed, 0 of 3,179
  outside the grid (below). I have no proof and I do not think there is
  a short one: the floor only gives M2 >= M1 - Delta_s, and on family A
  the halves form comes within 0.044 bits of the tree at m = 2 (M1 - M0
  0.126, M1 - M2 0.082). It is an observation.
- *"One rotated pair gains at most 1 bit":* a theorem, and the bound is
  strict. Let N be the network, D the network with the pair's two edges
  deleted, R and C the two reconnections. Any tree run on D instead of
  R or C has every step's open set a subset, so opt(R) >= opt(D) and
  opt(C) >= opt(D); and in any tree of R the step that merges the
  join's two ends has the join open, so it costs twice its cost on D:
  opt(R) > opt(D), likewise C. The optimal tree of D run on N opens at
  most the two deleted edges more per step: opt(N) <= 4 opt(D). Hence
  opt(R) + opt(C) > 2 opt(D) >= opt(N) / 2. For r >= 2 rotated pairs
  the same argument gives only Delta_s(r) > 1 bit, so there the bar is
  held by the search alone.

**Outside the registered grid** (`explore_offgrid.py`; my generator and
stream, index pairing only, not registered data). Bundles 4 to 16 at
q = 2, 3 and lambda = 2-4: 1,000 networks, 191 wins, largest margin
0.808 bits (q 2, lambda 2, bundles (12, 12), uniform endpoints), none at
1 bit, 0 halves wins; four of the cheapest schemes rotate two pairs.
Four dense tensors with independent bundles 0-4 on each side, lambda
1-3: 1,875 networks, no win of either form. lambda = 1 at q = 2, 3: 304
networks, 7 wins (largest 0.469), 0 halves wins.

## Findings

### M (a statement must change)

**M1. "Decided by the floor" does not cover schemes that keep pairs.**

- At fault: findings Result 4 "The other 30 are decided by the floor";
  Result 5's note "('floor: >=' is min(M1, M1w) - Delta_s(lambda), the
  least any rotated scheme of that cut can cost"; the verdict-rule list
  "B and C by the floor from m = 8"; spec item 2 "30 by the floor".
- Why: plan A3 has three inequalities. M1 - Delta_s and M1w - Delta_s
  bound only schemes that slice every pair. A scheme that keeps pairs
  is bounded by M0opt - Delta_s(r), which decides nothing against a
  line at M0\* - tau. P5's test (C19) uses the first two only, so on
  the 30 floor-decided instances (B, C at m = 8 to 32) no mixed scheme
  was bounded, and by C14 / C15 none was computed. That is the one
  kind of scheme that won in T2.
- The demo's own output contradicts the note: R3 160 s0 has M1w -
  Delta_s = 35.65 and a greedy M2w of 34.84 (`t3_output.txt` 539-541).
- What I ran (`main_mix`, `main_mix2`; OPTIMUS with M0's options): on
  the 30 instances, one pair rotated with the rest kept is below M0 on
  17 and one pair plain on 20. The greedy of C15 (joins kept, so an
  upper bound on the registered one) moves on 20 of 30, rotating a pair
  on 8, and ends up to 5.66 bits below M0 (C 32 s2, one rotated pair:
  more than the 1-bit theorem allows, so M0 is at least 4.66 bits from
  optimal there). Against M0\* it ends below on B 16 s1 and B 24 s0, s1, s2 (0.01,
  0.42, 0.22, 0.02 bits) and above on the rest; the closest approach to the
  POSITIVE line is 0.63 bits (B 24 s0, tau 1.05).
- So the 30 are NEGATIVE by the registered test also when mixed
  schemes are computed, and I do not grade this H. But the sentences
  must say what the floor decides: "floor-decided: no scheme that
  slices every pair can win; schemes that keep pairs were not computed
  at T3 (review: greedy from 'every pair kept' ends at most 0.42 bits
  below M0\*, at least 0.63 short of the line)". The column note
  becomes "the least any scheme that slices every pair can cost".

**M2. The tree had 4,000 order attempts, every slice network 16.**

- At fault: Result 4 "no rotated scheme is below min(M0\*, M1, M1w) at
  all"; Result 5 "No rotated or sliced scheme is below M0\* on any of
  the 24"; Result 8 "M0\* ... is 0.7-3.0 bits below every one of
  them"; spec item 2 "no rotated scheme is below the best tree found at
  all"; spec item 7 "1,000 attempts beat every sliced scheme".
- Each is true of the schemes as costed (C13: conatus 16) and is
  registered that way, but as written they read as a comparison of
  like with like. At the tree's effort (conatus 1000, 4 semen values)
  for the slice networks of "one pair rotated or plain, the rest kept"
  (18 instances: R3 n >= 40 and B, C m = 8): on R3 160 s0 one plain
  pair costs 31.87 and one rotated pair 32.28 against M0\* 32.68 (0.81
  and 0.40 bits below); R3 100 s1 and s2 come within 0.06 and 0.04;
  the other 15 are 0.13-1.2 bits above.
- A plain-sliced scheme below M0\* is impossible for an optimal tree,
  so this measures M0\*'s own distance from optimal (at least 0.81 bits
  on that instance); it supports Result 8's reading and removes its
  last clause. Proposed: state the effort of each side wherever M0\* is
  compared, and replace spec item 7's second half by "with 1,000
  attempts on both sides the two are within order noise (one of 18
  instances has a sliced scheme 0.8 bits below the tree)".
- Same sentence of the spec, second defect: "69 by exact computation
  of every rotated scheme". M2w is greedy only on 20 of the 69 (A at
  m = 7-12, two R3 instances at lambda = 7), as findings "Not covered"
  says; write "exact M2 and exhaustive or greedy M2w".

**M3. On 29 of the 99 instances the family POSITIVE test could not be
met by any true gain.** A scheme with r rotated pairs gains at most
Delta_s(r) bits on an optimal tree (strictly less than 1 bit at r = 1).
The line is tau below the tree, and tau >= Delta_s(lambda) on R3 at
n = 60, 100, 160 (9 instances; tau 2.81, 4.38, 7.73 against Delta_s <=
2.83), on C at m = 12-32 (12 instances) and wherever lambda = 1 (8 R3
instances at n <= 40). There NEGATIVE says only that order noise did not
fake a win. "All 99 family instances are NEGATIVE" (Result 4, spec item
2) should carry this; it is the first design review's H1 surviving in
the family half, and the reason the search carries the verdict.

**M4. "3,600 networks" are 2,759 distinct networks; "33" family-A
instances are 11.**

- With one tensor per quadrant the generator draws nothing: the c knob
  and the six reps are vacuous, and each (lambda, s_tb, s_lr) is one
  network counted 12 times (75 distinct of 900; the records are
  identical in each group). At q = 2, 884 of 900 are distinct up to
  relabelling inside quadrants; at q = 3 all 1,800.
- Family A has no random structure: its three seeds are one network
  (only the executed values differ), so "24 of 33" is 8 of 11 sizes and
  "99 instances" are 77 distinct networks.
- At fault: Result 1 "3,600 networks", Result 2 "0 of 900" and "0.9%",
  Result 6's 840 and 2,549 (180 of the 840 are 15 networks), spec item
  1, the candidate claim. No verdict moves; the 32 wins are 32 distinct
  networks. Proposed: "3,600 grid entries (2,759 distinct networks; at
  one tensor per quadrant 75, each counted 12 times)".

**M5. "B and C are gap-decided, not join-decided ... Joins are cheap
there" rests on the smallest of six join prices.**

- At fault: findings Result 5, second bullet; spec item 4 "On B and C
  joins are cheap (1.02-1.36)".
- The registered label takes the minimum over top, bottom, left, right
  and the two whole-network prices. That minimum is below alpha\* on
  all 42, as stated. But the largest of the six is 1.34-2.20 and at or
  above alpha\* on 37 of 42; in the whole form (the cheaper plain
  baseline on every B and C instance) at least one orientation is at or
  above alpha\* on 34 of 42 and both on 18. On B from m = 8 the minimum
  is the top half alone (1.02-1.09); on B and C from m = 8 the second
  smallest of the six is 1.18-1.34.
  A rotated scheme needs rows and columns slices, so it pays the dear
  groups too.
- Supported: from m = 8 the gap alone suffices for schemes that slice
  every pair. Not supported: that joins are cheap, or that the join
  price would not also have ruled rotation out. And for schemes that
  keep pairs neither mechanism applies (M1): there the plain-slicing
  gap of a single pair is under a bit (my probe: one pair sliced
  plainly costs at most 0.87 bits more than M0 on B and C at m >= 8,
  and less than M0 on 20 of the 30). Proposed: "B and C are gap-decided for schemes that slice every
  pair; join prices are mixed (cheapest group 1.02-1.36, dearest
  1.34-2.20)". The correction of the design review ("joins are the
  obstacle" right for A only) should be softened accordingly.

**M6. P5 did not fail "on its wording".**

- At fault: findings "P4 and P5 fail on their wording"; spec item 6
  "Two registered predictions failed on their wording".
- P4: fair. A tolerance 0.026 too tight at one size, and a side clause
  false by at most 0.082 bits.
- P5 predicted that the floor decides every B, C and R3 instance. It
  decided 30 of 66 and none of R3. That is a failed prediction about
  the mechanism, and after M1 the floor decided less than those 30
  suggest. The table row ("FAILS AS STATED", with counts) is accurate;
  the summary sentences are not. Proposed: "P4 fails on a tolerance and
  a side clause. P5 fails in substance: the floor decides 30 of 66
  instances and no R3 instance; no classification moves."

**M7. 0.671 bits is the grid's maximum, at the grid's edge.**

- At fault: the verdict paragraph "With optimal trees the largest gain
  of any rotated scheme over the best tree is 0.671 bits"; the
  candidate claim "by up to 0.671 bits ... always by rotating exactly
  one pair".
- 22 of the 32 wins sit at the largest registered bundle (4, 4) and 24
  at correlated endpoints; the search did not bracket the effect.
  Beyond the grid (my exploration, above) wins are common (191 of
  1,000), the largest margin is 0.808 bits, and four cheapest schemes
  rotate two pairs. None reaches 1 bit, so "never by a bit" survives
  what I tried; "0.9%" and "the exception" undersell how regular the
  effect is where bundles are large and aligned with the pairs (7 of 30
  grid entries at q = 2, bundles (4, 4), c = 1).
- Proposed: "on the registered grid" after 0.671; say that wins
  concentrate at the largest bundles and grow past them (review: 0.808
  at bundle 12, not registered); keep "always one pair" for the grid
  only. The 1-bit cap is a theorem for one rotated pair (proof above)
  and can be cited as such; for two or more it is not.

### L (wording, precision)

- **L1.** Checks table and the oracle paragraph: "1,459 + 189 checks".
  The nine rerun blocks repeat 108 checks of the first run; the block
  set has 1,540 distinct checks (1,459 + the 81 skipped). My oracle:
  1,540 of 1,540.
- **L2.** P1 / P2 "504 on 36 family instances": on every executed
  instance the greedy M2w is "every pair kept", so configuration 5 is
  configuration 1 again; 432 distinct checks. No family execution
  covers a whole-form scheme with rotated and kept pairs together. T1's
  gadgets do, and so do my 599.
- **L3.** Result 2 "No winner slices a pair plainly or rotates two":
  true of the cheapest scheme. On the 32 networks 57 schemes are below
  the tree: 50 rotate one pair and keep the rest, 6 rotate one and
  slice one plainly (networks 1256, 1257, 1422, 2507), 1 rotates two
  (network 2877, 0.064 bits). Write "the cheapest scheme".
- **L4.** Header "conventions C1-C21 registered before each task's
  data": git cannot show it. The plan, its predictions and the verdict
  rule are in 7638de70a, before T0's data, and unchanged since except
  the disclosed tau change (I diffed them). C1-C11 first appear in
  54980ed0d together with the T1 and T2 outputs, C12-C21 in c2afc8162
  together with `t3_output.txt`. The order rests on the plan's dated
  sections. Say so.
- **L5.** Result 6 and spec item 5 ("true, and worth little"): add to
  "Not covered" that the memory-matched baseline (the review's M1p) was
  dropped, so rotated against plain slicing under a memory cap, the
  only setting where either is used, was not measured.
- **L6.** Result 5 table, R3 n = 160, "best rotated 34.84-36.49": two
  of the three are plain-sliced schemes that rotate nothing (36.49 is
  PPKPPK, 36.22 is KKKKPKK). Head the column "best sliced or rotated".
- **L7.** Result 8 could cite its own best evidence: on R3 160 s1 the
  greedy "one pair rotated" is 2.02 bits below M0, twice what the
  theorem allows against an optimal tree, so M0 is at least 1.02 bits
  from optimal there.
- **L8.** "Not covered", pairings at lambda = 5, 6: can be narrowed.
  The registered pairings cover 17-24 of the 25 and 22-32 of the 36
  edge combinations; I ran the single rotation on all of them for all
  1,440 networks and nothing new wins and no win improves. Schemes
  with two or more rotated pairs under untried pairings remain open.
- **L9.** Candidate claim: its bracket tags are not grades of
  `claims.md` (see "The candidate claim").

### Code review (main.c, T2 and T3 paths)

No bug found that makes a reported number wrong. By reading unless
marked.

- T2: `dp_cost`, `slice_net`, `build_tables`, `join_choice`, `m2_sum`,
  `m2w_sum`, `eval_tables`, `floor_checks`, `registered_pairings`,
  `search_eval`, the record and report code. Verified by running: my
  oracle reproduces all six cost fields for every pairing at q <= 2 and
  where the minima sit, so the C9 order is as documented.
- T3: the floor test, tau, the POSITIVE test and the class strings are
  C19; the greedy is C15 (rotated before plain, lowest pair, strict
  improvement); the whole-network memo is keyed by state and
  orientation and cleared per instance; the all-join bounds are C16
  (never used to decide). Verified by running: classes recomputed from
  the printed costs, 99 of 99.
- P1 is independent of the cost code: the reference values come from
  enumeration or the sweep (plain modular arithmetic, no `contractio`),
  and the executor builds each slice from the basis vectors, not from
  `slice_net`.
- P2 is partly independent. It counts real ring multiplications of
  networks built from the attachments, so it would catch a wrong slice
  network or count. It shares `mu_of`, `is_fixing`, the G choices and
  the same OPTIMUS call with the cost side (equality relies on OPTIMUS
  being deterministic on the same network), so it cannot see a
  convention error common to both. My executed counts share none of
  it.
- Harmless: `dp_cost` skips a split whose exponent exceeds 61 instead
  of failing (costs here are below 2^30).

### The candidate claim

It is a claim (a negative result with stated bounds), and it should
enter `claims.md` split by strength, not as one sentence. D135 and D136
have no KC entries, so this would open the contraction line there (a
new part; next free number 62). Proposed:

- 62. Does rotated (singlet) slicing of the crossing pairs of a 2 x 2
  quadrant split beat the best single contraction tree, in
  multiplications with unlimited memory?
- 62.1. Not by one bit on the registered grid: 3,600 entries (2,759
  distinct dense binary networks of at most 12 tensors, lambda = 2-6,
  side bundles up to 4), optimal trees by subset dynamic programming on
  both sides, every kept / plain / rotated assignment and h, every
  pairing at lambda <= 4 and 8 at lambda = 5, 6. `[exact-search]`
  (D137 T2; two independent oracles)
- 62.2. It does beat the optimal tree by less than a bit: on 32 of
  those networks, by up to 0.671 bits, the cheapest scheme replacing
  one crossing pair by its two reconnections. `[exact]` (D137 T2; costs
  and the value identity re-derived in the T5 review)
- 62.2.1. One rotated pair gains strictly less than one bit against an
  optimal tree, on any network. `[proved]` (D137 T5 review)
- 62.3. On families A, B, C and random cubic graphs up to 160 tensors,
  with heuristic orders (16 attempts per slice network, 4,000 for the
  tree), no scheme found is tau below the best tree found.
  `[exact-search]`, with M1-M3 in the text. If that is too weak to be
  worth an address, leave 62.3 out and keep the families in the
  findings.

Drop "always by rotating exactly one pair" (true on the grid, false
beyond it), and do not call the family part "measured".

## What I did not check

- T0 and T1 were not rerun as such (the T3 rerun reprints T0's base
  costs); the T1 and T3 plants were not rerun; `oracle_d137.py` was not
  read or run.
- At q = 3, min M2 and min M2w are recomputed only on the 47 dumped
  blocks (17 wins, 30 samples). For the other 1,753 networks I have
  M0opt, M1, M1w and the single-rotation scan; a scheme rotating two or
  more pairs that wins there would be invisible to me. The
  literal-clause counts and gaps at q = 3 (including the 0.828 maximum)
  rest on main.c.
- The R3 generator (KL bisection, orientation rule, distance matching),
  `gen_R3`, the partition tree, apex / slab numbers (recounted from the
  output only), alpha\* and `consilium/formula.py`, Delta_s above
  lambda = 7.
- Family costs have no second implementation. I reran main.c's own
  code and added probes to it; an error in `optimus_steps` or
  `eval_order` would be in both. The library's order search itself was
  not reviewed.
- My probes on the families are single runs with the library's
  heuristic; the off-grid exploration is one stream, index pairing
  only. Both are review data, not registered data.
- Timings and worker budgets.
