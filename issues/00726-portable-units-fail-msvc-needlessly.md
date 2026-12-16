<!-- issue 00726 | source: audit of 2026-12-15 | written 2026-12-15 -->
# atomus, aerarium and compilator fail MSVC though they are not platform files by name

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/atomus.c, lib/circulus.c, lib/aerarium.c, lib/aerarium_instrumentum.c, lib/compilator.c
platforms: Windows (MSVC)
found by: R07-lib-a-c.md F5 (part of the class `windows-gate-checks-syntax-only`)

## What is wrong

Four files with no platform suffix are pinned in
tools/windows/exspectata_msvc.txt as failing under MSVC. The pin file
calls itself "MAPPA operis ... non tolerantia perpetua" (a map of work,
not a permanent tolerance). Each has a cheap way out, and two of them
do not say they are POSIX-only.

- atomus (memory ordering; the one house file that uses atomics) calls
  the GCC builtins __atomic_store_n and __atomic_load_n, which MSVC
  does not have. include/postulata_atomica.h documents this, but it
  means circulus (the single-producer single-consumer ring buffer),
  which depends on atomus, has no MSVC path either.
- aerarium (the passphrase-locked secret vault) and its command-line
  tool use open/fsync/link/O_NOFOLLOW, termios, sigaction, /dev/tty
  and HOME. Nothing in include/aerarium.h says the vault is POSIX-only.
- compilator ('clang -c' through a content-addressed cache) includes
  unistd.h only for getpid, which MSVC spells _getpid; aedilis_silva.c
  already shows the shim.

## Where

- pins: `lib/aerarium.c caput abest: unistd.h`,
  `lib/aerarium_instrumentum.c caput abest: sys/resource.h`,
  `lib/atomus.c C4013 '__atomic_store_n' undefined`,
  `lib/compilator.c caput abest: unistd.h` (tools/windows/exspectata_msvc.txt)
- `lib/atomus.c:16` `__atomic_store_n(locus, valor, __ATOMIC_RELEASE);`
- `lib/aerarium_instrumentum.c:22` `#define VIA_TERMINALIS "/dev/tty"`
- `lib/aerarium.c:7-21` the POSIX includes
- `lib/compilator.c:44` `#include <unistd.h>`; `:649`, `:774`, `:776`
  `(longus)getpid()`
- `lib/aedilis_silva.c:13-17` the existing `#define getpid _getpid` shim

## Why it matters

Each pin hides a unit that could build on Windows with a few lines (or
should at least say it is POSIX-only). Similar files in other slices:
lib/horreum_cliens.c (R08 F8), lib/r2_instrumentum.c (issue
`r2-instrumentum-posix-only-and-eintr`), lib/vates.c (R11 F1); manus.c
and nundinae_apple.c (issue `unused-unistd-include-pins-windows`).

## Suggested fix

- compilator: copy the aedilis_silva getpid shim under `#ifdef _WIN32`
  and drop unistd.h there.
- atomus: add an `#ifdef _MSC_VER` branch on _InterlockedExchange (or
  volatile with /volatile:ms and a compiler barrier), or state in
  atomus.h that the ring and atomics are GCC/clang only.
- aerarium: one line in include/aerarium.h stating that the vault is
  POSIX-only, until a Windows variant exists.
- Remove each pin once its file compiles.

## How to verify

Run porta_windows.sh on Windows after each change: the file should
leave the list of failures and its line should be removed from
exspectata_msvc.txt.

## Further instances

- From M02-concurrency-text.md F4 (I-M): the same atomus fault seen
  from the map side. `tools/windows/exspectata_msvc.txt:9` "lib/atomus.c
  C4013 '__atomic_store_n' undefined"; `lib/atomus.c:16`
  `__atomic_store_n(locus, valor, __ATOMIC_RELEASE);`. atomus has no
  test of its own (exercised only through probatio_circulus.c), so the
  Interlocked* branch, when written, needs one.
