<!-- issue 00825 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# knotapel/kill_caffeinate.sh kills every caffeinate process forever and has nothing to do with knotapel

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: knotapel/kill_caffeinate.sh
platforms: macOS (where caffeinate exists); pkill -f matches by full command line everywhere
found by: audits/2026-12-15/inventory/out/D17.md, section knotapel (overview) (Notes), Unit summary item 5

## What is wrong

The script is an endless loop that runs `pkill -f caffeinate` every
five seconds. `-f` matches any process whose command line contains
"caffeinate", not only macOS's caffeinate. Nothing in the tree calls
it; it sits in knotapel's root, unrelated to the research.

## Where

- `knotapel/kill_caffeinate.sh:2` `while true; do`
- `knotapel/kill_caffeinate.sh:3` `    pkill -f caffeinate 2>/dev/null`

## Why it matters

Run by accident (or by a sweep that runs every .sh), it silently stops
anything keeping the machine awake (a long build or benchmark) until
killed, and lets the Mac sleep mid-run.

## Suggested fix

Delete it, or move it to a personal scripts folder outside the
repository.

## How to verify

`ls knotapel/kill_caffeinate.sh` fails.
