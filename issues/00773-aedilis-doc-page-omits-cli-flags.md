<!-- issue 00773 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# aedilis.html names none of bin/aedilis's flags; the tool's header still says 'Phasis A'

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae/aedilis.html, tools/aedilis.c
platforms: documentation
found by: audits/2026-12-15/inventory/out/D15.md, section aedilis (Notes)

## What is wrong

aedilis is the build-closure tool at the root of the build. Its doc
page documents the library (lib/aedilis.c) and does not name a single
option of the program (only one "--" string on the whole page). The
instrumenta page has one line on it. The tool's own head is the
"Phasis A" usage described in tool-usage-comments-drift-from-code.

## Where

- `docs/bibliothecae/aedilis.html` (grep -c -- '--' gives 1)
- `tools/aedilis.c:1` `/* aedilis.c - AEDILIS CLI (bin/aedilis) - Phasis A`

## Why it matters

The tool every build runs through has no manual for `--currere`,
`--thesaurus`, `--radices`, `--partes`, `--manifesta` and the rest.

## Suggested fix

Add a "The program" section to aedilis.html listing each option and
what it prints or writes, taken from the argument parser.

## How to verify

Each long option string in tools/aedilis.c appears on the page.
