<!-- issue 00225 | source: tabularium 01M3B1EP2E7F71KYNEZWJTHSQ9 | written 2026-12-15 -->
# briar: when silva cannot parse a C region, relay clang's diagnostics; 'clang accepts' means a named silva limitation

slug: briar-relay-clang-diagnostics-on-parse-failure
tabularium id: 01M3B1EP2E7F71KYNEZWJTHSQ9
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-25   last event: 2026-09-26
tags: briar, diagnostica, clang, silva
within: briar (region)
blocked by / blocks / follows / relates to: relates to (cognatum):
  "briar: annotate known clang compile errors with one line about the
  dialect (-> briar -dialectus)" (wanted, open)

## Description
Title as filed also cites lapide bugs/001, 009, 010 [bug reports from
the lapide project, a user of briar].

Today a C syntax error in a thistle region prints
'x.thistle:N: regio C: parsura fracta (1 errores)' [C region: parse
broken (1 error)], N = the start of the failed top-level declaration
(silva's GLR wraps the whole unit in one ERROR node; no death token
recorded). clang gives exactly what is wanted for the same code:
"expected ';' after expression" with a caret, and for 's32 C = 1;' a
note 'expanded from macro C' (latina.h numeral 100).

Plan (silva-migratio-spec §5): on silva failure run clang
-fsyntax-only over the woven region text with briar's #line mapping and
relay its diagnostics (thistle lines, carets, macro notes).
Embedded-corpus mode: headers are not on disk, so the region's header
closure must be written out first (fabrica does this later today). If
clang ACCEPTS the region, say so: a silva limitation, not the author's
mistake - the honest classification of bugs/009 (va_arg with a pointer
type) and 010 (__attribute__) until phase 5 step 5.x gives native
located errors; keep clang then as a second opinion. Print briar's own
refusals through lib/excerptum for a uniform format. Gate: a fumus
[smoke test] section with the tester's three repros.

Actor: fran. Signed: Opus 5.5.

## Notes
- 2026-09-26: Status of the lapide bugs (2026-09-25, plan B
  silva-migratio): bugs/001 (silva error without location) - T15
  (8365fe4d) + T15b (643fb787): GLR death 'hic exspectatur' [expected
  here] / 'hic coepit' [began here] in tools/diagnostica and examen;
  briar itself does not yet paint the deaths (briar's silva pass reads
  the error count and the first line - _errorem_quaerere) - the clang
  report remains a second opinion. bugs/009 (va_arg with a type) -
  CURED on every path: T16a (acbd36ad, stand-in) + T16b (6bed8b82,
  briar's system lexicon). bugs/010 (__attribute__) - decision T17
  (...RKW1PMD): silva accepts, examen flags unless excused; not yet
  built.
- 2026-09-26: 2026-09-25 T17a (1e533c33): lapide bugs/010 CURED on the
  reporter's path - __attribute__ as an empty internal macro of silva's
  expander; attributa.thistle (lapide's repro) runs in briar. What
  remains of this wanted item: bugs/001 (briar prints only the first
  error line) -> silva-migratio T19b.
- 2026-09-26: 2026-09-25 T19b-1: bugs/001 LOCATION cured - briar reports
  the GLR death line in the .thistle + excerpts ('hic coepit' / 'hic
  exspectatur') via silva_mortes_scribere (before, the start of the
  ERROR node = the first line of the region). Remaining of lapide's
  requests: 2 token expected, 3 latina.h warning -> T19b-2; 4 all
  errors -> its own park (statement-level recovery). The clang report
  (this wanted item) now stays a 'second opinion' - not built.
- 2026-09-26: 2026-09-25 T19b-2: lapide's requests 2 and 3 done - the
  token found is named ('redde'), ';' perhaps missing after the
  previous token (position under it, as clang does), a latina.h warning
  ("'nomen' is a latina.h macro ('typedef'): choose another name") when
  a name was expected. Request 4 (all errors) parked (...M4X). The
  clang report (this wanted item itself) not built - silva now gives
  locations and causes; should it be closed? Fran's decision.
- 2026-09-26: 2026-09-26 VERIFIED against lapide's index (bugs/001 round
  VI, seven cases in the scratch, briar installed): ';' missing -> 9:5
  'redde' + ';' perhaps missing after ')' (position under ')') OK; 'C'
  reserved -> 'C' is a latina.h macro ('100') OK; '{' unclosed -> end
  of text + '}' perhaps missing OK (the first T19b-2 version gave a
  false ';' - corrected); nomen/casus -> latina.h warning OK; garbage
  '@' -> location without warning OK; ')' missing -> ')' perhaps
  missing OK; two ';' missing -> only the first (request 4, park
  ...M4X). To tell lapide: bugs/001 cured except request 4; their
  bundle to be closed by the reporter themselves (../lapide-v2 is not
  touched).

## Original (Latin)
titulus: briar: cum silva regionem C parsare nequit, diagnostica clang (-fsyntax-only, #line) referre; 'clang accipit' = limitatio silvae nominata (lapide bugs/001, 009, 010)

corpus: Today a C syntax error in a thistle region prints 'x.thistle:N: regio C: parsura fracta (1 errores)', N = start of the failed top-level declaration (silva's GLR wraps the whole unit in one ERROR node; no death token recorded). clang gives exactly what is wanted for the same code: 'expected ';' after expression' with caret, and for 's32 C = 1;' a note 'expanded from macro C' (latina.h numeral 100). Plan (silva-migratio-spec §5): on silva failure run clang -fsyntax-only over the woven region text with briar's #line mapping and relay its diagnostics (thistle lines, carets, macro notes). Embedded-corpus mode: headers are not on disk, so the region's header closure must be written out first (fabrica does this later today). If clang ACCEPTS the region, say so: silva limitation, not the author's mistake - the honest classification of bugs/009 (va_arg with pointer type) and 010 (__attribute__) until phase 5 step 5.x gives native located errors; keep clang then as second opinion. Print briar's own refusals through lib/excerptum for a uniform format. Gate: fumus section with the tester's three repros.

## Audit (2026-12-15)
verdict: superseded
evidence: the ticket's own notes (2026-09-26) record that silva now
  gives locations and causes in briar (silva_mortes_scribere, named
  in briar/fontes/briar_silva.h:57) and that lapide bugs/009 and 010
  are cured; the clang relay itself was never built (no
  '-fsyntax-only' use in briar/; the only ones in tools/ are
  unrelated). The last note asks Fran whether to close it. All-errors
  recovery lives in its own park (01M3FNAKW9AC4Q230EP0AE8M4X).
suggest: close (or rewrite as an optional 'clang second opinion'
  item if Fran still wants it)
