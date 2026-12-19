<!-- issue 00722 | source: audit of 2026-12-15 | written 2026-12-15 -->
# oratio/CLAUDE.md status stops at 2026-10-17 under a heading dated 2026-09-08

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: oratio/CLAUDE.md
platforms: all (documentation)
found by: R05-gesta-oracula-oratio-musica.md F12

## What is wrong

The orientation file for oratio has its status section headed
"Status (2026-09-08)", though entries under it run to 2026-10-17.
Later changes to oratio/fontes are recorded only in commit messages
and worklogs:

- e1c433df5 (2026-10-21) oratio_partes: lighter, faster annotation
  (decision of Fran's 2026-10-21; same public API)
- dec3157c4 (2026-10-21) oratio_vocabula takes const tables
- 5ce3c8fc1 (2026-11-11) fopen for reading replaced by
  lectiones_fopen across oratio

## Where

- `oratio/CLAUDE.md:12` `## Status (2026-09-08)`
- `git log --since=2026-10-18 -- oratio/fontes` shows the three commits above

## Why it matters

Agents read CLAUDE.md first. A heading older than its content, and a
status that misses the last two months, mislead about what state the
parser is in (for instance, that file reads now go through the read
journal).

## Suggested fix

Bump the heading to the last date covered and add one line per later
change, or add a line pointing to the worklogs for anything after the
last dated entry.

## How to verify

The heading date matches the newest entry, and each commit to
oratio/fontes after 2026-10-17 has a line or a pointer.
