<!-- issue 00284 | source: tabularium 01M4ENBJW8HW7SY1HR7V042JH9 | written 2026-12-15 -->
# credo: named sections + a verdicts file (machine) + guaranteed cleanup + fatal assertions - headers to Fran before code

slug: credo-named-sections-verdicts-cleanup
tabularium id: 01M4ENBJW8HW7SY1HR7V042JH9
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-08   last event: 2026-10-10
tags: credo, probationes, machina, conventiones
within: C89 development stack (area)
blocked by / blocks / follows / relates to:
- born of (natum-de): Conventions as declared data: credo, code generation, libraries vs applications, kind prefixes, implicit manifest, medicus (apertum, open)
- related (cognatum): Migration of early test exits to CREDO_CULPA (245 sites of 'imprimere("FRACTA' in 184 files) and of 18 hand-written exits to credo_omnia_praeterierunt (apertum, open)
- followed by (sequitur, side b): resident fabrica: tree watcher (apertum, open)
- followed by (sequitur, side b): fabrica slice 7: root suite as a step, credo sections as verdicts (root through a composite) (clausum, closed)

## Description
From the conversation of 2026-10-08 (vision …R43654). Today a section =
a { } block + imprimere("--- Probans X ---") [print "--- Testing X
---"]; credo [the house test framework] ignores sections (H3 points
had to be counted by title). FIRST SLICE: a CredoSectio table {titulus
[title], probare [test], parare [prepare], purgare [clean up] (ALWAYS
called - /tmp volumes do not leak), signa [tags] ("lentus fenestra"
[slow, window]), exspectata_fracta [expected broken] (a tabularium id)}
+ CREDO_PRINCIPALE(sectiones) (removes the preamble of 250 files) + a
filter CREDO_SECTIO=x + a TSV verdicts file per section (title, outcome
passed/broken/omitted/known-broken/UNEXPECTEDLY-passed, N/M, ms, first
break path:line, seed) + CREDO_NECESSE [required] (fatal: ends the
section via setjmp/longjmp or a child) in place of 'si (x != NIHIL)'
[if x is not null] guards. Consumers: runners and silva.py stop scraping
'TEST PASSED'; fabrica probationes_c keeps verdicts PER SECTION;
last-failed first for free. SECOND SLICE: CREDO_OMITTE(causa) [skip
with reason], strict xfail with a tabularium id (like examen
exclusions), CREDO_PER_CASUS(tabula) named cases, tags, random order
CREDO_ORDO=temere:semen [random:seed] or CREDO_SEPARATIM [separately]
fork per section (the node output would have found the pass). Later:
CREDO_AURUM [golden] (golden files with diff +
CREDO_AURUM_SCRIBERE=1 one), string diff (offset, context, invisibles),
CREDO_PER_SEMINA(n) [per seeds] with the seed printed. Incremental
migration: old suites stay until touched. Eskil's law: credo is in 252
files - HEADER to Fran before code. Avoid: mock frameworks (seam + fake
world are already DI), fluent chains, JUnit XML, discovery by ELF
sections.

## Notes
- 2026-10-08: Comparison with Fran's photograph (2026-10-08) - omitted
  items to add: (a) SHARED FAKE WORLDS as a pattern:
  probationes/fabrica_mundus_fictus [fake world] is the first header of
  fakes across suites; with layered volumes an in-memory fake file
  system would serve many suites (architecture, not credo). (b) GOLDEN
  REVIEW (cargo insta review): a tool that walks diffs and accepts/
  refuses each - after CREDO_AURUM. (c) MEASUREMENTS AS SECTIONS (Go
  testing.B): time per section into a measurement history - a signal
  other than passed/broken, later. Proposed order: 1+2 together
  (sections + verdicts, one design), 3 almost free after 1, coverage
  its own project.
- 2026-10-09: STEP I DONE 2026-10-09 (657b8e49, in main a387eb48): Fran
  approved the header; CredoSectio + credo_suitam_currere [run suite],
  a pool per section, purgare always, CREDO_NECESSE/_NON_NIHIL
  (longjmp; in a child _exit), CREDO_VERDICTA (SECTIO/SUITA TSV,
  flushed per section), CREDO_SECTIO filter. Gate 'credo'
  (tools/credo_fumus.sh), 6 plants red. Pilot: six fabrica suites, 38
  sections, the oracle per section the same. Remaining step II:
  OMISSA/NOTA_FRACTA/INOPINATA [omitted / known-broken / unexpected]
  (exspectata_fracta), tags and filter by tags, random order /
  SEPARATIM, tabular cases; then CREDO_AURUM, string diff, PER_SEMINA.
  Next consumer: fabrica probationes_c should read verdicts per section
  (fabrica slice 7, root as a step).
