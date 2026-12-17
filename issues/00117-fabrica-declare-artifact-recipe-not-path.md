<!-- issue 00117 | source: tabularium 01KZYN4VPZZCVESDP6AY5M4Z17 | written 2026-12-15 -->
# fabrica: an annotation should DECLARE the artifact and its recipe, not the output path (silent staleness measured twice)

slug: fabrica-declare-artifact-recipe-not-path
tabularium id: 01KZYN4VPZZCVESDP6AY5M4Z17
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-13   last event: 2026-11-04
tags: aedilis, fabrica, generata, stml, annotationes, atrium, visio,
  staleness
within: fabrica - makefile replacement (a region of the house)
relates to (pertinet-ad, from the other side): note "silex's glass seed
  onto atrium; linking failed without -framework Security; a smoke gate
  born" (a note; no status)
held within this ticket (intra, this ticket is the parent):
  - decision "fabrica v2: Q33-Q37 decided"
  - wanted "inventory of generated files (with suitable lenses)"
    (impletum, fulfilled)
  - decision "fabrica 1a: T7 before T6; caching only for 'cacheable'
    actions"
  - note "fabrica T6: verification cache (memorabilis) - -plenus 166 s
    -> 46.7 s"
  - note "fabrica slice 1a COMPLETE (T8): session hook, oracle gate,
    commit check"
  - inventory "committed generated files (fabrica)"
  - question "capsula_generare: same inputs, 22.4 MB today vs 12.8 MB
    committed - compression regression?" (apertum, open)
  - note "fabrica 1b: vocabulary before the executor (conversation with
    Fran, 2026-09-30)"
  - decision "fabrica 1b: Q38-Q47 decided - all recommendations, names
    as proposed"
  - tasks "fabrica 1b T1: two interfaces (kinds x strategies), behaviour
    kept"; "T2: composites, preconditions, unknowns"; "T3: sanare
    [heal] - executor and wrapper"; "T4: traces and the wrapper test";
    "T5: installers - preconditions, link and copy split"; "T6: briar
    decomposed"; "T7: runs, estimates, closure" (all perfectum, done)
  - note "fabrica: the lens 'effects outside outputs' (reading the
    scripts) vs 'measured writes' (T4) - reading is a lower bound"
  - wanted "fabrica: beyond scripts - granular actions, thin scripts
    (the way after 1b)" (apertum, open)
  - parked "fabrica: a cacheable amalgam chain - the judge dominates
    healing" (clausum, closed)
  - parked "fabrica: measure COLD traces (fresh tree)" (parcatum,
    parked)
  - question "scrinium_ligare_textum: an empty chorda (datum NIHIL) is
    bound as SQL NULL, not ''" (apertum, open)
  - note "AR15 added: a run of the judge's regenerations (measure before
    memorabilis)"
  - task "fabrica plan 2 T1: spike of the lessons book (lectiones.h,
    hooks L/A/X/D, lectiones_spica.sh, PASS/GAP decision)" (perfectum)
  - decision "fabrica plan 2 T1: the lessons-book spike PASSES - T2
    begins"
  - tasks "fabrica plan 2 T2: writes/environment, lint, verifying
    traces in the judge, first family (fragments), cache audit"; "T3:
    thesaurus [store] (CAS + actions + generations + purge), aedilis
    --thesaurus records"; "T4: compilator ('clang -c' through the
    store), familia, shadowing and compiler plants"; "T5: a thin toml
    governor (closures + compilator) with an oracle"; "T6: heal in
    parallel (waves, safe actions, agere_simul)"; "T6b: parallel judging
    (preview of regenerations) in iudicare -plenus and sanare"; "T7:
    excubitor - an oracle against the store (deletion deferred to the
    campaign)"; "T8: closure (As built, worklog, MEMORY, tabularium)"
    (all perfectum, done)
  - inventory "consumers of excubitor"
  - campaign "migration to the compilator (excubitor retired)" (aperta,
    open)
  - note "fabrica slice 2 COMPLETE (2026-10-03): read ledger, traces,
    store, compilator, familia, parallel heal + judging"

