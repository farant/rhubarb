<!-- issue 00843 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# nuntium_schema_generare.c has expressions broken by about 100 spaces of indentation

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/nuntium_schema_generare.c
platforms: all
found by: inventory/out/L14.md, section nuntium_schema_generare (Notes)

## What is wrong
nuntium_schema_generare writes C code from a nuntium message schema.
In several places a formatter has broken one expression across lines
with runs of 50 to 100 spaces in the middle, so a condition or a call
continues far off to the right. It compiles, but the logic is hard to
read and lines run to 126 columns.

## Where
- `lib/nuntium_schema_generare.c:387-389` `|| custos.datum[j]` / (about 100 spaces) `== '-') custos.datum[j] =` / (about 110 spaces) `'_';`
- `lib/nuntium_schema_generare.c:518-520` `per (k = typus_longitudo; k < maxima_typi` / (about 70 spaces) `+ I; k++) chorda_aedificator_appendere_character(aed,` / `' ');`
- `lib/nuntium_schema_generare.c:842-844` `si (i < numerus_definitionum` / (about 45 spaces) `- I) chorda_aedificator_appendere_literis(aed,` / `"\n");`

## Why it matters
Hidden bodies on the same line as their `si`/`per` read like part of
the condition; it is easy to misread or mis-edit. Cosmetic otherwise.

## Suggested fix
Reformat these statements by hand in house style (body on its own
line in braces). Check whether the formatter that produced them still
does so on other files.

## How to verify
No line in the file starts with more than about 40 spaces; the
nuntium_generare test still passes and generates the same
persona_gen.h/.c.

## Further instances

### From J07 (inventory/out/L20.md, section tabula_pixelorum, Notes)

- `lib/fenestra_textus.c:570` and `:584` (body of tabula_pixelorum):
  in `tabula_pixelorum_ponere_pixelum` and
  `tabula_pixelorum_obtinere_pixelum` the bounds test is broken after
  `|| y` and continues on the next line after about 120 spaces:
  `>= tabula->altitudo) redde;` and `>= tabula->altitudo) redde
  ZEPHYRUM;`. Same accident as above; harmless to the compiler.
