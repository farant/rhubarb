<!-- issue 00696 | source: audit of 2026-12-15 | written 2026-12-15 -->
# The colour library and the theme depend on each other

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/color.c, include/color.h, include/thema.h
platforms: all
found by: R07-lib-a-c.md F8

## What is wrong

color is a base library (colours and conversions). It includes the UI
theme header and calls into the theme for its palette, while the
theme's header includes color.h. So a base unit and a UI unit depend
on each other. color.h's comment does say that color_ex_palette uses
the theme, so the link is not hidden, but it runs the wrong way.

## Where

- `lib/color.c:3` `#include "thema.h"`
- `lib/color.c:48` `pal     = thema_palette_aquinas();`
- `include/color.h:44` `/* Creare colorem ex palette index (uses thema_palette_aquinas) */`
- `include/thema.h:5` `#include "color.h"`

## Why it matters

Anything that links color must also link thema and whatever thema
needs, so the dependency closure that aedilis computes for a small
program grows. It also makes it harder to give colour to a program
that has a different theme, or none.

## Suggested fix

Pass the palette into color_ex_palette as an argument, or move
color_ex_palette into thema, so color depends on nothing above it.

## How to verify

After the change, `grep -n thema lib/color.c include/color.h` finds
nothing, and the aedilis closure of a program that uses only color.h no
longer contains thema.
