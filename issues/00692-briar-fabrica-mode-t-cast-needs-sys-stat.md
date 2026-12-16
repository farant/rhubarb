<!-- issue 00692 | source: audit of 2026-12-15 | written 2026-12-15 -->
# briar_fabrica.c includes sys/stat.h only to cast a constant to mode_t

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: briar/fontes/briar_fabrica.c
platforms: Windows (MSVC); harmless elsewhere
found by: R04-briar-crusta-tessera.md F3

## What is wrong

`filum_modum_ponere` (lib's "set file mode") takes an `integer` (int),
but briar_fabrica.c (briar's project writer) passes `(mode_t)0755`.
That cast is the only reason the file includes the system header
`<sys/stat.h>`; every other system call in briar/fontes goes through
lib. MSVC's `<sys/stat.h>` has no `mode_t`, so this one line would stop
the file compiling there.

## Where

- `briar/fontes/briar_fabrica.c:15` `#include <sys/stat.h>`
- `briar/fontes/briar_fabrica.c:2156`
  `chorda_ut_cstr(p->via, piscina)), (mode_t)0755);`
- `include/filum.h:302-304` `filum_modum_ponere (constans character*
  via, integer modus);`

A grep for `mode_t`, `S_I` or `struct stat` in briar_fabrica.c finds
only line 2156.

## Why it matters

A needless system include and a type the callee does not take; it
breaks the unit's otherwise clean "system calls only through lib" rule
and its MSVC build.

## Suggested fix

Write `(integer)0755` and remove `#include <sys/stat.h>`.

## How to verify

Build briar on macOS and Linux after the change (no warnings, gates
green); grep the file for `sys/stat` and `mode_t` (none).
