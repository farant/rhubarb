<!-- issue 00879 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# vicus_applicatio.h and its doc page say it registers scriba, pictor and terminale; it registers twenty kinds

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/vicus_applicatio.h, docs/bibliothecae/vicus_applicatio.html
platforms: documentation
found by: inventory/out/L21.md, section vicus_applicatio (Notes); unit summary finding 3

## What is wrong
The header's opening comment says the shared composition registers the
kinds "scriba, pictor, terminale", and the doc page says "The kinds
scriba, pictor and terminale are registered" and lists $dies,
$terminale, $scriba and the $pictor commands. The body calls
`vicus_genus_addere` twenty times (scriba, pictor, terminale,
calendarium, nomenclator, admonitiones, aetherophonum, antiphonale,
statuae, mundus, scaena, psalterium, sancti, lector, navigator,
negotia, chronica, colloquia, indagatio, ...) plus an overlay kind, and
registers about 26 $commands ($question, $sound, $agenda, $world,
$psalterium, $search, ...).

## Where
- `include/vicus_applicatio.h:4-6` " * Quod principalia vici ...
  communicant: genera / * scriba, pictor, terminale registrata"
- `docs/bibliothecae/vicus_applicatio.html:16` "The kinds scriba,
  pictor and terminale are registered with their mount and describe
  functions"
- `grep -c vicus_genus_addere lib/vicus_applicatio.c`: 20

## Why it matters
vicus_applicatio (7061 lines) is where every app is wired in; its own
description being two-thirds wrong sends readers to the body for the
basic list.

## Suggested fix
Replace the list in both places with "every application kind (see
vicus_applicatio_aedificare)" or with the current list; better, keep
the registrations in a table that the doc page can be generated from.

## How to verify
The header and page agree with the `vicus_genus_addere` calls.
