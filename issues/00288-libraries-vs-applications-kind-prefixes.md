<!-- issue 00288 | source: tabularium 01M4ENBRRJRXCX663XAW9PTMJ2 | written 2026-12-15 -->
# Libraries vs applications: different shapes; flat apps/APP/SECTIO/ with kind prefixes 'genus__nomen' and an STML kind registry

slug: libraries-vs-applications-kind-prefixes
tabularium id: 01M4ENBRRJRXCX663XAW9PTMJ2
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-08   last event: 2026-10-15
tags: applicationes, praefixa, conventiones, sectiones-verticales
within: rhubarb docs and organization (area)
blocked by / blocks / follows / relates to:
- born of (natum-de): Conventions as declared data: credo, code generation, libraries vs applications, kind prefixes, implicit manifest, medicus (apertum, open)
- followed by (sequitur, side b): Implicit manifest: kind rules expanded into explicit fabrica actions + 'bin/fabrica cur VIA' (apertum, open)
- within this (intra, side b): decision "Code units: natura holds the KINDS (ontology), rhubarb policy in a house file, units declared in the repository - natura to be changed where it does not match reality" (a decision; no status)

## Description
From the conversation of 2026-10-08 (vision …R43654). LIBRARY
(horizontal): no state of its own, IO through seams, header designed by
hand (Eskil's law), minimal generation (data tables), tests per
function, include/ + lib/, the library name as prefix (fabrica_*.c) -
stays as now. APPLICATION (vertical slices): its own classified state,
IO through declared topology servants, messages between slices, HEAVY
generation (messages, state, dispatch, state machines A7.3,
serialization per state class, registration into the topology),
behaviour and trace tests, apps/APP/SECTIO/. Lint by place (…71YH A47:
one lint). PREFIXES (Fran): double '__' with no ambiguity (the house
uses '_' between Latin words); folder = thing, prefix = kind: forma__
stilus__ nuntius__ probatio__ generata__ [form, style, message, test,
generated]; the heart of a slice has no prefix (tabula.c,
tabula.stml); maximum depth apps/APP/SECTIO/ (a subfolder = two
slices). KIND REGISTRY in STML (like the canons): prefix, meaning,
authored/generated, consuming tool, extensions - without it prefixes
drift. Tests are already a prefix convention (probatio_*.c, the
probationes_c pattern). ORDER (A7.2 most strongly): a few slices by
hand in the target form (vicus/pictor/optchat), extract the generator
from real repetition - not before.

## Notes
- 2026-10-15: CENSUS 2026-10-15 (quinta, dcf80273, read only; script
  scratchpad census.py): 10090 files. (1) GENERATUM is not a place: 101
  files carry the mark, 98 OUTSIDE amalgama/ (apps/*/assets capsules,
  *_fontes_generata.sh, include/planta_lectio.h, knotapel
  demo-snapshot) -> provenance is its OWN axis (mark + fabrica action =
  the truth), not a kind of path. (2) subsystems (silva, toml,
  officina...) contain every kind (library, tool, test, fixture) ->
  subsystem = CONTAINER, not kind. (3) Nine tools say 'what is not ours'
  by hand, in eight different lists (lint_latinus/silva.py 8 folders;
  formare_viae without vendor/; hooks formatter + examen 4 only - an
  edit in vendor/oracula/knotapel/archivum is judged, a commit is not;
  canon probationes/, censor censoris/). (4) Missing kinds: assets
  (JS/CSS into capsules: lib/mensa_assets, speculum_assets,
  silex_assets), a foreign language at home (tools/vox TS), a fixture
  outside the tests (tools/specimina_anthropic), natura data
  (*.genera). Proposal: THREE axes - role (library/application/tool/
  test/fixture/assets/document/declaration), provenance (by hand/
  generated), care (house/foreign/example/archived); one STML registry
  read in C; first consumer: the exclusion list.
- 2026-10-15: 2026-10-15 (Fran): spec project-specs/unitates-codicis-spec.md
  DRAFT (c1b3fcb1 + following). Q1 ANSWERED: three mechanisms -
  unitas.stml in a directory (app, subsystem, vendor, research), an
  annotation in a file (tool, script; like <porta>), libraries through
  the stem + a list of families. knotapel = its own role 'investigatio'
  [research] (Fran). Tools by use: human / agent / build. Property
  'lingua' [language] added (tools/vox TS stays). NEW: documents as
  TYPED QUESTIONS ('jeopardy': how/can I/why/what, later limitation/
  pain) - a common pool, auditable anchored answers (par. VII).

## Original (Latin)
titulus: Bibliothecae vs applicationes: formae diversae; apps/APP/SECTIO/ plana cum praefixis generum 'genus__nomen' et registro generum STML

corpus: Ex colloquio 2026-10-08 (visio …R43654). BIBLIOTHECA (horizontalis): sine statu proprio, IO per suturas, caput manu designatum (lex Eskili), generatio minima (tabulae datorum), probationes per functionem, include/+lib/, nomen bibliothecae ut praefixum (fabrica_*.c) - manet ut nunc. APPLICATIO (sectiones verticales): status proprius classificatus, IO per servos topologiae declaratos, nuntii inter sectiones, generatio GRAVIS (nuntii, status, dispatch, machinae statuum A7.3, serializatio per classem status, inscriptio in topologiam), probationes morum et vestigiorum, apps/APP/SECTIO/. Lint per locum (…71YH A47: lint unum). PRAEFIXA (Frani): duplex '__' sine ambiguitate (house = '_' inter verba Latina); plica = res, praefixum = genus: forma__ stilus__ nuntius__ probatio__ generata__ ; cor sectionis sine praefixo (tabula.c, tabula.stml); profunditas maxima apps/APP/SECTIO/ (subplica = duae sectiones). REGISTRUM GENERUM in STML (ut canones): praefixum, significatio, auctor/generatum, instrumentum consumens, extensiones - sine eo praefixa vagantur. Probationes iam conventio praefixi sunt (probatio_*.c, exemplar probationes_c). ORDO (A7.2 fortissime): sectiones aliquot manu in forma scopo (vicus/pictor/optchat), generatorem ex repetitione vera extrahere - nondum ante.

## Audit (2026-12-15)
verdict: partly done
evidence: The registry part moved on as 'unitates': unitates.stml
  (cura, vita, usus, genus ...), per-directory unitas.stml files,
  `bin/fabrica quid VIA` (tools/fabrica.c:21-23). project-
  specs/unitates-codicis-spec.md says 'Nothing built, nothing moved'
  about directories. No '__' kind-prefixed files under apps/, and no
  apps/APP/SECTIO/ slices (apps/vicus is flat).
suggest: rewrite: keep only the kind prefixes and vertical-slice
  layout, pointing at unitates for the registry
