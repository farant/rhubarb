<!-- issue 00738 | source: audit of 2026-12-15 | written 2026-12-15 -->
# The vendored sqlite compile flags are copied by hand into six build files

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: build scripts (aedilis.stml, compile_tests.sh, gesta/, briar/)
platforms: all
found by: audits/2026-12-15/R06-knotapel-archivum-vendor.md F3

## What is wrong

The eight flags for compiling vendor/sqlite3.c (-O2, FTS5,
THREADSAFE=0, DQS=0, DEFAULT_MEMSTATUS=0, OMIT_LOAD_EXTENSION,
OMIT_DEPRECATED, DEFAULT_WAL_SYNCHRONOUS=1) are written out
separately in six places. They are identical today but nothing ties
them together. Also, compile_tests.sh applies the same VENDOR_FLAGS
list (sqlite defines included) to vendor/bearssl_amalgama.c, whereas
aedilis.stml (the build description read by aedilis, the house build
tool) gives bearssl only -O2: harmless (unused defines) but the two
builds differ.

## Where

- `aedilis.stml:121` `<fons via="vendor/sqlite3.c">` (flags on lines 122-129)
- `compile_tests.sh:49` `declare -a VENDOR_FLAGS=(` (also used for `vendor/bearssl_amalgama.c`, listed at line 47, compiled at 227-229)
- `gesta/compile_probationes.sh:60` `declare -a VENDOR_FLAGS=(`
- `briar/compile_probationes.sh:211` `declare -a VENDOR_FLAGS=("-O2" "-DSQLITE_ENABLE_FTS5" "-DSQLITE_THREADSAFE=0"`
- `gesta/tabularium.sh:29` `declare -a VENDOR_FLAGS=(`
- `gesta/tabulariumd.sh:31` `declare -a VENDOR_FLAGS=(`
- `aedilis.stml:133-134` bearssl amalgam with `-O2` only

## Why it matters

A flag changed in one place and not the others gives two sqlite
builds with different behaviour (for example FTS5 present in one
binary and missing in another). The Windows port worklog gave this
very reason for fixing a BearSSL miscompile in the generator rather
than with a flag ("a flag would have to be remembered in each",
porta_windows.worklog.md:546-549).

## Suggested fix

Keep the list once, in the `<vendor>` block of aedilis.stml, and
have the shell scripts read it (as porta_windows.sh already does for
include roots), or source one shared shell file. Give bearssl its own
list in compile_tests.sh.

## How to verify

`grep -rn 'SQLITE_DQS' --include=*.sh .` should then find one
definition (or none outside the shared file), and every build still
produces a working tabularium and passing scrinium tests.
