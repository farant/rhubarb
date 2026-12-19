<!-- issue 00298 | source: tabularium 01M4KS9Z4Q8E5802QYDW51P785 | written 2026-12-15 -->
# credo_suitam_currere_cum is 340 lines (slice I: 135) - split it into steps: validation, fixture, one section, summary

slug: split-credo-suite-runner-function
tabularium id: 01M4KS9Z4Q8E5802QYDW51P785
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-10   last event: 2026-10-10
tags: credo, refactio, legibilitas
within: (none)
other fields: anchored to the symbol credo_suitam_currere_cum

## Description
Reading of the credo II closure (2026-10-10): lib/credo.c grew from
1195 to 1874 lines; organization by flags is sound (GRADUS, AREA, ORDO,
SIGNA, its own FRACTURAE EXSPECTATAE [expected breaks]), but the suite
runner accumulated every branch: refusals before the run (filter, table
and environment tags, empty cause, CREDO_ORDO), the suite fixture (pool,
area, parare_suitae pseudo-section, broken exit), the section loop
(OMISSA, area, step, act, purgare, area deletion, NOTA_FRACTA/
INOPINATA, file) and the summary and SUITA line. Refactor with no change
of behaviour: _credo_suitam_validare / _credo_suitam_parare /
_credo_sectionem_currere / _credo_suitam_concludere [validate / prepare
/ run section / conclude] - the credo smoke test (I-XIII) protects it;
the plants do not change. Not in T9 (the merge).

## Notes
(none)

## Original (Latin)
titulus: credo_suitam_currere_cum CCCXL lineae (slice I: CXXXV) - in gradus findenda: validatio, fixura, sectio una, compendium

corpus: Lectio clausurae credo II (2026-10-10): lib/credo.c 1195 -> 1874 lineae; organizatio per vexilla sana (GRADUS, AREA, ORDO, SIGNA, FRACTURAE EXSPECTATAE propria), sed cursor suitae omnes ramos accumulavit: recusationes ante cursum (filtrum, signa tabulae et ambitus, causa vacua, CREDO_ORDO), fixura suitae (piscina, area, parare_suitae pseudo-sectio, exitus fractus), ansa sectionum (OMISSA, area, gradus, agere, purgare, area delenda, NOTA_FRACTA/INOPINATA, plagula), compendium et linea SUITA. Refactio sine mutatione morum: _credo_suitam_validare / _credo_suitam_parare / _credo_sectionem_currere / _credo_suitam_concludere - fumus credo (I-XIII) eam tuetur; plantae non mutantur. Non in T9 (fusio).

## Audit (2026-12-15)
verdict: still valid
evidence: lib/credo.c is now 3508 lines; credo_suitam_currere_cum
  starts at line 3097 and runs to the end of the file (~411 lines,
  longer than the 340 cited); none of the proposed helpers
  (_credo_suitam_validare etc.) exist.
suggest: keep (update the line count)
