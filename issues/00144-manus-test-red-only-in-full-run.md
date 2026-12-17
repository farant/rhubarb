<!-- issue 00144 | source: tabularium 01M1F96B3RPMDFMBPHQ451K71B | written 2026-12-15 -->
# probatio_manus: red in the FULL root run, green alone - measured twice 2026-09-01

slug: manus-test-red-only-in-full-run
tabularium id: 01M1F96B3RPMDFMBPHQ451K71B
kind: question (quaestio)
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-09-01   last event: 2026-09-01
tags: manus, probationes, gui, focus
within: none
blocked by / blocks / follows / relates to: none

## Description

The same V (5) assertions, twice, in the full run (./compile_tests.sh): credo_manus_existit '.nusquam' x3 (509), credo_manus_abest '.nulla' (721), credo_manus_focus '#i1' (760). Alone (./compile_tests.sh manus) GREEN twice the same day, same objects. Nothing today touched manus (the session = materia/css B1-B6).

Suspicion: focus theft in a long run (memory note about fumus/GUI) OR interference by preceding suites in window state.

NOT to be called flaky - deterministic IN CONTEXT (the plant-reading law: the label 'flaky' may not ignore a deterministic red). Diagnosis needs: a full run on an untouched machine, then bisection of the preceding suites.

## Notes

(none)

## Original (Latin)

### titulus

probatio_manus: rubra in cursu PLENO radicis, viridis solitaria - bis mensurata 2026-09-01

### corpus

Assertiones V eaedem bis in cursu pleno (./compile_tests.sh): credo_manus_existit '.nusquam' x3 (509), credo_manus_abest '.nulla' (721), credo_manus_focus '#i1' (760). Solitaria (./compile_tests.sh manus) VIRIDIS bis eodem die, eadem obiecta. Nihil hodiernum manum tetigit (sessio = materia/css B1-B6). Suspicio: furtum foci in cursu longo (nota memoriae de fumus/GUI) AUT interferentia suitarum praecedentium in statu fenestrarum. NON flaccida vocanda - determinata IN CONTEXTU (lex plantae-lectionis: titulus 'flaccida' ruborem determinatum ignorare non licet). Diagnosis postulat: cursum plenum machina intacta, deinde bisectionem suitarum praecedentium.

## Audit (2026-12-15)

verdict: cannot tell
evidence: probationes/probatio_manus.c exists and still holds the
  '.nusquam' assertions (lines 831, 864, 1108). The line numbers in the
  ticket (509, 721, 760) no longer point at those assertions. I found
  no note in lib/manus.worklog.md about red-only-in-full-run, and I
  could not run the suite (read-only, GUI test).
suggest: keep (re-measure with a full ./compile_tests.sh run, then
  close or bisect)
