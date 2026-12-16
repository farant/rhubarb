<!-- issue 00734 | source: audit of 2026-12-15 | written 2026-12-15 -->
# silva/CLAUDE.md's origo fallback example points at the wrong line

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: silva/CLAUDE.md
platforms: all (documentation)
found by: R01-silva.md F6

## What is wrong

The re-orientation protocol (step 6, "warm the bench") gives a
known-good command for the `origo` bench tool, which shows the
expansion story of a token: `./silva/origo.sh lib/piscina.c 239:5`,
promising the `if` that latina's `si` expands to. lib/piscina.c has
moved on: line 239 is now the second line of a declaration, and the
nearest `si` is in `alioquin si` ("else if") at line 234. The example
no longer shows what it says, so the first thing a new session does
with this tool is meet a puzzling result.

## Where

- `silva/CLAUDE.md:84-85` `` `./silva/origo.sh `` /
  `` lib/piscina.c 239:5` ('if' <- si). ``
- `lib/piscina.c:239` `            memoriae_index capacitas_nova =`
- `lib/piscina.c:234` `        alioquin si (piscina->est_dynamicum)`

## Why it matters

The protocol exists so a fresh session builds trust in the read
bench by seeing real output. A stale anchor teaches the opposite.
Any pinned line number in a house file will drift again.

## Suggested fix

Either point it at line 234 with the column of `si`
(`lib/piscina.c 234:18`; counted by hand, not run), or better anchor it to
something that does not move, e.g. a line in a frozen fixture under
silva/probationes/fixa/, or let origo take a symbol plus an offset.

## How to verify

Run the command given in silva/CLAUDE.md and see that its output
names `si` expanding to `if`.
