<!-- issue 00751 | source: audit of 2026-12-15 | written 2026-12-15 -->
# saltuarius and ludus_tessera tests make fixtures through a POSIX shell and redirect stdout with mkstemp and dup

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: saltuarius/probationes, ludus_tessera/probationes
platforms: Windows (MSVC, cmd)
found by: R04-briar-crusta-tessera.md F8

## What is wrong

The saltuarius tests (the TUI code explorer's) create their fixture
folders with `system("mkdir -p ...")`, and one copies files with
`system("mkdir -p '...' && cp ...")`; both need a POSIX shell.
ludus_tessera's bridge test redirects stdout through `mkstemp`, `dup`
and `dup2`, which MSVC does not provide under those names. The
library code of these units has no such calls; only the tests do.

(briar's plagulae test also does `chdir("/tmp")`; that instance is
filed under the class issue home-and-tmp-assumed-posix.)

## Where

- `saltuarius/probationes/probatio_saltuarius_salve.c:59`
  `(vacuum)system(mandatum);` (a `mkdir -p` command)
- `saltuarius/probationes/probatio_saltuarius_limes.c:51`
  `(vacuum)system(mandatum);` (a `mkdir -p` command)
- `saltuarius/probationes/probatio_saltuarius_limes.c:370`
  `(vacuum)system(mandatum);` (`mkdir -p '...' && cp ...`)
- `ludus_tessera/probationes/probatio_ludus_tessera_pons.c:202-216`
  `fossa = (s32)mkstemp(via); servata = (s32)dup(I); ...
  (vacuum)dup2(fossa, I);`

## Why it matters

These tests cannot be compiled or run on Windows, and the `system`
calls ignore their result, so a failed `mkdir` would surface later as a
confusing fixture error rather than at its cause.

## Suggested fix

If Windows tests are wanted: use `filum_directorium_creare_cum_parentibus`
and `filum_scribere` (already in lib) in place of the shell, and check
their results; for the stdout redirect, put the dup/mkstemp behind a
small lib helper with a Windows variant (`_dup`, `_dup2`,
`_mktemp_s`), or test the bridge's write through a memory sink instead.

## How to verify

Grep these test folders for `system(`, `mkstemp`, `dup2`: none after
the fix; the gates stay green on macOS and Linux.
