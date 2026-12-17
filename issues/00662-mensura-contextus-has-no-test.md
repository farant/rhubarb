<!-- issue 00662 | source: audit of 2026-12-15 | written 2026-12-15 -->
# mensura_contextus has no test, and its new Windows branch behaves differently

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: lib/mensura_contextus.c (build/run context for the measurement journal)
platforms: all; the untested Windows branch matters on Windows
found by: M01-foundations.md F1

## What is wrong

No file in `probationes/` (the tests folder) includes
`mensura_contextus.h` or calls any of its functions
(`mensura_contextum_parare`, `mensura_contextum_arboris`, ...). They are
called only from `tools/mensor.c` and `tools/fabrica_memoria.c`. The
plan's map named `probationes/probatio_mensura_cursus.c` as its test,
but that file tests the run journal in mensura.c and does not include
this header.

On 2026-12-11 (commit 681cf54d8) the unit gained a Windows branch:
`getcwd` through `_getcwd` with separators turned to "/", and `setenv`
through `_putenv_s`. The commit message itself notes a difference:
`_putenv_s` with an empty value REMOVES the variable, so a child sees it
absent and computes it again, where under POSIX it inherits an empty
value. None of this is tested.

## Where

- `lib/mensura_contextus.c:25` comment "NOTA: _putenv_s cum valore ..." (note on the empty-value difference)
- `lib/mensura_contextus.c:28` `#define setenv(n, v, superscribe) _putenv_s((n), (v))`
- `grep -rln mensura_contextus probationes` prints nothing.

## Why it matters

The context it records (working directory, tree, environment handed to
children) is what makes measurements comparable. A fault here
corrupts the measurement journal quietly, and the Windows-only
behaviour difference is exactly the kind a test should pin.

## Suggested fix

Add `probationes/probatio_mensura_contextus.c` covering: context of a
known tree, the path separator normalisation, and the environment
handed to a child, with the empty-value case stated per platform (or
make the Windows branch avoid the empty-value removal, for example by
never setting an empty value and documenting it).

## How to verify

The new test runs green on macOS, Linux and under MSVC, and fails if
the `_putenv_s` branch or the separator conversion is broken.
