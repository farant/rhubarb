<!-- issue 00643 | source: audit of 2026-12-15 | written 2026-12-15 -->
# tabulariumd turns each accepted socket into stdio streams with dup and fdopen, which Windows cannot do

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: high
confidence: sure
area: gesta/instrumenta (tabulariumd_principale.c)
platforms: Windows (does not build or serve); macOS and Linux fine
found by: R05-gesta-oracula-oratio-musica.md F1

## What is wrong

The daemon's main program (tabulariumd, the TCP server for the
household records) takes each accepted TCP connection, asks for its
raw descriptor with `tcp_obtinere_fd`, duplicates it twice with
POSIX `dup`, and wraps the copies as two C stdio streams with
`fdopen`: one for reading ("intra", in) and one for writing
("extra", out). It includes <unistd.h> for this.

On Windows a socket is a SOCKET handle, not a C runtime file
descriptor. MSVC has no <unistd.h>, and `_dup`/`_fdopen` do not work
on socket handles, so the program cannot compile there as written,
and even with the names patched it could not read or write a socket
through FILE*.

The fault is hidden because no gate compiles this file under MSVC:
porta_windows.sh compiles only `lib/*.c` and `gesta/fontes/*.c`, not
gesta/instrumenta. Linux does build it (tools/linux/fumus_tabulariumd.sh:31).

## Where

- `gesta/instrumenta/tabulariumd_principale.c:30` `#include <unistd.h>   /* dup - FILE* lectionis/scriptionis separati */`
- `gesta/instrumenta/tabulariumd_principale.c:256` `integer  fd     = (integer)tcp_obtinere_fd(rc.connexio);`
- `gesta/instrumenta/tabulariumd_principale.c:257` `FILE* intra  = fdopen(dup(fd), "r");`
- `gesta/instrumenta/tabulariumd_principale.c:258` `FILE* extra  = fdopen(dup(fd), "w");`
- `porta_windows.sh:50` `for f in lib/*.c gesta/fontes/*.c; do` (gesta/instrumenta not covered)

## Why it matters

The daemon is the shared store that fori, apps/forum and apps/villa
talk to. Without it nothing on Windows can use the records office over
TCP. Because no gate sees the file, the plan's Windows status for gesta
reads better than it is.

## Suggested fix

Serve the connection through the house TCP layer instead of FILE*: a
line reader and writer over `TcpConnexio` (tabellarius, the house
framing layer, already frames MCP lines over a transport). Then the
daemon needs no POSIX header. Until then, name
gesta/instrumenta/tabulariumd_principale.c in the Windows pins, and
consider adding gesta/instrumenta/*.c to the Windows compile gate so
such files are at least seen.

## How to verify

- Compile gesta/instrumenta/tabulariumd_principale.c with MSVC (or add
  it to porta_windows.sh): today it fails on <unistd.h>.
- After the fix: `grep -n 'fdopen\|unistd' gesta/instrumenta/tabulariumd_principale.c`
  returns nothing, the Windows gate compiles it, and the Linux smoke
  (tools/linux/fumus_tabulariumd.sh) still passes.
