<!-- issue 00076 | source: tabularium 01KYCKGJ6YNMHRHEK4MSYWTQGC | written 2026-12-15 -->
# Sententiae: location-addressed documents in the forum - the book as the thing, the tree as a projection

slug: forum-sententiae-addressed-documents
tabularium id: 01KYCKGJ6YNMHRHEK4MSYWTQGC
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-25   last event: 2026-07-25
tags: forum, sententiae, visio, apps
within: none
blocked by / blocks / follows / relates to:
  - fulfils: first-class sententiae: parsed into addressable points [wanted, apertum = open] (01KYAJX10HR1EY1AGCQBEANN60)

## Description

From a conversation with Fran 2026-07-25: a new form in the forum application. Fran writes documents as LOCATION-ADDRESSED OUTLINES (example: de-imagine.md, 273 sentences, 14 parts, locations like 4.obj.1.1). Goal: insert the paper, resolve it into a structured projection, so that individual sentences can be commented on, marked, searched, cited (DI/4.obj.1.1).

FOUNDATIONAL DECISION: the book (verbatim markdown) = THE TRUTH; the sentence tree = A REBUILDABLE PROJECTION. The same as tabularium.jsonl (truth) to .db (projection). Three consequences: (I) the reader can be improved forever without data migration; (II) anchors attach to the location AS WRITTEN BY THE AUTHOR + a text seal, NEVER to what the reader generates - otherwise the history of comments gets bound to a reader version and (I) dies; (III) resolution is ONE-WAY - the text is edited, projected sentences never are; so the reader never has to become a typesetter.

THE FORM IS AN API (Steenberg): the markdown convention lives in Fran's fingers and in the 273 existing sentences; the reader can change for free. So always cleverness of the reader before a change of form.

FINDINGS FROM MEASUREMENT (not from guesswork): all locations begin at column zero, nesting is ENTIRELY in the location, never in indentation - 273 without exception. So a core of ~15 lines. THREE TRAPS: (1) tags extend across continuation lines - a line-by-line extractor found 2 of 8 retractions and SILENTLY reported success; so a fixed order: JOIN continuations, then extract tags; (2) location segments are number-OR-name ('obj' 21 times) - a digits-only grammar loses all objections; (3) not every bracket is a grade (15.1 carries a grade AND a free annotation).

