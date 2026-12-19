<!-- issue 00827 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# docs/knotapel.html and knotapel/research/README.md state results that claims.md marks fallen

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/knotapel.html, knotapel/research/README.md
platforms: documentation
found by: audits/2026-12-15/inventory/out/D17.md, sections knotapel (overview), knotapel demos, knotapel reading and archive (Notes), Unit summary item 1

## What is wrong

knotapel's live record of what holds is knotapel/claims.md, which
tags many entries [falls] (48 lines carry the tag). The two public-facing summaries predate the
exact audits and point to no corrections:

- docs/knotapel.html goes no further than demo 113 (demos run to 137)
  and never mentions claims.md.
- knotapel/research/README.md states as "The Core Result" that 65,536
  valid triples (~35%) compute XOR. claims.md 9.2 says those figures
  came from caps: uncapped, 28,644 triples work (10.9%), and 9.3 says
  random phases do about as well.

## Where

- `knotapel/research/README.md:16` `## The Core Result`
- `knotapel/research/README.md:18` `... **saturated** with XOR solutions (~35% of all triples work). 65,536 valid triples ...`
- `knotapel/claims.md:362`-`:364` (9.2: "65,536 valid triples", "~35%" ... came from caps)
- `docs/knotapel.html` (highest demo named: demo_113; no "claims.md")

## Why it matters

A reader (or an agent) who starts from the doc page or the research
README takes fallen claims as results.

## Suggested fix

Put a dated correction banner at the top of both, pointing to
claims.md; then bring docs/knotapel.html through demo 137 or mark it
as covering D01-D113 only.

## How to verify

Both files name claims.md near the top; the README's core result
matches claims.md 9.2.
