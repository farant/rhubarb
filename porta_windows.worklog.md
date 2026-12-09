# porta_windows worklog

## 2026-12-09 - first light

`./porta_windows.sh` is the Windows sibling of `porta_linux.sh`: one
`cl /Zs /MP` pass over lib/*.c + gesta/fontes/*.c (about 25 s, most of
it vcvars start-up), failures compared against
`tools/windows/exspectata_msvc.txt`. Baseline: 440/498 clean, 58 pinned.
Run it from Git Bash on a Windows machine with Visual Studio's C++
workload; `tools/windows/ambitus.bat` finds the compiler via vswhere.

The pin list is a WORK MAP, not a tolerance: each line names its cause.
Rough shape of the 58: `unistd.h` 17, `sys/time.h` 16, bearssl header 8,
sockets/poll 6, the rest single platform files (macOS, Android,
termios, dirent, atomics). `./porta_windows.sh -pinnas` regenerates the
list from the current state.

Decisions:
- Errors only. Warnings are not gated yet; the house standard would be
  /W4 /WX and that is later work. `_CRT_SECURE_NO_WARNINGS` is set
  because C4996 (about 900 hits, 785 of them sprintf) objects to
  standard C itself.
- Include roots are read from `aedilis.stml <inclusa>` so there is one
  list. The first hand-run with only -Iinclude showed 9 false failures.
- One cl process with /MP, not one per file: 7 s against minutes.
- An error line the script cannot attribute to a source file is exit 2
  (apparatus), never silently dropped.

BEARSSL - ACTION NEEDED ON THE MAC. `vendor/bearssl_amalgama.h` line 3-4
defines `inline` as `__attribute__((unused))` for any pre-C99 compiler,
which catches MSVC (it has `inline` as a keyword under /TC but does not
define __STDC_VERSION__). The fix is in `tools/bearssl_amalgamare.py`
(adds `&& !defined(_MSC_VER)`), but the header is generated and the
generator needs Python + clang, neither present on the Windows machine,
so the header was NOT regenerated here. Verified on a scratch copy that
the changed line makes aead.c and tls13.c compile. After regenerating
on the Mac, 8 pins become VANA and should be deleted.

`tools/windows/probatio.sh <titulus> <lib>...` builds, links and runs
one test with a hand-given closure - a bridge until aedilis and the real
runner build on Windows. First test: piscina, 146/147 (the one failure
is the fork stub; see lib/credo.worklog.md).

Not visible to this gate: `long` is 32 bits on Win64 (LLP64). `i64`/
`s64` are `long long` and fine, but any bare `longus` that assumes 64
bits or holds a pointer compiles clean here and breaks at run time.
