<!-- issue 00857 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# silva's preprocessor passes #error through silently and answers defined(__FILE__) false

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: silva/fontes/silva_expandere.c
platforms: all
found by: inventory/out/D01.md (silva_expandere state line; Unit
  summary item 4)

## What is wrong

Two departures from C89 in silva's preprocessor (silva_expandere),
both known to its authors as "named limits" but nowhere reported to
the user of a verdict:

1. `#error` is not recognised. Any directive name other than the
   known ones is classed `SILVA_DIR_IGNOTA` ("unknown") and its line
   passes through to the output unchanged, "byte-conservatively". A
   `#error` in an active branch therefore produces no diagnostic and
   the file is judged as if the line were not there. C89 (3.8.5)
   requires a diagnostic.
2. `defined(__FILE__)` (and so `defined(__LINE__)`,
   `defined(__STDC__)`) in `#if` is false, because `defined` looks
   only in the user macro table and the predefined macros are
   produced elsewhere. C89 says these names are defined.

(`__DATE__` and `__TIME__` are absent on purpose, for determinism;
that is a recorded choice and not part of this issue.)

## Where

- `silva/fontes/silva_expandere.c:353`
  `    SILVA_DIR_IGNOTA       /* alia (error/...) */`
- `silva/fontes/silva_expandere.c:556-558`
  `si (verbum->genus != SILVA_LEX_IDENTIFICATOR)` ... `redde SILVA_DIR_IGNOTA;`
  and `:596` `redde SILVA_DIR_IGNOTA;` (any other name)
- `silva/fontes/silva_expandere.c:2081-2082`
  `/* ELIF/ELSE/ENDIF sine regione, NULLA, IGNOTA:`
  ` * transeunt ad reliqua (byte-conservativum) */`
- `silva/fontes/silva_expandere.c:2914-2915`
  ` * vide phase-log). Nota: "defined(__FILE__)" in #if adhuc FALSUM`
  ` * est (tabulam solam inspicit) - limes notatus.`

Consequence already met in the house:
- `include/postulata_atomica.h:17-22` (and `include/postulata_neon.h:21-22`):
  the house removed a `#error` branch from these headers because
  "the #error branch fooled silva" when the header was judged alone
  (`Ramus '#error' hic silvam fallebat`, 2026-10-21).

## Why it matters

examen and the portability gates use silva to judge C files. A
platform guard of the common form `#if ... #else #error unsupported
#endif` is a no-op to silva, so silva can pass a file the compiler
rejects, and the house has begun shaping headers around the gap
instead of fixing it. A `#if defined(__STDC__)` test takes the wrong
branch under silva, so silva judges different code from the compiler.

## Suggested fix

Recognise `error` as its own directive kind: keep the line in the tree
(byte fidelity is unaffected) and, when the branch is active, raise a
diagnostic that examen reports. Make `defined` consult the predefined
names `__FILE__`, `__LINE__`, `__STDC__` as well as the table. Then
decide whether postulata_atomica.h and postulata_neon.h should get
their `#error` back.

## How to verify

Preprocessor tests: `#error x` in an active branch yields a
diagnostic, in an inactive branch none, and the file still writes
back byte for byte; `#if defined(__FILE__)` takes the true branch.
