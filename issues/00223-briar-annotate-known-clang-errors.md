<!-- issue 00223 | source: tabularium 01M3AGQQJZXNJQMNE1J07H6MGK | written 2026-12-15 -->
# briar: annotate known clang compile errors with one line about the dialect (pointing to briar -dialectus)

slug: briar-annotate-known-clang-errors
tabularium id: 01M3AGQQJZXNJQMNE1J07H6MGK
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-24   last event: 2026-09-24
tags: briar, documentatio, clang, errores
within: briar documentation (region)
blocked by / blocks / follows / relates to: relates to (cognatum):
  "briar: when silva cannot parse a C region, relay clang's
  diagnostics; 'clang accepts' = a named silva limitation" (wanted,
  open)

## Description
From the same feedback (D2): users learn the dialect from compile
errors, so the hint belongs at that moment. briar already captures
clang's stderr on a failed build; recognize a handful of known messages
and append one line each:
- 'initializer element is not a compile-time constant' -> C89 constant
  aggregates, fill at run time;
- -Wsign-conversion involving i32/s32 -> i32 is unsigned, s32 signed;
- a latina.h macro used as an identifier (e.g. nomen -> typedef, examen
  reports a syntax node) -> forbidden identifiers.
Each line ends 'vide briar -dialectus' [see briar -dialectus, the
dialect card]. Match on clang's line format, not a loose word (lesson
of silva.planta 'error:'). Filed after the card (the ...dialectus park)
so the hints have somewhere to point.

Actor: fran. Signed: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: briar: annotationes in erroribus compilationis - nuntios clang notos agnoscere et lineam unam dialecti addere (-> briar -dialectus)

corpus: From the same feedback (D2): users learn the dialect from compile errors, so the hint belongs at that moment. briar already captures clang's stderr on a failed build; recognize a handful of known messages and append one line each: 'initializer element is not a compile-time constant' -> C89 constant aggregates, fill at run time; -Wsign-conversion involving i32/s32 -> i32 is unsigned, s32 signed; a latina.h macro used as an identifier (e.g. nomen -> typedef, examen reports a syntax node) -> forbidden identifiers. Each line ends 'vide briar -dialectus'. Match on clang's line format, not a loose word (lesson of silva.planta 'error:'). Filed after the card (…dialectus park) so the hints have somewhere to point.

## Audit (2026-12-15)
verdict: still valid
evidence: the dialect card exists (briar/fontes/briar_dialectus.c,
  'briar -dialectus' in briar/fontes/briar_imperium.c:117), but no
  code matching clang messages and appending 'vide briar -dialectus'
  was found in briar/fontes/ (grep for 'vide briar -dialectus' and
  'compile-time constant' finds nothing there).
suggest: keep
