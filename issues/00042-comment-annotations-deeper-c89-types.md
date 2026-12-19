<!-- issue 00042 | source: tabularium 01KXTX7FA3261E985ASTS74MFG | written 2026-12-15 -->
# Comment annotations: C89 with deeper types (a TypeScript-shaped vision)

slug: comment-annotations-deeper-c89-types
tabularium id: 01KXTX7FA3261E985ASTS74MFG
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-18   last event: 2026-07-28
tags: silva, examen, visio, annotationes, lint
within: comment annotations (a region)
relates to (this is side b of each):
  - complectitur [is embraced by]: "Identity and intent layer: a
    grammar of STML annotations in comments" (parked, clausum /
    closed)
  - extendit [is extended by]: "examen: the 'servat' contract —
    pointer lifetime (heap/arena) as the second member of the
    contract family" (wanted, apertum / open)
  - extendit [is extended by]: "Shape flow: the provenance lattice as
    a framework — five analyses from one foundation" (wanted, apertum
    / open)

## Description
Fran's vision, 2026-07-18 (after the flow-1 arc): augment C89 through
PARSABLE comment annotations — the code compiles everywhere (stays
pure C89), a deeper type layer lives in the comments, and examen
[the linter] / silva [the C parser library] enforce it. The
TypeScript/JavaScript analogy: ERASABLE types.

PRECEDENTS: Splint/LCLint (/*@null@*/, killed by annotation burden +
false positives — a lesson!), Frama-C ACSL (industrial), SAL (via
macros — pollutes the token stream; the comment route does not),
Closure Compiler / JSDoc (typed JS BEGAN as comments).

