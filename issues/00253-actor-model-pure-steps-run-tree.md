<!-- issue 00253 | source: tabularium 01M3XQVDSY87M80CKNDTFA71YH | written 2026-12-15 -->
# Programming model: actors as pure steps + effects through servants + a 'run tree' (runtime AST) - an exploratory library

slug: actor-model-pure-steps-run-tree
tabularium id: 01M3XQVDSY87M80CKNDTFA71YH
kind: wanted
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-02   last event: 2026-10-02
tags: visio, exemplar-programmandi, actores, effectus, arbor-cursus,
  parallelizatio
other fields: natura = visio (a vision)
within: (none)
blocked by / blocks / follows / relates to:
  - born of: "Kinds of programs (capabilities) + a book of reads in
    filum: dynamic dependencies measured, lint enforces the channel
    statically" (01M3XNM1HN, wanted, apertum = open)
  - related to: "Session and actor as entities" (01KXPRZGGA, parked
    work, parcatum = parked)
  - related to (from the other side): "Conventions as declared data:
    credo, code generation, libraries vs applications, kind prefixes,
    implicit manifest, doctor" (01M4EN9MZQ, wanted, apertum = open)

## Description
Fran 2026-10-02 (after parcum [parked item] AR15; conversation on BEAM,
microkernels, steps): 'no threads by design' was the prudence of the
beginning, not dogma - in time safe and transparent parallelisation
will be wanted. But the greater gain is not speed: the right
decomposition (actors = step functions with state + a pool + a message
box; inputs PULLED, effects through servants/an interface; nothing
shared and mutable, the silva lint enforces it) gives a 'RUN TREE' -
as silva gives the tree of STRUCTURE, a run gives a queryable graph of
BEHAVIOUR: provenance (why does this byte exist -> the reads), exact
replay and going backwards, a diff of runs by steps, tests about
behaviour ('the generator never pulls the clock'), measurement per
step. Text logs = the weak form; here the trace is COMPLETE because all
traffic passes through a recorded channel. The SAME form at every
size: fabrica already is one (jobs = actors, need = pull, plans =
effects, runs = trace) - the library gives the same inside a program.
Suggested ORDER: (1) actors as hand-written steps (protothreads,
Dunkels) + a DETERMINISTIC single-threaded scheduler + effects through
an interface, the trace first; (2) prove it on a small real thing;
(3) silva generates the state machines (async in the manner of
C#/Rust; reductions inserted in loops as in BEAM); (4) separately a
parallel scheduler (threads, nothing shared, the pool handed over), the
same trace semantics. A virtual machine is NOT necessary (arbitrary
preemption, hot code, foreign code - we do not need them). Precedents:
BEAM/OTP, Pony, Go, Rust async, libdill, Cilk, microkernels/Plan 9,
effect handlers (Koka), Erlang seq_trace, OpenTelemetry. An exploratory
library of its own, outside fabrica; the API after exploration (Eskil).

## Notes
- 2026-10-02: FROM THE DREAMS INTERVIEWS (Fran, 2026-10-02;
  ../dreams-interview.md Evans+Mikhailov, ../anton-part1.md 'large
  arrays of things'). (A) DOUBLE STATE (Dreams): new G = f(const old G,
  input bundle) - other threads (render, audio) read the immutable G
  without locks; deletion = not copying across; no fragmentation;
  cache order sorts itself; 'uniformly slow' (worst case = the case
  always). In the house: TWO ALTERNATING POOLS (read from A, build B,
  piscina_vacare(A) [empty pool A], swap) = a semispace collector
  copying by the program's semantics. Actor: new_state =
  step(const old_state, messages). (B) DETERMINISM AT RUN TIME: run a
  frame twice and compare byte by byte (= fabrica's 'memo audit').
  (C) A CRASH CARRIES A REPRODUCTION: image + initial state + all
  inputs + last good state (after the end, a PNG); reproduction without
  clicks - valid ONLY inside the hermetic boundary (network not
  recorded -> irreproducible) = 'the channel must not be perforated'.
  Alex's metric: TIME TO REPRODUCTION, not compile time. (D) Spectrum of
  data by speed of change: recreated per frame / written once
  (content-addressable store) / the middle = persistent copy-on-write
  Merkle trees (Hickey) - the house lacks the middle. (E) LBP2
  discovered dependencies one at a time (a network trip each) -> Dreams
  enumerates them all BEFORE the run (monadic -> applicative).
  (F) Asserts = hard crashes even in release, ONLY about invariants,
  never about input. (G) Anton 'large arrays of things': one fixed pool,
  INDICES not pointers, index 0 = NIL (a nulled thing that exists;
  reading gives zeros, writing goes to a garden - the chain
  kid.kid.sib.type does not crash), ZII [zero is initialisation],
  intrusive lists/trees (parent, first child, next/previous sibling;
  circular -> last is derived), slot map (used[] + free list +
  generations = 'thing ref' refs), invalid states impossible by
  construction (a thing in one place only). INDICES ARE THE KEY TO
  CONVERGENCE: double state (copy between pools), FR-012 (relocatable/
  serialisable by memcpy), diff and snapshots - pointers break them
  all. NB: materia (MateriaNodus: loci*, pater*) relies on pointers - a
  note, not a proposal. (H) Fran: 'too much' for a job, but sensible
  for interactive/realtime - and the 'too much' version will give jobs
  unexpected gains too (cf. fabrica itself = 'recompute everything,
  cache on top' Alex).
- 2026-10-02: ANTON PART II (../anton-part2.md): ThingRef = {index,
  generation}; deref -> index, or 0 (nil) if the generation does not
  match (weak-pointer semantics without machinery); get =
  things[deref(ref)] with no 'if'. NIL MUST BE GUARDED: a setter ignores
  a write into nil (assert in debug; trick: nil in read-only memory);
  refs can carry debug information (creation frame). An intrusive FREE
  LIST (first_free, next_free[]) O(1); ZII: find_empty = first_free
  (0 = nil = no slot); untouched slots: prepopulate or a 'high water'
  index. FIFO reuse (last_free) -> spreads generations over all ->
  32-bit ref (~20 index, ~10 generation; 'used' in a generation bit).
  Paper: 2^31 / 60 fps ~ 414 days - ignore it and say why. Iteration:
  up to MAX, never to a count; or a function + void* user_data (C;
  never silently slower; parallel application for stateless
  mutations) - the form of the house's seams. SORTING/COMPACTION breaks
  indices: Dreams builds a remap table (old->new) and rewrites ALL refs
  INSIDE the pool - possible because the pool owns its refs; the same
  that per-frame copying (double state) requires. Refs OUTSIDE the pool
  would falsely match after compaction -> either they do not survive,
  or go through one indirection; a lint should enforce the rule.
  'Optimisable code': stay near optimal at no cost; SoA getters/setters
  later allow it invisibly. Particles are not things (no stable ref;
  dense SoA, SIMD). Anton: typing code by hand 'so that it gets into
  the bones' = Fran's way. SUGGESTED FIRST STEP if the vision is
  explored: a LIBRARY OF A POOL OF THINGS (true nil, generational refs,
  intrusive FIFO free list, iteration by function) - the foundation of
  actors, double state, FR-012 snapshots; API = ref type + nil
  semantics (Eskil). Friendly house foundations: xar fills with zeros
  and never moves, piscina [the pool allocator], seams through function
  tables.
- 2026-10-02: MODULAR MONOLITH (Fran, 2026-10-02): the disciplines of
  microservices without the network - their price (partial failures,
  latency, discordant clocks, release coordination, eventual
  consistency) comes from many machines, not from the disciplines.
  TRANSFERRED (with what the house already has): explicit contracts
  (message schemas - nuntium.h); correlation ID / distributed tracing
  (OpenTelemetry) = the 'cause' link -> run tree; event log as truth
  (tabularium .jsonl true, .db a projection - the house ALREADY so);
  bounded queues / backpressure (fixed-capacity pools); bulkheads
  (pools per actor, regions per kind - goblin pool); supervision /
  health / circuit breakers (fabrica = supervisor of jobs); idempotent
  operations (content-addressable writes, only if changed); metrics per
  servant (runs, tempora.tsv); location transparency (an actor later
  moved into a process/machine without code changed - Erlang
  distribution, an option not a price). FREE IN A MONOLITH: one total
  order (deterministic scheduler), unambiguous failures, cheap messages
  (refs into pools, not serialised bytes), debugging in one place (one
  snapshot). THE DANGER = EROSION: physical separation enforces
  boundaries for free; in a monolith every boundary breaks with one
  shortcut. SILVA = A SUBSTITUTE FOR THE NETWORK as the enforcer of
  boundaries (lint rules: no mutable globals, no pointers into a
  foreign pool, effects only through servants, messages of declared
  types) - the same hardness, at compile time, without run-time cost.
  A gain of its own: parts with their own contracts and traces
  understandable ALONE - the CLAUDE.md documentation problem (30+
  libraries, short sessions without context); Conway's law: our
  communication structure = Fran + short sessions -> parts
  understandable by themselves.
- 2026-10-02: TWO MODULARITIES (Fran, 2026-10-02) - WHY ALL THIS:
  libraries give modularity of IMPLEMENTATION (units of code, belonging
  to no program, 'what can be done') - divide and conquer over time,
  most useful. But as soon as a large program is built (briar, silex,
  vitrea, residents), the libraries share one space and one call graph:
  implicit ownership of state, source boundaries vanish at run time ->
  a MONOLITH; each program finds its own internal organisation for it.
  What is wanted is modularity of the INSTANCE (running parts: who owns
  state, who talks to whom, what if a part fails) - which actors/
  servants/supervision give (OTP: 'application' + supervision tree).
  Program = a declared TOPOLOGY of running parts built from library code
  (actors, kinds/capabilities, joined servants, supervision) - perhaps
  STML, as aedificatio.stml declares how a program is built: static
  analysis on the running structure BEFORE the run ('which parts of
  briar can reach the network?'), and the run tree has a skeleton
  (static topology + dynamic trace). They strengthen each other: the
  rules that make actors safe (no mutable globals, IO through a handed
  servant, no hand in foreign memory) = the rules of LIBRARY HYGIENE;
  one lint enforces both; the library discipline of years pays again.
  Documentation: the program's structure becomes a readable/queryable
  document, like the library headers.
- 2026-10-02: (1) VERTICAL SLICES (Fran, 2026-10-02): code by FEATURE,
  not by layer - interface, logic, state, message types, tests, trace
  queries of one feature in one place. Two modularities = TWO AXES:
  HORIZONTAL libraries (layers belonging to no program), VERTICAL
  slices (units of the instance structure of one program). Program =
  vertical slices built from horizontal libraries. In the actor model:
  a slice = a flock of actors + declared messages + view - the unit of
  the declared topology and what a short session understands alone.
  The house already leans this way: subsystems (briar/, silva/,
  tessera/ with sources, tests, tools, aedificatio.stml); a briar
  .thistle = a vertical slice in one file (prose, C, html/css/js);
  vitrea (C + asset capsule). Design question: what passes between
  slices -> only declared messages, never shared state (silva enforces
  it). (2) FOUR KINDS OF PROGRAMS (Fran): job, application (app),
  servant (server, daemons too), simulator - distinguished by WHAT
  MOVES THE NEXT STEP: input (runs to the end; termination,
  determinism; memory of the whole run - fabrica) / a human event
  (idle until something happens; human response; undo/redo, session
  replay) / requests from other programs (runs long; supervision,
  isolation; trace per request) / the clock (advances even without an
  event; time limits, determinism per frame; frame snapshots, run
  twice - Dreams). In the machine = SCHEDULER POLICIES over the same
  step actors (to the end / wake on event / on request / on the clock
  pulse). Real programs = COMPOSITIONS: a game = simulator +
  application (menus, editor); silex = servant + application; briar =
  job (build) + application (viewer); MCP residents = servants whose
  requests are small jobs; fabrica a job (perhaps a watch servant
  later). The earlier kinds (generator, query, test, installer) =
  subdivisions within JOB: two levels - the kind says how it is run,
  the capability bundle what it may touch.
- 2026-10-02: STATE CLASSES (Fran, 2026-10-02) - a third axis: state
  classified by ORIGIN and LIFE, the class DECIDES the handling. First
  sketch: PERSISTENT (written by authority: documents, user work,
  tabularium; event log as truth, COW versions, undo, backup, never
  derived) / KINETIC (animation, particles, physics in motion;
  recreated per pulse, dense SoA, double state, never persistent nor
  undo, outside crash snapshots or reconstructible) / INPUT LOG
  (observed: controller bundles, clock readings, network responses,
  the filum book of reads; append-only, small; with persistent it
  makes replay) / DERIVED (cache/projection: fabrica memory, nexus,
  tabularium .db, layouts, Dreams SDF; always deletable, keyed by the
  source seal, never backup, right only if equal to recomputation) /
  CONTENT (immutable: audio, fixtures, sprites; written once,
  content-addressable, shared) / SESSION/VIEW (focused tab, scroll,
  selection; small, kept for warm return - Alex's 'fourth tab' -
  outside the document) / RUN/COORDINATION (boxes, locks, requests in
  flight; owned by the scheduler, never into persistent, restored on
  restart) / TEMPORARY SCRATCH (a pool per step, emptied) / TRACE (run
  tree, runs, tempora.tsv; append-only, a retention policy not
  backup). GAIN: a declared class gives a pool its handling for free
  (serialisation/backup, double state, undo, crash snapshot =
  persistent + input log as in Dreams, verification: derived against
  recomputation, persistent against the log). SILVA CAN ENFORCE THE
  FLOW OF INFORMATION: persistent from persistent + input log ONLY
  (never from kinetic - animation does not leak into a document);
  derived is written only by its derivation; run state never in
  persistent. The house already does it informally: tabularium .jsonl
  persistent / .db derived; build/ derived; GENERATUM = committed
  derived; the Dreams spectrum (per frame / middle / immutable) =
  kinetic / persistent with sharing / content. It fits the kinds of
  programs as a MIXTURE: a simulator mostly kinetic, an application
  persistent + session, a servant persistent + coordination, a job
  input + content -> derived. UNCERTAIN: boundaries (session vs
  persistent - a document's selection?), some perhaps merge - real use
  will decide.
- 2026-10-02: SESSION vs PERSISTENT (Fran, 2026-10-02) - boundaries
  resolved: the class is decided by SCOPE, RETENTION is a separate
  dial. SESSION state is bound to the session with a client (an
  application window, an MCP client, a tab, a connection); PERSISTENT
  is shared across all sessions ('database'). So a document's
  selection/scroll = SESSION (two sessions in the same document have
  their own selections - hence selection is not persistent), content =
  persistent. Session retention is chosen per application: discard at
  the end; last while the session runs without writing to disk; FREEZE
  and restore (scroll, focused tab - Alex's 'fourth tab'); perhaps
  migrate (hand over to another machine). So two dimensions: scope
  (step / session / shared) x durability (in memory / restorable /
  durable with a log). A session = an ENTITY with its own life (its
  own pool, a region of indices): freezing is cheap if session state
  is in its own index pool (memcpy - FR-012 again). Related: parcum
  'Session and actor as entities' (…24F, 2026-07): the tabularium
  resident should never hold session state (K4 'parametric
  everywhere') - the same distinction found from the servant's side.
- 2026-10-02: IDENTITY FOLLOWS SCOPE (Fran, 2026-10-02):
  PERSISTENT/SHARED -> a public ID, unique, stable, never reused,
  linkable from outside (ULID as tabularium's res_id); CONTENT -> ID =
  the content seal (same content, same ID everywhere); DERIVED -> a key
  computed from the source seals (fabrica memory), never assigned;
  SESSION -> LOCAL handles (pool ref: index + generation, 32 bits) -
  cheap, meaningless outside the session, reusable (generations
  protect); KINETIC -> often none, or an index into a table
  ('particles are not things'). BOUNDARY: what passes from a session
  into the shared (save, a message to another session/servant, a
  written link) must translate local handles into public IDs; the
  session holds a table public ID -> local handle (like interning) -
  cf. a file descriptor (process-local) vs a file of global identity;
  Erlang local pid vs registered names; rowid vs UUID. A SILVA RULE
  (information flow, like the others): a local handle is never
  persisted nor sent outside the session (the same fault as a pointer
  in a file). A FROZEN session carries its handles inside the frozen
  pool - consistent, restored together. The house already has the
  public side (ULID + a 6-letter human suffix, fabrica seals, aedilis
  paths); the local side = the pool-of-things library will add it.

## Original (Latin)
titulus: Exemplar programmandi: actores gradibus puris + effectus per servos + 'arbor cursus' (runtime AST) - bibliotheca exploratoria

corpus: Fran 2026-10-02 (post parcum AR15; colloquium de BEAM, microkernels, gradibus): 'no threads by design' erat prudentia initii, non dogma - cum tempore parallelizatio tuta et pellucida desiderabitur. Sed lucrum maius non celeritas: decompositio recta (actores = functiones gradus cum statu + piscina + capsa nuntiorum; ingressus TRACTI, effectus per servos/interfaciem; nihil commune mutabile, lint silvae cogit) dat 'ARBOREM CURSUS' - ut silva arborem STRUCTURAE dat, cursus graphum MORUM dat quaeribilem: provenientia (cur hic octetus exstat -> lectiones), replicatio exacta et iter retro, differentia cursuum per gradus, probationes de moribus ('generator horologium numquam trahit'), mensura per gradum. Acta textualia = forma debilis; hic tractus COMPLETUS quia omnis commercium per canalem notatum transit. EADEM forma omni magnitudine: fabrica iam est (opera = actores, need = tractus, consilia = effectus, cursus = tractus) - bibliotheca eandem intra programma dat. ORDO suasus: (1) actores gradibus manu scripti (protothreads, Dunkels) + ordinator UNIUS fili DETERMINATUS + effectus per interfaciem, tractus primarius; (2) in re parva vera probare; (3) silva machinas status generat (async more C#/Rust; reductiones in ansis inseritae ut BEAM); (4) seorsum ordinator parallelus (fila, nihil commune, piscina tradita), eadem semantica tractus. Machina virtualis NON necessaria (praeemptio arbitraria, codex calidus, codex alienus - non egemus). Praecedentia: BEAM/OTP, Pony, Go, Rust async, libdill, Cilk, microkernels/Plan 9, effect handlers (Koka), seq_trace Erlang, OpenTelemetry. Bibliotheca exploratoria propria, extra fabricam; API post explorationem (Eskil).

## Audit (2026-12-15)
verdict: cannot tell
evidence: lib/actor.c and lib/reactor.c now exist but were not read; no pool-of-things library (ThingRef / generational refs) found by grep in lib/ and include/.
suggest: keep; check lib/actor.c against it
