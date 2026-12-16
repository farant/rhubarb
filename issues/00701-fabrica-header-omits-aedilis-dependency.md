<!-- issue 00701 | source: audit of 2026-12-15 | written 2026-12-15 -->
# fabrica.h omits that the judge depends on aedilis_hospes

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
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

## Further instances

### From J03 (inventory/out/L07.md, fabrica_ordo and fabrica_sanare Notes)

Two more stale or misplaced comments in fabrica.h (confirmed by reading
at dd41b2c2e; not run):

- `include/fabrica.h:1073-1076` above `fabrica_undas_formare`:
  `/* Undae: actiones ... quae SIMUL currere possent ...` /
  ` * Monstratur solum (Q41: sanare seriatim currit). */` = "shown only
  (Q41: heal runs serially)". lib/fabrica_sanare.c now heals wave by
  wave with members run at once: `_sanare_per_undas` at
  `lib/fabrica_sanare.c:3024`, called at `:3148` (plan 2 T6). The
  library doc page fabrica.html already says actions "heal and are
  judged in parallel", so header and page disagree.
  Fix: say waves are used by fabrica_sanare and how many run at once.
- `include/fabrica.h:1117-1127`: the long comment describing
  `fabrica_sanare` ("Sanare. 'electa': viae artificiorum ...") sits
  directly above the AMBITUS SANANDI comment and
  `fabrica_ambitum_sanandi` (`:1135`), and fabrica_vestigium_sanandi
  comes between, while `fabrica_sanare` itself is declared at
  `:1157` with no comment of its own. A reader takes the heal contract
  for the scope function's. Fix: move that comment block to sit above
  the `fabrica_sanare` declaration.
