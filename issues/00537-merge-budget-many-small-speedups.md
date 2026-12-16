<!-- issue 00537 | source: tabularium 01M5ZVPVG1C6S9X170P726V7D2 | written 2026-12-15 -->
# Merge budget: cut the time a merge into main takes through many small interventions (single thread first)

slug: merge-budget-many-small-speedups
tabularium id: 01M5ZVPVG1C6S9X170P726V7D2
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-30
tags: budget-fusionis, perficientia, mensor
actor: fran
within: (none)
contains (children 'within' this ticket):
  - budget B0: 'mensor quaestio fusio' - fusio_probare run as parent
    (phases + gates as children) and one table: merge commit, gates
    in order, timeline, running (desideratum, impletum = done)
  - budget B1: inventory of libraries by measured time (sample of the
    heaviest suites) + bundles for sub-agents for performance ideas
    (desideratum, apertum = open)
  - budget B2: file tree from the trace (fabrica-8 stage III, liber) -
    ~0.55 s per member that runs (desideratum, apertum = open)
  - budget B3: silva parse shared between the corpus gates (silva,
    silva-m3, examen-corpus, oraculum-silvae) - key = file seal +
    silva digest (desideratum, apertum = open)
  - budget B4: probatio_cellae under ASan (~5 min in venenum) - exact
    arithmetic allocations (surdus/extensio) or a smaller load under
    ASan (desideratum, apertum = open)
  - budget B5: the pre-commit lint/format hook should not run again
    after a recent commit (receipt) - git commit 2.5 + hooks 1.0 min
    in a merge (desideratum, apertum = open)
  - budget B7 (later, process): frigida's 14 parts at once
    (independent parts, 8 cores) - ~22 -> ~10 min (desideratum,
    apertum = open)
  - budget B8 (later, process, its own spec): merge gates at once by
    independent groups - 52 min serially today (desideratum, apertum
    = open)
  - python gate ~7.5 min (the most expensive gate): measure, then
    cheapen the mock-commit fixtures and split the suite into a
    parallel composite (parcum, parcatum = parked)
  - mensor quaestio facta: query facts by title - statistics, per
    composite, with the parent run's title (desideratum, apertum =
    open)
  - budget B9: mensor intervention cohorts - 'mensor interventio
    notare' + 'quaestio cohortes' by git ANCESTRY (not time) - a fair
    before/after comparison (desideratum, impletum = done)
  - budget B1 run II: Fran's decisions 2026-10-30 (decretum, no status)
  - budget B1 run II in main (ff 20f603f1): D8 E1 A6 E10 B14 B4 B8 B6
    B3 E3(ludus_tessera) (nota, no status)
  - budget B2 in main (ff 33c0ba18): H2 H5 H4 I1 I2 + D4, A.3
    translation, healing order, installation diary (nota, no status)
  - silva budget S9 (measurement): semantics by stage - exact
    instruction counts, the pass after the walk is 37% of semantics
    (nota, no status)
  - lexeme sweeps stage I: semantics -11.8%, percursus -3.4% (57a956bd)
    (nota, no status)
  - lexeme sweeps stage II: shared flow comments, semantics -14.1%
    (fcdf1d44) (nota, no status)
  - silva tree: shared subtrees (DAG) - where from? (410 units, sizeof
    from a macro) (quaestio, clausum = closed)
  - lexeme sweeps stage III: extensions from the flow, _affigere 7.3%
    -> 2.7% of semantics time (62dbb9aa) (nota, no status)
  - main semantic walk profiled: intervals 18 G, annotations 14.9,
    typing 11.3, data flow 11.2 (quinta b87c4693) (nota, no status)
  - main walk I: bounds once + order indices, intervals 18.0 -> 15.9 G
    (96052ff1) (nota, no status)
  - main walk II: intervals for drawn orders only, 15.9 -> 11.1 G
    (a68fe60b) (nota, no status)
  - frigida anatomy (2026-11-09, 06f0eaae): suites mostly run on one
    core; officina ALONE red (depends on radix) (nota, no status)

## Description
Fran 2026-10-27: "every bit adds up" - 40 interventions of 1-2 minutes
are worth as much as one big one; single thread first (parallel
processes later); any intervention is allowed as long as the
library's usability and maintainability are not broken. BASELINE table
(merge of quinta 2026-10-27, 7dc70441): merge commit 17.3 min (gates
12.1, git commit 2.5, hooks 1.0, format 0.7, fabrica 0.5),
fusio_probare [the merge test] gates 52.0 min (silva 7.1, venenum 4.4,
instrumenta 3.3, pythonica 3.3, silva-m3 2.9, hooks 2.8, aedilis 2.7,
examen-corpus 2.3, oratio 2.2, producentes 1.6, ...), frigida [cold
build] median ~22 min (parts in series: radix 6.6, silva 4.9, briar
3.4, oratio 1.9 ...) - total ~95 min. Method: (1) measure (mensor
quaestio fusio, sample); (2) inventory of libraries by measured time;
(3) bundles of libraries for sub-agents (ranked ideas with the hot
path, estimate, test - not edits); (4) triage with Fran,
implementation inline one per commit with a measurement before/after.
Each intervention is a child 'within' this parked ticket, with the
MEASURED gain in a note when it is finished.

