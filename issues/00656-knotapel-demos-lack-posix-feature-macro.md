<!-- issue 00656 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Seven house-library knotapel demos use C99 library calls that glibc hides under -std=c89

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: likely
area: knotapel/ house-library demos (D126, D127, D131-D134, D137)
platforms: Linux with glibc (macOS and musl are permissive)
found by: audits/2026-12-15/R06-knotapel-archivum-vendor.md F7

## What is wrong

snprintf and log2 are C99 functions. Under `-std=c89` glibc does not
declare them unless a feature macro such as _DEFAULT_SOURCE is
defined before the first system header. The house supplies that
macro in include/postulata_posix.h (the POSIX platform prerequisites
header), whose own comment says glibc under -std=c89 hides these
declarations unless the macro comes before the first system header.
These demos do not include it first: D137 opens with `<stdio.h>`,
and the others open with a house header (quaternio.h, cellae.h,
dependentia.h, conllu.h) that reaches latina.h and so `<stddef.h>`
first. No house flag list adds -D_DEFAULT_SOURCE globally. The demos
build with -Werror (aedilis and archive.sh both use the house
flags), so an implicit declaration would be an error on Linux. They
build on the Mac. This is inferred from the headers; nothing was
compiled.

The audit also named D125 for log2/round; on checking, D125 has those
words only in comments and data strings, so it is not an instance.

## Where

- snprintf: `knotapel/demo_126_relation_profiles/main.c:517` `snprintf(b1, sizeof(b1), "%s", (const char *)magnus_ad_chordam(`; also D127, D131, D132, D133, D134 main.c (`grep -lw snprintf knotapel/demo_*/main.c`)
- log2: `knotapel/demo_137_g3_rotated_slicing/main.c:336` `return log2(v) + 64.0 * (double)i;` (also lines 3614, 4110)
- first include: `knotapel/demo_137_g3_rotated_slicing/main.c:92` `#include <stdio.h>`; `knotapel/demo_126_relation_profiles/main.c:72` `#include "quaternio.h"`
- `include/postulata_posix.h:4` ` * per-platformam. glibc sub -std=c89 declarationes POSIX CELAT nisi`
- older standalone demos (for example D81, D110) also call C99 math but carry no -Werror build line, so they are outside this issue.

## Why it matters

The demos, and their frozen snapshots, are the evidence for knotapel's
claims; on a Linux machine with glibc they would not build under the
documented command.

## Suggested fix

Make `#include "postulata_posix.h"` the first include of every
house-library demo (the house rule for POSIX-using files), or have
archive.sh and aedilis add it when a demo uses C99 library names.

## How to verify

On Ubuntu, `./bin/aedilis knotapel/demo_126_relation_profiles/main.c`
and the same for the other six: before the fix expect "implicit
declaration of function 'snprintf'" (or log2) as an error; after,
clean builds.
