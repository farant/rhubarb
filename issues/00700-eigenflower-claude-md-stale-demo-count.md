<!-- issue 00700 | source: audit of 2026-12-15 | written 2026-12-15 -->
# eigenflower/CLAUDE.md still says knotapel has 109 demos

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: knotapel/eigenflower/CLAUDE.md
platforms: all
found by: audits/2026-12-15/R06-knotapel-archivum-vendor.md F13

## What is wrong

eigenflower (the applied side of the knotapel knot-theory project)
describes knotapel in its CLAUDE.md as "109 demos". There are now
125 demo folders numbered up to 137, and several of the results it
lists have since been audited (it notes some of that on line 37 but
keeps the old count and the "proved it over 109 demos" claim).

## Where

- `knotapel/eigenflower/CLAUDE.md:5` `... (DKC — 109 demos, 4 formal proofs, novel results ...`
- `knotapel/eigenflower/CLAUDE.md:58` `... knotapel proved it over 109 demos. ...`

## Why it matters

Stale orientation text: a session starting in eigenflower takes the
older picture as current.

## Suggested fix

Update the count and point to knotapel/claims.md for current status
instead of restating figures that will go stale again.

## How to verify

`grep -n '109 demos' knotapel/eigenflower/CLAUDE.md` returns nothing.
