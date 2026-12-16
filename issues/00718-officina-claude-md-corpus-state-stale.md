<!-- issue 00718 | source: audit of 2026-12-15 | written 2026-12-15 -->
# officina/CLAUDE.md gives the corpus state of 2026-11-30 and does not mention M6

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: officina/CLAUDE.md (documentation)
platforms: all
found by: R02-officina.md F7

## What is wrong
The "VISIO" section of officina/CLAUDE.md states the corpus bar as of
2026-11-30: 215 of 476 root suites pass interpreted and 199 are held
by the `cursor` gate. The phase-log's 2026-12-12 report raised the
gate to 229 suites (251 passing; 267 at a 300-second ceiling), and
`probationes/fixa/cursor_transitus.txt` now holds 229 entries. The
file also says nothing of milestone M6 (the interpreter on Linux
x86-64, begun 2026-12-14/15).

## Where
- `officina/CLAUDE.md:60-63` "STATE 2026-11-30 (M5b slice 1): the bar is alive again after credo v2 killed it - 215 of 476 root suites pass interpreted, 199 are held by the gate `cursor` (fixa/cursor_transitus.txt)."
- `officina/phase-log.md:7256` "Gated: `cursor` 199 -> 229 suites"
- `officina/probationes/fixa/cursor_transitus.txt` (229 non-comment lines)

## Why it matters
CLAUDE.md is what every agent session reads first; a stale count
makes the gate look smaller than it is and hides that a Linux target
now exists, which bears on any change to platform code.

## Suggested fix
Update the STATE line to the 2026-12-12 figures (point to that
RELATIO in the phase-log) and add one line on M6 and its Linux
x86-64 interpreter target.

## How to verify
Read the STATE line against the latest RELATIO in phase-log.md and
against `grep -v '^#' probationes/fixa/cursor_transitus.txt | grep -c .`.
