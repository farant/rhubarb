<!-- issue 00563 | source: tabularium 01M67SNDWG7QXGM7YNP1J0DNC3 | written 2026-12-15 -->
# compile_tests.sh with a filter runs the test WITHOUT a memory cap (fabrica's 16 GiB cap applies only through bin/fabrica); about 75 GB on 2026-10-30

slug: filtered-test-run-lacks-memory-cap
tabularium id: 01M67SNDWG7QXGM7YNP1J0DNC3
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-31   last event: 2026-10-31
tags: memoria, probationes, custos, compile_tests

## Description
2026-10-30 (sexta worktree, musicxml P8): ./compile_tests.sh
probatio_musicxml_suite with MUSICXML_SILVESTRIA grew to about 75 GB
(Fran saw it; cause: one section pool across 1658 files, now a pool
per source). The fabrica (build tool) cap (FABRICA_MEMORIA_MB, 16 GiB
by default, measuring the footprint including compressed memory - the
wanted-ticket ...MZBA7S, fulfilled) applies only when fabrica runs the
suite; compile_tests.sh with a filter runs the binary directly, with no
cap. The credo (assertion) cap (256 MiB) judges only at the END of a
section.

Fran: 'just need some kind of cut-off if it goes over 10gb or
something like that (and makes sure to look at compressed)' and 'keep
polishing our guards as we go'.

Options: (a) compile_tests.sh runs the test binary under
tools/custos.sh (the guard) (CUSTOS_MEMORIA_MB from FABRICA_MEMORIA_MB,
10 GiB by default) even with a filter; (b) lower fabrica's default cap
from 16 to 10 GiB; (c) credo itself watches the footprint during a
section (it has no thread - via a signal/alarm?). Meanwhile:
tools/musicxml_silvestria.sh carries its own 10 GB guard.

## Notes
(none)

## Original (Latin)
titulus: compile_tests.sh cum filtro probationem SINE tecto memoriae currit (fabrica 16 GiB solum per bin/fabrica) - ~75 GB 2026-10-30

corpus: 2026-10-30 (sexta, musicxml P8): ./compile_tests.sh probatio_musicxml_suite cum MUSICXML_SILVESTRIA ad ~75 GB crevit (Franus vidit; causa: piscina sectionis per MDCLVIII fasciculos, nunc piscina per fontem). Tectum fabricae (FABRICA_MEMORIA_MB, ordinarie 16 GiB, vestigium cum compressis - desideratum ...MZBA7S impletum) solum cum fabrica suitam currit; compile_tests.sh cum filtro binarium directe currit, sine tecto. tectum credo (CCLVI MiB) solum in FINE sectionis iudicat. Franus: 'just need some kind of cut-off if it goes over 10gb or something like that (and makes sure to look at compressed)' et 'keep polishing our guards as we go'. Optiones: (a) compile_tests.sh binarium probationis sub tools/custos.sh (CUSTOS_MEMORIA_MB ex FABRICA_MEMORIA_MB, ordinarie X GiB) etiam cum filtro; (b) tectum fabricae ordinarium XVI -> X GiB; (c) credo ipse in sectione vestigium inspicit (filum non habet - per signal/alarmum?). Interim: tools/musicxml_silvestria.sh custodem X GB ipse portat.

## Audit (2026-12-15)
verdict: still valid
evidence: compile_tests.sh:735-767, probatio_una, runs
  "$output_binary" directly, not under tools/custos.sh (no custos or
  memory limit anywhere in compile_tests.sh); tools/fabrica_sutura.h:44
  still sets FABRICA_MEMORIA_ORDINARIA_MB to 16 GiB;
  tools/musicxml_silvestria.sh:28 keeps its own 10 GB guard.
suggest: keep
