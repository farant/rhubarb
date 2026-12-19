<!-- issue 00108 | source: tabularium 01KZP0WDN9748N9NJ8WD19J5SZ | written 2026-12-15 -->
# silex: one source for compiler flags (flags as data) + a staleness guard on generated build orders

slug: silex-flags-as-data-and-staleness
tabularium id: 01KZP0WDN9748N9NJ8WD19J5SZ
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-10   last event: 2026-09-05
tags: silex, compages, ergonomia, dilatum
within: none
received deferred work from (dilata_in): "silex: volumen-bearing
  scaffold - vendored build order in the generated aedificare.sh +
  vendoring of the volumen" (impletum, fulfilled)
signature: none

## Description
Two themes deferred from the -vitrea arc (spec:
project-specs/silex-vitrea-spec.md), each with its own TRIPWIRE:

(1) FLAGS AS DATA. The house flag set + the vendored defines now live in
THREE places (compile_tests.sh, aedilis, and silex's generated build
orders as stamped copies). Tripwire: a FOURTH consumer appears, or the
flag set changes; then a machine-readable data file that struere
[build] generates and everyone reads.

(2) A GUARD ON GENERATED BUILD ORDERS. Build orders are projections
(Fran's decision 2026-08-10: they may be changed); when renovare
[refresh] adds a file that the order does not name, the order goes
stale silently. Tripwire: the first real bite; then a parts-of-forms
warning (the order does not cover the closure), NOT regeneration (the
G9 wound of hand edits). Nothing to be built before the tripwires.

## Notes
- 2026-09-05: 2026-09-04: TRIPWIRE (1) FIRED: a FOURTH consumer of the
  flag set appeared: the briar build (project-specs/briar-spec.md v1.1
  in ../rhubarb-briar) writes build orders through silex's generators
  (lib/silex.c:741, a literal). Fran: flags are to be DERIVED from the
  sources. Briar v1 mixes the flag string itself into the cache key
  (seal = corpus.versio + the flag string + the bytes); the structural
  fix = flags as data in the embedded corpus + aedilis.stml in the
  corpus (today only aedilis.canon) + an aedilis extractor over the
  capsule. Fran's decision whether before briar or after.

## Original (Latin)
titulus:

    silex: fons unicus vexillorum (vexilla-ut-datum) + custodia staleness ordinum generatorum

corpus (exactly as stored):

Duo themata dilata ex arcu -vitrea (spec: project-specs/silex-vitrea-spec.md), ambo cum FUNE EXPECTATIONIS suo: (1) VEXILLA UT DATUM - pugnus domus + defines venditorii nunc in TRIBUS locis vivunt (compile_tests.sh, aedilis, ordines generati silicis ut exempla stampata). Funis: consumptor QUARTUS apparet aut pugnus mutatur - tunc plagula datorum machinalis quam struere generat et omnes legunt. (2) CUSTODIA ORDINUM GENERATORUM - ordines proiectiones sunt (decretum Fran 2026-08-10: mutare licet); cum renovare plagulam addit quam ordo non nominat, ordo stalus fit tacite. Funis: primus morsus verus - tunc monitio partes-formis (ordo clausuram non tegit), NON regeneratio (vulnus G9 manus-editionum). Nihil ante funes aedificandum.

## Audit (2026-12-15)
verdict: partly done
evidence: Part (1): tools/vexilla.sh (since 2026-09-02) is now the one seat for the house flags in shell scripts, and aedilis has --radices for it (tools/aedilis.c:947). But silex still carries its own literal copy in include/silex.h:142-146 (SILEX_VEXILLA_COMPILATIONIS, without the -fbracket-depth / -Wno-overlength-strings / -ffp-contract=off that vexilla.sh adds), so flags are not yet data that silex reads. Part (2), the staleness guard for generated build orders, was not checked.
suggest: rewrite: narrow to silex reading the flags from data, plus part (2)
