<!-- issue 00061 | source: tabularium 01KY470XWJHZN0VXTEYB0YPPZB | written 2026-12-15 -->
# After the annotation ladder: named &name; entities and projections (derived views)

slug: annotation-named-entities-and-projections
tabularium id: 01KY470XWJHZN0VXTEYB0YPPZB
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-22   last event: 2026-09-21
tags: stml, silva, annotationes, visio
within: comment annotations (regio)
blocked by / blocks / follows / relates to:
  - akin to: Text addressing: sentence locations from hash plus minting order, with redirections (a general library; first case Lapide, domestication in markdown) [parked work, parcatum = parked] (01M32P1023ZESYY37MPHKS62X6)
anchors: res 01KY46ZFDG7A0AZCKRP81N63KH

## Description

Named futures from the parked ladder ticket (01KY3D7EJP, closed by decision 01KY46ZFDG) that do NOT wait on the QC gate:

(1) &name; ENTITIES - named singletons in annotations (spec paragraph 2.5, reserved): a unique thing cited across files by name, resolved like a nid [node id] but with a human name; use case = architectural concepts ("&piscina-ordo;", "&caller-init;") citable in intentions.

(2) PROJECTIONS - documents as derived views over the identity layer: a MAP.txt auditor (the map checked against the tree via nids), anchors for living documents, deep links in the mirror overlay (Cmd+Shift+D -> annotation -> unit), a seed for structural diff (a nid stable across edits = the identity for a diff).

(3) MIRROR-LANGUAGE CONVERGENCE - a .c file as a double document (the C89 tree + STML micro-documents); the stripper becomes a VIEW, not a tool.

NB: the selector-scoped contracts are NOT here - they live in 01KXTX7FA3; only the QC gate remains (QC = the next tract, blessed 2026-07-22).

## Notes

- 2026-09-21: FRAN 2026-09-21: does citation rot suggest a flow 'reference -> projection into markdown -> staleness lint / re-projection'? (Part (2) of this parked ticket, in concrete form.)

  MEASURED (silva.citata() today, by class of document): ABSENT 732 = SPECS (plans, spec, conversations) 516 + OTHER 118 + HISTORY (worklogs, phase-logs) 76 + LIVING (CLAUDE.md, README, docs) 22. MOVED 453 = other 338, specs 88, living 14, history 13. Of the 22 living ones, several are TRUE, not rotten: 'md_registrum.c' at md/CLAUDE.md:58, where the document itself says it 'no longer exists'; example names ('liber.stml', 'Q0001_something.md'). So the rot of MENTIONS in living documents is ~3% of the total; the rest are historical documents that are truthfully old.

  CLAUDE'S CONCLUSION: the flow is sound and its parts exist, but it should NOT be aimed at mentions. (1) THE TENSE OF A DOCUMENT must be distinguished: HISTORICAL (a closed plan, a worklog, a phase-log, a tabularium note) cites 'as it was then' - to be pinned to a commit, EXEMPT from lint, never re-projected (that would rewrite history); LIVING (orientation, README, docs) professes to describe the present - lint there. A plan passes from living to historical when it is CLOSED - its status in tabularium can tell the lint this. (2) WHAT TO PROJECT in living documents: copies of code (signatures, structs, registry tables), MEASURED NUMBERS (pins: '1,272/1,324'), command output in tutorials (doctest-style; imago_capere/conferre [image capture/compare] already gives a mechanism). A number should be projected from the PIN, not from a live measurement - otherwise a document that silently follows the pin becomes a dead gate. (3) THREE CLASSES OF FAILURE: scope moved/renamed (lineage known) -> the reference is healed by redirection; content changed -> re-projection, and the VERDICT on the difference decides: cosmetic = silently, documentary/substantive = the surrounding section is flagged for review (prose next to a fresh projection rots semantically - this is the most valuable signal); scope deleted (tombstone) -> red, a human decides. (4) FORM: a pair of HTML comments in markdown ('html' nodes selectable in the md parser - proven), the projected content stays IN THE FILE (a raw reader and a new agent without the tool can read it); grammar = STML in a comment (decision 01KY46ZFDG: new families = vocabulary, never grammar); re-projection = Textus/Editio.replace_inter (anchors preserved) already exists. The house pattern is the same as for whole generated artefacts (tabula.md, CENSUS.md, c89.canon: -probare / -scribere [check / write], 'compare OUTPUT never times') - here at the granularity of a BLOCK inside a hand-written file. (5) CAUTIONS: projectors = a small CLOSED set (text, signature, pin, command output), never an expression language (the canon's law); on request only (the MPS disease). briar has already done the reverse direction (fragments + transclusion, plan IV: the document contains code); this is the other direction (code into the document).

  What live rot ACTUALLY bit in this session, and what projection could have done: the frameset table in html/CLAUDE.md = a false ANALYSIS (not projectable); a stale 'NEXT' in MEMORY.md = STATUS (tabularium's job, not projection); 'StmlTokenContext has no pool' in the plan and the worklog = a false FACT about a struct - a projection of the struct would have shown it. One out of three.

## Original (Latin)

titulus: Post-scalam annotationum: entia &nomen; + proiectiones (visus derivati)

corpus:

Futura nominata ex parco scalae (01KY3D7EJP, clausum decreto 01KY46ZFDG) quae portam QC NON exspectant:

(1) ENTIA &nomen; - singleton nominata in annotationibus (spec par 2.5 reservatum): res unica trans plagulas nomine citata, resolutio ut nid sed nomine humano; casus usus = conceptus architecturales ("&piscina-ordo;", "&caller-init;") citabiles in intentionibus.

(2) PROIECTIONES - documenta ut visus derivati super stratum identitatis: auditor MAP.txt (mappa contra arborem verificata per nids), ancorae documentorum viventium, nexus profundi in velamine speculi (Cmd+Shift+D -> annotatio -> unitas), semen diff structuralis (nid stabilis trans editiones = identitas diff).

(3) CONVERGENTIA SPECULI-LINGUAE - plagula .c ut documentum duplex (arbor C89 + micro-documenta STML); stripper fit VISUS non instrumentum.

NB: contractus selector-scopati NON hic - in 01KXTX7FA3 vivunt, porta QC sola restat (QC = tractus proximus, benedictus 2026-07-22).

## Audit (2026-12-15)

verdict: partly done
evidence: the &name; sign has landed, but in the natura/canon world,
  not in C-comment annotations: decision 01KZPEXT74 (2026-08-10,
  "individuals migrate to '&nomen;'") and lib/canon.c:780 / :1449,
  include/canon.h:236 ("forma sigillata verbatim: &nomen;"). No
  '&piscina-ordo;'-style entity found in lib/, include/ or silva/; no
  MAP.txt auditor found (grep 'MAP.txt' in tools/, silva/instrumenta/,
  lib/, apps/: none); no markdown projection/staleness-lint tool found.
  Part (3) (the stripper as a view) not looked for in depth.
suggest: rewrite - say that &name; now exists for natura individua
  (01KZPEXT74) and narrow the ticket to (a) &name; inside C-comment
  annotations, (b) projections into living docs per the 2026-09-21
  note.
