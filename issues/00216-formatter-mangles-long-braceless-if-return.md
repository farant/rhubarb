<!-- issue 00216 | source: tabularium 01M363G5HFPCV2EESET36EQAXT | written 2026-12-15 -->
# formator: a brace-less 'si (cond) redde X;' over 72 columns is broken with a continuation indented to a nonsense column

slug: formatter-mangles-long-braceless-if-return
tabularium id: 01M363G5HFPCV2EESET36EQAXT
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-23   last event: 2026-09-23
tags: formator, vitium, silva
within: none
blocked by / blocks / follows / relates to: relates to (cognata):
  "formator: nested brace-less 'per' loops are mangled (operands
  scattered across lines, 72-column width exceeded)" (question, open)

## Description
[formator = the code formatter; 'si (cond) redde X;' is the house
Latin for 'if (cond) return X;'.]

Found 2026-09-22 (iscntrl fix in lib/chorda_aedificator.c). The
formatter mangles an UNTOUCHED copy of the committed file by itself:
every brace-less single-line `si (cond) redde X;` longer than 72
columns is broken at an operator and the continuation is indented to a
nonsense column (~60-100 spaces), sometimes twice (the `redde`
expression too). Semantics and trailing comments survive; layout does
not. The pre-commit formats whole files, so ANY commit touching such a
file would ship it.

Minimal repro (10 lines): a function containing
`    si (alpha < 0 || beta < 0 || alpha > 30000 || beta > 400000) redde 1;`
->
`si (   alpha < 0 || beta < 0 || alpha > 30000` /
`        || beta` /
`<~92 spaces>> 400000) redde 1;`.
The braced form formats correctly.

Also observed (same session, not minimized): declarations inside an
inner `alioquin si` [else if] block shifted the OUTER function's
declaration alignment and the `alioquin si` line's indentation.

Workaround used: rewrote the five such lines in chorda_aedificator.c as
braced blocks and hoisted declarations. Other files with long
brace-less si-redde lines are exposed the same way - worth a corpus
count (grep 'si (.*) redde' over 72 cols).

## Notes
(none)

## Original (Latin)
titulus: formator: 'si (cond) redde X;' sine bracchiis supra LXXII columnas -> continuatio ad columnam absurdam (~90) indentata

corpus: Found 2026-09-22 (iscntrl fix in lib/chorda_aedificator.c). The formatter mangles an UNTOUCHED copy of the committed file by itself: every brace-less single-line `si (cond) redde X;` longer than 72 columns is broken at an operator and the continuation is indented to a nonsense column (~60-100 spaces), sometimes twice (the `redde` expression too). Semantics and trailing comments survive; layout does not. The pre-commit formats whole files, so ANY commit touching such a file would ship it. Minimal repro (10 lines): a function containing `    si (alpha < 0 || beta < 0 || alpha > 30000 || beta > 400000) redde 1;` -> `si (   alpha < 0 || beta < 0 || alpha > 30000` / `        || beta` / `<~92 spaces>> 400000) redde 1;`. Braced form formats correctly. Also observed (same session, not minimized): declarations inside an inner `alioquin si` block shifted the OUTER function's declaration alignment and the `alioquin si` line's indentation. Workaround used: rewrite the five such lines in chorda_aedificator.c as braced blocks and hoist declarations. Other files with long brace-less si-redde lines are exposed the same way - worth a corpus count (grep 'si (.*) redde' over 72 cols).

## Audit (2026-12-15)
verdict: already done
evidence: silva/instrumenta/principalia/formator.worklog.md:1085
  '2026-10-08 - R16 indentation anchored on the statement CONTAINING
  the break' describes this exact bug (`si (a || b || c || d) redde;`
  continued at ~120 spaces) and its fix, with a red-first test in
  silva/probationes/probatio_silva_formator.c:1888 ('R16 FIX').
  Not run. The side observation (declarations in an inner
  `alioquin si` block shifting the outer alignment) was not checked.
suggest: close (or rewrite to the unverified `alioquin si`
  alignment observation if it is still wanted)
