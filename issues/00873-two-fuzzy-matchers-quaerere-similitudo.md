<!-- issue 00873 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# Two fzf-style fuzzy matchers exist side by side: quaerere and similitudo

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: lib/quaerere.c, lib/similitudo.c
platforms: all
found by: inventory/out/L16.md (quaerere) and inventory/out/L18.md (similitudo), unit summaries ("fzf-style fuzzy matching" both)

## What is wrong
Two libraries implement the same algorithm (case-insensitive
subsequence match, bonuses at word boundaries and for runs, gap
penalties): quaerere (644 lines, allocating, with a filter-and-sort
API) and similitudo (278 lines, pure, no allocation). Each has its
own test and its own scoring constants, so the same query can rank
candidates differently depending on which one a tool calls.

## Where
- `include/quaerere.h:1` `/* quaerere.h - Fuzzy String Matching (fzf-style)`
- `include/similitudo.h:1` `/* similitudo.h - congruentia nebulosa, genus fzf (fuzzy matching) */`
- users of quaerere: `lib/sancti.c`; users of similitudo: `lib/canon.c`, `lib/nomenclator.c`, `tools/briar.c`, silva tools (arbor, nexus, emitte), officina's legatus, gesta's tabularium

## Why it matters
Duplicated code to maintain and two rankings for one idea. Low.

## Suggested fix
Keep one (similitudo is pure and has more users); give it the
filter-and-sort convenience quaerere offers, move sancti.c to it, and
retire quaerere with its doc page. Or, if both are kept on purpose,
say in each header why and which to use.

## How to verify
grep for `#include "quaerere.h"` finds nothing outside the retired
files; the sancti tests still pass.
