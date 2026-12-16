<!-- issue 00429 | source: tabularium 01M5AJSJKV0C6Q510NWSWB7ZT7 | written 2026-12-15 -->
# tabellarius: one medium and one low-severity finding (library audit of 2026-10-18)

slug: tabellarius-content-length-parse-unchecked
tabularium id: 01M5AJSJKV0C6Q510NWSWB7ZT7
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, tabellarius, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Medium-severity findings (1):

- tabellarius_epistulam_legere [read a message] parses Content-Length
  with strtol and never checks the end pointer. A non-numeric or empty
  value is read as 0, and a value like '2xyz' is read as its numeric
  prefix. The f[the text breaks off here in the original]
  (lib/tabellarius.c:111)

Low-severity findings (1):

- tabellarius_lineam_legere [read a line] compares the line against
  TABELLARIUS_CORPUS_MAXIMUM [maximum body size] only after the whole
  line is already in the arena, so the cap never limits memory. A line
  one byte over the cap costs abo[ut; breaks off]
  (lib/tabellarius.c:192-222)

Probes [sondae]: build/sonda/tabellarius_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: tabellarius: 1 media, 1 humilia (audit 2026-10-18)

corpus:
MEDIA (1):
- tabellarius_epistulam_legere parses Content-Length with strtol and never checks the end pointer. A non-numeric or empty value is read as 0, and a value like '2xyz' is read as its numeric prefix. The f (lib/tabellarius.c:111)

HUMILIA (1):
- tabellarius_lineam_legere compares the line against TABELLARIUS_CORPUS_MAXIMUM only after the whole line is already in the arena, so the cap never limits memory. A line one byte over the cap costs abo (lib/tabellarius.c:192-222)

Sondae: build/sonda/tabellarius_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/tabellarius.c:111 is still `mensura_corporis =
  strtol(linea + XV, NIHIL, X);` (no end pointer). In
  tabellarius_lineam_legere the TABELLARIUS_CORPUS_MAXIMUM check (line
  217-218) still runs after chorda_aedificator_finire has built the
  whole line.
suggest: keep
