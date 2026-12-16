<!-- issue 00126 | source: tabularium 01M0AG4PQY5YT8TV3D5SEXK0WY | written 2026-12-15 -->
# manus: typing should leave focus in the field (semantics of a typing user)

slug: manus-typing-keeps-field-focus
tabularium id: 01M0AG4PQY5YT8TV3D5SEXK0WY
kind: wanted (desideratum)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-18   last event: 2026-08-18
tags: manus, vitrea, probationes, laboratorium
within: none
blocked by / blocks / follows / relates to: none
written by: Fable 5

## Description

Measured in composite 0017 (2026-08-18): after manus_scribere [the UI-test driver's type command] activeElement = body - the typed text arrives (value + input events), but the focus does not stay. Earlier green runs (0014, Enter after typing) passed only because a previous click had focused the field. Working contract: type -> focus_ponere [set focus] -> native keys (in memory + worklog). Wanted: typing should keep focus as a typing user does - it removes a trap-shaped step. Source: lib/manus.c via the evaluator/writer; see lib/manus.worklog.md 2026-08-18.

## Notes

(none)

## Original (Latin)

### titulus

manus: scribere focum in campo relinquat (semantica usoris scribentis)

### corpus

Mensuratum in composito 0017 (2026-08-18): post manus_scribere activeElement = corpus - textus scriptus advenit (valor + eventa input), focus autem non manet. Cursus priores virides (0014 Enter post scribere) transibant solum quia ictus praevius campum focaverat. Contractus laborans: scribere -> focus_ponere -> claves nativae (in memoria + worklog). Desideratum: scribere focum retineat ut usor scribens - gradum decipulae-formem tollit. Fons: lib/manus.c via aestimatoris/scriptoris; vide lib/manus.worklog.md 2026-08-18.

## Audit (2026-12-15)

verdict: still valid
evidence: lib/manus.c manus_scribere script (about lines 1426-1458)
  sets e.value, dispatches input and change events, and re-reads the
  value, but never calls e.focus(); the focus action lives only in
  MANUS_JS_FOCARE and manus_focus_ponere (lib/manus.c:2265). Worklog
  lib/manus.worklog.md "2026-08-18 - scribere does NOT leave focus in
  the field" is the last entry on the subject. Not run.
suggest: keep
