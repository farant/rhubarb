# silva_amalgama worklog

## 2026-12-15 — host variants under guards (officina M6 I.2)

**Problem.** A library whose body differs by host has sibling
files (`lib/memoria_exsecutabilis_macos.c`, `..._posix.c`). The
manifest came from aedilis, which derives the present host's
variant, so the committed officina amalgam was the Mac derivation:
on Linux the manifest regenerated differently (one line) and the
committed amalgam did not compile (`libkern/OSCacheControl.h`).

**Rule now.** When a manifest names two or more siblings of one
stem (same path up to `_macos` / `_linux` / `_windows` / `_posix`,
same extension), each is emitted inside `#if <guard>` ...
`#endif /* <guard> */`. Guards: `defined(__APPLE__)`,
`defined(__linux__)`, `defined(_WIN32)`; `_posix` has no macro of
its own and gets the negation of the specific siblings present
(`!defined(__APPLE__)` here). A LONE variant gets no guard, so a
one-host manifest comes out byte for byte as before (checked:
silva and tessera amalgams `recens` after the change).

**System headers.** They are hoisted to the prologue because
latina's macros follow; a variant's headers therefore go to the
prologue too, under the same guard, unless an unguarded file
already asked for the same header (`_includenda_custodita_emittere`).
Officina: `<pthread.h>` and `<libkern/OSCacheControl.h>` under
`defined(__APPLE__)`.

**Duplicate check (S41) skipped for guarded files.** Siblings
define the same names by design. A real collision between a
variant and a common file is no longer caught by the amalgamator;
the standalone compile on that host catches it.

**Not checked by the mechanism:** that the house headers a sibling
needs are in the manifest (the generator adds the sibling body,
not its closure). A missing one fails the compile on that host.

**Where siblings come from.** `tools/amalgama_fontes_generare.sh`:
a policy that defines `hospites_amalgamatis` (officina: "macos
linux") gets, for each variant body, the variant each named host
would pick by the `<variantes>` line of aedilis.stml. Variant files
carry no harvested exclusion list any more: a harvest on one host
never sees the other branch, so the list could not be host-stable
(officina's was empty).

**Trap met.** The exclusions generator links
`officina/build/mech_*.o`; after editing this file run
`./officina/amalgamare.sh -obiecta` first or it runs the OLD
mechanism (it reported "definitio duplicata" from the stale
object).

## 2026-12-22 — a `_WIN32` condition follows a lifted include (officina M6 II.5)

**Problem.** Every `#include <...>` is lifted to the prologue, and
the condition around it was dropped. `lib/lectiones.c` has
`#else / #include <unistd.h>` inside `#ifdef _WIN32`; officina's own
files include `<dirent.h>`, `<poll.h>`, `<sys/wait.h>`. All of them
stood bare in the prologue, so `cl` stopped at the first line. The
same loss in the other direction broke the Mac on 2026-12-09
(`<io.h>` under `#ifdef _WIN32`), which is why lib/ uses a quoted
wrapper header that the amalgamator empties.

**Rule now.** While a file is processed, a small stack follows its
conditionals. Only conditions on `_WIN32` are understood: `#ifdef
_WIN32`, `#ifndef _WIN32`, `#if defined(_WIN32)`, `#if
!defined(_WIN32)`, with `#else`; `#elif` makes that level unknown.
An include inside such a condition is lifted under
`defined(_WIN32)` or `!defined(_WIN32)`, through the same list that
host variants use (so it merges with a `_windows` variant's block,
and a header some unguarded file also asks for stays unguarded once).
A variant file's own guard still wins over an inner condition. Any
other condition is dropped as before.

**Effect.** officina.c's prologue: common headers bare, then
`#if defined(_WIN32)` (windows.h, io.h, direct.h, process.h), then
`#if !defined(_WIN32)` (unistd.h, sys/time.h, sys/wait.h, dirent.h,
poll.h, sys/ucontext.h, sys/mman.h), then the variant blocks. The
silva and tessera amalgams regenerate byte for byte as before: they
have no include under a `_WIN32` condition.

**Named amalgam host.** officina's policy now names "macos linux
windows"; the generator adds lib/memoria_exsecutabilis_windows.c as
the third sibling, and the `_posix` sibling's guard becomes
`!defined(__APPLE__) && !defined(_WIN32)`.

**Test.** officina/probationes/probatio_officina_amalgama.c reads
the committed officina.c prologue: no POSIX-only header outside a
guard that excludes Windows, no Windows-only header outside
`defined(_WIN32)`, `<windows.h>` present. Red before the change (six
bare headers named). The real proof is the compile under `cl`: zero
errors and zero warnings at /W3.

**Not handled.** `#if defined(_WIN32) || ...`, nested negations,
and conditions on other host macros: dropped as before.
