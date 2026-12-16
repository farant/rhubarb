<!-- issue 00157 | source: tabularium 01M1JG8WA9MRY8JF4NGZRYK8YX | written 2026-12-15 -->
# Smoke test for runner registration: every */compile_probationes.sh, *_probare.sh, *_porta.sh should stand in the pythonica PORTAE table

slug: smoke-test-unregistered-test-runners
tabularium id: 01M1JG8WA9MRY8JF4NGZRYK8YX
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-03   last event: 2026-09-24
tags: portae, pythonica, probationes, fumus
within: pythonica (region)
blocked by / blocks / follows / relates to: (none)

## Description

A runner outside the table = a dead gate; this is the third occurrence
[PORTAE = the table of test gates in pythonica/silva.py; cursor = a
test-runner script].

Occurrences: the materia shim silently broken for a day (B6 earlier,
again 2026-09-02 after the silva runner went to two stages —
probatio_*.o caught in a glob), haruspex (121 s, bound to no gate).

Smoke test: enumerate the runner scripts by a glob over the
repository, compare them with the keys of PORTAE (pythonica/silva.py)
and with named exceptions (haruspex: deliberately outside), red if a
runner has no gate. Place: tools/portae_fumus.sh + an entry in PORTAE
('portae') so it guards itself. Plant [a deliberately planted fault to
prove the check fails]: a fake runner added -> red.

## Notes

- 2026-09-24: the inventory 'suitae probationum' [test suites]
  (…EH76CR) now measures this: every runner-shaped script is a row
  with 'in PORTAE' derived from silva.py (tools/inventarium_suitarum.py),
  and 'cur extra PORTAE' [why outside PORTAE] records why for the 5
  outside (all GUI or deliberately separate). villa and silex-semen
  were registered (4f889895). What is still missing for THIS wish is a
  GATE that fails when a new runner appears outside PORTAE without a
  reason — the derivation proposes the row, but nothing refuses.
  Candidate: a pythonica assertion comparing the derivation's rows with
  PORTAE + the reasoned exceptions.

## Original (Latin)

titulus: Fumus registrationis cursorum: quisque */compile_probationes.sh, *_probare.sh, *_porta.sh in tabula PORTAE pythonicae stet (cursor extra tabulam = porta mortua, tertia occasio)

corpus: Occasiones: shim materiae per diem tacite fractus (B6 olim, iterum 2026-09-02 post cursorem silvae duobus gradibus - probatio_*.o in glob), haruspex (121 s, nulli portae ligatus). Fumus: enumerare scripta cursorum per glob repositorii, conferre cum clavibus PORTAE (pythonica/silva.py) et exceptionibus nominatis (haruspex: consulto extra), rubrum si cursor sine porta. Sedes: tools/portae_fumus.sh + introitus in PORTAE ('portae') ut se ipsum custodiat. Planta: cursor fictus additus -> rubrum.

## Audit (2026-12-15)
verdict: out of date (rests on details no longer true)
evidence: tools/portae_fumus.sh does not exist, and
  tools/inventarium_suitarum.py, named in the 2026-09-24 note, was
  deleted by commit def78408e ("portae declaratae T5: cutover"), which
  moved gates to `bin/fabrica portae debitae` with a DEBITUM/INTECTUM
  [owed / uncovered] contract and a new smoke gate
  tools/portae_declaratae_fumus.sh. pythonica/silva.py now builds the
  table and calls fabrica (_portae_fabricae, ~line 2727). Whether
  INTECTUM already refuses a new unregistered runner was not checked.
suggest: rewrite against fabrica's declared gates, or close if
  INTECTUM covers it
