<!-- issue 00134 | source: tabularium 01M0DMSTEJYH4TC38AAKWZVM5W | written 2026-12-15 -->
# silva: tree <-> canonical STML (the sleeping half of the fidelity oracle)

slug: silva-tree-stml-round-trip
tabularium id: 01M0DMSTEJYH4TC38AAKWZVM5W
kind: parked work (parcum)
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-19   last event: 2026-08-24
tags: silva, stml, serialisatio, fidelitas, speculum, staging
within: stml (region)
blocked by: the stml pretty-printer corrupts mixed content (and it compounds) [01M0EDQ735BV73BMP44GF1DVZ5; clausum (closed); link solutum]; the stml pretty-printer corrupts mixed content (and it compounds) [01M0EDQ735BV73BMP44GF1DVZ5; clausum (closed); link vigens]

## Description

Proposed staging step (Fran 2026-08-19): silva's parse should be projected into canonical STML AND deserialised from it. NOT new - a sleeping pin of the VISION ("code->STML->load->emit == code", the other half of the fidelity oracle, never built), and spec-v2 already anticipates it (the registry = a shared vocabulary: node kind = selector tag = STML tag, line 442; "STML mirror + silva STML output = query surface across layers" line 507).

WHAT IT OPENS: (1) a second fidelity oracle + an AUDIT of the data model - whatever does not survive the round trip = hidden state, "the code is a database" mechanically enforced; (2) a canon generated from the grammar registry judges trees (the natura->canons feature); (3) the substrate of the forms language of mutatio-visio - the kind<->tag / slot<->element chart WHICH forms will consume, so to be done BEFORE the forms machine; (4) the mirror's entry (STML->tree->emission = code authored in STML); (5) solarium storage / silex volumes / tool boundaries (legatus returning STML subtrees); (6) hand-written golden trees in tests.

