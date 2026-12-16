<!-- issue 00575 | source: tabularium 01M6J9TBGA6YRPT740SHHVZNW0 | written 2026-12-15 -->
# formator mangles nested 'per' loops without braces (operands scattered across lines, 72-column width exceeded)

slug: formatter-mangles-nested-braceless-loops
tabularium id: 01M6J9TBGA6YRPT740SHHVZNW0
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-04   last event: 2026-11-04
tags: formator, silva
within: -
blocked by / blocks / follows / relates to: akin to (cognata)
  "formator: 'si (cond) redde X;' without braces over 72 columns ->
  continuation indented to an absurd column (~90)" (quaestio,
  apertum = open)
other fields: anchored to silva/fontes/silva_formator.c; signed
  Opus 5.5

## Description

2026-11-03, secunda [second worktree] (M5 T3,
probationes/probatio_codificator_a64.c): 'per (n...) per (immr...)
per (imms...) { ... }' [per = the house's Latin 'for'] - the
formator [code formatter] -scribere broke the head line like this:
'per (n = ZEPHYRUM; n <= I; n++) per (immr = ZEPHYRUM; immr\n <
LXIV; immr++) per (imms =\n ZEPHYRUM; imms\n < LXIV; imms++)' with
the closing brace at column 56; then -vitia reported two lines that
were too long (74, 79). A single loop, or braces, cures it. It is
legitimate C89; the formator seems to treat the body of a 'per'
without braces as the next statement on the same line. Expected:
either each 'per' on its own line with the body indented, or braces
inserted.

## Notes
(none)

## Original (Latin)
titulus: formator: 'per' nidificata sine bracchiis lacerat (operanda per lineas dispersa, latitudo LXXII excessa)

corpus:
2026-11-03 secunda (M5 T3, probationes/probatio_codificator_a64.c): 'per (n...) per (immr...) per (imms...) { ... }' - formator -scribere lineam caput ita fregit: 'per (n = ZEPHYRUM; n <= I; n++) per (immr = ZEPHYRUM; immr\n < LXIV; immr++) per (imms =\n ZEPHYRUM; imms\n < LXIV; imms++)' cum bracchio clausuro ad columnam LVI; deinde -vitia duas lineas nimis longas (74, 79) nuntiavit. Ansa sola aut bracchia sanant. C89 legitimum; formator corpus 'per' sine bracchiis ut sententiam sequentem in eadem linea tractare videtur. Expectatio: aut quaeque 'per' in linea sua cum indentatione corporis, aut bracchia inserere.

## Audit (2026-12-15)
verdict: still valid
evidence: not reproduced (formator not run). The anchor
  silva/fontes/silva_formator.c does not exist and has no history in
  git; the formator is silva/instrumenta/silva_formator.c, whose last
  commit (5599acc63) is dated 2026-10-08, before this report, so no
  fix has landed. The triple 'per' head no longer appears in
  probationes/probatio_codificator_a64.c (the loop near line 439 was
  evidently rewritten), so the original witness is gone.
suggest: rewrite - correct the anchor to
  silva/instrumenta/silva_formator.c and add a minimal reproducer;
  consider merging with "formator: 'si (cond) redde X;' without braces
  over 72 columns" (both are a braceless body on the head line).
