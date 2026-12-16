<!-- issue 00424 | source: tabularium 01M5AJR81K55NGPHVM2QHCEZSF | written 2026-12-15 -->
# scrinium: two medium-severity findings (library audit of 2026-10-18)

slug: scrinium-memoria-path-and-error-lifetime
tabularium id: 01M5AJR81K55NGPHVM2QHCEZSF
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, scrinium, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Medium-severity findings (2):

- The header says the in-memory database is opened with ":memoria:",
  but the path is passed to sqlite3_open unchanged, so ":memoria:"
  creates an ordinary on-disk file and only SQLite's own ":memory:" is
  really in [the text breaks off here in the original]
  (lib/scrinium.c:31)
- The header says scrinium_error returns the last error's message and
  that the message lives for the life of the scrinium ('vita scrinii'
  [the life of the store]), but the function returns sqlite3_errmsg as
  it is, and SQLite resets that o[breaks off] (lib/scrinium.c:80)

Probes [sondae]: build/sonda/scrinium_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: scrinium: 2 media (audit 2026-10-18)

corpus:
MEDIA (2):
- The header says the in-memory database is opened with ":memoria:", but the path goes to sqlite3_open unchanged, so ":memoria:" makes an ordinary on-disk file and only SQLite's ":memory:" is really in  (lib/scrinium.c:31)
- The header says scrinium_error returns the last error's message and that it lives for the life of the scrinium ('vita scrinii'), but the function returns sqlite3_errmsg as is, and SQLite resets that o (lib/scrinium.c:80)

Sondae: build/sonda/scrinium_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: include/scrinium.h:51 still says 'aperire (via ":memoria:"
  = in memoria)'; lib/scrinium.c scrinium_aperire_cum (about line 373)
  passes `via` unchanged to sqlite3_open_v2, and no ":memoria:"
  mapping appears in lib/scrinium.c. include/scrinium.h:83 still says
  'vita scrinii' and scrinium_error (lib/scrinium.c:425) still returns
  sqlite3_errmsg as is.
suggest: keep (refresh line numbers)
