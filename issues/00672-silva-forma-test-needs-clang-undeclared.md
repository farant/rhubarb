<!-- issue 00672 | source: audit of 2026-12-15 | written 2026-12-15 -->
# The silva_forma test needs clang on PATH and nothing says so

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: silva/instrumenta/silva_emendatio.c, silva/probationes/probatio_silva_forma.c
platforms: Windows (MSVC, no clang by default) and any machine without
  clang; macOS and the Ubuntu box used so far have it
found by: R01-silva.md F4

## What is wrong

`silva_emendatio` (an instrumenta module that judges an edit to a C
file) checks the edited text by running the program named `clang`
with `-fsyntax-only`. The compiler name is a string literal; it does
not use the house's compiler setting (lib/compilator.c:970 honours a
`FABRICA_CLANG` environment override) and has no MSVC path (`cl /Zs`).

The test of `silva_forma` (a fontes unit, "C fragments with holes")
links silva_emendatio and asserts that the clang check passes, so the
forma test fails wherever clang is absent. Nothing shows this
dependency: forma.c includes no instrumenta header; the test file
does not declare the outside program (silva/CLAUDE.md lines 130-132
ask tests that run a house binary to declare it with
`<aedilis instrumentum="bin/X"/>`, and give no form for an outside
compiler); silva/aedificatio.stml and silva/CLAUDE.md never mention
clang.

The same module falls back to `/tmp` for scratch space when TMPDIR is
unset; that part is listed under the class issue
`home-and-tmp-assumed-posix`.

## Where

- `silva/instrumenta/silva_emendatio.c:273-274` `argumenta[ZEPHYRUM]  = "clang";` /
  `argumenta[I]         = "-fsyntax-only";`
- `silva/instrumenta/silva_emendatio.c:283-284` `r = processus_exsequi((constans character* constans*)argumenta,` /
  `CXX * M, piscina);` (good: it goes through the house process layer)
- `silva/probationes/probatio_silva_forma.c:11` `#include "silva_emendatio.h"`
- `silva/probationes/probatio_silva_forma.c:835` `/* clang: textus bonus tacet, numerus argumentorum falsus non */`
  ("clang: good text is silent, a wrong argument count is not")
- `silva/probationes/probatio_silva_forma.c:848` `CREDO_VERUM(silva_emendationem_compilare(c->piscina,`
  (asserts the clang run succeeded; a missing clang makes it false)

## Why it matters

On Windows the silva suite would show a forma failure that has
nothing to do with forma, and the cause (no clang) only appears in
the failure text. Anyone porting or trimming dependencies cannot find
this need by reading includes or the build file. It also ties a
fontes test to one compiler for a check MSVC could do.

## Suggested fix

1. Take the compiler from one place: the house compiler setting
   (`FABRICA_CLANG` or whatever lib/compilator.c reads), with an MSVC
   branch (`cl /nologo /Zs /TC`) on Windows.
2. Declare the dependency beside the test (a line in
   silva/aedificatio.stml or a test annotation for outside programs),
   and in silva/CLAUDE.md's Build/test paragraph.
3. Either move the clang half of the forma test into a test of
   silva_emendatio, or make it report "skipped: no compiler" by name
   (not silently pass) when the compiler is absent.

## How to verify

On a machine without clang on PATH (or with PATH emptied for the
run), run `./silva/compile_probationes.sh forma`: today the clang
assertion fails. After the fix it either uses the configured compiler
or reports a named skip.
