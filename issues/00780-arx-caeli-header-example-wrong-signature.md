<!-- issue 00780 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# arx_caeli.h's usage example calls arx_caeli_creare with three arguments; it takes one

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/arx_caeli.h (spatial card editor widget)
platforms: all
found by: inventory/out/L02.md, arx_caeli, Notes

## What is wrong

The EXEMPLUM (usage example) at the head of arx_caeli.h shows
`arx_caeli_creare(piscina, intern, repo)`. The function now takes a
single `ContextusWidget*` (the widget context that carries the arena,
intern table and repository).

## Where

- `include/arx_caeli.h:27` ` *   ArcCaeli* arc = arx_caeli_creare(piscina, intern, repo);`
- `include/arx_caeli.h:144-145` `arx_caeli_creare (` /
  `    ContextusWidget* ctx);`

## Why it matters

The example is the first thing a reader copies; it does not compile.

## Suggested fix

Change the example to build or receive a ContextusWidget and pass it:
`ArcCaeli* arc = arx_caeli_creare(ctx);`.

## How to verify

Read the example against the declaration.