## Notes
- 2026-10-28: B1 compiled (2026-10-28), 5 analyst batches A-E; full
  list in the session scratchpad b1/compilatio.md (+ ideas_A..E.md).
  Baseline corrected: a typical merge is ~90 min (frigida median ~21,
  not 36.5 - that run overlapped a secunda commit). TIER 1 (no decision
  needed, ~11-17 min): E2 one header find per wrapper call (39 scripts)
  1.5-3; D Magnus 16 B + gcd/normalisation shortcuts + lentus split
  (venenum+radix) 2.4-2.9; A1 apparatus passes --thesaurus to aedilis
  1.35-1.6; E3 raw-clang suites -> compilator 1.5-3 (L); A3 excludenda
  -fsyntax-only + awk 0.55-1.1; stml internals B3-B14 ~1; E7
  sqlite/silva.c compiled once 0.5-1; C1 xar inline fast paths 0.5-0.8
  (macro wrinkle); A2 skip 2nd semantic analysis 0.6-0.8; E6
  --memoria-oraculi in 2 gates 0.7-0.8; E8 compilator misses chunked
  0.5-0.75; A4 tag->genus table 0.45-0.6; C2 piscina fast path
  0.3-0.45; E10 instrumenta relink skip; A6 oraculum cache; C3
  chorda_aequalis_literis (tests first); C4 hash growth; A7 canon scan.
  TIER 2 (Fran rulings, ~6-10): E1 content-keyed receipts (fusio re-ran
  18 green gates, 246 s) 3-4; E4 frigida persistent compile cache 1-2;
  A8 shared corpus parse 1-1.5; excludenda runs twice in frigida?; E5
  hook trusts the commissio token 0.5; A5 parse once in lint/obsoleta;
  E9 formator -delta on merges; ASan thinner oracle sets; ThinLTO
  unmeasured. Everything: ~17-27 min -> ~63-73 min per merge.
- 2026-10-28: OVERNIGHT MANDATE 2026-10-28 (Fran, before bed): work
  AUTONOMOUSLY through TIER 1 of project-specs/budget-fusionis.md, then
  merge quinta into main. Rules agreed: one idea per commit via
  silva.commissio(..., interventio='...', budget='B1:<id>'), tests
  green + a deliberate plant caught + a worklog note; update the LUCRUM
  [gain] table in budget-fusionis.md as each lands. Unexpected blocker
  / a test whose purpose would need reinterpreting / anything needing
  a tier-2 ruling -> SKIP and note the reason here. No debugger (lldb
  needs permission - use printf). Order: E2, A3, A4, E7, C2, C3 (tests
  first), C4, C5-7, A7, B small items, D1-D6 (+lentus split), A6, E10,
  E8, A2 (only if the full-corpus diff is byte-identical), C1 (only if
  examen/legati/amalgamators accept), E3 last, one suite per commit.
  END: merge main into quinta, fusio_probare, ff main ONLY if all green
  and no worktree is mid-merge; one rerun for a known flake; a red
  caused by tonight's change -> revert that commit and rerun;
  nontrivial conflict -> stop, leave main. Morning: report landed
  (numbers) / skipped (why) / a per-diff reading guide. Landed so far:
  A1 cf6834d6 (aedilis 93.1G -> 9.5G instructions/call), E6 cfc28972
  (aedilis + instrumenta gates green). caffeinate -i -t 43200 running.
- 2026-10-29: The C3 commit attempt took 5.4 h and went red on
  probationes_radicis/probatio_communio_servus section 'tempus
  (long-poll)' (credo_falsum y.finita, :1143). Cause: the overnight
  caffeinate (-t 43200) had expired, the Mac idle-slept mid-gate, and
  timing assertions broke. Rerun alone: 18/18 twice. A flake under
  sleep, not C3. caffeinate restarted (-t 86400). Landed so far: A1
  cf6834d6, E6 cfc28972, E2 9c92a730, A3 c9c9a0ae, A4 d55701b0 (+7
  computus golds re-golded: allocationes_arboris +3/doc, cause in the
  commit), E7 b3a306e9, C2 76d45eb5.
- 2026-10-30: 2026-10-29 LESSON (deferred gates hide regressions): C2
  (76d45eb5) broke probatio_silva_canon_corpus - its `#define
  PISCINA_EXTRA_LINEAM` was EMPTY in the non-GNU branch (silva reads
  that branch), and canon_corpus asserts the real corpus has ZERO
  zero-token macro invocations (announced gap). The silva gate is
  gradus fusio [merge stage], so every commit since deferred it and
  nothing flagged it for 4 commits. Fixed in the next commit: the macro
  now carries the return type (`interior PISCINA_TARDA_GENUS` =
  `__attribute__((noinline)) vacuum*` / `vacuum*`), never empty;
  `interior` must stay VISIBLE or the amalgamator adds its own `static`
  (the first fix attempt -> duplicate 'static' in the silva amalgam ->
  bin/fabrica could not build; recovered by restoring the committed
  amalgam, rebuilding fabrica, regenerating). Process change for the
  rest of tier 1: run the silva suite (and other deferred gates
  touched) myself after lib/ changes instead of trusting deferral until
  fusio_probare.
