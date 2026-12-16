<!-- issue 00727 | source: audit of 2026-12-15 | written 2026-12-15 -->
# probatio_navigator.c tests navigator_entitatum, not navigator.c

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: probationes/probatio_navigator.c, lib/navigator_entitatum.c
platforms: all
found by: R09-lib-m-o.md F11

## What is wrong
The "navigator" family holds two unrelated units: navigator.c (the
village side-pane, recently worked on) and navigator_entitatum.c (an
older entity-browser widget used by layout.c, schirmata.c and
concha.c). The test named for the family, probatio_navigator.c,
includes only navigator_entitatum.h. navigator.c is actually tested by
probatio_navigator_latus.c and probatio_vicus_navigator.c. The older
file also carries an undated TODO for page height and a fixed initial
page size.

## Where
- `probationes/probatio_navigator.c:5` `#include "navigator_entitatum.h"`
- `lib/navigator_entitatum.c:856` `/* TODO: summa altitudines itemorum pro paginatio accurata */`
- `lib/navigator_entitatum.c:897` `nav->items_per_pagina  = XXX;  /* Valor initiarius */`

## Why it matters
Anyone looking for navigator.c's tests by name finds the wrong unit's,
and coverage tools that match test to source by name will misreport.
The TODO means paging assumes one line per item, which is wrong for
taller items.

## Suggested fix
Rename the test to probatio_navigator_entitatum.c when next touched
(and its build entry). Date or resolve the TODO.

## How to verify
After renaming, each of navigator.c and navigator_entitatum.c has a
test whose name begins with its own.

## Further instances

From J05 (inventory/out/L13.md, sections navigator and
navigator_entitatum; confirmed at dd41b2c2e): probatio_navigator.c
contains no CREDO assertion at all (0 matches); it opens a window
(`probationes/probatio_navigator.c:170` `fenestra = fenestra_creare(
piscina, &configuratio);`) and loops on events until closed (`:193`).
So navigator_entitatum, which concha still calls, has no automated
test, and the file cannot fail in a headless run. Renaming should come
with either a few headless assertions or a note that it is a demo,
not a test.