## Description
FRAN'S INSIGHT (2026-08-13, while atrium was being designed): the part
about building the speculum "sounds like a code-generation
consideration - silva and STML-in-comments pairs support it; perhaps
we want a generation + annotation layer in which we DECLARE something
and the layer can find it and build it correctly".

A PRECISE GAP. The vocabulary ALREADY EXISTS in part:

    <aedilis corpus="lib/x.c"/>      (~8 headers)
    <aedilis obiectum="build/..."/>  (tools/silex.c, apps with speculum)
    <aedilis vexillum="..."/>

and the manifest spec ALREADY names origins:
derivatum|aedilis.stml|FABRICA|annotatio|oraculum. So the notion
'produced by a fabrica [a build recipe]' sits in the language, but no
fabrica exists.

What the annotation declares today is an OUTPUT PATH. It declares no
RECIPE and no INPUTS. So nothing can know whether the artifact is
STALE.

MEASURED EVIDENCE (two faults of the same shape, found independently):
 1. mensor_ui_struere.sh must regenerate the capsule FIRST: changing
    index.html and rebuilding with aedilis alone gives a SUCCESSFUL
    build that runs the OLD page.
 2. silex_struere.sh links build/*.o and NEVER rebuilds them (its guard
    checks that build/ is non-empty, not that it is fresh): fresh
    sources + stale logic, and -versio shows correctly.
Both: "successful build, stale artifact, no error." That is the shape
the layer would remove.

And natura ALREADY built its own solution: tools/natura_canones.sh
-probare with EXIT 3 = 'canons fresh but READERS stale'. A two-step
chain made by hand: proof that the problem is real.

PRODUCERS TODAY (four, each with ad-hoc invocation and staleness):

    asset capsule (bin/capsula_generare <app>.toml)
    speculum source capsule (tools/speculum_generare.sh)
    canon readers (tools/canon_coquere.sh, natura_canones.sh)
    generated sources (tools/*_fontes_generare.sh)

PROPOSED FORM:

    /* now    */ <aedilis obiectum="build/speculum/villa/capsula_speculi_villa.c"/>
    /* fabr.  */ <aedilis fabrica="speculum" nomen="villa"/>

From that, aedilis DERIVES the path (the house way), KNOWS the recipe,
knows the inputs (the app's closure, which it already computes through
--partes), and so can JUDGE staleness.

THE HARD PART IS NOT THE DECLARATION BUT THE INPUTS. Declaring is easy;
knowing when something is dirty requires each fabrica to declare its
inputs. For the speculum the inputs = the app's source closure, which
aedilis ALREADY works out, so aedilis is the right home.

GUARDING PURITY: aedilis.h says "the Machine is PURE". Making it
EXECUTE products would break purity. So: aedilis should REPORT what is
stale AND THE COMMAND THAT HEALS IT (the house way: code 85's
diagnostic carries its own command); a thin script carries it out. The
machine judges; it does not act.

DIFFERENCE FROM MAKE/NINJA (and why build, not adopt): the declaration
lives in the C SOURCE next to the thing that needs it, found through
silva, not in a separate build table that drifts. The same property
that makes <aedilis corpus=> work well today.

ATRIUM IS NOT BLOCKED. The 'fontes' field in AtriumConfiguratio makes
omission VISIBLE (mensor_ui would CHOOSE to go without the speculum,
not forget it), which is today's fault. A fabrica would later do it for
free; atrium would be the first consumer.

