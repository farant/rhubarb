<!-- issue 00818 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# Stale header comments in indagatio_genera, layout, mensa, memoria_processus, moderamen_fons_forma, librarium_visus

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/ (six headers)
platforms: all (documentation)
found by: inventory/out/L10.md (indagatio_genera "### Notes"), L11.md (layout and librarium_visus "### Notes"), L12.md (mensa, memoria_processus, moderamen_fons_forma "### Notes")

## What is wrong
Each of these headers says something the code no longer does. One
issue for all six because each fix is a line or two of comment; each
library is its own bullet.

1. **indagatio_genera** (the house's searchable kinds). The header's
   table of kinds lists five (res, notae, liber, personae, sancti).
   The body also registers `comites` (companion books, added
   2026-10-22, keyed by a locus with a suffix pattern
   `comes/{clavis}/paginae`).
2. **layout** (first-generation widget screens from STML). The usage
   example calls `layout_creare(piscina, intern, "<layout>...",
   repositorium)`; the function takes `(ContextusWidget* ctx,
   constans character* stml)`. The header also says nothing of the
   second job the body does: seeding entities, semantic types and
   property definitions from `<entitas>` blocks.
3. **mensa** (board state RPC for vitrea apps). The header lists two
   registered handlers (`mensa_status`, `mensa_actum`); the body
   registers four, adding the content-addressed image store
   `mensa_imago_condere` and `mensa_imago_promere`.
4. **memoria_processus** (process memory footprint). The header names
   one implementation, `lib/memoria_processus_macos.c`; posix (Linux
   /proc) and Windows (psapi) bodies exist and differ in what "peak"
   means (on Linux VmHWM, which excludes swap).
5. **moderamen_fons_forma** (pure game-pad value conversions). The
   header says its caller is the macOS source "postea Windows"
   (Windows later); the Windows path through moderamen_fons_xinput.c
   already uses it.
6. **librarium_visus** (first-generation library browser). The header
   defines `LIBRARIUM_PAGINAE_MAX` (256), which nothing uses.

## Where
- `include/indagatio_genera.h:8-14` the table (`res`, `notae`, `liber`, `personae`, `sancti`); `lib/indagatio_genera.c:502-507` `Genus 'comites'` ... `comites_computare (`
- `include/layout.h:24-29` `LayoutDom* dom = layout_creare(piscina, intern,` ... `repositorium);`; `include/layout.h:79-81` `layout_creare (` `ContextusWidget* ctx,` `constans character* stml);`
- `include/mensa.h:15-17` `Tractatores registrati:` with two lines; `lib/mensa.c:404-410` four `internuntius_praebere` calls
- `include/memoria_processus.h:10` `Implementatio: lib/memoria_processus_macos.c (proc_pid_rusage,`
- `include/moderamen_fons_forma.h:5` `(lib/moderamen_fons_macos.m; postea Windows)`; `lib/moderamen_fons_xinput.c:7` `#include "moderamen_fons_forma.h"`
- `include/librarium_visus.h:44` `#define LIBRARIUM_PAGINAE_MAX    CCLVI`

## Why it matters
Headers are what sessions read first; each of these sends a reader to
a wrong signature, a missing handler or a missing platform body.

## Suggested fix
Add `comites` to the indagatio_genera table; correct the layout example
and add a paragraph on entity seeding; list all four mensa handlers;
name all three memoria_processus bodies with the Linux peak caveat;
change "postea Windows" to name moderamen_fons_xinput.c; delete
`LIBRARIUM_PAGINAE_MAX`.

## How to verify
Read each header against its body; `grep -rn LIBRARIUM_PAGINAE_MAX`
returns nothing; the layout example compiles if pasted into a test.
