<!-- issue 00669 | source: audit of 2026-12-15 | written 2026-12-15 -->
# r2_instrumentum.c is portable-named but POSIX-only, and its token read stops on EINTR

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure (portability); guess (EINTR)
area: lib/r2_instrumentum.c (the bin/r2_situla tool for Cloudflare R2)
platforms: Windows (does not compile); POSIX (EINTR point)
found by: R10-lib-p-r.md F4

## What is wrong
1. The file has no `_posix` suffix and no `_WIN32` arm, yet it
   includes `<sys/resource.h>` and `<unistd.h>` and calls
   `setrlimit(RLIMIT_CORE)` (so a core dump cannot spill the secret
   token to disk) and raw `read()`. The Windows gate pins it as not
   compiling under MSVC.
2. The loop that reads the token stops on any `r <= 0`. A `read()`
   interrupted by a signal returns -1 with errno EINTR, which would
   end the token early and leave a truncated secret. Whether a signal
   can arrive here was not checked (inferred).

## Where
- `lib/r2_instrumentum.c:10-11` "#include <sys/resource.h>" / "#include <unistd.h>"
- `lib/r2_instrumentum.c:59-64` "r = read(descriptor, capsa + lecta, (size_t)(CAPSA_SIGNI" ... "si (r <= ZEPHYRUM) { frange; }"
- `lib/r2_instrumentum.c:154-157` "/* imago memoriae (core) signum in discum effunderet */" ... "(vacuum)setrlimit(RLIMIT_CORE, &nullus);"
- `tools/windows/exspectata_msvc.txt:27` "lib/r2_instrumentum.c	caput abest: sys/resource.h"

## Why it matters
The name tells a reader (and the build) that the file is portable;
it is the only unit in the slice that is POSIX-only without saying
so. The EINTR case would give a confusing authentication failure.

## Suggested fix
Put the two OS calls behind a small `_posix`/`_windows` pair, or a
`_WIN32` arm using `_read` and no core limit (as `praeconium.c` does
for realpath). In the read loop, retry when `r < 0 && errno == EINTR`.

## How to verify
The MSVC gate compiles the file and its pin line can be removed. For
EINTR, a test that feeds the token through a pipe while a timer
signal fires reads the whole token.
