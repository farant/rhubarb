<!-- issue 00689 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Audit probes are kept after their defect is fixed, so the probe folder no longer says what is open

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: guess
area: probationes/fixa/sondae_auditus/ (repro probes from the October library audit)
platforms: all
found by: M04-formats-archives-documents.md F5

## What is wrong

The probe folder's README says each `<unit>_*.c` reproduces one
confirmed defect, and that when a defect is fixed its probe is turned
into a test in the unit's own suite "and delete the probe here". At
least one probe outlived its fix: `flatura_r1.c` is still present
although defect r1 (`_flatura_saltare_ad_byte` clearing the whole bit
buffer) was fixed on 2026-12-01 (lib/flatura.c:210-224, comment
"recensio imago M5"). About 400 probes remain, among them json 12,
stml 26, plist 11, multipart 10, url 9, uri 7, base64 11 and norma 2,
for units the plan's map calls solid or saturated. Nothing builds or
runs them ("Fixtures, not suites: nothing builds, runs, formats or
lints them"), so they also rot against the live API.

Whether the other parks are still open was not checked (the ledger
was not read and the probes were not run); this issue is only that the
folder's presence no longer means "open", as its README promises.

## Where

- `probationes/fixa/sondae_auditus/README.md:16-18` "When a park is fixed, turn its probe into a credo section ... and delete the probe here."
- `probationes/fixa/sondae_auditus/flatura_r1.c` (present)
- `lib/flatura.c:213` "bitus partiales solum abiciuntur ... recensio imago M5" (the r1 fix)

## Why it matters

A reader (or an audit) takes a probe's presence as a known open defect.
Stale probes overstate what is broken; and since nothing builds them, a
probe that silently stopped compiling hides whether its defect is
still there.

## Suggested fix

Walk the ledger parent named in the README (01M56KN2H67CEEZ5FMG4W316A9):
for each closed park, make sure a test section covers it and delete the
probe; for each open one, keep the probe. Optionally add a cheap
compile-only sweep of the folder so a probe that no longer builds is
noticed.

## How to verify

Every probe left in the folder has an open park in the ledger, and
`flatura_r1.c` is gone with its case covered in probatio_flatura.c.
