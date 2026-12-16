<!-- issue 00852 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# quaerere doc page says only its own tests use it; sancti does

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae/quaerere.html (fuzzy matching)
platforms: documentation only
found by: inventory/out/L16.md, quaerere Notes and Unit summary finding 4

## What is wrong
The page ends "Today only its own tests use it." lib/sancti.c (the
saints corpus reader) includes quaerere.h and uses it.

## Where
- `docs/bibliothecae/quaerere.html` "Today only its own tests use it."
- `lib/sancti.c` `#include "quaerere.h"`

## Why it matters
Someone retiring or changing quaerere on the page's word would break
sancti. See also two-fuzzy-matchers-quaerere-similitudo.

## Suggested fix
Edit the ledger inventory paragraph the page is generated from to name
sancti as the user, and regenerate.

## How to verify
The regenerated page names sancti.
