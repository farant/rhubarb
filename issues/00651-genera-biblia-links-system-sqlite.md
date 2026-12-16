<!-- issue 00651 | source: audit of 2026-12-15 | written 2026-12-15 -->
# tools/genera_biblia.c builds against the system sqlite, not the vendored one

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: tools/genera_biblia.c, compile_genera_biblia.sh
platforms: every system without a system sqlite and its headers (stock Windows/MSVC; Ubuntu without libsqlite3-dev); all systems for version drift
found by: audits/2026-12-15/R06-knotapel-archivum-vendor.md F1

## What is wrong

rhubarb vendors sqlite (vendor/sqlite3.c and vendor/sqlite3.h,
version 3.53.3) and every other user reaches it through scrinium
(the house database wrapper, lib/scrinium.c). The one exception is
genera_biblia (the tool that generates lib/biblia_dr.c, the
Douay-Rheims Bible table, from an events database). It includes the
system header `<sqlite3.h>` and links the system library with
`-lsqlite3`. Its build script also calls bare `gcc` with none of the
house flags (no -std=c89, no warnings, no -Werror).

## Where

- `tools/genera_biblia.c:10` `#include <sqlite3.h>`
- `tools/genera_biblia.c:3` ` * Compile: gcc -o genera_biblia tools/genera_biblia.c -lsqlite3`
- `compile_genera_biblia.sh:9` `gcc -o bin/genera_biblia tools/genera_biblia.c -lsqlite3`

## Why it matters

The tool builds only where a system sqlite with development headers is
installed, and against whatever version that is, not the 3.53.3 the
rest of the tree uses. It breaks the zero-dependency rule, and it
escapes the house flag gate, so C89 or warning faults in it go unseen.

## Suggested fix

Include `"../vendor/sqlite3.h"` and link the vendored sqlite object
built with the vendor flags (or rewrite the reads through scrinium),
and build it with the house flags, ideally through aedilis (the house
build tool). If the tool is legacy, mark it so and drop it from any
build list.

## How to verify

On a machine with no system sqlite (for example an Ubuntu container
without libsqlite3-dev), run `./compile_genera_biblia.sh`: today it
fails at the include; after the fix it builds and produces the same
lib/biblia_dr.c as before.