GRADE VOCABULARY (Fran's rule): whatever [name] appears before the first sentence in the preface = a declared grade, deduplicated. Positional, not phrasal - so it survives rewording of the declaring sentence, and needs no change of form. VERIFIED: the preface yields exactly 8 grades, no false positive, no undeclared grade in the body.

24 questions over 5 rounds. Main decisions: verbatim monospaced rendering + margin; comments = ordinary forum entities with an anchor; anchors to WHOLE sentences only; insertion = a gate that NAMES the damage before it writes; seal = the text with normalised spaces, grades excluded (Fran hand-wraps at 70 columns, so a byte seal would flag every paragraph for one word); canonical siglum (DI), slug alias; internal cross-references live at once, external ones come alive when the book of that siglum arrives (MS = Fran's own Magnetic Sector); named segments OPAQUE in v1; generated views WITH reconciliation against hand-written parts (the paper stays sovereign); a limbo for comments on deleted sentences.

Fran chose ALL four bundles in v1 - so v1 is big, laid out inside in steps S0-S7 in dependency order. S0 (reader) + S1 (seal + motion discrimination) are pure functions over text and carry ALL the risk: to be tested hard and completely before any UI.

Papers: project-specs/sententiae-interview.md (raw Q&A), project-specs/sententiae-spec.md (spec v1). Next: code exploration -> spec-v2.

## Notes

- 2026-07-25: CODE EXPLORATION DONE 2026-07-25 -> project-specs/sententiae-spec-v2.md. Four parallel explorers (forum UI, kinds+store+FTS, anchors+gesta, reader substrate). 7 of 9 open questions closed, most by EXPERIMENT in a staging store, not by reading alone.

  MAIN ANSWERS: (I) an anchor's `genus` field is an OPEN STRING, never validated - `locus` works today without any change to gesta (proven live: accepted, stored, returned). But an unknown kind is SILENTLY inert - it is returned, resolves nothing, emits no CAUTION. So storing = no code; resolving + reporting motion = entirely new code, at the cleanest seam I found (one `else if` in _ancoras_reddere before :1001). (II) NO size cap below 64 MiB; 45,144 bytes stored and automatically FTS-indexed; forum.db ALREADY carries 51,473 bytes. (III) link verbs are OPEN - cites/responds/refutes work today, 11 verbs already live in the table, back-links are returned automatically. (IV) NO stemming in FTS at all (not 'English only') - 'misericordia' does NOT hit 'misericordiam'; prefixes needed.

  CORRECTIONS TO SPEC v1: (a) the location grammar was WRONG - the first segment must be NUMERIC, otherwise any English word ending in a full stop matches (275 instead of 273; two false ones in the preface); and the preface ends at the first FENCE, not at the first line that imitates a location - the naive rule truncates the preface at line 15, IN THE MIDDLE of the grade-declaring sentence, destroying the vocabulary and the sigla table WHILE reporting success. (b) `via` [path], NOT `nid`, is the pattern: nid MINTS identity into the artefact itself (identitates.sh -scribere rewrites the file), which §II.3 forbids - and so nid can lack motion. Only via carries a real seal and makes a real comparison. (c) `mutatio` on `fons` is CLEAN (proven), provided the kind declares the field - the rule that generalises is "declare the field, then the change is clean", NOT "always a note"; villa used notes because it had no declared field. (d) `status` is a RESERVED key (there are 8, not 2) - use `status_libri`. (e) a SHA-256 seal via sigillum.h, never a 32-bit family (collision = a LYING anchor).

  WHAT THE MACHINE DOES NOT HAVE: (1) NOTHING sweeps anchors - _ancoras_reddere has one caller (res non-breviter); motion appears only when a human opens one thing fully. (2) anchors are FTS-INVISIBLE. (3) A MISSING seal IS SILENT - an unsealed anchor is indistinguishable from a verified one. So the insertion gate (§V.3) CANNOT be built on the existing machine: "which anchors point into this document" is a question nothing can answer. This is the biggest truly new work, in S4.

  CLAUDE.md IS WRONG about kind collision: "inspect the addere response for 'already taken'" does NOT work through the MCP path - the response is a clean success, the violation is buried in notes. The app must inspect the `genera` table BEFORE writing. A live clobber demonstrated: a colliding definition seized the schema, then a legitimate entity was judged against the SEIZED schema and every real field reported 'outside fields' - as a note, so the entity was created anyway.

  Defects filed: 01KYCMPY96 (forum.sh does not build the bundle), 01KYCMQ7EJ (_indicem_onerare never retries), 01KYCMQMED (legere/res dump the whole data).
- 2026-07-25: S0 + S1 COMPLETE AND GATED (2026-07-25, commit a31c686). include/sententiae.h + lib/sententiae.c + probationes/probatio_sententiae.c + 4 fixtures. 81 asserts; root suite 106 -> 107. Censor CLEAN, examen ACCEPT, clean compile on the first try under full flags. de-imagine.md itself is now in the repository (Fran agreed).

  TWO DESIGN FAULTS, CAUGHT IN DIFFERENT WAYS - both memorable:

  (I) PARENS_ABEST [parent missing] as a STRUCTURE fault would have blocked the real document on the FIRST RUN. Nine locations have no parent, all of the form X.obj.1 (4, 7, 10, 14, 15 twice, 18, 24 twice): a NAMED segment introduces a level that has no owning point - '4.obj' never exists, '4.obj.1' is the first objection. Demoted to an ANOMALY and narrowed so it fires only when all segments of the parent are numeric (so '1.1.1' without '1.1' is still caught). It fires zero times on the corpus, which is right. KEY POINT: found by QUERYING THE CORPUS before implementation, not by running the reader - otherwise it would long have looked like a READER fault.

  (II) There are SEVEN retractions, not EIGHT. The test was broken; THE READER WAS RIGHT. Line 17 of the preface is a vocabulary DECLARATION ([retracted: ...] with a literal ellipsis), not an applied grade. A confusion between DECLARING a grade and APPLYING it - which is the very distinction this reader is built around, and which 'grep -c' cannot have. The number had been written in the spec, in the conversation, in the header, in the interview paper; all corrected. The trap is SHARPER than written: of the 7 retracted, SIX extend across lines, so a line-by-line extractor finds only ONE (not two of eight).

  OTHER: _pendentem_condere extracted BEFORE the first compile (three places close a sentence; a divergence among the three would produce a false seal and so a LYING anchor). 'duplex' as a variable name - the third firing of the macro class in two days, a receipt placed in 01KXTRM0DB with the censor's form of failure (it SAW the break, listed eight macros none of which was at fault, reported 'CLEAN'; clang named it at once).

  NEXT: S2 = the store (kind 'liber' [book], a collision guard that must read the GENERA table not the addere response, the insertion/change path). The reader is complete and gated; nothing below it should derive its behaviour again.
- 2026-07-25: S2 COMPLETE (2026-07-25, commit 492f52c). probationes/probatio_sententiae_horreum.c, 32 asserts; suite 107 -> 108.

  DEVIATION FROM THE PLAN: spec-v2 laid out S2 as 'JS only, headless' - that combination DOES NOT EXIST (the forum's JS lives inside index.html, there is no headless shell). So a C gate through cliens_tabularii [the tabularium client] against an ephemeral daemon, the form borrowed from probatio_villa_agens.c. Better because probationes/ is swept by the runner and apps/ is not.

  WHAT IS PROVEN: a 45 KB document through JSON encoding (TWICE - 'datum' is a string containing JSON), through the wire, through SQLite, and back - BYTE FOR BYTE the same, and all 273 seals match. The exploration had proven that insertion does not err; this gate proves the text SURVIVES. The distinction matters because the seal is computed over text: one byte changed = every seal changed = every anchor broken.

  THE GATE FOUND A FAULT IT SUFFERED ITSELF: first run 29/30. The collision section (a second definition, same key, NO fields) seized the kind's registry, and _campos_iudicare does not judge a kind without fields AT ALL - so the judgement section two sections later silently broke. The blast radius the exploration described, reproduced by chance within minutes of writing.

  The order is now DELIBERATE and the sequence ASSERTED (IV judgement lives -> V collision erases -> VI recovery restores). Section V is now the most valuable of the whole gate: the complaint written had been 'the response does not report the collision'; the REAL cost is 'a colliding definition silently extinguishes field validation for EVERY entity of that kind, and nothing anywhere says so'. A correction of prose turned into a GATE.

  LAW ABOUT TESTS (new, general): sections can have an order dependency through SHARED STORE STATE, and the symptom can be two sections away from the cause. Bracketed cells LOOK independent and are not when they share a daemon.

  THIRD RECEIPT in 01KYB29BC6: 'compile_tests.sh | grep' returns nothing (ANSI bytes), and an empty grep SILENTLY exits 1 - so 'no tests ran' is indistinguishable from 'all passed'. Even stripping ANSI in a live pipe failed; the only reliable form is to redirect into a file and then strip.

  NEXT: S3 = rendering (the reading view). STEP ZERO: apps/forum/forum.sh does NOT build the bundle (01KYCMPY96) - every edit of index.html stays invisible until it is regenerated by hand.
- 2026-07-25: S3 COMPLETE (2026-07-25). Commits: 09de031 (S3a handler + gate), 172b1a6 (S3b rendering + insertion), a2a843d (grade tinting), ed10508 (forum.sh builds the bundle - closes 01KYCMPY96). FULL smoke; suite 108/108. FRAN TESTED IT LIVE against the real document.

  UI: a sixth table 'Sententiae'. Index of books -> 'insert document' (a NEW book only; the document is PARSED before writing, so a structure fault never enters the store) -> reader. A VERBATIM column (one overlay line per source line, white-space:pre, the margin shows the LOCATION not the line number), sidebar (14 parts + first-level questions, whose text is cut from the SOURCE by line number), a jump box, a header with badges, grades TINTED.

  THE TABLE HAS NO POLLING - deliberately: documents do not change unless you insert, and polling every 2 seconds would drag 45 KB per document (the box is 256 KB; 5 documents saturate it, a sixth gives an EMPTY page). They are loaded when you enter the table, parsed when you open. §XIV is avoided, not mitigated.

  RENDERING FROM THE SOURCE, NOT FROM THE TREE: the handler deliberately does NOT return the sentence text (the response would duplicate 45 KB for no consumer). The tree says only WHERE the locations are and what they mean - locations, lines, grades, SEALS. Verbatim by construction, not by discipline.

  THREE FINDINGS IN THE APPLICATION LAYER:
  (1) json_chorda_creare does NOT copy bytes (_literis copies). Given a STACK box => a HANG, not a crash nor a rejection: the series wrote the bytes received, the overlay could parse nothing, the promise never resolved, the catch never fired. Law in debugging-lessons (corrupt-response-hangs). The header of sententiae.h itself preaches the law 'no view outlives' - I violated it myself one layer up.
  (2) forum.sh did not build the bundle, AND fumus.sh [the smoke test] builds through forum.sh - so the only gate the forum UI has was testing a STALE UI. It was latent, which is worse.
  (3) THE ZERO-COLUMN LAW NOW HAS THREE CONSUMERS: the reader, the dimming of retracted items (the first form resolved only blank lines => a fence after a retracted point inherited the dimming), the grade tinter (open-bracket state). Three consumers = a grammar of the form, not a detail of the reader.

  SMOKE VISIBILITY GATE (permanent, added in S3a): the catch sends the message back through 'mittere' because the C prints sent bodies to stderr. It paid for itself twice within an hour - once diagnosing the hanging fault, once when the tinting assertion named itself. Before, a broken assertion was INDISTINGUISHABLE from a hang.

  NEXT: S4 - the 'locus' anchor resolver + the damage preview gate. The ONLY part whose machine does not exist: nothing answers the question 'which anchors point into this document'. OPEN DECISION, to be MEASURED not guessed beforehand: a LIKE scan over res.datum or a materialised anchor index. The kind 'locus' itself is free (an open string, proven live); resolution and motion reporting are new code, in one 'else if' inside _ancoras_reddere. Follow 'via', NOT 'nid'; read into 'pn', never into t->piscina.

## Original (Latin)

titulus: Sententiae: documenta locis inscripta in foro - liber ut res, arbor ut proiectio

corpus:

Ex colloquio Franis 2026-07-25: forma nova in applicatione fori. Fran scribit documenta ut SCHEMATA LOCIS INSCRIPTA (exemplar: de-imagine.md, CCLXXIII sententiae, XIV partes, loci ut 4.obj.1.1). Propositum: chartam inserere, in proiectionem structuratam resolvere, ut singulae sententiae commentari, notari, quaeri, citari possint (DI/4.obj.1.1).

DECRETUM FUNDAMENTALE: liber (markdown verbatim) = VERITAS; arbor sententiarum = PROIECTIO REAEDIFICABILIS. Idem quod tabularium.jsonl (veritas) ad .db (proiectio). Tres consecutiones: (I) lector emendari potest in perpetuum sine migratione datorum; (II) ancorae ad locum AB AUCTORE SCRIPTUM + sigillum textus adhaerent, NUMQUAM ad id quod lector generat - aliter historia commentariorum versioni lectoris colligatur et (I) pereat; (III) resolutio UNIUS VIAE - textus emendatur, sententiae proiectae numquam; ita lector numquam typographus fieri debet.

FORMA EST API (Steenberg): conventio markdown in digitis Franis vivit et in CCLXXIII sententiis exstantibus; lector mutari potest gratis. Ergo semper astutia lectoris prae mutatione formae.

INVENTA EX MENSURA (non ex coniectura): omnes loci a columna zephyro incipiunt, nidificatio TOTA in loco est, numquam in indentatione - CCLXXIII sine exceptione. Ergo nucleus ~XV linearum. TRES DECIPULAE: (1) tags per lineas continuationis extenduntur - extractor per lineas II ex VIII retractationibus invenit et TACITE successum nuntiavit; ergo ordo fixus: continuationes IUNGERE, deinde tags extrahere; (2) segmenta loci sunt numerus-AUT-nomen ('obj' XXI vicibus) - grammatica solis digitis omnes obiectiones amittit; (3) non omne uncinum gradus est (15.1 gradum ET annotationem liberam fert).

VOCABULARIUM GRADUUM (regula Franis): quodcumque [nomen] ante primam sententiam in prooemio = gradus declaratus, deduplicatum. Positionale, non phrasale - ergo reformulationem sententiae declarantis superstes, et nullam mutationem formae poscit. VERIFICATUM: prooemium exacte VIII gradus reddit, nullum falsum positivum, nullus gradus in corpore indeclaratus.

XXIV quaestiones per V rotas. Decreta praecipua: inscriptio verbatim monospatiata + margo; commentaria = entia fori ordinaria cum ancora; ancorae ad sententias INTEGRAS solas; insertio = porta quae damnum NOMINAT antequam scribat; sigillum = textus spatiis normatis, gradibus exclusis (Fran ad LXX columnas manu involvit, ergo sigillum per octetos omnem paragraphum ob unum verbum notaret); siglum canonicum (DI), slug alias; remissiones internae vivae statim, externae vivescunt cum liber eius sigli advenit (MS = Magnetic Sector Franis ipsius); segmenta nominata OPACA in v1; visus generati CUM reconciliatione contra partes manu scriptas (charta sui iuris manet); limbus pro commentariis sententiarum deletarum.

Fran OMNES quattuor fasciculos in v1 elegit - ergo v1 magnum est, per gradus S0-S7 intus dispositum ordine dependentiae. S0 (lector) + S1 (sigillum + discretio motus) sunt functiones purae super textum et TOTUM periculum ferunt: ante omnem faciem duriter et integre probandi.

Chartae: project-specs/sententiae-interview.md (Q&A crudum), project-specs/sententiae-spec.md (specificatio v1). Sequitur: exploratio codicis -> spec-v2.

## Audit (2026-12-15)

verdict: partly done
evidence: S0-S3 exist at dd41b2c2e: include/sententiae.h,
  lib/sententiae.c, probationes/probatio_sententiae.c,
  probationes/probatio_sententiae_horreum.c, and apps/forum/forum.c
  includes sententiae.h with a _sententias_parsare handler (line
  226); project-specs/sententiae-spec.md and sententiae-spec-v2.md
  exist. S4 is not built: _ancoras_reddere in
  gesta/fontes/tabularium.c (line 1072) still branches only on
  anchor kinds "symbolum", "nid" and "via"; there is no "locus"
  branch, so locus anchors are still stored but never resolved, and
  nothing answers "which anchors point into this document". S5-S7
  not looked for beyond this.
suggest: rewrite (narrow to the remaining work: S4 locus-anchor
  resolver and damage-preview insertion gate, then S5-S7; record
  S0-S3 as done)
