<!-- issue 00673 | source: audit of 2026-12-15 | written 2026-12-15 -->
# silva runs bin/aedilis through popen and a POSIX shell line instead of the house process layer

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: silva/instrumenta/principalia (arbor.c, computus.c), silva/probationes/apparatus.c
platforms: Windows (MSVC) broken; macOS and Linux work
found by: R01-silva.md F3; X2-outside-programs.md F5 (same call sites)

## What is wrong

Four places in silva ask the house build tool `bin/aedilis` for a
file's include closure (`--partes`) by building a shell command line
and opening it with `popen`:

- the shell line uses single-quote quoting, `2>/dev/null`, and (in
  the test harness) `cd '<dir>' && ...`, all POSIX shell;
- `popen` is POSIX; MSVC has only `_popen`, and it is not declared in
  the strict mode the house compiles with;
- a path holding a single quote breaks the command.

The house already has a platform layer for running a program with an
argument vector (`processus_exsequi`, with `lib/processus_posix.c` and
`lib/processus_windows.c`), and silva's own `silva_emendatio.c` uses
it. These four call sites bypass it. Two of them are the same
function copied: computus.c says it copies arbor.c.

The silent-failure side (nobody checks the exit status of `pclose`, so
a missing or broken aedilis gives an empty closure) is filed
separately as `aedilis-popen-exit-status-never-checked` (X2).

## Where

- `silva/instrumenta/principalia/arbor.c:108-110` `sprintf(mandatum, "./bin/aedilis '%s' --partes 2>/dev/null",` ... `tubus = popen(mandatum, "r");`
- `silva/instrumenta/principalia/computus.c:39-41` `sprintf(mandatum, "./bin/aedilis '%s' --partes 2>/dev/null",` ... `tubus = popen(mandatum, "r");`
- `silva/instrumenta/principalia/computus.c:27` `/* Clausuram capitum domesticorum ex aedile petere (ut arbor.c) */`
  ("ask aedilis for the closure of the home headers (as arbor.c)")
- `silva/probationes/apparatus.c:206-210` `"cd '%s' && ./bin/aedilis '%s' --partes"` /
  `" --thesaurus build/aedilis/obiecta 2>/dev/null",` ... `tubus = popen(mandatum, "r");`
- `silva/probationes/apparatus.c:246-250` `"cd '%s' && ./bin/aedilis --corpus '%s' --partes"` ... `tubus = popen(mandatum, "r");`
- `silva/instrumenta/principalia/arbor.c:19` `#include "postulata_posix.h"`
  (asks for POSIX declarations, so Linux glibc should be fine;
  inferred, not built)

## Why it matters

These programs (the `arbor.sh` and `computus.sh` benches) and the
test harness shared by silva's corpus tests (canon_corpus,
exemplaria_lint, arbor_plagula) cannot build or run under MSVC. silva
already runs on Windows (examen 493/493), so this is the piece
keeping the corpus tests and two benches Mac/Linux-only. The
silva/CLAUDE.md HISTORIA note (lines 161-165) records that the tests
moved off per-file popen to one `--corpus` call; the two bench
programs were left on the per-file form.

## Suggested fix

Write one helper (in silva/instrumenta, say `silva_clausuram_petere`)
that runs `bin/aedilis` through `processus_exsequi` with an argument
vector (no shell, no quoting, working directory passed as an argument
or the path made absolute), checks the exit code, and returns the
parsed closure. Call it from arbor.c, computus.c and apparatus.c and
delete the copies. On Windows run `bin/aedilis.exe`.

## How to verify

Build `silva/instrumenta/principalia/arbor.c` and `computus.c` and
the corpus tests with `cl /TC /W3 /we4013`: today `popen` is an
undeclared function (C4013, made an error). After the fix they
compile, and `arbor.sh` on a file whose path holds a single quote
gives the same closure as on a plain path.
