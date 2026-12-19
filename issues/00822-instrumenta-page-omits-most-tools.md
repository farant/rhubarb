<!-- issue 00822 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# instrumenta.html, the tools catalogue, omits 52 of the 94 programs in tools/

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae/instrumenta.html
platforms: documentation
found by: audits/2026-12-15/inventory/out/D15.md (Unit summary item 1, and "Absent from the instrumenta page" in many sections) and D16.md (Unit summary item 1)

## What is wrong

docs/bibliothecae/instrumenta.html is the catalogue of house tools. Of
the 94 `tools/*.c` files, 52 are not named on it (checked by grep of
each file name). Missing ones include tools in daily use: praeco
(which the repository's CLAUDE.md tells every agent to run), norma,
auditio (3,077 lines), arca, communio, ferramenta, graphis, aerarium,
clonare, horreum, negotia, statuae, plastica, mundus, scaena,
moderamen, iudex_unitatum, imago_photographica, navigator,
nundinae_apple, oceanus, r2_situla and both fiducia tools. Where a
tool is listed its one line often covers a fraction of it: mensor's
entry gives four of about ten verbs, and diagnostica's says it covers
"C89, CSS, HTML, Markdown..." though it has no Markdown client.

## Where

- `docs/bibliothecae/instrumenta.html` (146 table rows)
- `docs/bibliothecae/instrumenta.html:67` `<td>diagnostics for files through the materia clients (C89, CSS, HTML, Markdown...), one front for every language</td>`
- `tools/diagnostica.c:212` and `:812` (only .sh, .css, .html/.htm, .c/.h are dispatched)

## Why it matters

A session looking for "is there a tool that does X" reads this page
and concludes the tool does not exist, then writes another.

## Suggested fix

Generate the page's table from tools/ (as docs/instrumenta/ already
generates other pages), so a new tool cannot be missing; take each
line from the tool's usage function rather than its head comment.

## How to verify

`for f in tools/*.c; do grep -q "$(basename $f)" docs/bibliothecae/instrumenta.html || echo $f; done`
prints nothing.