## Notes
- 2026-08-13: FRAN (2026-08-13): "make makes sense as a design
  reference. The operation that runs can be arbitrary, but in the end
  it will have inputs and outputs (which might have hashes so we know
  whether they changed), and that is what we can evolve a unified
  vocabulary around."

  THREE THINGS THIS FIXES:
   1. ARBITRARY OPERATION, FIXED CONTRACT. A fabrica is not an
      enumerated kind that aedilis knows inside; it is any thing that
      returns {inputs} -> {outputs}. So speculum, the asset capsule,
      canon_coquere, fontes_generare are ALL the same shape, and a new
      fabrica changes nothing in aedilis.
   2. HASH, NOT MTIME, and this is EXACTLY what silex_struere.sh got
      wrong: its guard checked existence (build/ non-empty), not
      currency. mtime also lies: git checkout moves mtime without the
      content changing (false rebuilds), and a script that keeps an
      output unchanged sets a new mtime (false-negative staleness). Only
      content does not lie.
   3. A UNIFIED VOCABULARY = a surface that can be judged. When four
      producers share ONE shape, one tool can judge them all ('what is
      stale?'); today only natura has it (exit 3) and the others
      nothing.

  IMPLIED SHAPE: a registry of artifacts (inputs + outputs + a digest
  of each) stored after every build. 'Stale' = the digest of the inputs
  differs from the stored one. This is almost what volumen already does
  for documents; perhaps the right home, not a new table.

  OPEN: a digest per file or per closure? For the speculum the input is
  the app's CLOSURE (many files): the closure digest = a digest of
  digests, ordered so it is stable.
- 2026-08-25: Conversation with Fran 2026-08-25 (after the day of
  runner hygiene): FIRST CONSUMER candidate = the test runners. Reasons:
  few verbs (compile / link / run), the highest frequency (trust grows
  fast), a free oracle (six existing runners = a byte-for-byte diff),
  dependency knowledge ALREADY in C (aedilis generates lists, excubitor
  verifies from the graph; bash recomputes it WORSE: newest_header 50x
  find = the preflight tax of 45-66 s). Shape from the vision §9.2: a
  fabrica.stml document per subsystem (canon dialect 6 judges it), the
  document JOINS the aedilis graph rather than replacing it, the machine
  = a pure PLANNER (document + graph + hash state -> an inspectable
  plan), processus_exsequi at the edge. Content hashes, not mtime
  (solves excubitor's own caveat). Requirements carried over from
  today's hygiene: the exit contract 0/1/2, the build/test_logs/
  schema, the last verdict, 'the pass should measure itself'. ORDER:
  macros first (the document layer wants them: artifact families =
  fragments with arguments), then the fabrica interview/spec, then a
  walking skeleton against silva's runner (the old one = the oracle).
  FINAL RULE: bash never holds knowledge, only sequence (the bootstrap
  ladder stays, as make.bash does for Go). THE BELL: a seventh copy of
  a runner, or a new special unit by hand = stop patching, start the
  fabrica (the workshop already has 9 special units).
- 2026-09-30: SPEC v2 WRITTEN 2026-09-29 (project-specs/
  fabrica-spec-v2.md, not yet committed; Fran is reviewing): 8 audits
  measured. New findings: (1) the root fabrica.stml = silex's workshop
  marker (silex_fabricam_invenire climbs from the cwd);
  silva/fabrica.stml would fool silex -> Q33 the name; (2)
  excubitor.sh + fabrica.tsv = an EXISTING JUDGE (mtime, 188 s, 171
  STALE, 460 orphans), the EIGHTH notion of staleness; six
  silva_tabulae_* rules DEAD; (3) aedilis manifests SILENTLY
  incomplete: an unresolved quoted include -> system (briar 15,
  spectator 9, silex 2; the briar manifest 27 objects vs 79 linked);
  P1: aedilis should consult est_angulata (01KY118F already
  fulfilled); (4) generated files with no guard: silva_tabulae_* (2.5
  s, fresh), capsules 7 from TOML (capsula_mensor.c committed
  FORMATTED, the generator raw -> mensor_ui_struere dirties the tree),
  entitates; runae is guarded (generata 6; the amalgams now 7); (5)
  stale manifests probatio_toml, probatio_arbor_quaestio.
  Measurements: hashing all inputs (436 files, 49.9 MB) 0.44 s -O2 /
  0.82 s -O0 -> fast < 2 s with no cache; a loose sqlite already in
  build/aedilis/obiecta (10 s cold); the gate's receipt is bound to the
  hash of the WHOLE tree. Slice 1a = P1, P2, T1-T8 (table in spec §4).
  Questions Q33-Q37 await Fran.
- 2026-09-30: PLAN 1a committed 5b3a70e6 (Fran approved). P1 DONE
  982fec44: aedilis names unresolved quoted includes (fructus ->
  inresolutae, a manifest section if non-empty, a CAUTION on stderr;
  systemata/--partes unchanged on purpose: 12+ consumers). Roots
  briar/fontes, md/fontes, officina/instrumenta, silva/fontes added:
  CAUTIONS briar 15->0 (objects 27->73), spectator 9->0 (43->77), silex
  2->0 (hermetic link sound). generata sound, aedilis gate 189. Next:
  P2 (capsula_mensor raw + six dead fabrica.tsv rules).
- 2026-09-30: P2 DONE in two commits: d09e6dd1 (six dead fabrica.tsv
  rules; part of the capsule SILENTLY not committed: the pre-commit
  hook reformatted the raw capsule in the HEAD bytes) + c918661e (way
  B, Fran): the hook does not format a file with GENERATUM on its FIRST
  line (from the index) (hook smoke 19, born red); the generators
  capsula_generare / runae / entitates / lexicon write GENERATUM;
  capsules 7, runae_tabulae.c, entitates_html_tabula.c,
  silva_lexicon_c89.{c,h} recommitted raw (same content), the
  silva/tessera amalgams regenerated (lexicon + runae inside; generata
  7 caught it before the commit: the gate worked); runae -probare and
  generata 2 EXACT, generata 8 new (entitates). Tested: HEAD raw,
  mensor_ui_struere does not dirty the tree. The hook was the cause of
  the 'generation -> formatting' shape; T5 no longer needs formatting
  for these families. OWED BY HAND: apps/forum/fumus.sh (GUI, ask
  Fran). Next: T1.
- 2026-09-30: T1 DONE 36970f18: a pure core (include/fabrica.h,
  lib/fabrica.c): kinds of input, a set hash (path NUL sha256, in path
  order), the aedilis manifest (unresolved -> FALSE named), the
  REGENERATION / REPORT judgement (fast mode NOT_JUDGED; the write
  directory EMPTY by the seam's contract), a stable Kahn order. Test
  55/55 over the in-memory seam. A plant finding: the permutation
  assertion did not pin the path; renaming pins it (worklog
  lib/fabrica.worklog.md). Names: FABRICA_ACTIO_INSTITUTIO,
  FabricaProvenientia. Next: T2 (the declarations dialect; names from
  Fran).
- 2026-09-30: T2 DONE 6077db28: the declarations dialect (Fran's names
  approved): fabrica.stml v2 (subsystema via=), aedificatio.stml per
  subsystem (canon aedificatio.canon, registered); the readers
  fabrica_declarationes_legere / fabrica_subsystemata_legere with
  'path:line' locations; the reader also refuses a duplicate title (the
  canon cannot). Test 88/88; plant minimum=1 as predicted. Glossary:
  subsystema. Next: T3 (bin/fabrica + bootstrap).
- 2026-09-30: HIT: 2026-09-30, in T3 itself: a plant built in
  tools/fabrica.c, the source restored by cp IN THE SAME SECOND the
  object was compiled -> the struere.sh generated by aedilis (staleness:
  source -nt obj) recompiled nothing, bin/fabrica KEPT the plant, the
  smoke stayed red with the source restored byte for byte. 'successful
  build, stale artifact, no error' in action. Remedy here: touch +
  rebuild. The real remedy: slice 2 (objects by hash in
  build/aedilis/obiecta).
- 2026-09-30: T4 DONE a48ffd3e: the amalgam chain (9 artifacts, three
  subsystems) declared; FABRICA_SCRIPTURA in five scripts; -plenus 42 s,
  9 fresh; agreement with generata 7 on a valid plant. Findings:
  fontes_generata.h reads itself; excludenda links build/ objects warmed
  by amalgamare (an input in build/, declared now, its freshness by mtime
  until slice 2); generata 4 reports a break as STALE (T8). Inputs not
  yet complete (closures of the roots): T6 step 3. Next: T5 (root
  generated files: lexicon, numeri, runae, entitates, silva tables,
  capsules 7).
- 2026-09-30: T5 DONE 98d6bac6: 35 artifacts declared (the amalgam
  chain + lexicon, silva tables + c89.canon, numeri latina.h, runae,
  entitates, capsules 7); -plenus 78 s all fresh; three plants as
  predicted, two outside the old gates (new cover: silva tables,
  capsules). Two capsules with no TOML not declared -> 01M3R27R5J. Next:
  T6 (sqlite cache + input closures; step 3 measurement).
- 2026-09-30: T7 part I DONE e68a8aac: -provenientia
  (include/provenientia.h, lib/provenientia.c,
  tools/provenientia_scribere.sh, fabrica_actionem_sigillare);
  bin/fabrica (built twice) and bin/manus REPORT FRESH. THE ORIGINAL
  DISEASE CAUGHT: lib/manus.c changed -> bin/manus STALE, with the
  remedy. Smoke 11/11 (10: -provenientia from any dir; 11: digest ==
  report). Next: T7 part II (mensor, mensor_ui, stml, aedilis, natura 4,
  canon 2, briar, spectator, silex).
- 2026-09-30: T7 DONE (944afe57 part IIa, b12d0007 part IIb): 15
  installed binaries answer '-provenientia' and are judged FRESH. A hole
  closed: the main source (the manifest's scope) was never in the
  digest. silex_struere broken since 74642c4f (a duplicate symbol);
  fixed. OPEN: (1) freshness of the embedded corpus of briar/silex
  ('rebake after lib/'): a tree input or a corpus action (a question
  for Fran); (2) fast mode 6.0 s > 2 s: a per-run hash cache proposed
  (inputs hashed per output; the corpus capsule 49 MB three times).
  Next: T6 (after a decision on these).
- 2026-09-30: e7881679 (Fran's decisions after T7): a per-run hash cache
  (FabricaSutura.sigilla; fabrica_suturam_parare after a Bus error from
  an unset member) -> fast mode 1.66 s warm; an input kind 'plagulae'
  [files] (grade 0, suffixes) watches the embedded corpus of
  briar/spectator/silex; a plant in lib/qr.c (no closure) makes only
  the three stale: 'rebake after lib/' COVERED. Next: T6 (sqlite cache,
  'cacheable').
- 2026-11-04: HIT: negotia T2 plants (by hand, tools/negotia.c): plants
  2 and 3 of the same length, written in the same second; struere.sh
  (mtime) kept plant 2's object, plant 3 'survived' for a false reason.
  Remedy: a 1.2 s pause before writing and restoring
  (build/plantae_negotia_t2/plantae.py).

## Original (Latin)
titulus:

    Fabrica: annotatio DECLARET artificium + recipe, non semitam exitus (staleness tacita mensurata bis)

corpus (exactly as stored):

INTUITIO FRANIS (2026-08-13, dum atrium designatur): pars aedificandi speculi
"sonat ut consideratio generationis codicis - silva et pares STML in commentariis
sustinent; fortasse stratum generationis + annotationis volumus in quo aliquid
DECLARAMUS et stratum id invenire et recte aedificare potest".

LACUNA PRAECISA. Vocabularium IAM EXSTAT partim:
  <aedilis corpus="lib/x.c"/>      (~VIII capita)
  <aedilis obiectum="build/..."/>  (tools/silex.c, apps cum speculo)
  <aedilis vexillum="..."/>
et manifestum-spec origines IAM nominat: derivatum|aedilis.stml|FABRICA|
annotatio|oraculum. Ergo notio 'a fabrica productum' in lingua sedet - sed
nulla fabrica exsistit.

Quod annotatio hodie declarat SEMITA EXITUS est. Nihil declarat RECIPE nec
INGRESSUS. Ergo nihil scire potest an artificium STALUM sit.

EVIDENTIA MENSURATA (duo defectus eiusdem formae, independenter inventi):
 1. mensor_ui_struere.sh capsulam PRIMUM regenerare debet - index.html mutare
    et cum aedile solo reaedificare aedificationem FELICEM dat quae paginam
    VETEREM currit.
 2. silex_struere.sh build/*.o nectit et ea NUMQUAM reaedificat (custodia eius
    probat build/ non-vacuum esse, non recens) - fontes recentes + logica
    stala, et -versio recte apparet.
Utrumque: "aedificatio felix, artificium stalum, nullus error." Id est forma
quam stratum tolleret.

Et natura IAM solutionem propriam aedificavit: tools/natura_canones.sh -probare
cum EXITU III = 'canones recentes sed LECTORES stali'. Catena duorum graduum
manu facta - probatio quod problema verum est.

PRODUCTORES HODIERNI (quattuor, quisque cum invocatione et staleness ad hoc):
  capsula assetorum (bin/capsula_generare <app>.toml)
  capsula fontium speculi (tools/speculum_generare.sh)
  lectores canonum (tools/canon_coquere.sh, natura_canones.sh)
  fontes generati (tools/*_fontes_generare.sh)

FORMA PROPOSITA:
  /* nunc  */ <aedilis obiectum="build/speculum/villa/capsula_speculi_villa.c"/>
  /* fabr. */ <aedilis fabrica="speculum" nomen="villa"/>
Ex eo aedilis semitam DERIVAT (mos), recipe NOVIT, ingressus novit (clausura
app - quam iam computat per --partes), ergo staleness IUDICARE potest.

PARS DURA NON EST DECLARATIO SED INGRESSUS. Declarare facile est; scire quando
sordidum sit poscit ut quaeque fabrica ingressus suos declaret. Speculo
ingressus = clausura fontium app, quam aedilis IAM machinatur - ergo aedilis
sedes recta est.

CUSTODIA PURITATIS: aedilis.h dicit "Machina PURA est". Eam producta EXSEQUI
facere puritatem frangeret. Ergo: aedilis NUNTIET quid stalum sit ET MANDATUM
QUOD ID SANET (mos domus - diagnosticum codicis 85 mandatum suum fert);
scriptum tenue exsequatur. Machina iudicat, non agit.

DIFFERENTIA A MAKE/NINJA (et cur aedificandum, non adoptandum): declaratio in
FONTE C iuxta rem quae eam poscit vivit, per silvam inventa - non in tabula
aedificationis separata quae aberrat. Eadem proprietas quae <aedilis corpus=>
hodie bene operari facit.

ATRIUM NON OBSTAT. Campus 'fontes' in AtriumConfiguratio omissionem VISIBILEM
facit (mensor_ui speculum ELIGERET carere, non oblivisceretur) - quod vitium
hodiernum est. Fabrica id gratis postea faceret; atrium primus consumptor esset.

## Audit (2026-12-15)
verdict: superseded (in substance largely done, in another form)
evidence: the idea (declare each artifact's inputs, outputs and recipe;
  judge staleness by content hash; the machine judges and a wrapper
  heals) was built as fabrica: bin/fabrica iudicare / sanare
  (tools/fabrica.c:4-5, lib/fabrica.c, lib/fabrica_sanare.c),
  lib/thesaurus.c (the store), lib/lectiones.c, and per-subsystem
  aedificatio.stml documents with ingressus/exitus (inputs/outputs),
  e.g. the capsule chain at aedificatio.stml:481-505; fabrica.stml
  lists the subsystems. Its child tasks are recorded done in this
  ticket's own list. The exact form proposed here, a C-comment
  annotation <aedilis fabrica="speculum" nomen="villa"/>, was not
  adopted: no source uses '<aedilis fabrica=', and about 40 files still
  use <aedilis obiectum=...> (an output path only).
suggest: close as superseded by the fabrica program, or keep only as
  the parent of its still-open children (the capsula_generare size
  question, the scrinium NULL question, 'beyond scripts', cold traces)
