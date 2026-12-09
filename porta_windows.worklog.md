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

## 2026-12-09 (later) - wall clock moved behind fenestra_tempus

Survey of the portable-named files pinned for unistd.h / sys/time.h:
18 of them wanted only `gettimeofday`, each with a private three-line
"ms since epoch" helper. Added `fenestra_tempus_parietis_ms()` to
`fenestra_tempus.h` (the existing platform-clock seam; the name says
"window" but the header has had no window dependency since 2026-10-01)
with macOS, POSIX and new Windows implementations, and converted 19
files. `fasti.c` needed only seconds and now uses `time()`.
`lib/fenestra_tempus_windows.c` implements the whole header
(QueryPerformanceCounter, Sleep, GetSystemTimeAsFileTime).

Gate: 451/499 clean, 48 pinned. The gate also got stricter: `/we4013`
makes a call to an undeclared function an error. Without it `vates.c`
looked clean under /Zs while calling `nanosleep`, and would only have
failed at link time. That raised five new named pins (nanosleep,
realpath, _mkdir, S_ISDIR, __atomic_store_n).

Verified on the Mac mini over SSH (patch applied to a scratch worktree,
not committed there): all 24 touched files pass the house flags under
clang; probatio_piscina 168/168 with the Windows credo.c changes in;
wall clock agrees with time(). On Windows: wall clock agrees with
time(), a 250 ms sleep measured 253 ms.

Not done: `fenestra_tempus_posix.c` stays pinned on Windows - it is the
Linux variant and should not be swept there at all. The sweep has no
notion of per-platform variant files yet (aedilis has a variant rule;
the sweep globs lib/*.c).

Cold clone on the mini (frigida_probare, commit b275bd5c): 10 suites
green, 6 red, none of them from the Windows work:
- html, md, xml, toml: `/opt/homebrew/bin/python3` is hard-coded and
  the mini has Homebrew but no Homebrew Python (system Python is 3.9.6).
- radix: stops before any C test at
  `osascript -l JavaScript lib/speculum_assets/probatio_velaminis.js`
  ("undefined is not an object (evaluating 'res.structum')"). Same
  error when run by hand over SSH. Cause not found yet.
- oratio: one test, probatio_oratio_vocabula ("absens" entries); cause
  not found yet.
