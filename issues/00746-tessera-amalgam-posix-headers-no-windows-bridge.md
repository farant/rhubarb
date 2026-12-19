<!-- issue 00746 | source: audit of 2026-12-15 | written 2026-12-15 -->
# tessera's amalgam includes POSIX headers unconditionally, and no terminal unit has a Windows bridge

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: tessera (and saltuarius, ludus_tessera, lib/terminalis)
platforms: Windows (MSVC); macOS and Linux unaffected
found by: R04-briar-crusta-tessera.md F1

## What is wrong

tessera is the terminal cell layer ("stratum TUI"). Its generated
single-file build, `tessera/amalgama/tessera.c` (the amalgam), includes
`<termios.h>`, `<sys/ioctl.h>`, `<sys/time.h>`, `<sys/types.h>`,
`<signal.h>` and `<unistd.h>` with no platform guard, so it cannot
compile under MSVC. tessera's terminal bridge (the `tessera_pons`
vtable, a platform layer) has only a POSIX implementation
(`tessera_pons_posix.c`) and a memory one for tests; there is no
`tessera_pons_windows.c`, not even a stub. ludus_tessera's terminal
comes from `lib/terminalis`, which likewise has only
`terminalis_posix.c`. So all three terminal units (tessera, saltuarius,
ludus_tessera) have no Windows path at all.

Linux is covered: commit 9f390c9fb (2026-12-14) put
`#define _DEFAULT_SOURCE 1` before the system headers so glibc exposes
sigaction and cfmakeraw.

## Where

- `tessera/amalgama/tessera.c:15` `#define _DEFAULT_SOURCE 1`
- `tessera/amalgama/tessera.c:20-25` `#include <termios.h>` ...
  `#include <unistd.h>` (no `#ifdef`)
- `tessera/fontes/` holds only `tessera_pons_posix.c` and
  `tessera_pons_memoriae.c` as bridge implementations
- `lib/` holds only `terminalis_posix.c` for terminalis

## Why it matters

Fran is not planning a Windows port, but the root CLAUDE.md asks that
code sit behind a platform independence layer. The bridge vtable is
that layer; what is missing is a Windows implementation and an amalgam
that picks its system headers per host. Until then a Windows build of
anything using tessera fails at the first include, and the Windows gate
may not show it (see the class issue windows-gate-checks-syntax-only).

## Suggested fix

No action needed now. When Windows is wanted: add
`tessera_pons_windows.c` (console API: SetConsoleMode with
ENABLE_VIRTUAL_TERMINAL_PROCESSING, ReadConsoleInput,
GetConsoleScreenBufferInfo) and `terminalis_windows.c`, and have the
amalgamator emit the system includes per host, or wrap them in
`#ifndef _WIN32`.

## How to verify

Compile `tessera/amalgama/tessera.c` with `cl /c` (or a mingw
cross-compiler without POSIX emulation); it should fail at
`<termios.h>` today and succeed after the fix.
