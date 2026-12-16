<!-- issue 00788 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# calendarium_liturgicum doc page gives 24 functions (there are 25) and names calendario_visus as its only user

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae/calendarium_liturgicum.html (generated from the bibliothecae inventory ledger)
platforms: all
found by: inventory/out/L02.md, calendarium_liturgicum, Notes

## What is wrong

The doc page for calendarium_liturgicum (the Roman liturgical
calendar with the US proper) says lib/calendarium_liturgicum.c has 24
functions; the header declares 25 and the body defines 25. It ends
"The calendar view (calendario_visus) is its user", but it is now also
used by kalendarium, schirmata, vicus_applicatio, conspectus_dies and
tools/kalendarium_mensura.c. It says nothing of precedence, transfers,
holy days of obligation or feast search (`calendarium_invenire_festum`,
`calendarium_dies_obligationis`). "Last change" reads 2026-09-12.

## Where

- `docs/bibliothecae/calendarium_liturgicum.html:21` `(24 functions)`
- `docs/bibliothecae/calendarium_liturgicum.html:16` `The calendar
  view (calendario_visus) is its user.`
- `include/calendarium_liturgicum.h:250-427` 25 declarations;
  `grep -c '^calendarium_[a-z_]* *($' lib/calendarium_liturgicum.c`
  gives 25

## Why it matters

The count is generated and looks authoritative; the single named user
hides that the newer kalendarium page depends on this library.

## Suggested fix

Correct the ledger entry (count, users, the precedence and obligation
features) and regenerate; if the count is computed, find why it is one
short (perhaps the latest function was added after the count was
taken).

## How to verify

Regenerate and compare the count with the grep above.
