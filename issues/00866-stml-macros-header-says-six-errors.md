<!-- issue 00866 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# stml_macros.h says expansion has six named errors; the enum has 31

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/stml_macros.h (STML macro and template layer)
platforms: all
found by: inventory/out/L19.md, section stml_macros (Notes)

## What is wrong
The header's opening comment says every reference defect is loud with
"sex vitia nominata" (six named errors), first one wins. The error
enum that follows runs from `STML_EXPANSIO_BENE` (0) to
`STML_EXPANSIO_RECURSIO_NON_DESCENDENS` = XXXI, i.e. 31 named errors,
grown as the template machine (EXEMPLAR, CATENA, DIRIBITIO, PER, slot
projections) was added.

## Where
- `include/stml_macros.h:25-26` " * Omnis defectus referentiae CLARUS
  est (lex 6): sex vitia / * nominata, primum vincit."
- `include/stml_macros.h:207`
  `STML_EXPANSIO_RECURSIO_NON_DESCENDENS  = XXXI`

## Why it matters
Small, but the count is the first thing a caller reads about error
handling, and it is off by a factor of five. Callers must map 31 codes
to text themselves (there is no namer like `stml_html_vitium_titulus`
in this header), so an accurate overview matters.

## Suggested fix
Replace the count with "named errors (see the enum), first wins", or
give the current number. Consider adding a
`stml_expansio_vitium_titulus` beside the enum.

## How to verify
Count the enumerators in `include/stml_macros.h` and compare with the
comment.
