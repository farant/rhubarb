<!-- issue 00150 | source: tabularium 01M1G1DFXQGXDDNP0BXR5GEXS6 | written 2026-12-15 -->
# formator: a lone assignment ('x  = I;', a cluster of one) is governed by no rule - R9 is silent below II, R10 excludes '='

slug: formator-lone-assignment-spacing-unruled
tabularium id: 01M1G1DFXQGXDDNP0BXR5GEXS6
kind: question (quaestio)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-02   last event: 2026-09-02
tags: formator, silva, instrumenta, lint, asperitates
within: none
blocked by / blocks / follows / relates to: none
written by: Fable 5.1

## Description

Found in the pythonica gate 2026-09-01: 'x  = I;' (two spaces before '=') with no neighbour is not corrected - R9 (assignment alignment) is silent for single clusters (n < II), R10 excludes ASSIGNMENT operators (R9 claims it for itself).

Gap: a cluster of one should expect a single space (as the R7 cluster of one aligns the title).

Place: _aequationes_censere 'si (numerus < (i32)II) redde;' [if count < 2 return] -> for n == I the right column = cb + I. Fixture: 'x  = I;' alone -> 'x = I;'. Minor.

## Notes

(none)

## Original (Latin)

### titulus

formator: assignatio sola ('x  = I;' glomus unius) a nulla regula regitur - R9 infra II tacet, R10 '=' excludit

### corpus

Inventum in porta pythonicae 2026-09-01: 'x  = I;' (spatia duo ante '=') sine vicino non emendatur - R9 aequatio-assignationum glomera singula tacet (n < II), R10 operatores ASSIGNATIONEM excludit (R9 eam sibi vindicat). Lacuna: glomus unius spatium unicum exspectet (ut R7 glomus unius titulum ordinat). Sedes: _aequationes_censere 'si (numerus < (i32)II) redde;' -> pro n == I columna recta = cb + I. Fixum: 'x  = I;' solum -> 'x = I;'. Minor.

## Audit (2026-12-15)

verdict: still valid
evidence: silva/instrumenta/silva_formator.c:1948 still has
  'si (numerus < (i32)II) redde;' in the assignment-alignment check,
  so a cluster of one is still skipped. The formatter worklog
  (formator.worklog.md:1066-1068) records the finding as "Minor,
  noted", with no later fix.
suggest: keep
