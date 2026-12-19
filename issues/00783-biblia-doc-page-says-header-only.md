<!-- issue 00783 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# docs/bibliothecae/biblia.html says biblia is header-only; lib/biblia.c holds the accessors

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae/biblia.html (generated from the bibliothecae inventory ledger)
platforms: all
found by: inventory/out/L02.md, biblia, Notes

## What is wrong

The biblia doc page gives its implementation as "(header only)". The
accessors (`biblia_versus`, `biblia_nomen_libri`,
`biblia_capitula_in_libro`, `biblia_versus_in_capitulo`,
`biblia_invenire_librum`) are in lib/biblia.c and the data in
lib/biblia_dr.c. The page also names the Bible viewer as its only
user and does not mention `biblia_invenire_librum` (find a book by
name prefix).

## Where

- `docs/bibliothecae/biblia.html:21` `<tr><td>Implementation</td><td>
  <span class="nota">(header only)</span></td></tr>`
- `lib/biblia.c:10`, `:68`, `:80`, `:92`, `:157` the five accessors

## Why it matters

A reader sent to the header looking for the bodies finds nothing, and
the page is the entry point for anyone wanting scripture lookup.

## Suggested fix

Edit the bibliothecae inventory ledger entry for biblia: implementation
lib/biblia.c (accessors) and lib/biblia_dr.c (data); regenerate.

## How to verify

Regenerate and read the Implementation row.
