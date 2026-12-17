<!-- issue 00794 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# clonatio's doc page says only the macOS variant exists and that different volumes fail

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae/clonatio.html (generated from the ledger inventory)
platforms: doc only
found by: inventory/out/L04.md, section clonatio, Notes; unit finding 1

## What is wrong

The page, last regenerated from change c4e53249 of 2026-10-07, says
"the destination must not exist and must be on the same volume" and
ends "Only the macOS variant exists", and lists only
lib/clonatio_macos.c as the implementation. lib/clonatio_posix.c now
exists: on Linux it copies item by item with FICLONE where offered,
and copies across volumes (the header says EXDEV is never returned).

## Where

- `docs/bibliothecae/clonatio.html` "Only the macOS variant exists." and "Implementation lib/clonatio_macos.c"
- `include/clonatio.h:9-12` `Alibi (Linux): lib/clonatio_posix.c - arbor res post rem copiatur,` ... `copiat (EXDEV numquam)`

## Why it matters

A reader deciding whether bin/clonare works on the Linux lane is told
it does not.

## Suggested fix

Update the clonatio entry of the ledger inventory (the page says to
edit the inventory, not the page): name both variants, say the
same-volume rule is macOS-only, and that Windows has no body.

## How to verify

Regenerate the page and read it against include/clonatio.h.
