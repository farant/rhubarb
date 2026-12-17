<!-- issue 00272 | source: tabularium 01M4A86ZNN24B7BNNMF8N6SFQW | written 2026-12-15 -->
# One area for everything the root's tests write (build/probationes/)

slug: one-write-area-for-root-tests
tabularium id: 01M4A86ZNN24B7BNNMF8N6SFQW
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-07   last event: 2026-10-07
tags: fabrica, probationes, vestigium, porta-aedilis
within: fabrica slice 5: gates as verdicts - common granularity first (causes, enumerations, silva.py outside), then aedilis, fabrica, generata, oratio, pythonica (clausum, closed)

## Description
Finding of fabrica-5 T5b (2026-10-06): the root's tests [probationes
radicis] scatter their writes across the whole of build/ (5
directories, 28 files: build/probatio_*.db, -wal, -shm, .portus,
.jsonl, manus_ultimum.js ...). porta_aedilis [the aedilis gate]
declares them BY NAME as traces [vestigia] (Fran: option 'declare +
fix 3'); every new test that adds a new write makes the gate BROKEN
('wrote outside the trace') until it is declared. Proposal: one area
(build/probationes/<test>/) through a shared macro, migration by a
campaign; porta_aedilis then declares ONE trace. The root benefits
too.

## Notes
(none)

## Original (Latin)
titulus: Area una scriptorum omnium probationum radicis (build/probationes/)

corpus: Inventum fabrica-5 T5b (2026-10-06): probationes radicis scripta per totum build/ spargunt (V directoria, XXVIII plagulae: build/probatio_*.db, -wal, -shm, .portus, .jsonl, manus_ultimum.js ...). porta_aedilis ea NOMINATIM ut vestigia declarat (Fran: optio 'declare + fix 3'); omnis probatio nova scripturam novam addens portam FRACTAM facit ('scripsit extra vestigium') donec declaretur. Propositum: area una (build/probationes/<probatio>/) per macro communem, migratio per expeditionem; porta_aedilis deinde vestigium UNUM declarat. Radix quoque proficit.

## Audit (2026-12-15)
verdict: out of date (rests on details no longer true)
evidence: porta_aedilis no longer runs the tests
  (tools/aedilis_porta.sh:10-13: tests are members of
  'probationes_radicis', hand lists replaced by annotations). Root-
  test writes are now declared one by one as `<debitum_scripturae
  membrum=... via=...>` in the probationes_radicis action
  (aedificatio.stml ~1593-1618, e.g. build/probatio_filum.sera). 16
  files in probationes/ still write `build/probatio_*`. A per-section
  area now exists: credo_area (include/credo.h:1047). No
  build/probationes/<probatio>/ area seen.
suggest: rewrite: aim at the debitum_scripturae list in
  aedificatio.stml and migrate those tests to credo_area (or one
  build/probationes/<probatio>/ area) so the list can shrink to one
  line
