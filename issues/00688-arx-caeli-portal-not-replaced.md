<!-- issue 00688 | source: audit of 2026-12-15 | written 2026-12-15 -->
# arx_caeli keeps the old portal relation when a card's destination changes

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: lib/arx_caeli.c (ARX CAELI, the "Cloud Castle" widget app)
platforms: all
found by: R07-lib-a-c.md F7

## What is wrong

When a card (Carta) is a portal, arx_caeli turns its title into a slug,
finds or creates the destination screen (Schirma), and adds a
`portal_ad` relation from the card to that screen, but only if the card
has no `portal_ad` relation yet. If the card already has one (because
its title, and so its destination, has changed), nothing is done: the
old relation stays, pointing at the old screen. A TODO says so.

## Where

- `lib/arx_caeli.c:2829-2838` reads the card's existing `portal_ad`
  relations and creates a new one only when there are none
- `lib/arx_caeli.c:2840-2845` `/* Creare nova relatio: Carta --[portal_ad]--> Schirma */`
  `relatio_addere(..., "portal_ad", dest_schirma->id);`
- `lib/arx_caeli.c:2847` `/* TODO: si destinatio mutavit, delere veterem et creare novam */`
  (if the destination has changed, delete the old one and create a new one)

## Why it matters

Renaming a portal card leaves it leading to the screen it used to name,
while a new empty screen for the new name is created and left
unreferenced. Whether anything follows the relation rather than the
title at run time was not checked, hence "likely".

## Suggested fix

When an existing `portal_ad` relation names a different screen than
`dest_schirma`, remove it and add the new one (or update it in place,
if the repository offers that).

## How to verify

In a test, create a portal card titled A, process it, retitle it B,
process again, and check that the card has exactly one `portal_ad`
relation and that it points at screen "b".
