<!-- issue 00752 | source: audit of 2026-12-15 | written 2026-12-15 -->
# vexilla.sh's usage comment still adds -O2 for benchmarks though the table carries it

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: tools/vexilla.sh (the house compiler flag table)
platforms: all (documentation only)
found by: X3-floats.md F8

## What is wrong

The header comment of tools/vexilla.sh shows two ways to use the
flag table: an ordinary form, and a "benchmark" form that appends
`-O2`. But the table `VEXILLA_C89` itself now ends with `"-O2"` and
`"-g"` (set by fabrica-6 T8, per aedilis.stml:59), so the ordinary
form is already optimised and the benchmark line adds nothing but a
duplicate flag. The comment is stale.

## Where

- `tools/vexilla.sh:12`
  `#   declare -a GCC_FLAGS=("${VEXILLA_C89[@]}" "-O2")    # benchmark`
- `tools/vexilla.sh:51-52` `"-O2"` and `"-g"` inside the table.

## Why it matters

Harmless to the build; it misleads a reader into thinking the
ordinary build is unoptimised, and into thinking benchmarks and tests
run under different flags (they do not).

## Suggested fix

Drop the benchmark usage line, or replace it with a note that the
table already carries `-O2 -g`.

## How to verify

Read tools/vexilla.sh lines 9-14 against the table.
