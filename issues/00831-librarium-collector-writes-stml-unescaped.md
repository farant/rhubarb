<!-- issue 00831 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# librarium_collector writes STML by concatenation with no escaping

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: tools/librarium_collector.c (copies chosen books and writes a new librarium.stml)
platforms: all
found by: audits/2026-12-15/inventory/out/D16.md, section librarium_collector (Missing, Notes "Hazard"), Unit summary item 3

## What is wrong

`_generare_stml` writes each book's numerus, status, titulus (title),
auctor (author), annus, summarium (summary), notae and tags by
appending the raw text between literal tags. Nothing escapes '<', '&'
or '"'. The input comes from a parsed librarium.stml (where such
characters arrive unescaped) and from LLM-written summaries, so a
title like "Pride & Prejudice" or a summary with '<' produces broken
STML. The house STML writer (stml_scribere; gutenberg_index.c uses the
STML node API) would do it correctly.

## Where

- `tools/librarium_collector.c:177` `_generare_stml (`
- `tools/librarium_collector.c:209` `chorda_aedificator_appendere_literis(aed, "    <titulus>");`
- `tools/librarium_collector.c:210` `chorda_aedificator_appendere_chorda(aed, liber->titulus);`
- `tools/librarium_collector.c:224` `chorda_aedificator_appendere_literis(aed, "    <summarium>");`

## Why it matters

The output is embedded as an app's book catalogue; one ampersand makes
it unreadable or silently truncated.

## Suggested fix

Build the output as STML nodes and write it with stml_scribere, as
gutenberg_index.c does.

## How to verify

Feed a librarium.stml with a title containing '&' and '<'; the output
parses back and the title round-trips.
