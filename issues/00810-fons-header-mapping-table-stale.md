<!-- issue 00810 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# fons.h's codepoint mapping table no longer matches fons.c

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/fons.h (Unicode to bitmap glyph mapping)
platforms: documentation only
found by: inventory/out/L07.md, section fons, Notes

## What is wrong

The comment above `fons_codepoint_ad_glypham` gives the mapping as
"U+00A0-00FF -> 0xA0-0xFF (Latin-1 supplementum)" plus four
substitution rows. The body now:
- maps U+00A0 (no-break space) and the typographic spaces
  (U+2000-200A, U+202F, U+205F, U+3000) to an ordinary space 0x20;
- maps U+00A1-00FF directly ONLY when the glyph slot is not empty
  (plus U+00AD); empty slots fall through to substitutions then TOFU
  (fixed 2026-10-09, when '×' and forty others drew blank);
- has many more substitutions than the header lists (low-9 and
  reversed quotes, U+2015, minus sign, × to x, ÷ to /, bullet, degree,
  superscripts, and more).

## Where

- `include/fons.h:22-28` the `Mappatio:` table, in particular
  ` *   U+00A0-00FF  -> 0xA0-0xFF  (Latin-1 supplementum)`
- `lib/fons.c:48-52` NBSP to 0x20
- `lib/fons.c:57-62` typographic spaces to 0x20
- `lib/fons.c:65-71` `codepoint >= 0x00A1 && codepoint <= 0x00FF &&
  (codepoint == 0x00AD || !glypha_vacua(codepoint))`
- `lib/fons.c:79-` the substitution `commutatio` (switch)

## Why it matters

The header is the contract that docs are drawn from; a reader would
expect '×' to render as the Latin-1 glyph, which the body deliberately
avoids.

## Suggested fix

Replace the table with a short statement of the rules (ASCII direct;
spaces to 0x20; Latin-1 direct where the font has a glyph; otherwise
the substitution list in fons.c; else FONS_TOFU), pointing to the
switch for the full list rather than copying it.

## How to verify

Read the header against `fons_codepoint_ad_glypham` in lib/fons.c.