- 2026-10-09: ORDER (Fran 2026-10-09): fabrica slice 7 (…ZS, first
  consumer of the section files) FIRST, then credo step II
  (OMISSA/NOTA_FRACTA/INOPINATA, tags, random order / SEPARATIM,
  tabular cases); after that AURUM, string diff, PER_SEMINA; the
  surrounding tools (…ZAY: sanitizer gate first).
- 2026-10-10: STEP II DONE 2026-10-10 (quinta d2c91f9e..485a0b00; spec
  project-specs/credo-spec-2.md §VI 'As built'). Interview Q1 CHANGED by
  Fran: exspectata_fracta = a CAUSE in the source, never a tabularium id
  read (principle …RBA4W73). Done: tags (closed vocabulary) +
  CREDO_SIGNA_OMITTE -> OMISSA; NOTA_FRACTA/INOPINATA;
  credo_suitam_currere_cum (suite fixture, c->suita); CREDO_GRADUS
  (field 11); credo_area (per section and suite, deletion by path);
  CREDO_ORDO=mixtus[:semen] [shuffled:seed] +
  tools/credo_ordo_mixtus.sh; examen codes 92-95 (decision …P81256);
  tools/credo_convertere.py + commit note. 13 root suites have
  sections. Real findings: counters T6 (fabrica_gradus), fake world
  (genera/iudicium), printf NULL. REJECTED (Q6/Q7): SEPARATIM (fork per
  section), CREDO_PER_CASUS. REMAINING: CREDO_AURUM + golden review,
  string diff, PER_SEMINA, measurements as sections; surrounding tools
  (…ABZDAY: sanitizer gate first); incremental migration by the note.

## Original (Latin)
titulus: credo: sectiones nominatae + plagula verdictorum (machina) + purgatio certa + assertiones fatales - capita Frano ante codicem

corpus: Ex colloquio 2026-10-08 (visio …R43654). Hodie sectio = bloc { } + imprimere("--- Probans X ---"); credo sectiones ignorat (H3 puncta per titulum numeranda erant). SLICE PRIMA: tabula CredoSectio {titulus, probare, parare, purgare (SEMPER vocatur - volumina /tmp non effluunt), signa ("lentus fenestra"), exspectata_fracta (id tabularii)} + CREDO_PRINCIPALE(sectiones) (praeambulum CCL plagularum tollit) + filtrum CREDO_SECTIO=x + plagula verdictorum TSV per sectionem (titulus, exitus transiit/fractum/omissum/notum-fractum/INOPINATE-transiit, N/M, ms, prima fractura via:linea, semen) + CREDO_NECESSE (fatalis: sectionem finit per setjmp/longjmp aut filium) loco custodiarum 'si (x != NIHIL)'. Consumptores: currentes et silva.py desinunt 'TEST PASSED' radere; fabrica probationes_c verdicta PER SECTIONEM servat; ultimo-fracta primum gratis. SLICE ALTERA: CREDO_OMITTE(causa), xfail strictum cum id tabularii (ut exclusiones examinis), CREDO_PER_CASUS(tabula) casus nominati, signa, ordo temere CREDO_ORDO=temere:semen (sors) aut CREDO_SEPARATIM furca per sectionem (effusio nodi transitum inventa fuisset). Postea: CREDO_AURUM (aurea cum diff + CREDO_AURUM_SCRIBERE=1 unum), diff chordarum (offset, contextus, invisibilia), CREDO_PER_SEMINA(n) cum semine impresso. Migratio incrementalis: suitae veteres manent dum tanguntur. Lex Eskili: credo in CCLII plagulis - CAPUT Frano ante codicem. Vitanda: compages mock (sutura + mundus fictus iam DI sunt), catenae fluentes, JUnit XML, inventio per sectiones ELF.

## Audit (2026-12-15)
verdict: partly done
evidence: Steps I and II done (notes); the string diff was done in
  credo III (include/credo.h:239-243 'valores AMBO in fractura
  citantur ... differentiam primam'). No CREDO_AURUM, golden review or
  CREDO_PER_SEMINA in include/credo.h.
suggest: rewrite to the remainder (CREDO_AURUM + golden review,
  PER_SEMINA, measurements as sections), or merge with credo III: API
  before migrating subsystems + missing capabilities
