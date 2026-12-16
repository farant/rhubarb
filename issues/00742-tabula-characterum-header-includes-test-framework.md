<!-- issue 00742 | source: audit of 2026-12-15 | written 2026-12-15 -->
# tabula_characterum.h includes the test framework credo.h for a test helper

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/tabula_characterum (character grid)
platforms: all
found by: R11-lib-s-z.md F5

## What is wrong

tabula_characterum (a library unit: a grid of characters) declares in
its public header a test helper, tabula_asserere ("assert that the grid
equals an expected text"), which asserts through the credo test
framework. So the library header includes credo.h, and the library
object needs credo's object to link.

## Where

- `include/tabula_characterum.h:7` `#include "credo.h"`
- `include/tabula_characterum.h:453-454` `/* Assertio helper - comparat
  et imprimit si non aequalis` / ` * Usus cum CREDO framework`
- `lib/tabula_characterum.c:1100` `CREDO_VERUM(aequalis);`
- users of tabula_asserere: probationes/probatio_tabula_characterum.c,
  probationes/probatio_vim.c

## Why it matters

Every program that includes tabula_characterum.h pulls in the test
framework's header, and any program linking tabula_characterum.c must
also link credo, a dependency nothing declares. A library depending on
the test framework is the wrong direction.

## Suggested fix

Move tabula_asserere into a test-side helper (for example
probationes/tabula_characterum_probatio.h, or a small
tabula_characterum_probatio.c) used by the two tests, and drop
`#include "credo.h"` from the library header.

## How to verify

After the move, `grep -n credo include/tabula_characterum.h
lib/tabula_characterum.c` finds nothing, and a program using only the
grid links without credo; the two tests still pass.
