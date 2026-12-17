<!-- issue 00758 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# eventus_stml neither writes nor reads the menu item number, so replayed menu events lose their item

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: lib/eventus_stml.c (events to and from STML replay files)
platforms: all (menu events come from macOS today)
found by: inventory/out/L06.md, section eventus_stml, Missing (first bullet) and unit finding 2

## What is wrong

An `EVENTUS_MENU` event carries which menu item was chosen in
`datum.menu.signum`. eventus_stml knows the kind's name ("menu") but its
writer and reader have no case for `EVENTUS_MENU`, and the word
`signum` does not appear in lib/eventus_stml.c. A recorded menu event
is written as a bare `<eventus genus="menu" .../>` and read back with
`signum` zero.

## Where

- `include/eventus.h:361` `i32 signum;         /* a fenestra_menu_addere datum */`
- `lib/fenestra_macos.m:365` `eventus.datum.menu.signum  = (i32)[sender tag];` (the source sets it)
- `lib/atrium.c:573` `&& eventus.datum.menu.signum == (i32)ATRIUM_SIGNUM_VISIO)` (a consumer reads it)
- `lib/eventus_stml.c:234-374` the per-kind cases (mouse, key, wheel, resize, text, drop, capabilities); none for `EVENTUS_MENU`

## Why it matters

Recordings made by the notary or bin/auscultator and replayed later
(tools/auscultator.c, tools/auscultator_terminalis.c, and the
conformance tables through eventus_conformitas) cannot reproduce a menu
choice: atrium's "visio" menu item, for one, would replay as item 0.

## Suggested fix

Add a case for `EVENTUS_MENU` to both directions writing and reading a
`signum` attribute, in eventus_scribere_stml / eventus_legere_stml and
the notary variants; a file without the attribute reads as 0 as now.

## How to verify

Add a round-trip section to probatio_eventus_stml: an `EVENTUS_MENU`
with `signum = 7` written and read back must keep 7.
