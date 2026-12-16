<!-- issue 00832 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# First-generation librarium reader is untested, truncates paths silently, and duplicates lector

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: lib/librarium_lector.c, lib/librarium_visus.c (first-generation plain-text book reader and library browser)
platforms: all
found by: inventory/out/L11.md, librarium_lector and librarium_visus ("state:", "### Missing" first two bullets, "### Notes"), lector "### Notes" (duplicated functionality)

## What is wrong
1. No tests. librarium_lector (22 public functions: pagination,
   sentence mode, progress persistence) and librarium_visus (2805-line
   body) have no test file; `ls probationes | grep librar` finds none.
   They are still compiled into the first-generation shell (included by
   lib/concha.c and lib/schirmata.c).
2. Silent path truncation. `librarium_lector_carcare` copies the book
   path into a 512-byte buffer, cutting anything longer to 511 bytes,
   and then opens the truncated path. A long path opens the wrong file
   or fails as "empty book" with no word about why. The book id is cut
   to 31 bytes the same way.
3. Possibly doubled entity ids (guess). schirmata builds the id
   `"LibrariumStatus::%d"` and librarium_visus passes it as the slug to
   `entitas_scaffoldare(repo->datum, "LibrariumStatus", entitas_id)`,
   whose genus is already "LibrariumStatus"; the header's examples use
   the same form. Whether scaffoldare then makes
   `LibrariumStatus::LibrariumStatus::0` was not checked. Save and load
   use the same form, so it round-trips either way.
4. Duplication. lector, lector_bibliotheca and lector_paginae are a
   second, newer complete reader (EPUB, sentence-anchored positions
   that survive resizing, favourites, 650+ assertions). librarium_*
   keeps its own pagination and progress (saved as a page number, so
   it drifts when the window changes size). Neither page says which is
   current.

## Where
- `lib/librarium_lector.c:76-81` `len_via = strlen(via);` `si (len_via >= LIBRARIUM_LECTOR_VIA_MAX)` `{ len_via = LIBRARIUM_LECTOR_VIA_MAX - 1; }` `memcpy(lector->via_buffer, via, len_via);`
- `lib/librarium_lector.c:101` `lector->textus = filum_legere_totum(lector->via_buffer, lector->piscina);`
- `include/librarium_lector.h:34-35` `LIBRARIUM_LECTOR_NUMERUS_MAX XXXII`, `LIBRARIUM_LECTOR_VIA_MAX DXII`
- `lib/schirmata.c:843` `sprintf(entitas_id, "LibrariumStatus::%d", schirma_index);`
- `lib/librarium_visus.c:2556-2557` `entitas = repo->entitas_scaffoldare(repo->datum, "LibrariumStatus",` `entitas_id);`
- `include/librarium_visus.h:231,245` `(e.g., "LibrariumStatus::0")`

## Why it matters
Untested code that still builds can break without anyone noticing; the
truncation turns a long path into a quiet wrong result; and two
readers with different persistence rules invite fixes in the wrong one.

## Suggested fix
Ask Fran whether librarium_* is retired now that lector exists (the
inventory's open question). If retired, move librarium_lector and
librarium_visus to archivum/ with their callers in concha/schirmata. If
kept: refuse paths of 512 bytes or more instead of cutting them, add a
small test for load, page and sentence navigation and progress
round-trip, and settle the entity id form.

## How to verify
If kept: a test that loads a path of 600 bytes gets FALSUM with a
reason; a probatio_librarium_lector.c exists and runs in the suite.
If retired: grep finds no librarium_ include outside archivum/.
