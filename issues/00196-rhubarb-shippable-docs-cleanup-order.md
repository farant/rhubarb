<!-- issue 00196 | source: tabularium 01M32R6PSN7WSJN5NWSDTYF607 | written 2026-12-15 -->
# Rhubarb as a shippable artefact: cleaning up the markdown documents and the necessary building stones (order of steps)

slug: rhubarb-shippable-docs-cleanup-order
tabularium id: 01M32R6PSN7WSJN5NWSDTYF607
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-21   last event: 2026-09-21
tags: visio, documentatio, distributio, silex, md, consilium
within: "rhubarb docs and organization" (a regio [region], no status;
  01M37HMGWYTF1MGAD0W3FTH205)
blocked by / blocks / follows / relates to:
  blocked by: "The root suite is not green in a COLD tree: three classes
    of UNcommitted input (fixa/simplex, data/combinado.log,
    officina/build/census/*.census in the stml golden corpus)" (clausum,
    closed)
  builds on (aedificat-super): "Silex: one distribution binary - the
    sources of all libraries inside it (capsula), and a VCS seed" (a
    nota [note], no status)
  related (this ticket side a): "Text addressing: sentence locations
    from hash + minting order with redirects (a general library; first
    case Lapide, adopted into markdown)" (parcatum, parked)

## Description
FRAN 2026-09-21: the motive under today's threads (tabularium/Beads,
text addressing, projections) = to clean up the documentation and all
the markdown, and to tidy rhubarb itself as a shippable artefact - what
building stones are necessary? Conversation only; nothing decided.

MEASURED: tracked markdown 1237 files, 21.0 MB = project-specs 306
(31 %), knotapel 621 (28 %), episodes 56 (12 %), worklogs 146 (11 %),
phase-logs 6 (7 %), docs/ 30 (4 %, of which 26 in old/), root 13 (2 %),
README/index 24 (1 %), CLAUDE.md 12 (1 %). So the LIVE documentation a
user of the artefact would read ~ 6 % of bytes; 94 % workshop papers
(history, research, showcase, plans). The whole tracked tree 7547 files,
170 MB, 39 top-level directories. Headers in include/ 184, of which 181
have a substantial leading comment (3 thin) - the real API documentation
lives IN THE HEADERS; current docs/ = 4 files.

REFRAMING I - 'shippable' IS ALREADY DEFINED (note 01KZ4Y9A8T,
2026-08-04): the monorepo = the FACTORY, silex = the struck artefact
(a capsula [bundle] of sources, scaffold, renewal through three seals),
projects = consumers. So the scope of the cleanup = the BOUNDARY OF THE
CAPSULA, not the whole monorepo; most markdown is never shipped - it
needs CLASSIFICATION, not cleaning.
REFRAMING II - one primitive under everything: DERIVED CONTENT WITH THREE
SEALS (sent-then / present-now / source-new; a difference = hand-edited
= a wound). The silex note already said so: 'THE SAME PROBLEM SOLVED
TWICE TO BE SOLVED ONCE'. It serves: renewal of vendored libraries
(shipped in silex renovare), generated files (_coctum, canon), projected
blocks in documents, Lapide translations (the seal of the source
sentence at the time of translation).

ORDER OF STEPS (Claude's recommendation):
STEP I - things that BLOCK shipping: (a) a COLD-TREE gate - open
question 01M1QEETQY: the root suite in a fresh clone is NOT green, the
goldens pin the disk state of one machine; (b) a capsula manifest -
which libraries/headers/tests/documents are shipped (aedilis [the build
tool] gives closures; parked item Fabrica 01KZYN4VPZ); (c) an API
reference PROJECTED from the headers (184 headers, the caput tool
already exists) with a freshness gate in the manner of c89.canon - no
manual duplication.
STEP II - document hygiene, cheap: (d) a document's TENSE declared
(live / historical / research / not-a-product) by a directory convention
+ a mark; (e) a rot lint on LIVE ones only (22 absences today); (f)
status out of prose into tabularium (Beads threads); (g) the root to be
put in order (13 mixed md files). A quality gate ALREADY exists: the
newcomer regeneration over rhubarb.census (the census-seed memory) - an
agent without context receives only the document.
STEP III - the address library (parked item 01M32P1023): valuable,
especially for Lapide, but NOT a prerequisite for shipping; a subtle
thing should not block a simple cleanup.

## Notes
- 2026-09-21: FRAN'S CORRECTION 2026-09-21: even if silex is the
  vehicle, the ORGANISATION of files/directories and the DOCUMENTATION
  of files are things in themselves - rhubarb should become the STANDARD
  LIBRARY of an ecosystem where people learn C89 and build their own
  tools (silex = the all-in-one tool), and it will ALWAYS be a monorepo
  in which agents work. So 'scope = the capsula boundary only'
  (reframing I above) was TOO NARROW: the source tree carries three
  roles - it feeds the capsula, it is a TEACHING TEXT, it is the AGENTS'
  WORKSHOP; the latter two read the tree DIRECTLY.

  MEASURED: include/ has 184 FLAT headers, include depth 0-12 (13 layers
  invisible in the directory: 0:2, 1:10, 2:8, 3:49, 4:13, 5:19, 6:30,
  7:17, 8:10, 9:17, 10:4, 11:3, 12:2); the de facto core by fan-in:
  latina 187, piscina 168, chorda 152, xar 88, internamentum 50,
  chorda_aedificator 48, tabula_dispersa 28. Tracked top-level
  directories with neither README.md nor CLAUDE.md: 19 of 33 - among them
  include, lib, docs, tools, probationes, project-specs, natura, gesta,
  apps (the very DOORWAYS). Headers well commented (181/184). RESOURCES
  already present: oratio/glossarium.stml (1014 entries, under the
  canon) + a word lint at commit = every identifier word has a gloss
  source; 46 literate .thistle scripts (briar, facies -html); the 'school
  grade' laboratory (scala); ../silicetum = a real consumer.

  THREE AUDIENCES, ONE reference layer: all need a map with levels, a
  per-library reference, a glossary, one worked example - projected once
  it serves all. They differ in the top layer: LEARNERS need order and
  'why' (what should I read first); AGENTS need reflexes, traps, gates
  (what bites). The agents' layer is developed (CLAUDE.md, worklogs,
  MEMORY, MCP, census seed); the learners' layer is almost ABSENT.

  STONES ADDED: (1) a DERIVED MAP - levels from the include graph
  (aedilis/legati), not MAP.txt by hand (thing struck 01M1F8M5XY:
  hand-kept indexes bit three times in one day). (2) DIRECTORY DOORWAYS
  - a README per directory: a generated skeleton (what is here, how
  many, levels) + a paragraph of intent from the author; a lint 'tracked
  directory without a doorway'. (3) A CLASS declared per header (core /
  domain / app) by an STML annotation in the header comment - the
  capsula manifest AND the map are derived from it. (4) STABILITY
  declared per header + a gate: differre [the unit diff] makes a
  SUBSTANTIVE change of prototype in a stable API red unless a cause is
  named (the law of goldens carried over to the API; Steenberg:
  interface first). (5) A GLOSSARY PROJECTED per header ('words of this
  API') from the house glossary + dictionary - for a learner who does
  not know Latin. (6) EXAMPLES: probatio_x.c as the canonical example;
  thistle scripts as a running TUTORIAL form. (7) include/ should STAY
  FLAT (the custom of C libraries; the graph changes, include paths and
  all scripts would be touched) - a derived map in place of physical
  subdirectories; Fran's decision.
  Because agents read EVERYTHING, classifying documents by tense
  (live/historical) is all the more necessary.
- 2026-09-21: FRAN 2026-09-21: 'what do you think is IDEAL in general?'
  - Claude's SYNTHESIS (a recommendation, nothing decided).

  THESIS: the disease across all of today's threads is THE SAME - one
  fact written by hand in two places, one of which derives (status in
  MEMORY.md and plans; code copied into documents; module indexes;
  numbers in CLAUDE.md; a tabularium decision contradicted by the code;
  '_lt' versus 'la'). The house's medicine is likewise the same, and for
  code ARTEFACTS is already shipped very well (cooked registries, canon,
  fontes_generata, tabula.md, declared-and-derived diagnostics): ONE HOME
  FOR EACH FACT, everything else DERIVED, a gate comparing the OUTPUT.
  Ideal = extending the doctrine from code to KNOWLEDGE (documents,
  status, structure).

  PRINCIPLES: (1) a home per kind of fact - what the code IS lives in
  the code (headers, registries, annotations); what state work is in
  lives in TABULARIUM; why/narrative/history in dated append-only PROSE
  that never claims the present; orientation (how to think here, what
  bites) in FEW live documents written by the author; maps, references,
  indexes, glossaries, status lines, numbers = PROJECTED. (2) the
  author's intent in the text, the machine's state in the log. (3) live
  documents few and small, historical ones many and frozen; tense
  DECLARED; lint on live ones only. (4) derived beats declared, measured
  beats asserted. (5) one point = the COMMIT (gates, mintings, closing
  of tasks, lineage). (6) SHIPPABLE = survives two cold starts: a cold
  MACHINE (a fresh clone passes the suite) and a cold READER (an agent
  without context orients itself from the documents - the newcomer gate
  already exists). (7) on request, never everywhere; promotion by
  measured use. (8) EVERYTHING should degrade to plain text that a person
  reads WITHOUT our tools - the tools will die before the texts (a
  millennium horizon); hence projected content stays in the file, plain
  lines not blobs, a self-standing log format. DIVISION OF LABOUR: the
  person writes intent, judgment, order (and should hold only that in
  their head); the machine keeps the derived things true.

  NOT TO DO: the address library first; physically reorder directories;
  migrate whole plans into tabularium (skeleton only); an expression
  language for projections; learners' documents written by hand in
  scala before the projected reference layer.

  ORDER: I the cold-tree gate. II a tabularium session (Fran's original
  proposal today): canonical verbs impedit/pars-de [blocks/part-of] +
  migration of 9 links, views READY and WAITING-FOR-FRAN, a commit closes
  a task, the markdown mention index (676), a seal on the symbol anchor,
  merge=union, the false vigil warning. III declarations in headers
  (class + stability) -> derived map + capsula manifest + directory
  doorways. IV reference and glossary projected from the headers;
  document tense + lint of live ones. V the learners' layer: an ordered
  path by levels with thistle scripts, written by HAND (order and 'why'
  cannot be derived). VI the address library, led by Lapide, adopted
  into markdown - by then the three-seal primitive and the log format
  already exercised in steps II-IV.

## Original (Latin)
titulus: Rhubarb ut artefactum navabile: purgatio documentorum markdown et lapides aedificii necessarii (ordo graduum)

corpus:
```
FRAN 2026-09-21: motivum sub filis hodiernis (tabularium/Beads, inscriptiones textuum, proiectiones) = documentationem et omnia markdown purgare, et rhubarb ipsum ut artefactum navabile mundare - qui lapides aedificii necessarii? Colloquium solum; nihil decretum.

MENSURATUM: markdown tractum 1237 plagulae, 21.0 MB = project-specs 306 (31 %), knotapel 621 (28 %), episodes 56 (12 %), worklogs 146 (11 %), phase-logs VI (7 %), docs/ 30 (4 %, quarum XXVI in old/), radix XIII (2 %), README/index 24 (1 %), CLAUDE.md XII (1 %). Ergo documentatio VIVA quam usor artefacti legeret ~ VI % octetorum; XCIV % chartae officinae (historia, investigatio, spectaculum, consilia). Arbor tracta tota 7547 plagulae, 170 MB, XXXIX directoria summa. Capita in include/ CLXXXIV, quorum CLXXXI commentum ducens substantiale habent (III tenuia) - documentatio API vera IN CAPITIBUS vivit; docs/ currentia = IV plagulae.

REFORMATIO I - 'navabile' IAM DEFINITUM est (nota 01KZ4Y9A8T, 2026-08-04): monorepo = FABRICA, silex = artefactum percussum (capsula fontium, scaffold, renovare per tria sigilla), proiecta = consumptores. Ergo scopus purgationis = LIMES CAPSULAE, non monorepo totum; plurima markdown numquam navantur - CLASSIFICATIONE egent, non purgatione.
REFORMATIO II - primitivum unum sub omnibus: CONTENTUM DERIVATUM CUM TRIBUS SIGILLIS (missum-tunc / praesens-nunc / fons-novus; differentia = manu editum = vulnus). Nota silicis id iam dixit: 'PROBLEMA IDEM BIS SOLVENDUM SEMEL'. Servit: renovationi bibliothecarum vendicatarum (navatum in silex renovare), plagulis generatis (_coctum, canon), blocis proiectis in documentis, translationibus Lapidis (sigillum sententiae fontis tempore translationis).

ORDO GRADUUM (commendatio Claudii):
GRADUS I - navigationem OBSTANT: (a) porta ARBORIS FRIGIDAE - quaestio aperta 01M1QEETQY: suita radicis in clone recenti NON viridis, aurea statum disci machinae unius pinnant; (b) manifestum capsulae - quae bibliothecae/capita/probationes/documenta navantur (aedilis clausuras dat; parcum Fabrica 01KZYN4VPZ); (c) referentia API ex capitibus PROIECTA (CLXXXIV capita, instrumentum caput iam exstat) cum porta recentiae more c89.canon - nulla duplicatio manualis.
GRADUS II - hygiene documentorum, vilis: (d) TEMPUS documenti declaratum (vivum / historicum / investigatio / non-productum) per conventionem directorii + signum; (e) lint putredinis in VIVIS solis (XXII absentiae hodie); (f) status ex prosa in tabularium (fila Beads); (g) radix ordinanda (XIII plagulae md mixtae). Porta qualitatis IAM exstat: regeneratio advenae super rhubarb.census (memoria census-semen) - agens sine contextu documentum solum accipit.
GRADUS III - bibliotheca inscriptionum (parcum 01M32P1023): pretiosa, praesertim pro Lapide, sed navigationi NON praerequisita; ne res subtilis purgationem simplicem obstet.
```

## Audit (2026-12-15)
verdict: partly done
evidence: its blocker, the cold-tree question 01M1QEETQY, is now
  clausum (closed). A generated per-library reference now exists:
  docs/bibliothecae/ holds 273 pages, each marked "GENERATUM:
  docs/instrumenta/pagina_bibliothecae.py - noli manu mutare", last
  regenerated in fc12a0339 (2026-12-02); docs/ also has index, faq,
  agenda, formae, examen and other html pages. Directory doorways are
  still missing: include, lib, docs, tools, probationes, project-specs,
  natura, gesta and apps each have neither README.md nor CLAUDE.md.
  The figures are out of date: include/ now holds 517 headers, not 184.
  Per-header class/stability declarations, a derived map, and document
  tense marks were not looked for.
suggest: rewrite (refresh the figures; mark step I(c) and the reference
  layer as begun via docs/bibliothecae; keep the rest)
