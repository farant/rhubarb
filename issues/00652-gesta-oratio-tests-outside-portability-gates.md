<!-- issue 00652 | source: audit of 2026-12-15 | written 2026-12-15 -->
# gesta and oratio tests run on macOS only; no Linux or Windows gate runs them, and oratio's library is never compiled off the Mac

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: tools/linux, tools/windows, porta_windows.sh; gesta/probationes, oratio
platforms: Linux, Windows (unknown whether they pass)
found by: R05-gesta-oracula-oratio-musica.md F7, F10

## What is wrong

The portability harnesses cover less than they appear to:

- The Windows test runner (tools/windows/probationes.sh) collects only
  `probationes/probatio_*.c` at the repository root.
- The Windows compile gate (porta_windows.sh) and the Linux compile
  gate (tools/linux/percursus.sh, run by porta_linux.sh) compile only
  `lib/*.c` and `gesta/fontes/*.c`.
- The Linux container builds and smoke-tests tabulariumd
  (tools/linux/fumus_tabulariumd.sh) but does not run
  gesta/compile_probationes.sh.

So gesta's own 7 test files (gesta/probationes, about 10,000 lines)
run only on macOS, and oratio (the Latin prose parser: about 31,000
lines of library code under oratio/fontes and 19 test files) is
neither compiled nor tested by any Linux or Windows gate.

From reading, oratio's C looks portable (no POSIX headers, no
`#ifdef`, files opened through `lectiones_fopen`, data kept
byte-exact by .gitattributes), so the risk is mostly in its runner:
oratio/compile_probationes.sh needs bash, clang and `git ls-files`
(the corpus tests walk its output, lines 185-194). gesta's tests also
shell out (see daemon-started-with-shell-syntax).

## Where

- `tools/windows/probationes.sh:82` `ls probationes/probatio_*.c >> "$EX/electae.txt"`
- `porta_windows.sh:50` `for f in lib/*.c gesta/fontes/*.c; do`
- `tools/linux/percursus.sh:26` `for f in lib/*.c gesta/fontes/*.c; do`
- `grep -nE 'gesta|oratio' tools/windows/* tools/linux/*` matches gesta
  only (and gesta only for fontes and tabulariumd).

## Why it matters

A portability regression in gesta's tested behaviour or anywhere in
oratio would not be seen until someone builds on another system. The
gates' green result is easy to read as "the repository ports".

Related: port-gates-skip-parser-folders (the same gap for md, css,
html, xml, toml and materia).

## Suggested fix

- Add `gesta/compile_probationes.sh` and `oratio/compile_probationes.sh`
  to the Linux container run first (both are bash; gesta's already
  sources tools/hospes.sh, so it should pick gcc/-lm correctly). The
  container needs git for oratio's corpus listing, or the runner a
  fallback.
- Add `oratio/fontes/*.c` to the compile loops of percursus.sh and
  porta_windows.sh (with `-Ioratio/fontes`).
- Windows test runs can follow once daemon-started-with-shell-syntax
  is fixed.

## How to verify

After the change, `porta_linux.sh` output lists the gesta and oratio
test results and oratio/fontes files; `porta_windows.sh` lists
oratio/fontes files.
