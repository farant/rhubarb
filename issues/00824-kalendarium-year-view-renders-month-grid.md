<!-- issue 00824 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# kalendarium accepts the year view (annus) but draws the month grid under a year title

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: lib/kalendarium.c (calendar pane of vicus), apps/calendarium/organum.stml
platforms: all
found by: inventory/out/L10.md, kalendarium, "### Missing" and "### Notes" (the open question on "annus")

## What is wrong
The calendar's manifest lists `annus` (year) as one of the six allowed
values of its `visus` (view) field, and the library gives that view a
route (`calendarium/annus/2026`) and a title ("2026"). But no code draws
a year. The view tests in the body (`visus_diei`, `visus_agendae`,
`visus_hebdomadis`, `visus_monitorum`) know only day, agenda, week and
reminders; everything else falls through to the month grid. So a route
or history entry with `visus="annus"` shows a month grid whose title and
place say "2026", and the month keys then move by day and week inside
what the place line calls a year. The manifest comment calls the year
view stage "A5", which was not built.

## Where
- `apps/calendarium/organum.stml:30` `<optio>annus</optio>`
- `apps/calendarium/organum.stml:3` `... dies (A3), annus (A5).`
- `lib/kalendarium.c:5131` `"dies", "hebdomas", "annus", "agenda", "monita" };`
- `lib/kalendarium.c:5175-5177` `alioquin si (strcmp(visus, "annus") == ZEPHYRUM)` ... `sprintf(b, "calendarium/annus/%04d", ...)`
- `lib/kalendarium.c:5218-5220` the title "%d" for annus
- `lib/kalendarium.c:320-327` `visus_diei` (and its siblings at 594-616): no test for "annus"
- `include/kalendarium.h:247` the header documents `".../annus/2026"` as a place

## Why it matters
A view that the manifest accepts and the history can restore shows the
wrong thing with a misleading title. Anyone reading the header believes
a year view exists.

## Suggested fix
Either build the year view (twelve small month grids) or remove `annus`
from the manifest's options, from `visus_loci`, from `kalendarium_locus`
and `kalendarium_locus_titulus`, and from the header comment, so a
route naming it is refused like any other bad value. Which one is a
choice for Fran.

## How to verify
Mount the pane with route `calendarium/annus/2026` in a test (or set
`visus` to `annus` through the gate) and snapshot the drawing: today it
should be the month grid with the title "2026". After the fix, either a
year grid or a refused route.
