<!-- issue 00826 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# knotapel's scrutinium.h, gauss.h and eisenstein.h are unused copies superseded by include/partitio.h

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: knotapel/raqiya/
platforms: all
found by: audits/2026-12-15/inventory/out/D17.md, sections raqiya.h, gauss.h, scrutinium.h (Notes), Unit summary item 4

## What is wrong

scrutinium.h (a generic partition and graph analysis engine) was
translated into the house library include/partitio.h, which says so.
No knotapel demo includes scrutinium.h, gauss.h or eisenstein.h; only
their own tests in knotapel/raqiya/ do. raqiya.h meanwhile keeps its
own partition and edge-list code, so there are three implementations
of one idea. scrutinium.h mixes English and Latin function names.

## Where

- `include/partitio.h:20` ` * Ex scrutinio knotapel (knotapel/raqiya/scrutinium.h) translata, non`
- `knotapel/raqiya/scrutinium.h`, `gauss.h`, `eisenstein.h` (included only by `knotapel/raqiya/probatio_*.c`)

## Why it matters

Duplicated code drifts; a fix in partitio.h will not reach the
knotapel copy, and readers cannot tell which is current.

## Suggested fix

Mark the three headers legacy in knotapel/CLAUDE.md and point new work
at partitio.h; once demos 107-108 are frozen with archive.sh, delete
the unused headers and their tests.

## How to verify

`grep -rl 'scrutinium.h\|gauss.h\|eisenstein.h' knotapel --include=*.c`
lists nothing outside an archive.
