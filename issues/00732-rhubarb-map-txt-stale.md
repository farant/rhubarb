<!-- issue 00732 | source: audit of 2026-12-15 | written 2026-12-15 -->
# rhubarb's MAP.txt heads "Last updated 2026-08-17" with counts a third of today's

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: MAP.txt (repository root)
platforms: all (documentation)
found by: P20-stale-corrections.md F20 (and the M* audits, which found 41 headers unmapped in the plan's copy)

## What is wrong

The codebase map at the root of rhubarb still says "Last updated:
2026-08-17" and gives "include/ 145 header files" and "lib/ 147
implementation files (.c, .m)". Today include/ holds 517 headers and
lib/ 538 .c and .m files. The file was touched since (1f6e2bff1 on
2026-12-01 and b58fb5f87 on 2026-12-03, for the image decoders and
imago_photographica), so the date line is wrong about the file as well
as the counts; it is kept by hand and only patched piecemeal.

## Where

- `MAP.txt:3` "Last updated: 2026-08-17"
- `MAP.txt:13` "include/         145 header files (.h)"
- `MAP.txt:14` "lib/             147 implementation files (.c, .m)"

## Why it matters

MAP.txt is the first file a new session or agent reads for orientation.
Counts off by a factor of three and a date four months old tell the
reader the map can't be trusted, and the units added since August
(arca, aerarium, fortuita, moderamen, the Windows bodies and more) are
missing from it.

## Suggested fix

Generate the counts and the header list from the tree (a small tool
run by the build or a check), and keep only the hand-written prose by
hand; or retire MAP.txt in favour of the plan's MAP module and say so
in CLAUDE.md. At the least, update the date and counts.

## How to verify

The counts in MAP.txt equal `ls include/*.h | wc -l` and
`ls lib/*.c lib/*.m | wc -l`, and a check fails when they drift.
