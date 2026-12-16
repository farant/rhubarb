<!-- issue 00710 | source: audit of 2026-12-15 | written 2026-12-15 -->
# A materia test makes a directory with system("mkdir -p")

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: materia/probationes
platforms: Windows (cmd.exe has no `mkdir -p` and no single quotes)
found by: R03-materia-parsers.md F6

## What is wrong

The materia compiler-tool test (probatio_materia_coctor, testing
materia_coctor, the generator of registry files) creates its scratch
directory by building a POSIX shell command and calling `system()`.
`mkdir -p '...'` is sh syntax; under cmd.exe it fails (or creates a
directory named `-p`). The path comes from TMPDIR, which is not set on
Windows; then the test falls back to writing in the repository root,
which its own comment calls the old way.

## Where

- `materia/probationes/probatio_materia_coctor.c:510-512`
  `sprintf(via, "mkdir -p '%s/materia/build'",`
  `    radix_temporaria);`
  `CREDO_AEQUALIS_I32 ((i32)system(via), ZEPHYRUM);`
- `:507` `radix = radix != NIHIL ? radix : ".";` (fallback without TMPDIR)

## Why it matters

The test cannot run on Windows as written, and shelling out from a
test for something the house library can do is a needless outside
dependency. Also a path containing a single quote would break the
command.

## Suggested fix

Use the house directory-making call (whatever the file library,
filum, offers) instead of `system()`, and find the temporary folder
the way the class issue `home-and-tmp-assumed-posix` settles.

## How to verify

`grep -n system materia/probationes/*.c` finds nothing; the test runs
under the Windows gate once that gate runs tests.
