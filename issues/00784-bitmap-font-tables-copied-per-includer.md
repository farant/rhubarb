<!-- issue 00784 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# The 6x8 and 8x16 bitmap font tables are static in headers, so every including file gets its own copy

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/fons_6x8.h, include/fons_8x16.h (bitmap font data)
platforms: all
found by: inventory/out/L07.md, sections fons_6x8 and fons_8x16, Notes;
  Unit summary finding 5

## What is wrong

Both font tables are defined (not just declared) in their headers with
`interior` (the house spelling of `static`), so each translation unit
that includes the header compiles its own private copy of the data:
2 KB per includer for the 6x8 font, 4 KB for the 8x16 font.

Today fons_6x8.h is included by six library and test files and
fons_8x16.h by three, so a program linking several of them carries
duplicate tables, and a change to the font only reaches a file when
that file is rebuilt.

Also committed beside it is `include/fons_6x8.h.backup` (18,757
bytes), an older copy of the header tracked in git: dead weight that
greps and tools scanning include/ will trip over.

## Where

- `include/fons_6x8.h:28` `interior constans i8 fons_6x8[CCLVI][VIII] = {`
- `include/fons_8x16.h:23` `interior constans i8 fons_8x16[CCLVI][XVI] = {`
- includers of fons_6x8.h: lib/fons.c, lib/fons_visus.c,
  lib/mundus_mappa.c, lib/fenestra_textus.c, lib/glyphae_ductae.c,
  probationes/probatio_fons.c
- includers of fons_8x16.h: lib/gabc_pictura.c, lib/fenestra_textus.c,
  probationes/probatio_fons.c
- `include/fons_6x8.h.backup` (tracked: `git ls-files` lists it)

## Why it matters

Small waste per binary, but it also defeats the one-definition shape
the rest of the house keeps, and two copies of a table can drift if
one file is rebuilt and another is not (stale objects).

## Suggested fix

Move each table into a .c file (lib/fons_6x8.c, lib/fons_8x16.c) and
leave an `extern` declaration in the header; or, if the data must stay
header-only for amalgams, include it from exactly one .c file. Delete
include/fons_6x8.h.backup (git history keeps the old version).

## How to verify

`nm` on a binary that links fons and fenestra_textus shows one
`fons_6x8` symbol instead of several local ones; the fons test still
passes; `git ls-files include | grep backup` is empty.
