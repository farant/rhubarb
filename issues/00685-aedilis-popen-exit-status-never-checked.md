<!-- issue 00685 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Callers that read bin/aedilis through popen never check its exit status

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: silva/instrumenta/principalia, silva/probationes (apparatus)
platforms: all
found by: X2-outside-programs.md F5

## What is wrong

Four places run `./bin/aedilis ... --partes 2>/dev/null` through
popen() to get a file's closure (the list of sources it is built
from), read lines from the pipe, and then call pclose() without
looking at its return value. stderr is thrown away. So a missing,
stale or crashing bin/aedilis (aedilis is the house build-description
reader) gives an empty stream, and the caller carries on with an
empty closure as if the file had no dependencies.

## Where

- `silva/instrumenta/principalia/arbor.c:107-111`
  `sprintf(mandatum, "./bin/aedilis '%s' --partes 2>/dev/null",` /
  `tubus = popen(mandatum, "r");`, and line 138 `pclose(tubus);`
- `silva/instrumenta/principalia/computus.c:41-46`, the same, with
  line 69 `pclose(tubus);`
- `silva/probationes/apparatus.c:205-219` (apparatus_clausuram_petere,
  "ask for a closure") `" --thesaurus build/aedilis/obiecta
  2>/dev/null",` ... line 219 `pclose(tubus);`
- `silva/probationes/apparatus.c:254-292` (apparatus_clausuras_petere,
  closures for a whole folder); line 258 `redde corpus;   /* vacuum -
  consumptor clamat */` ("empty - the consumer will complain") covers
  only a failed popen, not a failed aedilis; line 292 `pclose(tubus);`
- the consumers cast the lookup away:
  `silva/probationes/probatio_silva_exemplaria_lint.c:823`
  `(vacuum)apparatus_clausuram_ex_corpore(clausurae_corporis,`
  (also probatio_silva_arbor_plagula.c:565,
  probatio_silva_canon_corpus.c:589).

## Why it matters

The three silva tests above declare `<aedilis instrumentum=
"bin/aedilis"/>`, so fabrica builds aedilis first and the normal path
is safe. The exposure is a run outside fabrica, or an aedilis that
fails on one file: every file then gets an empty closure, and whether
the test fails loudly depends on how the parser treats a closure with
no headers (not read; that is the 'likely' in the confidence). The
two desk instruments in silva/instrumenta/principalia have no such
guard and would report on zero closures silently.

## Suggested fix

Keep pclose()'s return value; if it is not a clean exit 0, report
"bin/aedilis fefellit" (failed) with the path and fail the caller (or
exit 2 "NIHIL CURSUM" if aedilis is absent). Consider dropping
`2>/dev/null` so aedilis's own error reaches the log. Better still,
use processus_exsequi, which returns the exit code and is journalled.

## How to verify

Rename bin/aedilis and run the silva exemplaria-lint test binary
directly (not through fabrica) and the arbor instrument: today they
proceed with empty closures. After the fix both must stop with a
message naming bin/aedilis.
