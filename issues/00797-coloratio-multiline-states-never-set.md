<!-- issue 00797 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# coloratio declares comment, string and STML line states it never sets; its doc page says multi-line strings and comments work

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/coloratio.h, lib/coloratio.c, docs/bibliothecae/coloratio.html
platforms: all
found by: inventory/out/L04.md, section coloratio, Missing (first bullet) and Notes; unit finding 2

## What is wrong

coloratio.h declares four line-end states: `STATUS_LINEA_IN_SPUTNIK`,
`STATUS_LINEA_IN_STML`, `STATUS_LINEA_IN_CHORDA` (inside a multi-line
string) and `STATUS_LINEA_IN_COMMENT` (inside a block comment). The
body only ever sets and tests the Sputnik state; the other three are
dead. The doc page says the two passes exist "so that multi-line
blocks (a <sputnik> script inside the text, a string, a comment) are
coloured with their context", which the code does not do for strings
or comments.

## Where

- `include/coloratio.h:66-69` `STATUS_LINEA_IN_SPUTNIK = 1,` ... `STATUS_LINEA_IN_COMMENT = 4   /* Inside block comment */`
- `lib/coloratio.c:821` `status  = STATUS_LINEA_IN_SPUTNIK;` (the only state ever set)
- `lib/coloratio.c:1075` `si (   status_initium == STATUS_LINEA_IN_SPUTNIK`
- `docs/bibliothecae/coloratio.html` (generated from the ledger inventory) "a string, a comment"

## Why it matters

A reader of the header or the page expects multi-line strings and
comments to colour correctly on the first-generation page; they do
not, and the unused enum values look like working states.

## Suggested fix

Either remove the three unused states and correct the inventory text
the page is generated from (say: only <sputnik> blocks carry state
across lines), or implement them. Edit the ledger inventory, not the
generated page.

## How to verify

grep for each state name in lib/coloratio.c finds a use, or the name
is gone; the regenerated page no longer claims strings and comments.
