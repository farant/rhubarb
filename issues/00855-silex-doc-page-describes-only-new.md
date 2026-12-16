<!-- issue 00855 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# silex doc page describes only version 0 "new", not its version-control half

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae/silex.html (scaffolder and small VCS)
platforms: documentation only
found by: inventory/out/L18.md, silex Notes and Unit summary finding 5

## What is wrong
The page says "Version 0 does 'new'" and describes the VCS only as
"in the vision". lib/silex.c now has status, condere (commit),
historia (log, also per file), differentia (diff), proicere,
renovare and partes; the page's "Last change" is 2026-10-02 while the
library changed on 2026-12-14.

## Where
- `docs/bibliothecae/silex.html` "Version 0 does &#x27;new&#x27;: it computes a library closure ..."
- `lib/silex.c:3244` `silex_status (`, `:3344` `silex_condere (`, `:3519` `silex_historia (`, `:4114` `silex_differentia_plicarum (`, `:4232` `silex_proicere (`, `:4555` `silex_renovare (`, `:5000` `silex_partes (`
- `include/silex.h:239` ` * VCS: status / condere / historia`

## Why it matters
The page undersells and misdescribes the tool; a reader will not know
silex already commits, diffs and logs.

## Suggested fix
Update the ledger inventory paragraph for silex to describe both
halves (scaffolding, and the volumen-backed VCS verbs) and regenerate.

## How to verify
The regenerated page names each verb that silex.h declares.
