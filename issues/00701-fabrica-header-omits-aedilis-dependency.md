<!-- issue 00701 | source: audit of 2026-12-15 | written 2026-12-15 -->
# fabrica.h omits that the judge depends on aedilis_hospes

status: open
verified: no (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/fabrica_declarationes.c, include/fabrica.h (the build judge)
platforms: all
found by: R08-lib-d-l.md F9

## What is wrong
fabrica.h lists the build judge's sources and dependencies and says
the machine touches disk and processes only through FabricaSutura. But
fabrica_declarationes.c also includes aedilis.h and calls
aedilis_hospes() (which answers from compile-time __APPLE__ / _WIN32 /
__linux__) to drop declarations whose `hospes=` attribute does not name
the present host. So the judge's verdict depends on the platform it was
compiled on, and fabrica links aedilis. Probably intended; the header
just does not say so (stale documentation).

## Where
- `lib/fabrica_declarationes.c:9` `#include "aedilis.h"`
- `lib/fabrica_declarationes.c:558-564` `/* hospes="macos linux" ...`
  then `constans character* hospes = aedilis_hospes();`
- `include/fabrica.h:4-9` the list of bodies, `:11-18` the includes,
  and `:31` `Machina PURA: discum et processus per suturam solam
  (FabricaSutura)`; none names aedilis

## Why it matters
Anyone reasoning about fabrica as a pure function of its inputs (or
porting it) will miss that the host is an input.

## Suggested fix
One line in fabrica.h naming aedilis_hospes as a dependency and why
(host-filtered declarations).

## How to verify
Read fabrica.h after the change; grep fabrica*.c for includes and check
each is named.
