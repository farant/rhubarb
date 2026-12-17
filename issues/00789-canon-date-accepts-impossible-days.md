<!-- issue 00789 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# canon's date value kind accepts impossible dates such as 2026-02-31

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/canon.c (STML schema checking)
platforms: all
found by: inventory/out/L03.md, canon, Missing (first item; a validation fault, not a new feature)

## What is wrong

canon judges STML documents against a .canon schema. An attribute of
the date kind (`yyyy`, `yyyy-mm` or `yyyy-mm-dd`) is checked by
`dies_bene_formata`, which tests the month against 1..12 and the day
only against 1..31, whatever the month and year. So 2026-02-31,
2026-04-31 and 2025-02-29 are judged sound.

## Where

- `lib/canon.c:326` `dies_bene_formata (`
- `lib/canon.c:402-411` `dd = (i32)(d->datum[VIII] - '0') * X` ...
  `si (dd < I || dd > XXXI)`
- probationes/probatio_canon.c has no case for an impossible day
  (grep for "-02-3" finds none)

## Why it matters

Documents that declare dates (natura census files, librarium, agenda
and calendar data checked by their canons) can carry a date that no
later date arithmetic can represent; the error then appears far from
the document, or a date is silently normalised to another day.

## Suggested fix

After the range checks, compare the day with the length of the month,
with February 29 only in leap years (Gregorian rule). fasti already
has `fasti_dies_in_mense` (include/fasti.h:216); canon does not depend
on fasti today, so either add the dependency or a five-line local
helper.

## How to verify

Add to probatio_canon.c: 2026-02-31, 2026-04-31 and 2025-02-29 refused
as bad form; 2024-02-29 and 2026-12-31 accepted.
