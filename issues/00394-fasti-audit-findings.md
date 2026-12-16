<!-- issue 00394 | source: tabularium 01M5AJGPZB8HRY8JVZ5X4ZE7NX | written 2026-12-15 -->
# fasti: three medium and one low finding (library audit of 2026-10-18)

slug: fasti-audit-findings
tabularium id: 01M5AJGPZB8HRY8JVZ5X4ZE7NX
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, fasti, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
fasti is the calendar/date library.

MEDIUM (3):
- fasti_parsare_iso (and therefore fasti_parsare_diem) accepts
  trailing bytes after YYYY-MM-DD and returns the date in the prefix.
  (lib/fasti.c:1027)
- The FASTI_FORMA_ANGLICA_LONGA [long English form] example in the
  header does not match the output. (include/fasti.h:77 against
  lib/fasti.c:865-880)
- fasti_parsare_diem is documented as trying several formats but tries
  only ISO. (include/fasti.h:422 against lib/fasti.c:1229-1245)

LOW (1):
- NEW: FASTI_FORMA_ANGLICA_LONGA labels negative years (BC, according
  to the header) 'AD'. (include/fasti.h:86 against lib/fasti.c:878-879)

Probes [sondae]: build/sonda/fasti_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: fasti: 3 media, 1 humilia (audit 2026-10-18)

corpus: MEDIA (3):
- fasti_parsare_iso (and therefore fasti_parsare_diem) accepts trailing bytes after YYYY-MM-DD and returns the prefix date. (lib/fasti.c:1027)
- The FASTI_FORMA_ANGLICA_LONGA example in the header does not match the output. (include/fasti.h:77 vs lib/fasti.c:865-880)
- fasti_parsare_diem is documented as trying several formats but only tries ISO. (include/fasti.h:422 vs lib/fasti.c:1229-1245)

HUMILIA (1):
- NEW: FASTI_FORMA_ANGLICA_LONGA labels negative (BC, per the header) years 'AD'. (include/fasti.h:86 vs lib/fasti.c:878-879)

Sondae: build/sonda/fasti_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/fasti.c changed since (5a0f3e61e, 0520e1d55) but not in
  these places. fasti_parsare_iso (from :1018) ends `redde
  fasti_dies_valida(*fructus);` with no check that the whole string
  was used; include/fasti.h:77 example "Thursday, December 25th 2025"
  while lib/fasti.c:874 appends " AD" for every year, negative ones
  included; fasti_parsare_diem (:1225-1240) tries ISO only, with a
  TODO for other forms. Line numbers have shifted slightly. Not run.
suggest: keep
