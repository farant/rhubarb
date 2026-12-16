<!-- issue 00813 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# functio.h says augmented sixths are "not yet"; the same header and the body implement them

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/functio.h (Roman-numeral harmonic function analysis)
platforms: documentation only
found by: inventory/out/L08.md, section functio, Notes (first bullet);
  Unit summary finding 5

## What is wrong

The opening comment of functio.h ends its list of what is read with
"Sextae augmentatae et cetera chromatica: nondum" ("augmented sixths
and other chromatic chords: not yet"). Later in the same header a
SEXTAE AUCTAE section documents augmented-sixth handling, and
lib/functio.c implements Italian, French and German sixths.

## Where

- `include/functio.h:17-18` `"(I)"; ignotum "?"; silentium "-".
  Sextae augmentatae et cetera` / `chromatica: nondum.`
- `include/functio.h:55` ` * SEXTAE AUCTAE: fenestra cum sexta aucta
  (explicatio.h) cuius bassus`
- `lib/functio.c:582-584` `/* sexta aucta (functio.h SEXTAE AUCTAE):
  ... It {0,4,10}, Fr {0,4,6,10}, Ger {0,4,7,10} a basso */`

## Why it matters

A reader of the header's summary concludes the feature is missing; the
header contradicts itself.

## Suggested fix

Change the line to say augmented sixths are read (see SEXTAE AUCTAE)
and name what chromatic chords, if any, are still not read (e.g.
Neapolitan, if that is the case).

## How to verify

Read the header top to bottom; no statement contradicts a later
section.
