<!-- issue 00867 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# symbola and tempestivum are called by nothing but their own tests

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/symbola, lib/tempestivum
platforms: all
found by: inventory/out/L20.md, sections symbola (used by, Notes) and tempestivum (used by, Notes); unit summary finding 4

## What is wrong
Two libraries are built, documented and tested but have no caller:

- symbola (Mach-O symbol-table reader, 670 lines): only
  probationes/probatio_symbola.c includes `symbola.h`. Its own doc page
  says "today only its tests use it". Last touched 2026-11-12 (sweep).
- tempestivum (timers stored as entities, 739 lines): only
  probationes/probatio_tempestivum.c and probatio_actor_integratio.c
  include `tempestivum.h`. It also carries an open TODO: it finds its
  timers by a full-text search of the repository for the genus string
  (`quaerere_textum`) and filters afterwards, because the repository
  has no query by genus. The doc page files it under "the first
  generation"; ludus keeps time differently.

## Where
- `grep -rln '"symbola.h"'` outside lib/, include/: only
  `probationes/probatio_symbola.c:5`
- `grep -rln '"tempestivum.h"'`: only `probationes/probatio_tempestivum.c:4`
  and `probationes/probatio_actor_integratio.c:19`
- `lib/tempestivum.c:287` `/* TODO: Addere quaerere_per_genus ad
  repositorium */`, `:300-301` the text-search workaround
- `docs/bibliothecae/symbola.html:16` "today only its tests use it"

## Why it matters
Unused code still costs: it is compiled and tested in every gate, swept
in every repository-wide change, and listed as a capability that
nothing exercises. tempestivum's workaround scans the whole repository
per call, which would matter the day someone does use it.

## Suggested fix
A decision for Fran: keep (and say in each header what it is kept
for), or move both to archivum/ with their tests. If tempestivum is
kept, replace the text search with a genus query on the repository.

## How to verify
After the decision, the grep above shows either a real caller or no
library.
