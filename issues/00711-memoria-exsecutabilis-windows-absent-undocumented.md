<!-- issue 00711 | source: audit of 2026-12-15 | written 2026-12-15 -->
# memoria_exsecutabilis has no Windows body and its header does not say so

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/memoria_exsecutabilis_* (executable memory, write-xor-execute)
platforms: Windows
found by: R09-lib-m-o.md F4

## What is wrong
The build tool aedilis chooses variants `linux="posix" windows="windows"`,
but there is no memoria_exsecutabilis_windows.c. The _posix file wraps
its whole body in `#ifndef _WIN32` and on Windows compiles to an empty
translation unit. A Windows build therefore compiles cleanly and would
fail only at link time for any caller. The header names the _posix
file as the implementation "elsewhere" (Alibi), which is not true on
Windows, and says nothing about Windows.

## Where
- `include/memoria_exsecutabilis.h:10-14` `Alibi: lib/memoria_exsecutabilis_posix.c (mprotect: ...)`
- `lib/memoria_exsecutabilis_posix.c:15-16` `#ifndef _WIN32` / `#include <sys/mman.h>`
- `lib/memoria_exsecutabilis_posix.c:166-168` `#else` / `nomen integer memoria_exsecutabilis_posix_vacuum;` / `#endif`
- `aedilis.stml:69` `<variantes praelatio="macos posix" linux="posix" windows="windows"/>`

## Why it matters
Today the only caller is the unit's own test (grep of lib, gesta,
tools, apps), so nothing breaks yet. But the first Windows caller will
meet an unexplained link error, and the Windows syntax gate cannot see
it (see windows-gate-checks-syntax-only).

## Suggested fix
Add one line to the header saying Windows is not supported yet; when a
caller needs it, add a _windows variant over VirtualAlloc and
VirtualProtect.

## How to verify
Read the header; on a Windows link of probatio_memoria_exsecutabilis
the missing symbols should appear, which confirms the gap.
