<!-- issue 00058 | source: tabularium 01KY39VJY5NWHHXGXQ0W2DD4CB | written 2026-12-15 -->
# silva: an Objective-C layer (a house dialect, a three-rung ladder)

slug: silva-objective-c-layer
tabularium id: 01KY39VJY5NWHHXGXQ0W2DD4CB
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-21   last event: 2026-07-21
tags: silva, visio, grammatica, examen

## Description
Assessment 2026-07-21 (Fran's question after the amalgamation arc):
FEASIBLE — silva's [the C parser library's] maximalist decisions
cooperate exactly. Reuse: preprocessor ~100% (+ #import as a synonym),
the GLR engine 100% (table-agnostic by construction — an objc.stml
grammar = new tables, the same engine), write / query / commit ~100%
(registry-driven), the oracle = the same mechanism (class names as
typedefs). New work = the GRAMMAR (~40-60 productions on top of c89's
~115, size M2b/M2c) + NAMES with Fran + @ tokens in the lexer.

ONE WALL: the SDK headers (Apple's attributes / generics /
nullability) — avoided through an API-injected context (praebere /
lexicon, the seat already shipped): a HOUSE DIALECT = our 4 .m files
with Cocoa opaque. Demand: the whole macOS platform layer (fenestra /
tls / clipboard / vitrea); the invisible-twins class is documented
(the tls bug found by the VANA adjudication BECAUSE .m is outside
examen's walk).

THE LADDER (each rung pays on its own): 1. an @ lexer ->
censor / lexical tools on .m (fulfils 01KXZYG2SE); 2. a grammar ->
trees / round trips / query, aedilis drops the -MM line; 3. a class
oracle + semantics (id / Class / SEL) -> examen on .m. A prior
question: grammar composition (objc.stml + c89.stml) vs copy-and-
extend — drift between the two = a rot risk; composition = the honest
prerequisite.

## Notes
- 2026-07-21: SECOND CONSUMER OF RUNG 1 (Fran, 2026-07-21): ObjC
  syntax highlighting in speculum [the code-mirror / browser view].
  After aedilis integration the capsule carries an HONEST closure —
  .m files are ALREADY shown in speculum (lib/vitrea_macos.m, a test
  pin!) but today's highlighter = JS-side, C-shaped -> the platform
  layer is rendered degraded. Composes with speculum's named future
  "silva-driven highlighting through the bridge" (the real lexer gives
  token classifications, not a regex approximation — the fidelity
  doctrine: regex = the grep class). Rung 1 now has THREE consumers:
  censor-in-.m (01KXZYG2SE) + speculum highlighting + the foundation
  of later rungs. The doctrine's threshold (second consumer = pull) is
  crossed.
- 2026-07-21: SIMULATION DONE (project-specs/silva-simulatio-objc.md,
  SO1-SO7). REAL foundations: tls_macos.m = ZERO @-constructs (540
  lines, ObjC by extension only); zero blocks in the whole corpus (the
  decision holds); opaque #import = CORRECT V1 behaviour (odd
  directives already pass byte-preserved); the .m files are LATIN; @
  today = OCTETUS_IGNOTUS [unknown byte] (a fidelity bar pinnable
  BEFORE the change). A LOAD-BEARING FINDING (SO4): the wrappers link
  no silva — but the lexer is SEPARABLE (silva_token.o +
  silva_lexema.o alone, the amalgamator machine's precedent) -> +2
  objects, a PRECEDENT of layering lib/ -> silva/fontes — FRAN'S
  DECISION. SO5: the JS highlighter fallback cannot die
  (probatio_velaminis without a bridge) -> frozen as a fallback. SO1:
  @ = ONE kind (SILVA_LEX_AD), two tokens, the expander untouched.
  The rung-1 estimate SHRANK under simulation. Verification owed: one
  vitrea @{ strike. Decisions before building: SO4 layering + SO5
  freezing.
- 2026-07-21: THE DIAGNOSTICS ANGLE (Fran, 2026-07-21): these layers
  also open LSP / hook diagnostics for .m — today the whole surface is
  EMPTY (the examen-custos hook does not fire on .m, legatus's
  diagnostics say nothing, the symbol index does not walk .m; the
  only judgement = the compiler at suite time; the tls bug hid there).
  A SPLIT OF COSTS from the simulation census: (1) A NEW RUNG 1.5 —
  the @-free half (tls 540 lines, clipboard) = C dressed as .m; their
  emptiness = POLICY, not capability; the real obstacle = unknown
  Security / CF types -> the TU degradation class; THE CURE IS
  ALREADY BUILT = the lexicon pattern (hand-written miniature headers
  that silva PARSES — the systema_posix precedent that killed the
  POSIX-spam class): a small Security / CF lexicon entry + admitting
  the @-free .m files into the walk = FULL JUDGEMENT + the hook's push
  + legatus diagnostics IN THE VERY FILE where the last .m bug hid,
  with rung 1 barely required. Perhaps the highest
  diagnostics-per-effort of the whole ladder. (2) The truly-ObjC half
  (fenestra / vitrea) = rung 2 (trees -> shape-generic checks for
  free, method bodies = compound statements -> the existing CFG
  applies inside; a symbol walk -> legatus's navigation surface). The
  cost of the delivery pipes ~zero: the hook is extension-carried,
  legatus diagnostics ride the same examen engine — judge once, all
  surfaces inherit (the architecture's push dividend).

## Original (Latin)
titulus: silva: stratum objc (dialectus domestica, scala trium graduum)

corpus: Aestimatio 2026-07-21 (quaestio Frani post arcum amalgamatis): FACTIBILE — decisiones maximalistae silvae exacte cooperantur. Reusus: praeprocessor ~100% (+#import synonymum), machina GLR 100% (tabula-agnostica per constructionem — grammatica objc.stml = tabulae novae, machina eadem), scribere/quaestio/commissio ~100% (registro-ducta), oraculum = mechanismus idem (nomina classium ut typedefs). Opus novum = GRAMMATICA (~40-60 productiones super c89 ~115, magnitudo M2b/M2c) + NOMINA cum Frano + lexemata @ in lexatore. MURUS UNUS: capita SDK (attributa/generica/nullability Apple) — vitatur per contextum API-iniectum (praebere/lexicon, sedes iam navata): DIALECTUS DOMESTICA = plagulae .m nostrae IV cum Cocoa opaco. Postulatio: stratum platformae macOS totum (fenestra/tls/clipboard/vitrea); classis geminorum-invisibilium documentata (cimex tls per adiudicationem VANA inventus QUIA .m extra ambulationem examinis). SCALA (gradus quisque solus fert): 1. lexator @ → censor/instrumenta lexicalia in .m (implet 01KXZYG2SE); 2. grammatica → arbores/circuitus/quaestio, aedilis lineam -MM deponit; 3. oraculum classium + semantica (id/Class/SEL) → examen in .m. Quaestio praevia: compositio grammaticarum (objc.stml + c89.stml) contra exemplar-et-extende — deriva inter duas = periculum putredinis; compositio = praerequisitum honestum.

## Audit (2026-12-15)
verdict: still valid
evidence: no SILVA_LEX_AD token kind in silva/fontes/*.h; no objc
  grammar in silva/grammatica/ (only c89 and skeleton grammars). Some
  details have aged: lib/tls_macos.m is now
  lib/tls_securetransport_macos.m, and lib/ now has ten .m files, not
  four. project-specs/silva-simulatio-objc.md exists.
suggest: keep (refresh the file list and counts when next touched)
