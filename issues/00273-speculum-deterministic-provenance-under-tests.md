<!-- issue 00273 | source: tabularium 01M4A871B2DR1SRAQ7G7X77ZBE | written 2026-12-15 -->
# Speculum: deterministic provenance when generated under tests

slug: speculum-deterministic-provenance-under-tests
tabularium id: 01M4A871B2DR1SRAQ7G7X77ZBE
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-07   last event: 2026-10-07
tags: fabrica, speculum, porta-aedilis, approximatio
within: fabrica slice 5: gates as verdicts - common granularity first (causes, enumerations, silva.py outside), then aedilis, fabrica, generata, oratio, pythonica (clausum, closed)

## Description
Finding of fabrica-5 T5b (2026-10-06):
build/speculum/hospes/capsula_speculi_hospes.c (made by
tools/speculum_generare.sh, called from compile_tests.sh) embeds the
time, the commit (HEAD) and the dirty flag - its bytes change on every
root run. porta_aedilis sees it by EXISTENCE only (X; clang reads the
content outside the reads log [liber lectionum]): a named approximation
(Fran: 'existence, named'). Proposal: under tests (caller
compile_tests.sh), provenance without time/commit/dirty, so that the
content can enter the key without being invalidated by every commit;
the speculum_hospes action can then be judged by regeneration.

## Notes
(none)

## Original (Latin)
titulus: Speculum: provenientia determinata cum sub probationibus generatur

corpus: Inventum fabrica-5 T5b (2026-10-06): build/speculum/hospes/capsula_speculi_hospes.c (tools/speculum_generare.sh a compile_tests.sh) tempus, commissum (HEAD) et sordidum infigit - octeti omni cursu radicis mutantur. porta_aedilis eam per EXSTANTIAM solam videt (X; clang contentum extra librum legit): approximatio nominata (Fran: 'existence, named'). Propositum: sub probationibus (vocator compile_tests.sh) provenientia sine tempore/commisso/sordido, ut contentum clavem intrare possit sine irritatione omni commissione; actio speculum_hospes tunc regeneratione iudicari potest.

## Audit (2026-12-15)
verdict: partly done
evidence: tools/speculum_generare.sh:46-51 'DETERMINISTICA (quaestio
  …4HNHT89B, Franus 2026-10-23)': time is now the COMMIT time, not the
  clock (line 167), and 'dirty' is replaced by a digest of the
  embedded sources (lines 168-172); aedificatio.stml:1238 declares the
  output `provenientia="regeneratio"`, so the speculum_hospes action
  is judged by regeneration. But the commit hash
  (`commissum=$COMMISSUM`, lines 165, 178) and commit time are still
  embedded, so the bytes still change on every commit.
suggest: close (the main aim, judgment by regeneration, is met) or
  rewrite to the remaining per-commit hash/time only
