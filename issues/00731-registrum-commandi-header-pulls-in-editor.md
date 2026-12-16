<!-- issue 00731 | source: audit of 2026-12-15 | written 2026-12-15 -->
# registrum_commandi.h includes pagina.h only for one pointer member

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: include/registrum_commandi.h (command registry)
platforms: all (build closure)
found by: R10-lib-p-r.md F7

## What is wrong
The command registry header includes `pagina.h` (the 2D text editor)
only to declare a `Pagina* pagina` member. `pagina.h` in turn includes
`fenestra.h` (window), `vim.h`, `tabula_characterum.h` and
`coloratio.h`. Since aedilis (the build tool) builds a test's
dependency closure from includes, every user of the registry, for
example `probationes/probatio_coloratio.c`, pulls in the editor and
the window layer. The closure effect is inferred, not measured.

## Where
- `include/registrum_commandi.h:6` "#include \"pagina.h\""
- `include/registrum_commandi.h:36` "Pagina* pagina;           /* Which pagina triggered command */"
- `include/pagina.h:7-10` includes fenestra.h, tabula_characterum.h, vim.h, coloratio.h
- `include/pagina.h:40` "nomen structura {" (the Pagina struct has no tag)

## Why it matters
Larger link closures for tests and tools, slower builds, and the
window layer dragged onto platforms that may not need it.

## Suggested fix
Give the Pagina struct a tag in pagina.h and forward-declare it in
registrum_commandi.h (as registrum_widget.h does for
ContextusWidget). Then add `#include "pagina.h"` to any of the
registry's users that relied on getting it transitively (several
headers include registrum_commandi.h: layout.h, concha.h, widget.h,
schirmata.h, libro_paginarum.h).

## How to verify
Everything still builds; the aedilis closure of probatio_coloratio no
longer lists pagina, fenestra or vim.
