<!-- issue 00796 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# color_ex_palette reads the palette table with an unchecked index

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/color.c
platforms: all
found by: inventory/out/L04.md, section color, Notes

## What is wrong

`color_ex_palette(i32 palette_index)` computes `palette_index * 3` and
reads three bytes from the 16-colour Aquinas palette (48 bytes in
lib/thema.c) with no check that the index is in 0..15. A negative
index or one of 16 or more reads outside the table.

## Where

- `lib/color.c:40-52` `color_ex_palette (` ... `offset  = palette_index * III;` ... `r = ((i32)pal[offset + ZEPHYRUM] * CCLV) / LXIII;`
- `lib/thema.c:8` `hic_manens constans i8 palette_aquinas[XLVIII] = {`
- callers: `lib/thema_visus.c:185, 193, 243, 352-353` (the last pass `visus->exemplar_fg`, `visus->exemplar_bg`)

## Why it matters

The present callers pass loop indices and stored theme indices that
look bounded, so no fault is known; an index read from a saved file
or STML would read past the palette.

## Suggested fix

Clamp or refuse out-of-range indices (return `COLOR_NIGER`, or take
index & 15), and say which in color.h.

## How to verify

Add a test: `color_ex_palette(-1)` and `color_ex_palette(16)` return
the documented fallback; ASan build stays quiet.

## Further instances

### From J07 (inventory/out/L20.md, section thema, Missing first item)

The semantic-role table in thema is indexed the same way, one step
earlier, so an out-of-range role reaches `color_ex_palette` with a
garbage palette index:

- `lib/thema.c:46` `hic_manens i32 mappa_semantica[COLOR_COUNT];`
- `lib/thema.c:101` `palette_index = mappa_semantica[color];`
  (`thema_color`, no check that `color` < `COLOR_COUNT`)
- `lib/thema.c:111` `redde mappa_semantica[color];`
  (`thema_palette_index`, same)
- `lib/thema.c:176` `mappa_semantica[color] = palette_index;`
  (`thema_ponere_mappam`: writes outside the table for a bad role, and
  stores any palette index unchecked, which `thema_color` later hands
  to `color_ex_palette`)

thema has no dedicated test (about 150 calls of `thema_color` in 29
files). Related but separate: `thema_ponere_palette` has no effect at
all, because `color_ex_palette` always reads the Aquinas table
(tabularium ticket 01M5AJV86740C09JRW9ZB383Y3, "thema: two
medium-severity findings"); fixing that and the range check together
would be natural.
