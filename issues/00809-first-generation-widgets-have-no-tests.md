<!-- issue 00809 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# arx_caeli, biblia_visus and calendario_visus have no tests

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/arx_caeli.c, lib/biblia_visus.c, lib/calendario_visus.c (first-generation schirmata widgets)
platforms: all (the widgets draw only on macOS today)
found by: inventory/out/L02.md, arx_caeli, biblia_visus, calendario_visus (state; Missing: Tests (core)); unit summary finding 4

## What is wrong

Three first-generation widgets of the schirmata/concha app (December
2025) have no test at all: arx_caeli (the spatial card editor, 3082
lines), biblia_visus (the Douay-Rheims reader, 1367 lines) and
calendario_visus (the liturgical month view, 1487 lines). No file
under probationes/ includes their headers. probatio_kalendarium.c
tests the later calendar page, not calendario_visus.

They are still compiled and wired: lib/concha.c registers all three
(lines 248, 253, 256), lib/schirmata.c switches to them, and
lib/libro_paginarum.c and probationes/probatio_combinado.c include
schirmata.h or concha.h. No program under tools/ or apps/ includes
concha.h or schirmata.h today, so whether these widgets are still
meant to live is a question for Fran.

## Where

- `grep -rln 'arx_caeli\|biblia_visus\|calendario_visus' probationes`
  finds nothing
- `lib/arx_caeli.c:2847` an open TODO (the stale portal relation,
  filed as arx-caeli-portal-not-replaced) that a test would have pinned

## Why it matters

These are the house's widget code with the most logic per line
(collision on drag, pagination so no verse is split, history and saved
state in entities) and nothing guards them against regressions from
changes in widget, entitas_repositorium, thema or delineare. A defect
already sits in arx_caeli unnoticed.

## Suggested fix

If the widgets are to live on, add headless tests of their pure parts:
arx_caeli card creation, collision and move against an in-memory
repository; biblia_visus pagination (no verse split; Psalm 118's 176
verses fit in 64 pages) and `biblia_visus_navigare_ad` parsing;
calendario_visus key moves across month and year ends. If they are
retired in favour of the newer panes, say so and remove them instead.

## How to verify

New tests run in the ordinary suite and fail when, for example, the
collision check is removed.
