<!-- issue 00239 | source: tabularium 01M3NBKXAEFDWRTRW9G168NBVC | written 2026-12-15 -->
# toml: the tail after Q14 - TOML 1.1 and writing TOML

slug: toml-tail-v1-1-and-writing
tabularium id: 01M3NBKXAEFDWRTRW9G168NBVC
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-29   last event: 2026-09-29
tags: toml, materia, cliens
within: Materia Parsers (region)
blocked by / blocks / follows / relates to: born of (natum-de): "toml:
  a whole TOML parser as a client of materia (TOML 1.0) - migrate the
  lib/toml.c subset" (wanted, impletum = fulfilled)

## Description
Tail of the toml client (plan closed 2026-09-28, ffc329ba; spec §IX +
§X).
(1) TOML 1.1 as a dialect flag, not a rewrite: newlines and trailing
commas in inline tables (today NAMED as 1.1 diagnostics in
toml_coctum [the cooked TOML view]), \e and \xHH escapes, optional
seconds; judge = toml-test's separate 1.1.0 list (already in the frozen
v2.2.0 fixture).
(2) Writing TOML: serialize a cooked view; format-preserving edits
through the byte-exact tree (change one value, keep every comment) -
T8's nodus/definitio [node/definition] pointers are the hook.
(3) Consumers waiting on sections: capsula tool configs, briar project
settings, lapide's pins in one file.
Not in this tail (they live elsewhere): materia depth limits (park
...FAD8), html_arbor flat-Xar (park ...11BN).

Signed: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: toml: cauda post Q14 - TOML 1.1 et scriptio TOML

corpus: Tail of the toml client (plan closed 2026-09-28, ffc329ba; spec §IX + §X). (1) TOML 1.1 as a dialect flag, not a rewrite: newlines and trailing commas in inline tables (today NAMED as 1.1 diagnostics in toml_coctum), \e and \xHH escapes, optional seconds; judge = toml-test's separate 1.1.0 list (already in the frozen v2.2.0 fixture). (2) Writing TOML: serialize a cooked view; format-preserving edits through the byte-exact tree (change one value, keep every comment) - T8's nodus/definitio pointers are the hook. (3) Consumers waiting on sections: capsula tool configs, briar project settings, lapide's pins in one file. Not in this tail (live elsewhere): materia depth limits (park …FAD8), html_arbor flat-Xar (park …11BN).

## Audit (2026-12-15)
verdict: still valid
evidence: toml/fontes/toml_coctum.h:28 and :54 still name TOML 1.1
  forms as a diagnostic ('tabula-compacta/toml-1.1'), so no 1.1
  dialect flag; no writer (no toml_scribere or serializer) in
  toml/fontes/.
suggest: keep