QUESTIONS: scope staging (subtree+tokens+trivia first; the full parse - directives, regions not taken, layers - later); shared structure through references (#id document space - origin chains, ambiguous arms sharing tokens); trivia through raw tags (!) for byte fidelity; a canonical dialect + a reader perhaps generated (the canon_coquere feature); size = a projection for exchange/tests, not bulk storage.

Self-standing, read-only, a brute oracle from day one (round-trip equality + the existing roundtrip corpus).

## Notes

- 2026-08-19: Directions named by Fran (continued conversation): (1) AN EXPLORER TOOL (like astexplorer.net) - source on one side, tree on the other, for learning the queryable vocabulary (kinds/slots/attributes); substrate ready: atrium/vitrea/imperium + resident legatus as backend; geometria_fida extents would make a macro collapse VISIBLE (stacked sites) - the tool TEACHES provenance. The laboratorium 'fons oculus' [source eye] to be inspected (perhaps a proto). (2) COMPRESSED NODES - a repeating structure = a pure function of a few variables; components with slots as a BIDIRECTIONAL LENS: destructuring (match) / generation (template) / compression (recognition) = three views of ONE parametrised figure; mining components from the corpus mechanically possible (a figure appearing 40x = a candidate). Doctrinal limit: computing projections is allowed (precedent pipe-views); a compact form AUTHORED as truth = a LANGUAGE = the mirror's door (deliberate, not drift). (3) STML FRAGMENTS for SHARED structure - expansion bodies, ambiguous arms, origin chains are a DAG dressed as a tree; fragments+transclusion = STML's native sharing mechanism (refer, do not duplicate - the identity/collapse distinction appearing a THIRD time); this = the real pull that would make transclusion resolution in C (RESERVED in stml-visio) real. So the serialisation step becomes a genuine exerciser of sleeping STML pins - each with a real consumer.

- 2026-08-19: DECISION (Fran): the NEXT WORK after compaction. Full vision written: project-specs/arbor-stml-visio.md (a51a6e8) - staging M1 (subtree+tokens+trivia, gate = round trip over the roundtrip corpus + a representation audit) / M2 (full parse: directives, regions, layers, origin chains through #id fragments) / M3 (explorer) / M4 (components/mining). Re-entry protocol in §7 (readings + interview first + an M1 simulation before the spec). Doctrinal limit §4: computing projections is allowed; an authored compact form = a language = the mirror, deliberately.

- 2026-08-19: Re-entry after compaction 2026-08-19: staging decisions. Order = exhibits first (a small simulation: seam headers read + candidate STML written by hand for II-III real subtrees: a simple declaration / a CREDO call with an origin chain / an AMBIGUOUS node) -> full conversation (exhibits = preview) -> spec v1 -> explorer agents -> v2 -> plan -> M1. THE DRIVER OF M1's SCOPE = the forms substrate (mutatio-visio §3 consumes the vocabulary; a minimal canonical form driven by the registry - which the M2 fidelity oracle also wants). The explorer in M3 nonetheless.

- 2026-08-19: Step I done: project-specs/arbor-stml-exhibita.md - candidate STML written by hand for III real subtrees against the cooked registry (SILVA_C89_REGISTRUM: 58 Latin kebab kinds, 176 slots with prefix tok_, a single INDEX = ambiguus.canonica). Main findings: (1) the vocabulary already suffices - Latin kinds + English tokens = namespaces disjoint BY LANGUAGE, one rule (lower case + _->-); (2) the inventory of derivable fields = the representational review itself (parent/line start/length/layer-0 positions derivable; def-site positions must be carried); (3) sharing at three scales as §3c predicted - trivia (nesting), AMBIGUOUS arms (fragments+transclusion), origin chains (pool + #id attributes); proposed law: shared content -> transclusion, referred identity -> #id attribute; (4) the canonical document must not lie (carried positions = redundancy that can disagree); (5) M1 makes a clear break at the expansion boundary (like scribere). X (10) questions for the conversation in §V. Next: the full conversation, exhibits = preview.

- 2026-08-19: Steps II+III done in the same session: a conversation of XII (12) questions (raw transcript = project-specs/arbor-stml-interview.md) + spec v1 (project-specs/arbor-stml-spec.md). Capital decisions: the ARBOR dialect (an <arbor> wrapper for a subtree, <parsura> M2, one form of the language); kind=tag and slot=wrapper alternating uniformly; token kind=tag (one rule: lower case + _->-); value = text only (attributes cannot carry a quote); layer-0 positions DERIVED at loading (the canonical document cannot lie - recomputed fields are compared at the gate = a mechanical representational review); a whitespace law driven by the canon (value-bearing elements written tight and significant, white text ignored elsewhere); trivia as compact lenses; a DOUBLE reference law (content->transclusion, identity->#id attribute); registry version = grammar + seal, refusal on mismatch; GENERIC reader/writer driven by the registry (no generation - three grammars for free); M1 gate = tree equality over subtrees of the roundtrip corpus ONLY (mined subtrees + hand-made golden trees = deferred with named sites). A clear break at the expansion boundary. Next: explorer agents -> spec v2 (VII questions in spec §10), after Fran's review.

- 2026-08-20: Step IV done: spec v2 grounded in code (project-specs/arbor-stml-spec-v2.md, b4219d6). Four parallel explorers + seven follow-up queries. SEVEN v1 assumptions corrected by measurement:
  
  (1) Namespaces NOT disjoint - 'assignatio' is both node kind XXXV (35) and SILVA_LEX_ASSIGNATIO; 'corpus' is both a kind and a slot name. Fran's decision: tokens get the prefix 'lex-'. REASON: a query could never reach token kinds (it compares token->valor, not the kind; the NOMINA_GENERUM table is separate and never linked into the registry) - so the prefix STATES the namespace boundary, it does not hide it.
  (2) The source table lives in SilvaExpansio.fontes - a bare node CANNOT resolve fons_index. SilvaExpansio* is a NECESSARY parameter.
  (3) the stml pretty-printer CORRUPTS mixed content and COMPOUNDS (live proof: "n" -> "\nn\n" -> "\n\nn\n\n"). Fran's decision: FIX lib/stml.c, do not work around it (question 01M0EDQ735BV, link 'blocks'). Against my advice (a value wrapper) - the house doctrine of fixing tool pains sharply won.
  (4) sigillum (SHA-256) was never amalgamated (differre is a tool); friatio_fnv1a [FNV-1a hash] is ALREADY in the amalgam, in the SAME translation unit, no plumbing. XXXII (32) bits suffice: ONE comparison is made, so a false acceptance = 2^-32, not a birthday bound.
  (5) silva's tests share NOTHING (each its own translation unit) - so the comparator is a PUBLIC API of the sources. The next consumer is already visible: the mutation gates.
  (6) TWO GATES needed: tree equality is BLIND to double ownership of trivia (both owners look locally right); only emission reveals it, as doubled bytes. Single ownership of trivia is guarded NOWHERE at run time.
  (7) the stml writer emits fragments AND transclusions fully, tested, even through the path of a hand-built node - the sharing mechanism works as designed.
  
  Also: arbor DELIBERATELY diverges from scribere in AMBIGUOUS (scribere emits only the canonical one) = the first substantive capture of the representational review. Identity sharing is KEPT (Fran's decision) - named cost: parent limitation by walk order, parked twice, arbor perhaps the consumer who owns the revision. An embedded tree can use a query to choose subtrees (registry = selector tag VERIFIED verbatim, quaestio.c:289-309) - the gate itself proves the shared vocabulary.
  
  AMALGAM TRAPS: amalgamare.sh does NOT regenerate its manifest and NO gate detects staleness - a new module without the generators = an amalgam silently FALSE that passes its own gates. Order in spec §9. A '-probare' gate proposed (model natura_canones.sh) - scope left to Fran.
  
  PENDING: the blast radius of the stml fix (who writes pretty=VERUM; whether committed artefacts change bytes) - the plan waits.

- 2026-08-20: T1 DONE (manifest staleness gate): 51cdcf1 + 7a9c0c5.
  
  A PLANTED FAULT measured both ways, as the doctrine demands. WITHOUT the gate: the amalgamator succeeded without complaint, the new module (silva/fontes/silva_vetustas_probanda.c) was ENTIRELY absent from the output (grep = 0), and the output compiled cleanly under the house's FULL flags - the omission wholly invisible. WITH the gate: exit 1, the module named, the regeneration command named, before anything is built.
  
  THE GATE CAUGHT REAL STALENESS ON ITS FIRST RUN: fontes_generata.h had been stale since 7ba8d84 - postulata_posix.h in silva's closure (silva_c89_semantica.{c,h}) but absent from the manifest. Regenerated, amalgam +35 lines, VERIFIED. Nobody had seen it because nothing was looking.
  
  TWO PRE-EXISTING DEFECTS fixed en route (51cdcf1): (i) the exclusions writer for SILVA was entirely BROKEN - the amalgamator recipe there is a TWIN of the one in amalgamare.sh and had diverged (silva_unitates.c fed3e78 added there, never here); nobody knew because nobody ran it. (ii) A broken run DELETED THE COMMITTED OUTPUT: _caput_emittere writes before the loop (empty lists, because the amalgamator is recompiled each round), so a break in the first round removed CLIII (153) names - it happened to me today. Fix: a template + an EXIT trap; only success keeps.
  
  LESSON ON TWO MODES OF DIVERGENCE: staleness of EXCLUSIONS is loud (a function pruned but called = a compile error at gate III - happened to me in T0 through a new stml_scribere helper); staleness of SOURCES is silent (a file absent from the manifest is never read). The explorer had called both 'silent'; measurement showed the difference. The gate catches both.
  
  Cost: the exclusions test takes VII (7) seconds (VI rounds) - much less than estimated. The sources test builds aedilis.
  
  A DOOR named in a comment: the amalgamator recipe should be shared (now twinned in amalgamare.sh + the exclusions writer) - this very kind of divergence will be born again.

- 2026-08-20: STATUS AT COMPACTION 2026-08-20. XIII (13) commits this session; the tree safe except four of Fran's files (never to be committed).
  
  DONE: exhibits -> conversation (XII decisions) -> spec v1 -> four explorers + VII queries -> spec v2 (§0 = VII assumptions corrected by measurement) -> a plan of VIII tranches -> T0 (stml fix + silent closing, 679/679) -> T1 (staleness gate for three projects).
  
  NEXT: T2, the vocabulary layer. To read in order: project-specs/arbor-stml-spec-v2.md (§0 first - what measurement corrected), then arbor-stml-plan.md T2. T2 steps: seal via friatio_fnv1a (ALREADY in the amalgam, no plumbing, XXXII bits suffice because ONE comparison is made); registry name helpers (a fifth duplication - promotion = a door, not T2 work); a kind->letter spelling table with ITS OWN GATE (the lexicon must re-read it and return the kind - a SECOND source of truth that can diverge); tag mangling (kind verbatim; token lower case + _->- + prefix 'lex-'; the 'assignatio' collision to be tested explicitly).
  
  TWO THINGS THE PLAN HAS NOT YET TAKEN IN, to handle before T2: (i) silva/arbor.sh ALREADY EXISTS - a tree printer ('arbor' = the Latin word for 'tree', not the predecessor) - so our dialect's name collides with a LIVE tool; decide whether the dialect or the tool is renamed. (ii) silva/emendare.sh = 'code fixer, THE FIRST WRITING ACTION' with numbered codes and -scribere: mutatio-visio was written without knowing this; the mutation verbs must extend it, not run parallel.
  
  OPEN in the amalgam (do not block T2): --excludenda <path>; flag convention (XI of XIX); a test whether the committed amalgam is newer than the sources; haruspex called nowhere; a deliberate slow step.

- 2026-08-20: NAME COLLISION RESOLVED (9668cd2), before T2 as was fitting.
  
  Fran's decision: the dialect 'arbor' STAYS; the tool is renamed. silva/arbor.sh -> silva/impressor.sh, with its source (instrumenta/principalia/arbor.c -> impressor.c) and its manifest. Reason: the dialect's name will go into thousands of documents and into the function prefix; the tool is a dev-time printer with four references, and its header ALREADY called itself 'tree printer' - it took its own name, it did not receive a new one.
  
  After archiving the predecessors (parked item 01M0FT8AE7VP) 'arbor' will mean one thing in the LIVE tree.
  
  MEASURED in passing: the printer's manifest returned nine sources, the SAME as before - the closure does not move with the renaming. The other XIX (19) launcher manifests regenerated at the same time: NO divergence. The generator takes ~III (3) min for all XX (20) (aedilis through principalia + silva/fontes/*.c glob each).
  
  TWO TRAPS found in passing, both mine:
  (1) the '# principalia:' line in a GENERATED file is a HAND surface - the generator re-reads it and keeps it. The hook refused the edit (rightly: the header says 'DO NOT EDIT BY HAND'). The right path = write a new seed, then run the generator; this is the very birth path for a NEW principal, because the generator iterates over EXISTING files.
  (2) 'until [ ! -e /proc/$$ ]' is IMMEDIATELY true on darwin - /proc does not exist. The wait loop exited at once and falsely reported the generator finished. Kind: a guard that always passes on a platform where its subject is absent.
  
  The REMAINING door (ii), NOT T2: silva/emendare.sh = 'the first writing action' with numbered codes and -scribere. mutatio-visio was written without knowing this; the mutation verbs must EXTEND it, not run parallel. It belongs to mutation (01M0DKV2K1), not to this parked item.
  
  arbor_typus.o (an orphan object in the root, Jan. 2026, not tracked by git) removed.
  
  NEXT: T2 itself, four artefacts. Note the distinction that governs the work: ONLY step IV (the spelling table) creates NEW truth - the rest is derived from existing tables. So its gate (the lexicon re-reads the spelling and returns the kind) is where care must be spent.
  
  The seal VERIFIED to be total, not a sample: SilvaRegistrumCoctum has exactly four fields (two arrays + two numbers), so walking genera[] + loci[] covers the whole structure - no hidden state the seal could miss.

- 2026-08-20: T2 DONE - the vocabulary layer (silva/fontes/silva_arbor.{h,c} + probatio_silva_arbor.c). DXVIII (518) assertions green. Detail: silva/fontes/silva_arbor.worklog.md.
  
  THE DISTINCTION THAT GOVERNED THE WORK: of the four artefacts ONLY the spelling table creates NEW truth; seal, lookups and mangling are derived from existing tables so they cannot disagree. All the care of the gate went there.
  
  THE SEAL IS TOTAL, not a sample - a property, not luck: SilvaRegistrumCoctum carries exactly four fields (two arrays + two numbers), so walking genera[] + loci[] covers the whole structure. No version field anywhere: the tables' content is the only version signal. VIII (8) digits zero-padded (appendere_hex_i32 REJECTED: '%x' gives variable length, a seal 0x0000abcd would become 'abcd'). A separator after each field - without it 'ab'+'c' and 'a'+'bc' would give the same material (tested).
  
  SEAL SENSITIVITY tested per FIELD over a synthetic registry: kind title, loci_offset, loci_numerus, slot title, slot species - five changes, five different seals, then restoration to the base (so that 'different' is not mistaken for 'sensitive').
  
  A DOUBLE SPELLING GATE. The positional table carries a redundant 'genus' field whose only job is to let the lookup prove ITS OWN alignment - with a disturbed enumeration it REFUSES rather than lie. That ALONE would be a DEAD guard, though (a test iterating 'kinds that have a spelling' would pass when broken), so the test names the ends EXPLICITLY and demands presence. BOTH DEFECTS PLANTED: '=>' for '->' -> II (2) failures named ('DIVERGENTIA: SAGITTA'); PLUS/MINUS rows swapped -> III (3) failures named ('DEEST: PLUS'). A canary of XCV (95) kinds: a new token kind breaks this test, so that someone classifies it.
  
  LXXX (80) fixed spellings (XXXII (32) words + XLVIII (48) punctuators) read back correctly on the FIRST run, '#' '##' '...' '<<=' included.
  
  MEASURED COLLISIONS tested explicitly, because they justify the whole prefix: 'assignatio' (node kind XXXV and token) - 'lex-assignatio' is NOT a node kind, bare 'assignatio' is NOT a token. 'corpus' (kind II and slot name) gave the sharpest test: 'corpus' is a REAL slot of definition-function but NOT of the kind 'corpus' (whose slots are tok_aperta/elementa/tok_clausa) - a lookup ignoring kind scope would give a PLAUSIBLE WRONG answer. Hit and error both asserted.
  
  The inverse direction of tags implemented by FORWARD mangling of all kinds - so they CANNOT diverge.
  
  TWO TRAPS, both mine: (i) 'registrum' is a latina macro (register) - 'SilvaRegistrumCoctum registrum;' declared nothing, hence a cascade of 'incompatible class assignment' at ALL call sites because the DEFINITION could not be parsed. EXAMEN [the house pre-compile check] flagged it before clang and I DISTRUSTED the tool - a lesson about trusting tools. (ii) '/proc' does not exist on darwin: 'until [ ! -e /proc/$$ ]' immediately true, falsely reported running work as done.
  
  THE STALENESS GATE (T1) EARNED ITS KEEP: its first firing on REAL staleness, not planted. It refused, named both rows, named the command. Exclusions CLIV -> CXLVIII (154 -> 148): six functions (appendere_i32/s32, spectare, destruere, _format_integer_*) ceased to be dead - exactly the supply the seal introduced.
  
  AMALGAM: all gates green (standalone at full severity, hospes XXXVII/XXXVII (37/37), nm-intersection 0, censorship). The tree functions are EXTERNAL in the amalgam (not static), so adding them to silva.h is a matter of declaration for hosts, not of linking - T7 as the plan says.
  
  DOOR: name lookups a FIFTH hand-rolled description (scribere:76, commissio:471, parsare:10, quaestio:289) - noted in a source comment, does not block M1.
  
  NEXT: T3 writer (tree -> STML). Remember that arbor deliberately diverges from scribere in AMBIGUOUS - the first substantive capture of the representational review.

- 2026-08-20: T3 DONE (b6c6d92) - writer tree -> STML. DLXI (561) assertions; silva XLIII/XLIII (43/43); amalgam gates all green. Detail: silva/fontes/silva_arbor.worklog.md.
  
  DEVIATION FROM THE PLAN, deliberate: the signature took a 'grammatica' parameter. The registry CANNOT NAME itself - no version or identity field in SilvaRegistrumCoctum (the same fact the seal relies on). A hard-coded "c89" while any registry is accepted would be a lie that the document would then CARRY.
  
  AMBIGUOUS: the divergence is an ABSENCE of code. No special case was needed - the generic walk emits the whole list of interpretations, and NOT making it special is the divergence itself.
  
  A FINDING THAT WOULD HAVE SILENTLY CORRUPTED DOCUMENTS: trivia lenses are a NECESSITY, not decoration. The value of SPATIA/TABULAE/NOVA_LINEA [spaces/tabs/newline] is whitespace ONLY, and the stml pretty writer DELIBERATELY strips such nodes (fidelity versus legibility). Indentation emitted as text would have perished without any error. The lens carries the count in an ATTRIBUTE, where nothing strips it.
  
  GENERAL FORM, to carry into T5: when a form has a TRANSPARENT class, whatever falls into it needs a representation OUTSIDE it. The same reasoning gave birth to _textus_tutus (it refuses a whitespace-only or NUL-bearing value rather than silently lose it) - T6 will measure whether it fires on the real corpus.
  
  T0 TWICE IN SITU: (i) token elements are MIXED content, exactly the form T0 fixed; an assertion now guards the literal string, so T0's fix has a guard at a REAL site, not only in synthetic forms. (ii) all closings are silent '</>'; my first assertions guessed '</lex-integer>' and failed - the writer right, the test wrong.
  
  THE PLAN'S PREDICTION CAME TRUE TO THE LETTER: T7 step II had anticipated that arbor would pull stml_scribere back out of EXCLUDENDA_STML. Measured CXLVIII -> CXXXI (148 -> 131), and the XVII (17) reviving names are the WHOLE half of the writer, _lineae_contenti included - a silent-closing helper written in T0, pruned at birth because its only caller was itself excluded. Arbor is the FIRST STML writer of silva at run time.
  
  A TEST DEFECT WORTH REMEMBERING: '<<#lexN>>' CONTAINS the string '<#lex', so a bare substring count counts fragments AND transclusions together, and identity breaks for reasons that mimic a writer defect. Substring counts over NESTING syntax must prove containment, not presume it.
  
  NEXT: T4, the comparator (silva/fontes/silva_arbor_aequalitas.c). Remember: a PUBLIC API of the sources, NOT a test helper (silva tests share nothing by construction; next consumer = the mutation gates). The signature returns SilvaArborDifferentia, which NAMES the first divergence - a boolean alone is useless in a gate. A planted fault PER FIELD: a comparator that cannot break is of the dead-guard class.

- 2026-08-20: T4 DONE (7d97c9e) - the tree comparator. DCXXVI (626) assertions; silva XLIII/XLIII; amalgam gates all green. Detail: silva/fontes/silva_arbor.worklog.md.
  
  POSITIONS FORCED A MODE (Fran's decision): the plan had listed only initium_lineae [line start], but spec §4 wants RECOMPUTED fields compared, and positions are the biggest part of that class. Skipping them would leave T5's derivation almost untested; always comparing them would break the mutation gates (a moved subtree is the SAME tree). Fran asked about a pure STML AST without source text - the same matter from a third side. Hence STRUCTURAL versus FIDELITY.
  
  A CORRECTION WORTH MORE THAN THE MODE ITSELF: 'positions only when both tokens have byte_offset >= 0' is EXACTLY the guard-without-subject defect (/proc on darwin, this morning) - a derivation defect setting everything to -I would be silent. So VALUES follow the mode, PROVENANCE (the sign of byte_offset) is compared in BOTH modes, with a test asserting both.
  
  A GUARD WAS HIDING AN EMPTY TEST, found by REMOVING it: the parent test 'si (a->pater != NIHIL) {...}' [if parent not null] PASSED guarded. With the guard removed it went red and revealed that the DECLARATION HAS NO PARENT AT ALL - the top node sits in the root LIST, and the commit fixes the parent among NODES, not from the list. The guarded form asserted exactly NOTHING and looked like a working test. Fixed via a nested node (typus-primitivus). General lesson: a conditional clause around an assertion is a SILENT EXIT; the only way to know whether it bears weight is to DELETE it and watch. Twice in the same pass (the same trivia guard).
  
  THE AMALGAM CAUGHT WHAT THE MODULAR BUILD CANNOT SEE: the 'interior' statics _nodi_aequales and _valores_aequales collided with statics of the same name in silva_glr.c. Both files compile cleanly SEPARATELY - but in a single-file amalgam every 'static' shares ONE namespace. A CLASS TO NOTE: the modular build and the amalgam impose DIFFERENT rules, and the amalgam's rule is invisible until you run it; a new 'interior' helper with a generic name is a latent collision. All nine statics now carry the '_arbor_' prefix.
  
  In the same failure: the broken exclusions run left the committed manifest INTACT (template+trap added in T1). The first REAL exercise, not planted.
  
  PARENT: only nullness is compared. Comparing pointers across two trees means nothing; a stronger guard ('the parent equals the node we came from') breaks over SHARED subtrees because commit assigns from the LAST visit in walk order.
  
  WHAT IT DELIBERATELY DOES NOT SEE, stated explicitly in the header: DOUBLE ownership of trivia - the very reason T6 has a SECOND oracle. Let nobody 'fix' the comparator until it catches everything and collapses two disjoint classes of defects into one.
  
  NEXT: T5, the reader (STML -> tree). Steps in the plan. Three things to carry from T3/T4: (i) the reader must take the value VERBATIM through stml_textus_internus, NEVER _normalizatus; (ii) trivia lenses must be resolved (n= -> spaces), and the general form 'a transparent class needs a representation OUTSIDE itself' will turn up there again; (iii) a tree without an anchor (all synthetic) must leave coordinates at -I, which the comparator already guards through provenance.

- 2026-08-20: T5a DONE (a3a9452) - reader, validation + construction. DCLXVI (666) assertions; silva XLIII/XLIII; all gates green. Scope deliberately split from T5 (Fran approved): T5a validates and builds, T5b derives fixtures and resolves transclusions.
  
  TWO FINDINGS ABOUT SCOPE (not about logic):
  
  (i) stml_textus_internus covers ALL DESCENDANTS. The spec says the value must be taken VERBATIM through it, not normalised - right about TRANSFORMATION, silent about SCOPE. A token element of arbor is MIXED content (text beside <ante>/<post>), so a token carrying a comment in its trivia would have the comment text ABSORBED into the value, SILENTLY. The reader takes DIRECT children only. The same law as T3's trivia lenses from the other side: it is not enough to choose the right transformation - the SCOPE too.
  
  (ii) THE WRITER'S REFUSAL MAKES THE READING UNIVOCAL. On the first run the round trip refused 'value in a fixed-spelling kind' at line VI: the pretty writer emits newlines as DIRECT text nodes, so every pretty-written token seemed to carry a value. Fix = skip whitespace only; SAFE because the writer REFUSES a whitespace-only value (_textus_tutus, T3, added for another reason). ONE contract across two sides, and both had to be written before either was safe. A POSITIVE instance of a form that usually shows up as a defect.
  
  A PLANTED FAULT THAT PROVED THE WRONG THING: the 'unknown kind' refusal first substituted '<declaratio>', whose closing tag is NAMED (the element exceeds T0's XXX-line threshold for silent closing). Changing only the open tag made the tags MISMATCHED, so the document died as a PARSE defect and the test 'passed' the refusal for the wrong reason, never reaching the vocabulary. A SHARP LAW: it is not enough that the defect is real and the gate goes red - the fault must fail for the reason that is being TESTED.
  
  T4's COMPARATOR CAUGHT THE READER ON ITS FIRST REAL USE: the first divergence 'nodus/pater-nullitas' [node/parent-nullness], exactly the case for which T4's header says that guard was written. Twice I guessed the field and twice I erred; PRINTING the field + path solved it in one run. The path '16.0' (kind XVI, slot 0) = an output structure doing what a boolean could not.
  
  NEXT: T5b. Steps: (1) fix the parent by a walk; (2) initium_lineae; (3) longitudo [length]; (4) layer-0 positions from the wrapper's anchor; (5) resolve transclusions so that shared tokens are the same OBJECT (identity is the point); (6) silva_committere(piscina, silva_valor_nodus(radix), tabularium, NIHIL, NIHIL, NIHIL) - a read tree cannot be queried or re-canonicalised before commit (the bare form expressly sanctioned, silva_commissio.h:163-165).
  
  A T5b DESIGN DECISION TO MAKE BEFORE WRITING: derive positions through the EMISSION PRIMITIVE (silva_lexema_emittere_in), NOT through a second counting walk. That one already knows the bytes exactly (trivia before + value with splits reinserted + trivia after); a second implementation would be a SECOND source of truth that would silently diverge into WRONG coordinates - the same class as the spelling table, but worse because silent.
  
  Note also: T5a's round-trip test carries an assertion that WILL CHANGE in T5b (now 'refuses, naming the parent' -> then 'fully equal'). That is deliberate: the test is a DOCUMENT of what T5a does not yet deliver, not a simulation.

- 2026-08-20: T5b DONE (24924c9) - ORACLE A LIVES. DCLXXXIII (683) assertions; silva XLIII/XLIII; all gates green. Full round trip: parse -> write -> read -> equality in FIDELITY mode, positions included.
  
  PARENT WAS A CALL, NOT A WALK: the plan lists 'recompute parent' as a step, but silva_committere already does it (header: 'oracle/resolver NIHIL allowed - then no resolution, parent + normalisation ONLY'). Fixing the parent and the commit that makes a read tree queryable are the SAME operation. Ten seconds reading the header removed a whole step - akin to the rule of pricing narrowings at the SEAM.
  
  POSITIONS: a SECOND implementation, but a GATED one. I had hoped to reuse silva_lexema_emittere_in (the plan in the previous note), but it emits before+value+after as ONE MASS and gives no intermediate positions; positions PER COMPONENT are exactly what is needed. So a scanner of its own was necessary. What keeps it honest is that the round-trip gate compares its output against the LEXER itself on every fixture - unlike the spelling table, here the second source has an oracle that judges it DIRECTLY, not through a proxy.
  
  TWO FINDINGS FROM WRITING (not reading): (i) SPLITS must be counted - the value is CLEAN and the splices are reinserted by emission, so skipping them makes everything after a splice-bearing token slip; (ii) LOGICAL versus PHYSICAL LINES - 'linea' counts physical ones, CONTINUATION included, but initium_lineae counts LOGICAL ones, so CONTINUATION must NOT set the 'next token starts a line' flag, NOVA_LINEA must. Two counters over the same bytes.
  
  SHARED TOKENS MUST NOT ADVANCE THE CURSOR TWICE: ambiguous arms cover the same source bytes. Once resolution makes them the SAME OBJECT, the guard 'already set -> skip' falls out of preserved identity BY ITSELF.
  
  BY SPLITTING THE DERIVATION THE AUTHORED CASE BECAME HONEST (Fran's question about a pure STML AST without source text, now bearing a third fruit): the first form guarded the WHOLE walk with the anchor, so a document without an anchor got no derived fields. A DESIGN defect, not a test one: initium_lineae and longitudo come from TRIVIA and VALUE, only COORDINATES need the anchor. Now 'without an anchor' = 'without coordinates', not 'nothing derived'.
  
  FAULTS PLANTED AGAINST MY OWN SUCCESS (full equality on the first run is suspect): anchor b="0" -> b="500" = fidelity diverges at token/offset, structure holds; anchor REMOVED = coordinates -I, the comparator refuses on provenance, line structure still derived; an unknown transclusion id is refused. The FIRST is the most important: without it 'positions agree' could mean 'derivation works' OR 'the comparator never looked'.
  
  IDENTITY ASSERTED AS IDENTITY: arms DIFFERENT OBJECTS, first tokens the SAME POINTER (CREDO_AEQUALIS_PTR). Content equality would have passed with duplicated tokens.
  
  NEXT: T6, the M1 gate (probatio_silva_arbor_circuitus.c). Steps in the plan:
  (1) the corpus probationes/fixa/roundtrip (LXXVIII (78) fixtures; path via RHUBARB_RADIX else ".."; no reusable enumerator - fidelity inlines its own opendir loop, :207-246);
  (2) choose subtrees through a compiled query (the gate itself SAMPLES the shared vocabulary);
  (3) ORACLE A per fixture;
  (4) ORACLE B - bytes via silva_scribere_nodum. NOT redundant: the comparator CANNOT see DOUBLE ownership of trivia (both owners look locally right); only emission reveals it as DOUBLED bytes;
  (5) a 'work' pool PER FIXTURE, to be destroyed on every exit (a silent death measured: formator.c:265-270, arena exhausted at CCXXX+ (230+) files);
  (6) a REPRESENTATIONAL REVIEW in the worklog - what did not survive the round trip, BY NAME;
  (7) planted fault: value changed -> A fails; trivia in two owners -> B fails while A PASSES. If A fails too, the trivia model is other than measured - stop and investigate.

- 2026-08-20: T6 DONE (43cfeb73) - THE M1 GATE IS GREEN. LXXVIII (78) files, CCLXXXI (281) subtrees, CCLXX/CCLXXXI (270/281) through BOTH oracles, NO divergences. XI (11) non-passing cases = a documented M1 refusal (non-FONS token, expansion boundary) - design, not leftovers. silva XLIV/XLIV; amalgam gates all green.
  
  THE REPRESENTATIONAL REVIEW FOUND TWO REAL DEFECTS - its job done. On the first run oracle A was LXXIX/CCLXXXI (79/281).
  
  (i) 'nodus/pater-nullitas' CIX (109) = a defect in MY COMPARATOR (T4). A subtree CHOSEN within a larger tree has a parent; the same READ SEPARATELY cannot. The guard compared something whose answer lies OUTSIDE the comparison. Fixed: parent compared for INTERIOR nodes only. AN IMPORTANT SECONDARY NOTE: the T4 test that planted this fault planted it at the ROOT, so after the fix it WENT SILENT - a test that plants a fault in a place the fix exempted becomes empty WITHOUT ANY SIGNAL. Moved to an interior node + a new assertion that the root is deliberately not compared.
  
  (ii) 'lexema/offset' CLXXVIII (178) = a REAL defect in the writer's anchor. The anchor was taken from the FIRST token, but emission starts with LEADING TRIVIA; the reader therefore put the cursor at the token, emitted the trivia before it, and all sites slipped by the length of the indentation. A SMALL TEST COULD NOT CATCH IT: 'int n = 0;' has its first token at offset 0 WITHOUT leading trivia - the ONLY form in which the defect vanishes. A clean instance of the law 'fixtures share your assumptions; the corpus does not'.
  
  (iii) 'lexema/initium-lineae' X (10) = NOT a defect but a REPRESENTATIONAL FACT. Whether the first token starts a line depends on what stands BEFORE the subtree IN THE FILE - it cannot be derived from the subtree. It is context, like the anchor itself, so it is carried in the wrapper ('linea-initium').
  
  SPEC §8's JUSTIFICATION FOR ORACLE B IS FALSE, MEASURED. The spec and plan say B is needed because the comparator is BLIND to DOUBLE ownership of trivia ('both owners look locally right'). The plan itself said: if A fails too, STOP AND INVESTIGATE. The planted fault, measured: 'double ownership: A CAUGHT, B CAUGHT'. REASON: A compares trivia arrays PER TOKEN, so a second owner shows an array where the origin had none, and A sees it as 'trivia/ante'. The case the spec imagined requires the origin to have EQUAL-CONTENT trivia at BOTH sites; but then the bytes also agree and B is EQUALLY SILENT. In the round trip A is NOT weaker than B on trivia ownership.
  
  B IS NEVERTHELESS KEPT for another reason THAT IS TRUE: it is an INDEPENDENT oracle. (i) it exercises the silva_scribere_nodum path over READ trees, which A never touches; (ii) it would catch a defect in A ITSELF - a comparator falsely saying 'equal' makes A blind BY CONSTRUCTION, B cries. The disjunction is now asserted DIRECTLY: a planted 'longitudo' fault makes A fail and B PASS (length is compared but never emitted). Without that assertion 'both oracles green' could mean 'we did the same thing twice'.
  
  TO CORRECT IN THE SPEC: project-specs/arbor-stml-spec-v2.md §8 carries a false justification for oracle B. I did not amend it (the spec is a historical document); the test header carries the measured correction, and so does this note. If a spec v3 is ever written, this is the first thing to correct.
  
  A NOTE ON METHOD: THREE times in this arc I guessed the diverging field and THREE times I erred (T5a twice, T5b once). PRINTING the comparator's field and path solved it in ONE run, every time. The output structure (SilvaArborDifferentia) earned its keep: with a boolean, each of these would have been a manual bisection.
  
  NEXT: T7, amalgam integration - steps in the plan. Note that steps 1-2 (regenerate manifests) were ALREADY done tranche by tranche, so step 3 remains: extend silva/amalgama/silva.h with the PUBLIC prototypes (writer, reader, comparator, seal) in vanilla C89 style (int/const, SilvaPiscina*, no latina). The tree functions are ALREADY EXTERNAL in the amalgam (measured in T2), so it is a matter of DECLARATION for hosts, not linking. Then steps 5-6: full tests + a REPORT into the parked item with a tools debrief.

- 2026-08-20: M1 REPORT - ARBOR DONE (T0-T7, nine commits this session).
  
  TABLE: M1 gate = LXXVIII (78) files, CCLXXXI (281) subtrees, CCLXX (270) through both oracles, NO divergences; XI (11) refusals, all 'non-FONS token' (documented expansion boundary). DCLXXXIII (683) unit assertions. silva XLIV/XLIV (44/44). Root CXXXIV/CXXXVII (134/137) (three pre-existing: natura_canones, natura_glossae, planta_lectio - the same as at the start of the session). Amalgam: standalone at full severity + hospes XXXVIII/XXXVIII (38/38) + nm-intersection 0 + censorship.
  
  COMMITS: 9668cd2 (impressor), 4b7a194 (T2), b6c6d92 (T3), 7d97c9e (T4), a3a9452 (T5a), 24924c9 (T5b), 43cfeb73 (T6), 6aeaab46 (T7).
  
  T7 MAIN FINDING: the silva.h declarations were UNTESTED. silva.c does NOT include the silva.h header, so NOTHING in the build compiles the hand-written prototypes against the amalgamated bodies - adding declarations and watching green gates would have proven ONLY that the header PARSES, and the whole tree surface could have been wrongly declared. Fix: hospes.c runs the FULL round trip through the HEADER (seal, writer, reader, comparator) and links against the amalgam. CALIBRATED: 'grammatica' declared as 'int' stops the host compiling. AN HONEST LIMIT: it catches what a CALLER would notice, not a pure type-preserving ABI (C never compares signatures across TUs).
  
  T7 SECOND FINDING: the hand surface for a new public TYPE is TWO places - the declaration in silva.h AND the name in the amalgamator's CADENDA_TYPEDEF. An enumeration too, because C89 forbids duplicated ENUMERATORS, not only typedefs. The amalgam taught this by refusing (self-correcting drift, as the header promises).
  
  TOOLS DEBRIEF:
  USED: legatus (corpus over TYPES - SilvaRegistrumCoctum/SilvaToken/StmlNodus/SilvaOrigo in one call, which grep would not give); silva/formator.sh -scribere (on every new file, for conformity); silva/censor.sh (latina macros in names); the examen hook; porta_vetustatis [the staleness gate] (fired twice on REAL staleness); amalgamata_probare; compile_probationes -filtrum.
  GAINS: (i) legatus corpus over types = the session's most effective tool; a type chart in one call versus grep+Read; (ii) formator after editing = zero style labour; (iii) EXAMEN PRECEDED CLANG twice (registrum-as-name; a placeholder left behind) - the house tool before the compiler; (iv) the T1 staleness gate earned its keep twice.
  ROUGH EDGES: (i) the formator re-formats files BETWEEN my edits, so the Edit old_string often does not match - a python re-write was necessary; (ii) small fixture tests could NOT catch the anchor defect (the corpus was needed) - not a tool roughness but a lesson; (iii) MEMORY.md exceeded its limit mid-session, compaction necessary.
  WANTED: (i) a gate that tests the silva.h surface against the bodies AUTOMATICALLY (now hospes must be extended by hand with a new API - the same class as CADENDA); (ii) haruspex is still called nowhere (CXXI (121) sec., asks for a slow step); (iii) a 'which new public type?' guard that catches a forgotten CADENDA_TYPEDEF BEFORE amalgamation.
  
  CORRECTION BANKED: spec-v2 §8 carries a false justification for oracle B (T6 measured 'A CAUGHT, B CAUGHT'). The test header carries the correction; the spec untouched as a historical document. If v3 is written, the first thing to correct.
  
  NEXT (M2, scope in the plan's 'Deferred'): the full <parsura> form (directives, branches not taken, tail trivia, layers) + origin chains with an <origines> pool + hiding (caecatio) + conditional regions + CANON PROJECTION from the registry. Suggested order: canon projection FIRST - independent of <parsura>, much cheaper, makes tree documents self-judging under a machine we already have. The rest (origin/hiding/conditionals) is one interwoven text, and the origins pool is the part of GREATEST VALUE because without it arbor cannot touch OUR latinised code at all.
  
  A MEASUREMENT PENDING (Fran asked, I did not measure): the refusal ratio against silva's own latinised sources. The roundtrip corpus is PLAIN C, so the XI/CCLXXXI (11/281) ratio does NOT represent M1's reach in our code. Ten minutes; a number useful for sizing M2.

- 2026-08-20: MEASUREMENT BEFORE M2: an origins census + the refusal ratio (a probe, not committed).
  
  ANSWER: latinised code with ACTIVE expansion is refused at a RATE OF C% (100%). Not almost all - ALL.
  
  MEASURED (a minimal pair, because the first measurement was FALSE - see below):
  - a two-line file '#include "latina.h" / integer a = ZEPHYRUM;': LXIII (63) tokens, of which XXXV (35) EXPANSIO. Subtrees IV (4), refused IV (100%).
  - a macro defined in the file itself ('#define DUO 2 / int a = DUO;'): I (1) EXPANSIO token, the subtree refused (100%).
  - stringification: '#define CR(x) probare(#x, (x))' produces a CHORDA [string] token - so credo.h (#x at lines 76-88) makes a CHORDA origin in EVERY test of ours. Confirmed.
  
  CENSUS OF ARMS (what the M2 pool must carry):
  - EXPANSIO: DOMINANT. The first arm and indisputably necessary.
  - CHORDA (stringification): REAL, through credo.h in every test.
  - PASTA (##) [token pasting]: in include/ only in the PREDECESSORS' headers (arbor2_lexema.h, arbor_lexema.h, arbor2_token.h - to be archived) and villa_lectores.h. So almost absent in LIVE code, but not zero.
  - API: from injected definitions only (LSP/hospes), not from parsing a file.
  
  PLAN FOR M2: the origins pool should carry EXPANSIO + CHORDA from day one; PASTA and API can be deferred IF the refusal is named (not a silent omission) - but since the union already has four arms, implementing three may be cheaper than two with a gate.
  
  A METHOD CAUTION - THE FIRST MEASUREMENT WAS FALSE, AND CONFIDENTLY SO: the first probe parsed silva/fontes/*.c standalone and reported 'refused 0 (0%), all FONS'. The conclusion drawn from it would have been 'M1 handles our code well, the origins pool is of lesser value' - the OPPOSITE of the truth. Cause: silva never opens files itself; includes not supplied remain UNKNOWN (learning mode), so latina.h was never read and 'si'/'per' stayed identifiers. Nothing expanded, so nothing was refused. A configuration that NOBODY uses.
  
  The minimal pair revealed it in one run. LESSON: when you measure a tool's reach, MEASURE THE CONFIGURATION CONSUMERS REALLY USE - otherwise you return a confidently false number, and here that number would have turned M2's priority upside down. Akin to the law 'fixtures share your assumptions'.
  
  A technical note for the full M2 measurement: our sources reach latina.h TRANSITIVELY through their own headers (silva_arbor.c -> silva_arbor.h -> latina.h), so a true measurement must supply the WHOLE include closure (bin/aedilis --partes gives it). The probe did not; the minimal pair suffices to settle the design question.

- 2026-08-21: M2 §2 PLAN APPROVED - the spec of the <parsura> form written and committed (2f9b8e1e, project-specs/arbor-parsura-spec.md). Brainstorm with Fran, section by section.
  
  A FINDING THAT RESET THE QUESTION: the seam already exists. silva_scribere_fontem (silva_scribere.h:84, impl :675) already rebuilds the WHOLE file from the parse byte-exactly. So the question is not 'how do we serialise the fields of SilvaParsura' but 'what must the document return so that the EXISTING emitter produces identical bytes'. Closure = tree + directives + regions (branches not taken) + tail trivia (lexema_finis or the EOF of the include) + sources + extents. SIX things; everything else is parse telemetry that the emitter NEVER reads.
  
  DECISIONS (Fran, each approved):
  1. Document = a projection of the FILE, not of the parse. Layers/acts/counters/health flags EXCLUDED. FRAN'S REASON, better than 'derivable': the STML form is MUTABLE and amenable to edits, and layers are the OUTPUT of expansion - so editing a layer is INCOHERENT. A document that could carry an edited file beside an unedited layer could LIE. The same law that made M1 derive sites. <strata> reserved like 'origo=' in M1.
  2. Document order = FILE order (directives where they are written). Safe because document order and LOADED structure are different things: <directiva> is distinguishable from a node, so the reader HOISTS them into parsura->directivae and the LOADED tree keeps structural purity (silva_scribere.h:19). Only two kinds of content: nodes and token runs - because SilvaRamus keeps a branch not taken as lexemata_cruda (a Xar of TOKENS), not as raw bytes. M1 already writes both.
  3. est_sumptum [is-taken] NOT carried: the VISION holds 'the default path is one configuration among many'; moreover the distinction is ALREADY structural (a taken branch = nodes, not taken = <cruda> tokens). A second falsifiable copy of what the form already says.
  4. ORIGIN = a NESTED form, the exhibits' §II pool SUPERSEDED. The origin element INSIDE the token element, carrying the FULL invocation (an invocation carries trivia), def-site by REFERENCE (def-f/def-l) never inlined. Chains by LITERAL NESTING - this property beats the pool form (a chain is containment, not a series of #id jumps). Shared invocations (a function-like CR(x)) through the double law: a named fragment at first use, transclusion afterwards.
  5. Two amendments: <stringificatio> instead of <chorda> (chorda is also a token kind - a gratuitous collision); HIDING (caecatio) EXCLUDED and reserved (cauda="#c7") because it is not in the emission closure - hidesets prevent recursion, rebuilding never consults them.
  6. SLOTS RESERVED, not built: &...; is the reference delimiter, the sigil INSIDE names the space - &x; mundane, &@x; TEMPLATE. Forms: &@name; (attribute value | text), &@...children; (spread - Fran's '...' prefix, so that 'children' is NOT a magic name and a collision becomes impossible), <lex-x &@position;/> (sugar, reserved). Slots DECLARED, not inferred (otherwise a typo would silently mint an empty slot). No computation; define-side/use-side visually distinct; CANON-GATED.
  
  A MEASUREMENT (scratchpad probe, not committed) THAT CHANGED THE PLAN:
  - STRUCTURAL INFLATION MEASURED: LXXIII (73) roundtrip files, CCLV (255) top nodes written (VIII refused), 53765 source bytes -> 1173082 bytes of pretty STML = XXI.VIII x (21.8x); non-whitespace 527724 = IX.VIII x (9.8x). SO 55% OF THE ARBOR DOCUMENT IS THE PRETTY WRITER'S INDENTATION, and silva_arbor.c:1490 HARD-SETS stml_scribere(..., VERUM) - no 'pretty' key exists. If size ever really gets in the way, THAT is the first lever (one line), not the fragment system.
  - ORIGIN LOAD of lib/chorda.c with the full closure: 8956 tree tokens, DCCCCXXIII (923) EXPANSIO (10.3%), 0 CHORDA, XXXVII (37) distinct macros, XXIV.IX (24.9) average uses/macro, ZEPHYRUM with CXCV (195) uses. Verbose load ~84916 bytes, compact ~13853 = 84% saved OF THAT YIELD - but the yield is ~8% of the pretty document. So compression gains ~7% of the whole.
  => FRAGMENT COMPRESSION NOT IN M2. Reserved WITH THE NUMBER. Fran: 'we don't have to build that machinery now, just keeping it in mind as a future pass'.
  => When it is built, scope = STRUCTURAL FORMS (where the 9.8x really lies), NOT macro origins. Measurement CHANGED the scope of compression.
  
  A METHOD CAUTION FIRED TWICE THIS SESSION: the include closure must be supplied or NOTHING expands and a CONFIDENTLY FALSE number is returned. On 2026-08-19 probe v1 erred this way ('refused 0, all FONS'). TODAY AGAIN: zsh does NOT split an unquoted variable into words, so five headers arrived as ONE argument and again nothing expanded - caught ONLY because the probe prints a CAUTION per unread header (2 EXPANSIO instead of 923). Hence §6.5: a gate that CRIES when a file transitively including latina.h returns ZERO EXPANSIO tokens. A tool receives its gate at birth.
  
  THE M2 GATE (§6): verdict = BYTE equality against the file ON DISK. Stronger than the M1 gate because the expected value is OUTSIDE silva (the file, not silva's own output) - a symmetric defect between silva's writer and reader CANNOT hide on that side. This is the VISION's oracle itself. The comparator becomes a DIAGNOSIS (names the diverging field/path - which in T6 solved every divergence in one run), not a second verdict; the M1 framing 'two disjoint oracles' stops being right at file scale because B now has ground truth.
  
  THE CORPUS IN TWO STAGES: (i) plain C, LXXIII (73) roundtrip files, 100% to be expected - M1 refuses VIII (8) of CCLXIII (263) top nodes there, all at the expansion boundary, which §3 removes exactly; (ii) LATINISED, lib/*.c with full closures (bin/aedilis --partes) - this corpus is refused 100% TODAY, and moving it to green is M2's TRUE ASSERTION.
  
  ARCHITECTURE: a NEW file silva/fontes/silva_arbor_parsura.c (silva_arbor.c already ~2700 lines), surface in silva_arbor.h. scribere_parsuram/legere_parsuram; M1's writer+reader for the tree called UNTOUCHED. HOISTING is the only truly new algorithm - the first defect is to be expected there and planted deliberately. Prefix _parsura_ on every static (the M1 collision already bit once). Amalgam obligations: CADENDA_TYPEDEF + hospes.c through the HEADER.
  
  NEXT: an implementation plan (writing-plans) from this spec, or M2 §3 (canon projection - independent, but it first needs a canon-side amendment: tight uniqueness canon.canon:20-27).

- 2026-08-21: T1-T3 SHIPPED (M2 §2). Commits: bcd8a80f (T1), 117a58b8 (T2), d1799aed (T3a), 3db61828 (T3b part I), 6171d8eb (T3b). Plus 2f9b8e1e spec, d5e77deb plan, 90d4e417 plan correction.
  
  STATUS: a whole file passes a byte-exact round trip - wrapper, sources, tree, directives, regions (woven AND degraded), tail. LII (52) assertions; silva XLV/XLV; the amalgam VERIFIED at every tranche.
  
  THREE CORRECTIONS OF THE PLAN, all found at the SEAM or by MEASUREMENT, none from reasoning:
  
  (1) FILE STRUCTURE (90d4e417, before any line was written). The plan put the parse layer in a NEW file. Wrong: silva_arbor_scribere_nodum returns TEXT, not StmlNodus*, and ArborScriptor.numerus_notarum resets to zero PER CALL - so two top nodes would both emit '<#lex1>' and the document would carry DOUBLED identities. Fragments appear only in AMBIGUOUS nodes, so they are INVISIBLE to fixtures and would appear as a CORPUS defect. Fragment numbering is DOCUMENT-scoped. Lesson: 'narrowings are to be priced at the seam, not from memory' - I wrote the plan from memory and memory erred within the hour.
  
  (2) T3 MUCH SMALLER THAN ESTIMATED (d1799aed). A WOVEN region emits its lines FROM THE TREE (one owner), so M1's node path ALREADY handled it. Measured with five forms: THREE of FIVE were already green before I wrote a line. Only DEGRADED regions were real work.
  
  (3) SPEC §1 ON ANCHORS IS FALSE (3db61828). Spec: 'the file itself is the start, so all sites derive from offset ZERO'. The WRAPPER rightly carries no anchor; the TOP CHILDREN MUST carry one, because non-tree content can lie within a node's byte span.
  
  THE DEEPEST DEFECT AND ITS FIX (6171d8eb): arbor emits CONTIGUOUS bytes but its tokens can be INTERRUPTED. Re-inserting anchors per child fixes the children, it cannot fix the tree. The fix Fran chose: a GAP-AWARE CURSOR - gaps in ArborCursor, _positiones_lexematis skips them; all derivation flows through one function so there is one point of change. SITES STAY DERIVED (the spec's law kept): a gap is computed from the derivation of the SPLICE ITSELF, not carried. TWO PASSES needed: splices make gaps, so they must be read before the tree.
  
  GATE DISCIPLINE - five planted faults, each taught something:
  - T1 tail omitted: of THREE round trips ONLY ONE failed. A newline after ';' is the 'post' trivia of the semicolon; only superfluous blank lines fall into EOF. So tests I and II would NEVER have noticed a missing tail. Calibration showed not only that the gate lives but WHICH test tests what.
  - T2 order inverted: III (3) failed, all on bytes; the STRUCTURAL assertions stayed correct (they do not depend on order) - so both classes of assertion are needed.
  - T2 the FIRST attempt at a planted fault COULD NOT COMPILE ('set but not used' under -Werror). NEW LAW: a planted fault that breaks compilation does NOT test the gate.
  - T3b with gaps disabled: forms I and II ONLY fail - the machinery bears weight PRECISELY, neither more widely nor more narrowly.
  
  AN EMPTY TEST - A CLASS BITING AGAIN (T3a): a byte-exact round trip can pass EVEN IF silva does not create the region at all. A guard added (xar_numerus(regiones) > 0). But the FIRST attempt at the guard was inserted into an 'si (causa != NIHIL)' block - a branch that runs ONLY ON FAILURE. It compiled, passed, and was DEAD CODE. Only the UNMOVED ASSERTION COUNT revealed it. Root cause: python .replace() found nothing (the formator had re-formatted the lines) but printed 'patched' anyway - a SILENTLY NULL TRANSFORMATION. Since then I require assertions in all scripts.
  
  TOOLS: examen fired before clang FIVE times (chorda types i8*, a non-existent chorda_invenire_literis, the arity of chorda_ex_literis, i32-unsigned for negative indices, a C99 declaration after a statement). censor once FALSELY diagnosed ('latina macro in name position') where the real cause was an unknown type - a header was missing; the tool nevertheless gave the right answer by RUNNING. The annotation scanner triggers on a tag at the START of a comment.
  
  NEXT: T4 comparator beyond trees.

- 2026-08-21: T4-T6b SHIPPED. BOTH GATES FULL. Commits: 87b1eee3 (T4 comparator), e70f2588 (T5 M2 gate), befe0d71 (T6 nested origin), 913299ee (T6b chain anchor).
  
  FINAL TABLE:
    M2 gate (whole files)  LXXVIII/LXXVIII (78/78) byte-exact
    M1 gate (subtrees)     CCLXXXI/CCLXXXI (281/281) through BOTH oracles
  Both: NO refusals, NO divergences, comparator blind nowhere. Before M2: M1 was CCLXX/CCLXXXI (270/281) with XI (11) subtrees ENTIRELY REFUSED.
  
  silva XLVI/XLVI; root CXXXIV (134); censor CLEAN; amalgam VERIFIED.
  
  THE ANCHOR LAW - IT FAILED THREE TIMES, WITH THREE FACES. 'The anchor is where EMISSION BEGINS, not where the token stands.'
   (i) M1 T6: leading trivia - CLXXVIII (178) divergences.
   (ii) M2 T5: the SAME defect REINTRODUCED, because I wrote a NEW anchor helper for the parse rather than use M1's reasoning. IV (4) files, delta = the size of each leading comment.
   (iii) M2 T6b: an EXPANDED token begins emission at the layer-0 invocation, but silva_token_ex_expansione (silva_token.c:78) copies the lexical fields FROM THE BODY - so it carries the DEF-SITE location. A node whose first token is expanded was anchored in ANOTHER file. Measured in latina.h: 'nomen insignatus brevis i16;' line CCCXLIX (349) received the anchor of line XXXIX (39) ('#define nomen typedef').
  A GENERAL LAW from the second face: A NEW SURFACE THAT RE-IMPLEMENTS AN OLD CONCEPT RE-DISCOVERS ITS DEFECTS. The reasoning is to be COPIED, not re-thought. Now _parsura_lexema_emissionis serves BOTH anchors.
  
  A FALSE HYPOTHESIS PUBLISHED AND REFUTED - a lesson bigger than the fix. In befe0d71 I wrote that the residue came from expanded tokens SHARING a def-site object. Plausible, FALSE: silva_token_ex_expansione creates a NEW token on every expansion. One reading of the code refuted it. Had I not tested it BEFORE compaction, the next session would have taken a false lead from a COMMIT - the most trusted artefact in the repository. LAW: a hypothesis written in a commit MUST say 'not yet tested', and must be settled before compaction while settling is cheap.
  
  SITES: DERIVE WHERE POSSIBLE, GATE WHERE IMPOSSIBLE. The M1 law stands, but M2 found two places where derivation is not inconvenient but IMPOSSIBLE: (a) top children carry anchors, because non-tree content can lie within a node's byte span, so document order cannot express byte order (the wrapper however carries none - the file is its own start); (b) expanded tokens carry sites, and ONLY they - their coordinates belong to ANOTHER file, entirely absent from this stream.
  
  THE GAP-AWARE CURSOR + TWO PASSES: arbor emits contiguous bytes but its tokens are INTERRUPTED. Gaps in ArborCursor; _positiones_lexematis skips them; all derivation flows through that leaf so there is one point of change. A gap is NOT a carried site - it is computed from the derivation of the SPLICE ITSELF. It forces two passes: splices MAKE gaps, so they must be read before the tree.
  
  AN EXPANDED TOKEN DOES NOT HOLD BYTES (silva_scribere.h:22) - the invocation holds them. Derivation must do the same.
  
  REGIONS: MEASUREMENT REDUCED THE WORK. A WOVEN region emits lines from the TREE (one owner), so _regiones_colligere skips it. Five forms measured BEFORE code: THREE of FIVE already green. Only DEGRADED ones were work.
  
  REPRESENTATIONAL GAPS NAMED (not silent): WOVEN regions are not reborn in a loaded expansion (their splices point to the SAME tokens the conditional node carries; rebuilding would break identity - '#id' references ACROSS SECTIONS would be needed, the same machinery T6 brought for origin); 'expressio' not carried; hiding excluded (cauda="#c7" reserved); documents of included files REFUSE BY NAME.
  
  TEST DISCIPLINE - three new laws:
   - a planted fault that breaks COMPILATION does NOT test the gate (the first in T2 left unused variables under -Werror).
   - calibration says WHICH test does the work: an omitted tail broke ONE of THREE, because a newline after ';' is the semicolon's 'post' trivia and only SUPERFLUOUS blank lines fall into EOF. Two of the three were decoration for that field.
   - beginning to CARRY a value can SILENTLY kill a guard that presumed its emptiness (the expansion branch after the 'already set' guard). The delta was EXACTLY the length of the macro name - the number named its cause.
  
  A DEAD TEST, THE ONLY SIGNAL THE ASSERTION COUNT: an emptiness guard fell into an 'si (causa != NIHIL)' branch - a branch that runs ONLY on failure. It compiled, passed, never ran. Root cause: python .replace() found nothing (the formator had re-formatted the lines) but printed 'patched'. An assertion in the script is now required.
  
  CORPUS > FIXTURES, AGAIN AND MEASURABLY: LXXVI (76) unit assertions stayed green while the corpus cried on FOUR files (T5). No fixture had a leading comment.
  
  SPEC CORRECTIONS: §1 (anchors) was FALSE - the wrapper rightly carries none, top children MUST. §8 (oracle B) already known false from M1.
  
  NEXT: T7 the latinised stage (lib/*.c with closures via bin/aedilis --partes) + an APPARATUS GATE (zero EXPANSIO in a file including latina.h = a clear failure; it has already fired twice for two causes); then T8 amalgam (CADENDA_TYPEDEF + hospes through the header; silva_arbor_parsurae_aequales a new public API).

- 2026-08-21: T7 DONE (c9f5636a). M2 §2 T1-T7 complete; only T8 amalgam remains.
  
  CLIV/CLIV (154/154) THROUGH BOTH ORACLES. The STML projection equals silva ITSELF: whatever silva can emit goes round byte-exactly through STML. No refusals, no divergences, comparator blind nowhere. Start of this day: 0/CLIV.
  
    plain (LXXVIII):      LXXVIII/LXXVIII (78/78) both
    latinised (CLIV):     CLIV/CLIV (154/154) both
    M1 subtrees:          CCLXXXI/CCLXXXI (281/281) both
    adversarial cases:    XXIV (24)
  
  THE TOOL THAT SOLVED THE PHASE: a SEPARATING oracle - DIRECT emission (without STML) BESIDE the full round trip. Without it a CORE defect and a PROJECTION defect are wrapped in one number. The M2 gate puts the expected value OUTSIDE silva; this splits the OTHER axis. Every remaining finding depended on it. TO KEEP.
  
  VIII (8) of our defects fixed; II (2) of silva's (PASTA deferral via a new 'invocatio' field - SilvaToken CXX->CXXVIII (120->128); an EMPTY expansion that SILENTLY lost bytes while reporting success). Only API remains in the origin deferral.
  
  TWO LAWS, EACH FOUR TIMES: the anchor law (anchor = where EMISSION begins) and the law of the duplicated surface (a new surface RE-DISCOVERS old defects). The fix for the fourth face of the second was to DELETE the inline copy, not amend it - three fixes had never propagated.
  
  The amalgam regenerated and verified TWICE today (hospes XXXVIII/XXXVIII (38/38), nm-intersection 0), so T8 is less than written in the plan.
  
  Full narrative: silva/fontes/silva_arbor.worklog.md + silva/phase-log.md (the evening REPORT).

- 2026-08-21: M2 §2 WHOLLY DONE (T1-T8, 01330b3e). The arc closed.
  
    M1 subtrees          CCLXXXI/CCLXXXI (281/281) both oracles
    M2 plain (LXXVIII)   LXXVIII/LXXVIII (78/78) both
    M2 latinised (CLIV)  CLIV/CLIV (154/154) both
    adversarial cases    XXIV/XXIV (24/24)
    hospes via silva.h   XXXIX/XXXIX (39/39)
    silva tests          XLVI/XLVI (46/46)
  
  T8: three parse prototypes into the public header (the M2 surface was previously INVISIBLE to the host); a byte-exact host exercise against the SOURCE BYTES, with the source chosen so that a directive + an extent + an EMPTY expansion are all present.
  
  CALIBRATION: a fault planted in the EXCLUSIONS HARVEST failed first, not in the host - the build broke off before the host. The host tested separately catches the fault INDEPENDENTLY, with a better diagnostic. There are TWO gates, not one as the plan said. LAW: question the FIRST failure.
  
  A NEW TOOL: ./silva/arbor.sh <source.c> -> a document on stdout. It measured at once and INVERTED my conjecture about ambiguity: expansion is a PRECONDITION of ambiguity, not a cause of clarity - without latina.h ZERO ambiguities because THE PARSE BREAKS (XLV (45) ERROR nodes).
  
  SEQUENCE in the park: M2 §3 (canon projection, independent, asking for the 'tight' canon-side amendment) or M3 (explorer, vision §3a - over M1's output, in the laboratorium first; the 'fons oculus' sketch to be inspected BEFORE building).

- 2026-08-22: M3 (explorer) BEGUN in the laboratorium, two steps committed.
  
  0027 A GENERAL STIRPS [stem/tree view] (seal 603, 46/46; the whole of 28 files green). 'arbor-insularum' [the islands tree] is NOT REUSABLE - it reads files, not nodes: three tags (arbor/dir/plagula), identity 'via' joined from NAMES, only LEAVES selectable, 'apertus' rewritten into a DURABLE island. All four false for a syntax tree. So a NEW component 'stirps'.
  - A FIFTH NATURE 'contentum' named (data-contentum): an island read ONCE, never written. The reader already had it without a name (data-textus versus data-fons). A MEASURED CONSEQUENCE: because content is immutable, EXPANSION CHANGES THE TIER - the tier follows from the NATURE of the data, not from taste.
  - IDENTITY = AN INDEX PATH ('0.2.1') because ANCESTORS ARE PREFIXES: 'reveal' is pure string work, no walk. That same property carries the next step (reveal a node from a source position).
  - Three virtualisation traps, one a REAL component defect (reveal did not bring the node into view; the first fix SILENTLY did nothing because 'spatium' is set by the PAINTER - order paint->scroll->paint). Assertion 'scrollTop > 0' pinned.
  
  0028 STML COLOUR (seal 626, 23/23; probare 38/38).
  The derived-layers model UNTOUCHED by a FIFTH language, but the lexer HAD TO BE PUBLISHED: the STML tokenizer already carried byte extents, 'interior', hidden. New rhubarb surface 0919f180: 'StmlLexema' + 'stml_lexemata_colligere'.
  - WHY POSSIBLE: '_tok_proximus' ITSELF governs raw mode, so a bare token loop handles it right. Asserted twice, with oracles of different kinds.
  - TOTALITY measured: tokens cover the input CONTIGUOUSLY and WHOLLY.
  - Without parsing: what stml_legere REFUSES still yields a stream.
  - Plan: colour BY NODE KIND (attributes without offsets; re-lexing refused - a duplicated surface earns its defects).
  - The six common classes do NOT suffice; six added in the VENDORED template only.
  
  FRAN'S CORRECTIONS, both true: a BEFORE capture ('<trivia (>') has NO closing - my fixture was faulty; and a raw pair should carry one colour ('</corpus>' turned to 'crudum' [raw], the plan in the PIPE not in the lexer). A DOUBLE assertion (raw present, key absent) so that a rule poured on one side does not pass.
  
  COMPONENT DOCTRINE (Fran): new component work lives in the experiment's VENDORED template, NEVER at the top. The top restored from the silex volume byte for byte (silex has no per-file verb).
  
  REMAINS in M3: stirps to show silva's REAL output (the JS grammar does not read '</>', '#' seals, BARE attributes - which a C parsing pipe solves), then a source/tree pair with a bidirectional link.

- 2026-08-22: M3 ADVANCED: 0030 + 0031 committed; RHUBARB enlarged twice.
  
  RHUBARB (two commits, tests 730/730):
  - 0919f180 'stml_lexemata_colligere' + 'StmlLexema': a PUBLIC token stream, carrying byte extents. A TOTAL stream (contiguous, without gaps); no parsing, so half-finished text is workable where stml_legere rightly refuses. Possible because '_tok_proximus' ITSELF governs raw mode, no parser needed.
  - bd623d46 'StmlNodus.positus_initium/finis': a byte extent, from the opening tag through the closing, children included. ONE SEAM ('finis_ultimus' in the parser context) for XIV (14) sites. A C test: 'p' and 'q' on the SAME LINE, distinguished by extent - a test that a line alone does not suffice for a containment question. NB silva's amalgam does NOT carry these (stml is not in RADIX_FONTES).
  
  LABORATORIUM (0027-0031, all committed; the whole of XXXII (32) files green after everything):
  - 0027 stirps: a general STML tree; a FIFTH NATURE 'contentum' named; measured consequence (immutable content -> EXPANSION CHANGES THE TIER); identity = index path because ANCESTORS ARE PREFIXES.
  - 0028 stml colour: a fifth language; the six common classes do NOT suffice (STML has more sigils).
  - 0029 silva stirps: the tree as a DERIVED layer (the first that returns STRUCTURE); document whitespace omitted but COUNTED (125+186=311 - an arithmetic guard); identity survives a REBUILD.
  - 0030 inspector: two faces, a mutual link, scroll kept in step by SOURCE LINE. Three new seams (tectumPonere; extent in the ROW as data-attributes; public methods on the element).
  - 0031 triple inspector: THE WHOLE OF SILVA vendored (amalgam), the tree from the PARSE, REAL C extents via 'silva_nodus_extensionem'.
  
  A DECISION FRAN FOUND: arbor holds 'derived sites' - ONE anchor, the rest by cursor ('_lexema_ponere'), so that the document does not carry a STALE site. So C extents must be ASKED of silva, never faked; faking would duplicate the spelling table, whose failure would SILENTLY mis-highlight. This justifies vendoring the amalgam - not a shortcut but the right road.
  
  REMAINING / OPEN DOORS:
  - the arbor<->stml link is ABSENT in 0031 (0030 has it): there the tree follows the document, here the parse. Carrying both at once asks for a new surface.
  - click granularity is the LINE, not the column (extents already carry the column, so the next step can take it).
  - the amalgam in the laboratorium is OLDER than today's commits (it does not need them; if it ever does, regenerate).
  - M2 §3 (canon projection) remains untouched.

- 2026-08-24: M3 step 0032 (inspector link) SHIPPED, seq 686: TWIN extents through the tree's order - C from silva, STML from a NEW rhubarb surface that the experiment pulled: stml_scribere_sedibus (the serialiser's side table, 346ab557) + SilvaArborScriptura.sedes_valorum (the writer join, 1cda4d31) + the amalgam regenerated (70359f41 - the debt of bd623d46 settled in passing: the SilvaStmlNodus mirror lacked positus). Rhubarb: parity 205/205, census 66/66, silva 50/50, hospes 39/39. Lab: 0032 smoke 27/27, 0031 regression 17/17, probare 38/38. The STML face that 0031 left bare is now fully linked: a hover lights both, a click on either reveals, scrolling through the tree as a join. Doors: keeping in step with the tree hidden not asserted; column granularity.

## Original (Latin)

### titulus

silva: arbor ⇄ STML canonicum (dimidium dormiens oraculi fidelitatis)

### corpus

Gradus scaenicus propositus (Fran 2026-08-19): parsura silvae in STML canonicum proiciatur ET ex eo deserializetur. NON novum - pin VISIONIS dormiens ("code->STML->load->emit == code", altera pars oraculi fidelitatis, numquam aedificata) et spec-v2 iam anticipat (registrum = vocabularium commune: genus nodi = tag selectoris = tag STML, linea 442; "Speculum STML + silva STML output = superficies quaestionis trans strata" linea 507). QUOD APERIT: (1) oraculum fidelitatis alterum + AUDIT modeli datorum - quod circuitum non supervivit = status occultus, "codex est basis datorum" mechanice impositum; (2) canon generatum e registro grammatico arbores iudicat (lineamentum natura->canones); (3) substrato linguae formarum mutatio-visio - charta genus<->tag/locus<->elementum QUAM formae consument, ergo ANTE machinam formarum sequendum; (4) ingressus speculi (STML->arbor->emissio = codex in STML auctus); (5) repositio solarii / volumina silicis / limites instrumentorum (legati subarbores STML reddens); (6) arbores aureae manu scriptae in probationibus. QUAESTIONES: gradatio ambitus (subarbor+lexemata+trivia primum; parsura plena - directivae, regiones non sumptae, strata - postea); structura communicata per references (#id spatium documenti - catenae originum, bracchia ambigua lexemata communicantia); trivia per tags crudas (!) pro fidelitate byte; dialectus canonicus + lector fortasse generatus (lineamentum canon_coquere); magnitudo = proiectio pro commercio/probationibus, non repositio molis. Sui iuris, sola-lectio, oraculum brutale a die primo (aequalitas circuitus + corpus roundtrip exsistens).

## Audit (2026-12-15)

verdict: partly done (the round trip itself is built)
evidence: silva/fontes/silva_arbor.{h,c}, silva/arbor.sh and
  silva/fontes/silva_arbor.worklog.md exist; the worklog records
  M2 section 2 complete (heading "2026-08-21 - T8: amalgam
  integration. M2 §2 COMPLETE.") and later runs on materia
  (2026-09-25 T10b-T10d) and gate measurements (2026-10-21). The
  ticket's own notes record M1 done 2026-08-20 and M2 done
  2026-08-21, M3 (explorer) begun in the laboratorium 2026-08-22..24.
  The blocker 01M0EDQ735BV (stml pretty-printer corrupting mixed
  content) is closed. M3 explorer state not checked (it lives in the
  lab store, not in rhubarb); M4 (components/mining,
  project-specs/arbor-stml-visio.md:155) not found built.
suggest: rewrite (close the tree<->STML round trip as done; carry
  M3 explorer and M4 components as their own tickets if still
  wanted)
