<!-- issue 00707 | source: audit of 2026-12-15 | written 2026-12-15 -->
# knotapel/CLAUDE.md asks for explorers-log.md updates but the log stops at 2026-10-13

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: knotapel/CLAUDE.md, knotapel/explorers-log.md
platforms: all
found by: audits/2026-12-15/R06-knotapel-archivum-vendor.md F10

## What is wrong

The last section of explorers-log.md is the "Synthesis (2026-10-13)"
covering D114-D125. Demos D126 to D137 appear in it once in 6 869
lines. knotapel/CLAUDE.md still tells the explorer to write to the
log periodically and to prepare log updates before each next demo.
Either the log was retired in favour of claims.md and CLAUDE.md is
stale, or the log has fallen behind.

## Where

- `knotapel/CLAUDE.md:10` `- there is a file called explorers-log.md that the explorer can (and should periodically) write to`
- `knotapel/CLAUDE.md:25` `... explorer should prepare this as well as updates to explorers log for team lead once we move on to next demo.`
- `grep -cE 'D1(2[6-9]|3[0-7])|Demo 1(2[6-9]|3[0-7])' knotapel/explorers-log.md` gives 1

## Why it matters

A new session orients from CLAUDE.md and the log; it will read a log
two months and twelve demos behind as current, or spend effort
updating a document that is no longer kept.

## Suggested fix

Add one line to CLAUDE.md saying which of the two is kept (claims.md
plus findings.md, or the log as well), and either bring the log up to
D137 or mark it closed at 2026-10-13.

## How to verify

Read CLAUDE.md: it names one place for current status, and the log
either reaches D137 or says where it stops.
