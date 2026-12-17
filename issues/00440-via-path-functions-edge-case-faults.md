<!-- issue 00440 | source: tabularium 01M5AJY67R7MD443YTNHG592JE | written 2026-12-15 -->
# via: six medium and three low-severity findings, eight proposed tests (library audit of 2026-10-18)

slug: via-path-functions-edge-case-faults
tabularium id: 01M5AJY67R7MD443YTNHG592JE
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, via, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
via is the house file-path library. Several findings give only the
probe's output, without the input; that is as in the original.

Medium-severity findings (6):

- via_extensio / via_nomen_radix [extension / name without
  extension]: extensio is "" (NIHIL) and nomen_radix is the whole name
  for every name whose first byte is '.' (lib/via.c:396, nomen_radix;
  lib/via.c:434, extensio)
- via_directorium / via_nomen / via_nomen_radix / via_extensio
  [directory / name / stem / extension]: all four results alias the
  input (alias=1) and read back as 'QQQQQQQQ', 'QQQQQQQ', 'QQQ',
  'QQQQ' [after the input buffer is overwritten]. via_normalizare and
  via_iungere [normalize, join] do copy. (lib/via.c:340, 376, 411, 453)
- via_absoluta [make absolute]: 'foo/../bar' comes back unchanged:
  relative and not normalized, with via_est_absoluta [is absolute]
  FALSUM. The caller cannot tell this from success. (lib/via.c:279)
- via_directorium_currens [current directory]: mensura 0, datum NIHIL
  (getcwd ERANGE into the fixed 4096-byte stack buffer, with no
  retry). via_absoluta('sub/../file') then returns the relative input
  unchanged. (lib/via.c:536)
- via_existit [exists]: VERUM: stat() sees only the prefix before the
  NUL. (lib/via.c:499)
- via_nomen / via_extensio / via_directorium: nomen is the whole input
  (2147483664 bytes), extensio is empty, directorium is "." (mensura
  1). (lib/via.c:39, lib/via.c:72)

Low-severity findings (3):

- via_normalizare: the input comes back unchanged (datum NIHIL,
  mensura 0). (lib/via.c:168)
- via_iungere: "foo//bar" and "//". (lib/via.c:135)
- via_normalizare: 2013 allocations for 1000 components; 7.9 MB of
  arena for a 200 KB input at 10^5 components (200027 allocations).
  Output correct. (lib/via.c:197)

Proposed tests [probationes propositae] (8; cases that behave
correctly but are not tested):

- via_normalizare: '..' above root on absolute paths: "/..",
  "/a/../../b", "/" + 10^5 "../" + "x" -> "/", "/b", "/x"
- via_normalizare: a single climb past the start plus the
  kept-'..' guard: "a/../../b" -> "../b", "./../a" -> "../a",
  "a/../.." -> "..", "../x/.." -> [the text breaks off here in the
  original]
- via_normalizare: idempotence: normalizare(normalizare(x)) ==
  normalizare(x) over a table (dots, "...", ".hidden", trailing slash,
  "//", b[breaks off]
- via_nomen_radix / via_extensio: radix + extensio == nomen for every
  input: "foo.", "/a/b.c/", "..", "..foo", "...", "a.b/c", "/", ""
- via_directorium / via_nomen: all-slash and repeated-separator
  inputs: "///", "//foo", "/a//", "foo//", "a/..", "", "a" against
  POSIX dirname/basename
- via_absoluta: cwd = "/": "foo" -> "/foo" (no "//"), "" -> "/"; "../"
  x 11 -> "/"; "" -> cwd with no trailing slash
- via_existit: a non-NUL-terminated arena slice ("build/sonda" taken
  from "build/sondaXYZ" -> VERUM); a dangling symlink -> FALSUM (stat,
  n[breaks off]
- via_normalizare / via_absoluta / via_directorium: piscina [arena] ==
  NIHIL

Probes [sondae]: build/sonda/via_*.c (run with ./tools/sonda.sh VIA).
Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: via: 6 media, 3 humilia, 8 probationes propositae (audit 2026-10-18)

corpus:
MEDIA (6):
- via_extensio / via_nomen_radix: extensio "" (NIHIL) and nomen_radix the whole name, for every name whose first byte is '.' (lib/via.c:396 (nomen_radix), lib/via.c:434 (extensio))
- via_directorium / via_nomen / via_nomen_radix / via_extensio: All four results alias the input (alias=1) and read back as 'QQQQQQQQ', 'QQQQQQQ', 'QQQ', 'QQQQ'. via_normalizare and via_iungere do copy. (lib/via.c:340, 376, 411, 453)
- via_absoluta: 'foo/../bar' comes back unchanged: relative and not normalized, with via_est_absoluta FALSUM. The caller cannot tell this from success. (lib/via.c:279)
- via_directorium_currens: mensura 0, datum NIHIL (getcwd ERANGE into the fixed 4096-byte stack buffer, with no retry). via_absoluta('sub/../file') then returns the relative input unchanged. (lib/via.c:536)
- via_existit: VERUM: stat() sees only the prefix before the NUL (lib/via.c:499)
- via_nomen / via_extensio / via_directorium: nomen is the whole input (2147483664 bytes), extensio is empty, directorium is "." (mensura 1) (lib/via.c:39, lib/via.c:72)

HUMILIA (3):
- via_normalizare: The input comes back unchanged (datum NIHIL, mensura 0) (lib/via.c:168)
- via_iungere: "foo//bar" and "//" (lib/via.c:135)
- via_normalizare: 2013 allocations for 1000 components; 7.9 MB of arena for a 200 KB input at 10^5 (200027 allocations). Output correct. (lib/via.c:197)

PROBATIONES PROPOSITAE (8; casus recte se gerentes sed non probati):
- via_normalizare - '..' above root on absolute paths: "/..", "/a/../../b", "/" + 10^5 "../" + "x" -> "/", "/b", "/x"
- via_normalizare - single climb past start plus kept-'..' guard: "a/../../b" -> "../b", "./../a" -> "../a", "a/../.." -> "..", "../x/.." ->
- via_normalizare - idempotence: normalizare(normalizare(x)) == normalizare(x) over a table (dots, "...", ".hidden", trailing slash, "//", b
- via_nomen_radix / via_extensio - radix + extensio == nomen for every input: "foo.", "/a/b.c/", "..", "..foo", "...", "a.b/c", "/", ""
- via_directorium / via_nomen - all-slash and repeated-separator inputs: "///", "//foo", "/a//", "foo//", "a/..", "", "a" against POSIX dirname/basename
- via_absoluta - cwd = "/": "foo" -> "/foo" (no "//"), "" -> "/"; "../" x 11 -> "/"; "" -> cwd with no trailing slash
- via_existit - non-NUL-terminated arena slice ("build/sonda" taken from "build/sondaXYZ" -> VERUM); dangling symlink -> FALSUM (stat, n
- via_normalizare / via_absoluta / via_directorium - piscina == NIHIL

Sondae: build/sonda/via_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid (spot-checked)
evidence: lib/via.c via_extensio still returns empty when the name's
  first byte is '.' (about 20 lines into the function) and returns
  chorda_sectio(titulus, ...), a slice that aliases the input. The
  current-directory helpers still use a fixed IV * MXXIV (4096) byte
  buffer for getcwd (lib/via.c:607, 619, 634). The other findings were
  not re-checked.
suggest: keep (note that the leading-dot rule may be intended for
  hidden files; say so in the header if it is)
