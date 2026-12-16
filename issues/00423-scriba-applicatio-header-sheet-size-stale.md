<!-- issue 00423 | source: tabularium 01M5AJR600MEZBP5H7YKHEDXGV | written 2026-12-15 -->
# scriba_applicatio: one medium-severity finding (library audit of 2026-10-18)

slug: scriba-applicatio-header-sheet-size-stale
tabularium id: 01M5AJR600MEZBP5H7YKHEDXGV
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, scriba_applicatio, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Medium-severity findings (1):

- The opening comment of include/scriba_applicatio.h says a new sheet
  is LXVIII x LVI [68 x 56] (the TabulaCharacterum default). The code
  actually sizes a new sheet from the surface: cells minus margins and
  the s[the text breaks off here in the original]
  (include/scriba_applicatio.h:8-9 vs lib/scriba_applicatio.c:182-189)

Probes [sondae]: build/sonda/scriba_applicatio_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: scriba_applicatio: 1 media (audit 2026-10-18)

corpus:
MEDIA (1):
- The opening comment of include/scriba_applicatio.h says a new sheet is LXVIII x LVI (the TabulaCharacterum default). The code actually sizes a new sheet from the surface: cells minus margins and the s (include/scriba_applicatio.h:8-9 vs lib/scriba_applicatio.c:182-189)

Sondae: build/sonda/scriba_applicatio_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: include/scriba_applicatio.h:8-9 still reads "Folium novum
  LXVIII x LVI (TabulaCharacterum defalta)"; lib/scriba_applicatio.c
  now sizes the sheet with folii_dimensio(latitudo, CELLULA_LATITUDO,
  ...) and folii_dimensio(altitudo, CELLULA_ALTITUDO, ...) at lines
  209-211, i.e. from the surface.
suggest: keep (a one-line header fix)