- 2026-10-30: A2 SKIPPED (2026-10-30): "skip 2nd semantic analysis
  when silva_recanonicare returns 0" fails its purity precondition.
  Differential over `./silva/percursus.sh -semantica` (whole corpus):
  old binary deterministic (6,320,002 typings, 5,991,508 typed
  expression nodes, twice); with the skip: 6,320,005 / 5,991,511 - +3
  typings, the same 2,913 diagnostics, the same verdicts. So for at
  least one file with versae == 0, analysis #1 types 3 more nodes than
  analysis #2 on the SAME tree: analysis is not a pure function of
  (tree, systema) - candidates: sem1 annotations persisting in the
  commissio tree, or oraculum_augere/responsa_vacare state read by
  analysis. Not landing a change that alters examen's counts. Open
  question worth a park: is the 2nd-pass divergence intended (then
  document it) or a latent impurity bug (then the skip becomes safe
  after fixing it, and examen/LSP get ~25% faster)? percursus.c left at
  HEAD.
- 2026-10-30: C1 SKIPPED (2026-10-30): xar header-inline fast paths
  (static __inline__ + same-name function-like macros) pass probatio_xar
  35/35 and examen ACCIPE (accept) - but examen only accepts because
  silva reads the non-GNU branch and never SEES the inline code (house
  tooling blind to it). The silva amalgamator then breaks: the
  excludenda harvest amalgam gets the helpers twice ("redefinition of
  '_xar_numerus_inl'", "conflicting types for '_xar_obtinere_inl'") and
  renames the `xar` parameter inconsistently ("use of undeclared
  identifier 'xar'") -> amalgama_silva, aedilis, compilator all fail to
  rebuild. Reverted to HEAD, heal clean. Doing it properly needs
  amalgamator support for header-inline helpers (prefix rules for
  _xar_*_inl, dedupe) - a tooling task, not a perf tweak; ThinLTO (C8,
  unmeasured) would get the same inlining without touching headers.
  Baseline for the record: arbor_plagula 231.0 G instructions. Landed
  this round so far: C3 3f011d2a, C4 c87ab9cb, C5+C6 e6d18854,
  A7+B5+B9 (+C2 fix) 20bd074d, D1+D2 e8dcabb6, D3 e8be2b15, E8
  72a5f370, D5 1272c226. Skipped: A2 (impurity, +3 typings), C1
  (amalgamator).

## Original (Latin)
titulus: budget fusionis: tempus fusionis in main minuere per interventiones parvas multas (singulo filo primum)

corpus: Franus 2026-10-27: 'every bit adds up' - XL interventiones I-II minutarum aeque valent ac una magna; singulo filo primum (processus paralleli postea); omnis interventio licet dum usus et conservabilitas bibliothecae non franguntur. BASIS mensa (fusio quintae 2026-10-27, 7dc70441): commissio fusionis 17.3 min (portae XII.I, git commit II.V, unci I.0, forma 0.7, fabrica 0.5), fusio_probare portae LII.0 min (silva 7.1, venenum 4.4, instrumenta 3.3, pythonica 3.3, silva-m3 2.9, unci 2.8, aedilis 2.7, examen-corpus 2.3, oratio 2.2, producentes 1.6, ...), frigida mediana ~22 min (partes seriatim: radix 6.6, silva 4.9, briar 3.4, oratio 1.9 ...) - summa ~95 min. Methodus: (1) metiri (mensor quaestio fusio, sample); (2) inventarium bibliothecarum per tempus mensum; (3) fasciculi bibliothecarum agentibus subsidiariis (ideae ordinatae cum via calida, aestimatione, probatione - non editiones); (4) triage cum Frano, implementatio inline una per commissum cum mensura ante/post. Quaeque interventio filius 'intra' hunc parcum, cum saltu MENSO in nota cum perficitur.

## Audit (2026-12-15)
verdict: partly done
evidence: project-specs/budget-fusionis.md exists with tiers, a LUCRUM
  (landed) table (section V, line 108), round 2 (VI) and cold-clone
  anatomy (VII, 2026-11-09). Its figures: merge commit ~17 -> 5.9 min,
  gates ~52 -> 41.4, frigida ~21 -> 16.3 (lines 143-145); a later
  merge at 52.9 min total (line 222) against the ~95 min baseline in
  this ticket. Many children are done (B0, B9 impletum; B1 run II and
  B2 round in main per the linked notes). Still open children: B1-B5,
  B7, B8, mensor facta, the python gate.
suggest: keep as the umbrella; rewrite the body's baseline to the
  current figures