THE HOUSE'S POSITION: (1) TOLERA = the FIRST annotation language
already shipped (trivia -> line -> validation + the IRRITUM rot-lint
= the solution to the rot that killed Splint); (2) the VISION pin
"comments are content with structure" = a representation substrate
already promised (the arbor2-comment-spec attachment heuristics); (3)
the summary tables (foreignness, chorda-awareness 59, param-const, the
future nullability table) = the FACTS annotations would declare — now
in check code, they would migrate to annotations beside the
declarations; (4) THE FLOW LAYER JUST SHIPPED = the checking half:
annotations without flow are shallow (Splint's weakness), flow
without annotations hits the intraprocedural wall (the &x contract!)
— ANNOTATIONS ARE THE INTERPROCEDURAL SUMMARIES THAT FLOW NEEDS.

POSSIBLE VOCABULARY (in Latin): implet [fills] (an out-param
initialises — sharpens the &x rule), nihil_licet / numquam_nihil [null
allowed / never null], possidet / mutuatur [owns / borrows] (pool
discipline = arena-based ownership, TRACTABLE), index_intra(mensura)
[index within (length)] (refinements — the atoi bugs of code 59),
units / new-types (i32-index vs i32-count — the pain of the 177 sites),
typestate (open / closed).

RISKS + REMEDIES: annotation burden (GRADUAL typing — unannotated =
today's behaviour; the foreignness funnel as an opt-in model), false
positives (the TOLERA / census / adjudication process ALREADY
EXISTS), STRICT erasability (never runtime semantics — the TS lesson
of enums).

THE WAY TO GROW (not system-first!): the TOLERA pattern — one word,
one consumer: the nullability API table (step 3) becomes the first
annotation in xar.h / piscina.h instead of a coded table; then implet
for the &x rule; the vocabulary settles before a general grammar
(capture-then-fill held three times).

RESONANCE: the two-dimensional inflection from CLAUDE.md — a valid C
line stays linear, the comment channel carries arbitrary inflections
(inflection saturation without confusion).

## Notes
- 2026-07-18: SELECTOR EXTENSION (Fran 2026-07-18, second
  conversation): SELECTOR-scoped contracts over a CSS-like query —
  what TypeScript structurally cannot do: "every function
  [titulus^=tcp_] carries the -1 sentinel", "every parameter
  [titulus=piscina] is borrowed", "every field [titulus$=_index] is an
  index unit, not a count" — the (regular!) Latin naming convention
  becomes a checkable contract. THE CHECKS ARE ALREADY HAND-COMPILED
  POLICIES (code 59 = a selector written as C); the generic engine =
  selector + contract as DATA into the judging funnel — the natural
  end state of the code system. "Code is a database" is completed by
  "types are queries over the database". Industrial PRECEDENT: CodeQL
  (but foreign / heavy; ours = a query layer the parser already
  carries). RISK: action-at-a-distance (the author does not see the
  contract) — REMEDY: the inverse query "which policies bind this
  node?" is cheap BECAUSE selectors are queries = a surface for
  solarium / legatus (hover = contract). PRECEDENT FOR CONFLICTS: CSS
  specificity itself — the analogy carries resolution semantics with
  it (a lexical annotation = most specific). ORDER: lexical
  annotations first (the nullability table in xar.h), selectors after
  pulling the QC pseudos (parked item 01KXPV9FPK — :calls() etc. =
  the pseudo-selectors the contracts want). Link: the configuration
  consolidation parked item (01KXSAKD) = the same instinct (policy
  data held captive in code); the annotation layer = their eventual
  grammar.
- 2026-07-22: GATE STATUS CHANGED (2026-07-22): the whole annotation
  grammar exists (the 0-E scale complete, parked item 01KY3D7EJP
  closed by decision 01KY46ZFDG) AND the first semantic contract
  family is LIVE (codes 77-79, true dataflow, dogfooded in
  silva_nodus.h). Selector-scoped contracts ("every function matching
  selector X must carry annotation Y" — conventions become laws) now
  have ONE gate left in the way: the QC query pseudo-classes. QC = the
  next blessed pull; once shipped, this parked item becomes an
  immediate pull candidate.
- 2026-07-28: Harvest of the 2026-07-28 conversation (after step 1 of
  the contracts): the refinement registry = a table (typedef ->
  meaning); kinds of meaning beyond intra [within], each a small
  census-calibrated lint: (1) TIME — Momentum / Mora [instant /
  duration] with an algebra (m-m=duration, m+m=error) + a
  backing-type rule (durations SIGNED by obligation — the i64 family
  impossible in the declaration itself; a clock-taint root without
  flow); (2) ENUM EXHAUSTIVENESS — an enum contract over a typedef
  genus restores what s32 storage + conversion erased (-Wswitch is
  blind in all of silva's switches — the largest unguarded surface);
  (3) INDEX SIGNS — IndexVariabilis / IndexBloci against confusing
  dense tables (dangerous this very week); (4) ChordaInternata
  [interned string] (pointer equality allowed) vs bare (memcmp
  required); (5) OrdoRetis [network byte order] vs host (nuntium /
  tcp — silent corruption); (6) Cruda / Sancta [raw / sanitised]
  (forum / hospitium injection, declaratively); (7) power-of-two (a
  provable dispersed-table mask); (8) a constrained backing type
  (Denarii never floating). Order of measured pain: time > exhaustive
  > indices. A single sign (assignment-bounds) lint emits kinds 4-6 at
  once.
- 2026-07-28: Addendum to the 2026-07-28 harvest (Fran: a list of
  prohibitions on a function / typedef — chorda in str fns):
  reformulated as REQUIRES / PROVIDES (capabilities): parameters
  REQUIRE properties (a param contract requires NUL-terminated), types
  PROVIDE them or lack them; one rule = the required is in the
  provided at call sites. A per-function prohibition = a blunt form
  of the same; properties cover whole families. UNIFIES harvest kinds
  4-6 (sanctified / interned / network-order = properties of the same
  engine). THE SEAT OF LIBC REQUIREMENTS = systema_posix.h (a curated
  surface guarded by auspex — the _lectores_nul table of code 59, today
  coded, migrates there and becomes extensible). Flow steps: v0
  syntactic EXISTS (code 59, direct c.datum); v1 annotations without
  flow (the externals table + requirements of house functions, e.g.
  hospitium's HTML emitters require sanctified); v2 alias (p = c.datum;
  strlen(p)) = the chorda-taint lattice of the map — a BOOLEAN
  property; the shape engine is already exactly that (a cartridge, not
  a new engine). The law of composition of the whole layer:
  annotations declare facts at the boundaries, flow carries facts
  between boundaries, call sites are where they meet.

## Original (Latin)
titulus: Annotationes commentariorum: C89 cum typis profundis (visio TypeScript-formae)

corpus: Visio Fran 2026-07-18 (post arcum fluxus-1): C89 augmentum per annotationes commentariorum PARSABILES — codex compilat ubique (C89 purum manet), stratum typorum profundius in commentariis vivit, examen/silva id exsequuntur. Analogia TypeScript/JavaScript: typi ERASABILES. PRAECEDENTIA: Splint/LCLint (/*@null@*/, mortuus onere annotationum + falsis positivis — lectio!), Frama-C ACSL (industrialis), SAL (via macronum — cauda lexematum polluit, via commentariorum non), Closure Compiler/JSDoc (JS typatum COEPIT ut commentaria). POSITIO DOMUS: (1) TOLERA = lingua annotationum PRIMA iam missa (trivia->linea->validatio + IRRITUM putredo-lint = solutio putredinis quae Splint necavit); (2) pin VISIO "commenta contentum cum structura" = substratum repraesentationis iam promissum (heuristica adhaesionis arbor2-comment-spec); (3) tabulae summariorum (alienitas, chorda-conscientia 59, param-const, tabula nullabilitatis futura) = FACTA quae annotationes declararent — nunc in codice gradus, annotatione iuxta declarationes migrarent; (4) STRATUM FLUXUS MODO MISSUM = dimidium examinans: annotationes sine fluxu vadosae (debilitas Splint), fluxus sine annotationibus murum intra-proceduralem ferit (contractus &x!) — ANNOTATIONES SUNT SUMMARIA INTERPROCEDURALIA QUAE FLUXUS EGET. VOCABULARIUM POSSIBILE (Latine): implet (out-param initiat — regulam &x acuit), nihil_licet/numquam_nihil, possidet/mutuatur (disciplina piscinae = proprietas arena-basata TRACTABILIS), index_intra(mensura) (refinamenta — insecta atoi codicis 59), unitates/novi-typi (i32-index vs i32-numerus — dolor vim 177 sedium), typestatus (apertum/clausum). PERICULA + REMEDIA: onus annotationum (typatio GRADUALIS — non-annotatum = mores hodierni; infundibulum alienitatis exemplar opt-in), falsa positiva (processus TOLERA/census/adiudicatio IAM exsistit), erasabilitas STRICTA (numquam semantica temporis cursus — lectio TS de enums). VIA CRESCENDI (non systema primum!): exemplar TOLERA — vocabulum unum, consumptor unus: tabula APIum nullabilitatis (gradus 3) fit annotatio prima in xar.h/piscina.h pro tabula codificata; dein implet pro regula &x; vocabularium stabilitur ante grammaticam generalem (capere-dein-implere ×3 tenuit). RESONANTIA: inflexio 2-dimensionalis ex CLAUDE.md — linea C valida linearis manet, canalis commentariorum inflexiones arbitrarias fert (saturatio inflexionis sine confusione).

## Audit (2026-12-15)
verdict: partly done
evidence: the annotation grammar and contract codes exist
  (EXAMEN_CODEX_CONTRACTUS_VIOLATUS / _STALUS / _ABSENS /
  _INTERVALLI_VIOLATUS, POSTULATA_DESUNT in
  silva/fontes/silva_c89_semantica.h); the QC pseudo-classes named as
  the last gate now exist (silva/fontes/silva_quaestio.c 84-100:
  primus, ultimus, habet, non, vocat, definit). silva/phase-log.md
  10099-10103 says the query ladder is complete and that
  selector-scoped contracts are next. I found no selector-scoped
  contract engine.
suggest: keep (the gate it waited on is open; it is now a pull
  candidate)
