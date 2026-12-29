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

## 2026-12-09 (evening) - examen.exe links and runs; one real divergence found

Goal: get silva's `examen` running natively. Silva's own 68 sources were
66/68 clean under `cl /Zs` (only popen/pclose in arbor.c, computus.c -
not needed by examen). What actually blocked the link was four lib files
in examen's closure, now ported with `_WIN32` branches:

- `iter_directoria.c`: FindFirstFileA/FindNextFileA branch, shaped like
  the macOS getattrlistbulk branch (name, kind, size, mtime from the one
  call; stat() only for reparse points = est_nexus). Names come back in
  the ANSI code page, NOT UTF-8 - open gap for non-ASCII file names.
- `lectiones.c`: `<io.h>` _open/_write/_close; O_CLOEXEC -> _O_NOINHERIT
  | _O_BINARY; mode _S_IREAD|_S_IWRITE (CRT rejects 0644). O_APPEND on
  the Microsoft CRT is seek-then-write, not atomic across processes -
  the fabrica read-ledger's shared-descriptor assumption does not hold.
- `via.c`: _getcwd, backslashes normalised to '/'. via_est_absoluta
  etc. still know nothing of drive letters ("D:/...") - untested.
- `vigilia.c`: st_mtime (whole seconds). The same-second window that
  nanosecond mtimes closed on macOS/Linux is OPEN on Windows.

`tools/windows/silva_instrumentum.sh <titulus>` builds one silva tool
(bridge, like probatio.sh): it reads the SAME source lists as the Mac
script (silva/<t>_fontes_generata.sh, materia_substratum.sh), so the
closure is not restated. examen: 56 sources, 0 warnings, links.

Differential against the mini over lib/*.c (493 files): 448 identical
verdicts, 45 REICE on Windows that are ACCIPE on the Mac. Cause is NOT
the port: examen offers every .h under "." to the expander, and a bare
`#include "latina.h"` from lib/x.c resolves by basename, FIRST WINS.
There are three latina.h in the tree. NTFS enumerates alphabetically, so
`briar/probationes/fixa/amalgama/fabrica/include/latina.h` (a 32-line
fixture) beats `include/latina.h`; APFS order happens to favour the real
one. The 45 are exactly the lib files that include latina.h directly
(45 of 48). So the Mac verdicts rest on directory enumeration order - a
latent fragility in examen (and presumably the other tools sharing the
walk), surfaced by Windows. Not fixed: silva design decision (Fran).
11 header basenames are duplicated in the tree.

## 2026-12-09 (night) - the 45-file divergence is fixed in silva, not in the port

Resolution of the entry above: the basename "first wins" rule now ranks
duplicates inside `silva_includendum_praebere` (see
silva/fontes/silva_expandere.worklog.md, same date). examen.exe: 493/493
ACCIPE, byte-identical to the Mac. Sorting `directorium_ambulare` was
tried and withdrawn (breaks two officina tests on the Mac for a reason
not yet found); the walker's logic is unchanged from before today, only
the `_WIN32` branches were added. silva.c was regenerated on the mini
(amalgamare VERIFICATUM) and carried back as a patch.

WSL: Ubuntu-24.04 installed (WSL2) but first-run setup not finished, so
the Linux gate has not been tried here yet.

## 2026-12-09 (late) - what the Mac suites found once they could run

Homebrew Python on the mini let the suites run for real. They found
three breaks from this branch's own commits, none visible to a compile
check:

- Link: `briar` keeps its lib list by hand and lacked the new clock
  file; four generated source lists were stale for the same reason.
- Latin lint: three new identifier words. Renamed to known words
  (`_credo_vicarius_*`, `_gradus_praebendi`); `dirent` got a glossary
  entry. The prose ceiling (29 %) was crossed by the Windows terms in
  these worklogs: 21 glossary entries.
- Officina amalgam: its generator lifts every `#include <...>` line of
  a vendored file to the top, ignoring `#ifdef`. `<io.h>` in
  lectiones.c broke the Mac build. Windows system headers now live in
  one private header, `lib/systema_windows.h`, included by name.

Rule learned: a commit made on Windows passes none of the house gates.
Before committing here, apply the diff on the mini and run the lint and
the suites that link the touched files.

Final state on the mini: silva 57/57, officina 19/19, briar 20/20,
gesta 7/7, oratio vocabula green, lint NOVA 0, both amalgams verified.
Windows: sweep 460/499, examen output equal to the Mac's.

## 2026-12-09 (night) - Linux under WSL: sweep green, first test run

Ubuntu 24.04 under WSL2 (gcc 13.3) is now a Linux judge on this
machine, without Docker. It is stricter than the gcc 11 container the
Mac gate uses: the pin list was empty and 31 files failed.

Sweep now 493/499 clean, 6 pinned (Mac/Android-only files):

- `tools/linux/percursus.sh` lacked six subsystem include folders.
- 13 files: gcc 13 proves `sprintf` can overflow, or flags an int/i32
  mix. Buffers sized for the worst case; shifts and sums cast.
- `thesaurus.c` built paths with `%.*s` of unbounded length. New
  `_viam_iungere`: checked join; on overflow the result is EMPTY, never
  truncated (a truncated path could name another file, and this code
  deletes).
- `mundus_latus.c` had a function named `exire`, which latina.h maps
  to `exit`. Renamed `egredi`.
- `pseudoterminale_posix.c`: `<util.h>` is macOS; Linux has `<pty.h>`.

First test run (helper scripts in build/porta_linux_wsl, not
committed): objects of the sweep in one archive, each
`probationes/probatio_*.c` linked against it. Of 564: 305 green,
15 failing, 244 not built (they need sqlite, bearssl, fenestra or
subsystem sources that this quick method does not link).

Traps:
- Run on Ubuntu's own filesystem (a clone in ~), not /mnt/d: the
  thesaurus concurrency test fails on the Windows mount.
- A fresh clone has no build/ folder; some test then creates `build`
  as an empty FILE and later tests break. Not yet traced.
- `compile_tests.sh` cannot run on the mini over SSH: its osascript
  check needs a display session. Root tests were hand-built there.

## 2026-12-10 - aedilis under Linux; tests through real closures

`bin/aedilis` builds and runs under Ubuntu (gcc 13). By hand so far:
`tools/aedilis_struere.sh` calls `clang` by name and sources
vexilla.sh (clang-only `-fbracket-depth`), so it does not run there
as-is. Recipe: lib files of `tools/aedilis_fontes_generata.sh` + silva.c
(-O2) + tools/aedilis.c + the provenance object from
`tools/provenientia_scribere.sh` (PROVENIENTIA_TOLERANS not needed
when bin/fabrica is absent).

silva.c had never been compiled on Linux. Three errors:
- `snprintf` undeclared: the amalgam defined `_DEFAULT_SOURCE` after
  the system headers. The amalgamator's preamble now defines it first.
- a stale copy of the stml_macros sign fix (the previous commit
  changed lib/stml_macros.c without regenerating silva.c).
- one deliberate switch fallthrough. gcc's "fall through" comment is
  NOT recognised before `casus`: the comment must precede the `case`
  token, and `casus` is a macro. Restructured so nothing falls
  through. Rule for the house: a fallthrough cannot be annotated for
  gcc in Latin C; write the condition instead.

All 564 root tests through aedilis closures, flags of
tools/linux/probatio.sh (which has -O2): 352 green, 12 failing,
200 not built. Nearly all 200 are gcc 13 -O2 warnings in about 20
shared lib files (maybe-uninitialized, unused-result of fread/write,
sprintf sizes). The sweep (percursus.sh) has no -O2 and so is green;
the two scripts disagree and the sweep should gain -O2 once the
files are fixed.

## 2026-12-10 (later) - gcc 13 -O2 warnings in 20 lib files; sweep gains -O2

`tools/linux/percursus.sh` now compiles with -O2, like the house
flags. gcc gives maybe-uninitialized, format-overflow and
unused-result only when optimising, so the sweep had been green while
200 test programs could not be built. With -O2: 493/499, same 6 pins.

Two of the 20 were REAL bugs, both the same shape - a value written
and read inside one call's argument list:

    mensuram_capere(co, caput_notae(&notae[a], &d), d, &m);

C does not define the order arguments are evaluated in. clang goes
left to right, so on the Mac `d` was written first; gcc may read the
old `d`. Five sites in `gabc_compositio.c` (now through a helper,
`mensuram_notae`) and one in `cellae.c` (`_imago_clavis(..., &epsilon),
epsilon`). Rule for the house: never pass `&x` and `x` to the same
call.

Also real, smaller:
- `uuid.c`: a short read of /dev/urandom left bytes undefined; now
  falls to the rand() branch.
- `nervus.c`: result of `nervus_creare` was thrown away, then `rete`
  used; now checked.
- `adumbratio.c`: a NULL pointer handed to `%.*s` (length 0, still
  undefined).
- `thesaurus.c` `_viam_struere`: the last unbounded sprintf of a path;
  now through `_viam_iungere` (empty, never truncated).

The rest are things gcc cannot prove: guarded sprintf joins rewritten
as memcpy (compilator, conspectus, herbarium), buffers sized for the
worst case of the format (fictio, kalendarium, stilus_terminalis),
`%.200s` in argumenta, variables given a starting value (tabularium,
gabc spatium, imago_jpeg columna, laqueus, lector, navigator).

`(void)` does NOT silence glibc's warn_unused_result (system, write,
fread): the value must be stored or tested. cliens_tabularii got a
small helper `_imperium_currere`; pseudoterminale tests the write.

formator -scribere on the mini rewrapped long lines elsewhere in
argumenta.c (it was not conformant before); the rest of the diff is
only the fixes.

Root tests under Ubuntu after this (564): 470 green, 18 failing,
76 not built (was 352 / 12 / 200). The 76:
- 35 need a window or clipboard backend, or a Mac-only module
  (fenestra_*, clonatio, memoria_exsecutabilis): no Linux
  implementation exists. Platform work, not warnings.
- 3 need the generated speculum capsule.
- 38 are warnings in the TEST files themselves (probationes/, about
  85 sites: sprintf sizes, unused results of system/write, `%zu`,
  setenv undeclared, st_mtimespec). The sweep does not compile
  probationes/, which is why they were not seen.
The 6 new failures are tests that ran for the first time
(pseudoterminale expects a /dev/tty* name, Linux gives /dev/pts/N;
aemulator_hospes, antiphonale_latus, communio, communio_servus,
dithering_exemplaria_velox). Not looked into yet.

## 2026-12-10 (night) - process isolation on Windows: the supervisor

Decided and built; the detail is in lib/credo.worklog.md of this
date. In short: on Windows the test binary re-runs itself as a child
and watches it; isolated expressions run inline in the child, and a
child that dies or hangs inside one is restarted past it. POSIX keeps
fork. probatio_piscina is now 189/189 on Windows and
probatio_credo_processus (planted crash, planted infinite loop) 4/4.
The blocker "root tests cannot run as suites on Windows until
isolation is settled" is gone; what remains is a runner (aedilis and
compile_tests.sh do not exist on Windows yet) and the 39 pinned files.

## 2026-12-11 - aedilis and a root test runner on Windows

`./tools/windows/aedilis_struere.sh` builds `bin/aedilis.exe` under
MSVC (no warnings, about 17 s), from the same lists the Mac uses:
tools/aedilis_fontes_generata.sh + silva.c (/O2) + tools/aedilis.c +
the provenance file. Four files needed a _WIN32 arm, all small:
aedilis_silva.c, thesaurus.c and tools/aedilis.c only wanted `getpid`
(`_getpid`, <process.h> now in lib/systema_windows.h); filum.c wanted
<direct.h> for `_mkdir` and an `S_ISDIR`. Three files are called
aedilis.c (lib/, tools/, provenance) and cl names objects by basename,
so two of them get explicit object names.

`bin/aedilis <test> --varians windows --partes` gives the closure
with the `_windows.c` variants chosen. That is all a runner needs.

`./tools/windows/probationes.sh [name...]` is the runner: closures
through aedilis, every closure source compiled once (per source
directory, cl /MP), then each test compiled, linked and run, eight at
a time. The MSVC environment is captured ONCE and cl.exe is called
straight from bash; going through ambitus.bat costs about 2 s per
call. Results in build/porta_windows/probationes/summa.txt, one line
per test: VIRIDIS, FRACTA <code>, or NON_AEDIFICATA <cause>. Trap:
`/TC` on a command line that also lists .obj files makes cl read the
objects as C source; the test source is given with `/Tc` instead.

First full run, 564 root tests, about 4 minutes: 279 green, 19
failing, 266 not built. 489 of 512 closure sources compile.

Not built, by what blocks them (a test can wait on several):
- sources that do not compile yet, by number of tests waiting:
  reactor 113, tls 91, communio_cliens 58, praeconium 36, mensura 31,
  diurna 30, custodia 11, herbarium 8, horreum 7, vates 6,
  horreum_cliens 6, arca_anulus 6, tessera_es256 5, manus 4, and a
  tail of ones and twos.
- link: no Windows variant exists for machina_identitas (54 tests),
  fenestra (window, about 30), processus (10), tcp (about 8),
  clipboard, pseudoterminale, rete.
- 27 test files that do not compile themselves (mostly a POSIX header
  included by the test).
reactor, tls and machina_identitas alone stand in front of roughly
half of what is not built.

The 19 failures, first look only:
- chorda: `chorda_ut_s32("2147483648")` does not report overflow -
  `long` is 32 bits on Windows, so the range check through a long
  cannot see it.
- via: the current directory is not recognised as absolute (drive
  letter).
- fasciculum: writes a "#!/bin/sh" script and runs it.
- cellae, cellae_lenta, flatura_benchmark: time limit (300 s).
- vigilia, moneta, pecunia, extensio, laqueus_rete, codificator_a64,
  capsula, capsula_caudae, auris, tibia, generare, glyphae_ductae,
  dithering_exemplaria_velox: not looked into. Five of these also
  fail under Ubuntu, so they may be "not macOS" rather than Windows.

## 2026-12-10 - the merge check (fusio_probare) run on the mini

`silva.fusio_probare('main')` is the house check before a merge: every
gate the branch's files owe (58 here), then a fresh-clone test if all
are green. It needs a clean committed tree ON A BRANCH (a detached
head makes probatio_git fail), so on the scratch tree: check out a
scratch branch, commit the candidate there, run it detached (about 25
minutes).

First run stopped at the pre-checks, three real finds that the
hand-run gates of the earlier commits never covered:
- generata: tessera/amalgama/tessera.c was stale since the
  stilus_terminalis.c buffer fix (only the silva and officina
  amalgams were being regenerated). ANY lib change can stale any of
  the amalgams - run tools/generata_iudicare.sh, not two amalgamators.
- vexilla: tools/windows/probatio.sh wrote `-Iinclude` by hand and
  tools/radices_manu.tsv only shrinks. The script was a bridge until a
  runner existed; deleted in favour of tools/windows/probationes.sh.
- examen-corpus: probatio_imago_photographica.c wrote two statics in
  a section without resetting them (now a purgare hook on the two
  sections); lib/credo_windows.h cannot be checked standalone (a
  fragment included by credo.c after <windows.h>) and is pinned in
  silva/probationes/fixa/examinis/exclusiones.txt with its reason.

Second run: 51 of 58 green. The 7 red, none from the branch:
- credo (check XVII under ASan) and venenum (ASan "CHECK failed
  ... asan_init_is_running"): fail the same way on unmodified main
  on the mini.
- radix: 561/562, probatio_fiducia_der. The test asserts the
  generated localhost certificate has a two-byte inner length
  (30 82); the mini's Homebrew OpenSSL 4.1.1 writes a 339-byte
  certificate whose inner length is one byte (30 81). The branch
  touches neither the test nor the generator script.
- android-struere, ios-struere (no NDK / Xcode on the mini),
  briar-fumus (a tool binary not built in the scratch tree), frigida
  (no live annals beside a scratch tree): apparatus, exit 2.
Because of the reds the fresh-clone step did not run.

## 2026-12-10 (evening) - the 19 failing root tests on Windows, triaged

Windows root tests: 288 green / 10 failing / 266 not built (was
279 / 19 / 266). Linux (WSL): 472 / 16 / 76 (was 470 / 18 / 76),
sweep 493/499. Windows sweep 463/499, unchanged.

Real bugs in lib, fixed:
- `chorda_ut_s32` / `chorda_ut_i32`: where `long` is 32 bits, strtol
  clamps an overflowing value to LONG_MAX and the range comparison
  after it can never see it. Now errno/ERANGE is checked too.
- `via.c` knew nothing of drive letters. Under `_WIN32` only (on POSIX
  "C:" is a legal file name): `via_est_absoluta("C:/x")` is true,
  "C:x" stays relative; `via_normalizare` keeps the prefix and
  normalises the rest (".." cannot climb above "C:/");
  `via_directorium("C:/foo")` is "C:/"; `via_nomen("C:/")` is "".
  Backslashes and UNC are still not recognised - the house separator
  is "/" and `via_directorium_currens` already converts. New
  Windows-only section in probatio_via.c.
- `filum_delere`: POSIX remove() also deletes an empty directory, the
  Microsoft CRT's deletes files only. Now falls back to _rmdir.
  Showed as probatio_icones green on a clean D:\tmp and red on every
  later run (its cleanup left the folders behind).
- `lib/git.c` had a static function `_rotl`. That is an MSVC intrinsic
  and under /O2 it "cannot be defined". Renamed `_git_rotare`.

Bugs in tests, fixed:
- probatio_pecunia: `_congruit(..., f(..., &x), x, ...)` - x written
  and read in one call. Argument order is unspecified; MSVC goes right
  to left and passed the untouched x (4752 "oracle" mismatches). Same
  class as the gcc finds of 12-09. Worth a lint rule some day.
- probatio_laqueus_rete: `-3183514275L`. Under C89 rules a decimal
  constant that does not fit `long` becomes `unsigned long`; with a
  32-bit long the minus then wraps (cl warns C4146). Written as
  `-(s64)3183514275UL`. Only values between 2^31 and 2^32 are hit.
- probatio_codificator_a64: `~0x0UL` is 32 ones on Windows, not 64.
  Now `~(i64)0`.

Runner (tools/windows/probationes.sh):
- /O2, like compile_tests.sh. Without it cellae, cellae_lenta and
  extensio hit the 300 s limit under 8 workers. /O2 also turns on
  intrinsics, which is how the `_rotl` clash surfaced - the sweep
  (no /O2) does not see that class.
- creates <drive>:\tmp. 47 tests write "/tmp/..." by hand; on Windows
  that is the root of the current drive and does not exist by itself,
  so results depended on which test created it first (capsula,
  fasciculum).

The 10 that remain, by cause:
- Port gaps (real work): moneta - `moneta_octeti_fortuiti` reads
  /dev/urandom and fails closed on Windows; uuid.c falls back to
  unseeded rand() there, which is worse. One house source of system
  randomness is wanted (BCryptGenRandom or rand_s on Windows) - an
  API decision, not made. vigilia - needs sub-second file times
  (st_mtime is whole seconds; GetFileTime has them); the test then
  passes NULL to strstr and crashes (0xC0000005).
- Bit-exact float output pinned on macOS/arm64: tibia, dithering_
  exemplaria_velox, glyphae_ductae, auris. All four also fail on
  Linux/gcc, so this is "not Apple clang", not Windows. Either the
  tests get per-platform digests or a tolerance, or they are marked
  Mac-only.
- POSIX / Mac only: generare (writes #!/bin/sh scripts, chmod),
  fasciculum (.app bundle, executable bit), capsula_caudae (needs
  assets appended to the binary by a build step the runner lacks;
  also red on Linux).
- flatura_benchmark: a benchmark, over 300 s here and on Linux.

Linux reds not shared with Windows (not looked into): aemulator_
hospes, antiphonale_latus, apns_vivum (exit 2), nundinae_apple,
processus, pseudoterminale, specula, tls_gradus. probatio_git is red
there only on a detached HEAD.

Mac mini (scratch tree): formatter back to baseline counts, lint NOVA
0, generata sana (after `bin/fabrica sanare` of bin/compilator and
compile_tests_fontes_generata.sh - a lib change stales the judge's own
tools), examen-corpus holds, vexilla ok, amalgams verified, root tests
git, chorda, via, pecunia, laqueus_rete, codificator_a64, filum,
icones, thesaurus green, suites silva 57/57, officina 19/19, oratio
19/19 (silva and officina before the git.c rename).

Aside: the machine bugchecked (0x119, video scheduler) around 20:26
during these runs. Nothing here uses the GPU; noted in case it recurs
under load.

## 2026-12-10 (night) - system randomness: lib/fortuita.c

`moneta` is green on Windows: new module `fortuita` (one function,
`fortuita_systematis`, no fallback; BCryptGenRandom on Windows,
/dev/urandom elsewhere), and moneta and uuid now draw from it. See
lib/fortuita.worklog.md for the decisions and the build-list fallout.

Windows root tests 290 green / 9 failing / 266 not built (of 565);
sweep 464/500. Linux 473 / 16 / 76; sweep 494/500. Mac mini: full
root suite 548 of 549 (probatio_fiducia_der, the known OpenSSL 4
one), all 15 subsystem suites green, generata sana, examen-corpus
holds, lint NOVA 0, formatter conformis on the new files.

Trap: over SSH the Macs run zsh, which does not split `$VAR` into
words - `bin/fabrica sanare $LIST` passed one argument and fabrica
answered "a nulla actione productum". Put such loops in a script run
by `sh`.

## 2026-12-10 (late) - vigilia: sub-second file times on Windows

The Microsoft CRT's stat gives whole seconds, so vigilia's "written
later within the same second is newer" did not hold. New Windows-only
function `lectiones_mtempus_ns_windows(via)` (lectiones.c already has
<windows.h>): GetFileAttributesExA, FILETIME (100 ns units since 1601)
converted to nanoseconds since the Unix epoch, so it stays comparable
with `st_mtime * 10^9`. Returns 0 when the path cannot be read; both
callers then fall back to the whole second. Used by vigilia's
`_mtempus_ns` (which now takes the path) and by iter_directoria's
Windows arm. The Mac and Linux arms are untouched.

What is NOT closed: NTFS stamps a write with the system clock, and
that clock advances in ticks (1 to about 16 ms). Two writes inside one
tick get the SAME time. With only the lib change the test passed 21
runs of 25. So the window went from one second to one tick, not to
zero. The test's `_scribere` now, on Windows only, rewrites a probe
file until its time is newer than the file just written, so the next
write is certainly later: 60 of 60, and green under the full parallel
run. Real callers have no such wait - a source edited within ~16 ms
of the binary being written can still be missed on Windows.

Windows root tests 291 green / 8 failing / 266 not built; sweep
464/500. The 8 left are all "not a Windows bug": four float digests
pinned on macOS (also red on Linux), three POSIX/Mac-only tests,
one benchmark. Linux 472 / 17 / 76, sweep 494/500; the extra red
there, probatio_fiducia, passes 5 of 5 alone (a flake under the
8-way run, not looked into). Mac mini: formatter unchanged counts,
lint NOVA 0, generata sana, examen-corpus holds, root tests vigilia,
iter_directoria, lectiones, thesaurus, filum, fabrica green, silva
57/57, officina 19/19, gesta 7/7, briar 20/20, tessera 15/15, oratio
19/19 (the suites before the test-only change). officina's amalgam
regenerated (lectiones is in it).

## 2026-12-11 - the Linux-only failing root tests, triaged

Eight tests failed on Ubuntu (WSL, gcc 13.3 -O2) and nowhere else.

ONE REAL BUG, in the vendored TLS amalgam: `nundinae_apple` -
`br_md5` of "abc" gave a DIFFERENT digest on every run. BearSSL's
inner.h turns on BR_LE_UNALIGNED on x86, and then br_dec32le /
br_enc64le read and write the same byte buffer through different
union types (br_union_u32, br_union_u64). Upstream compiles each
source file on its own, so the compiler never sees both sides. In
our ONE-file amalgam gcc -O2 inlines them into br_md5_out and its
strict-aliasing pass moves the store after the load: the round ran
on uninitialised stack. Evidence: -O0 and -O1 right, -O2 wrong and
different every run, -O2 -fno-strict-aliasing right, sanitizers
right. Never seen before because the Macs are arm64 (no unaligned
path) and MSVC has no such pass. SHA-1 and SHA-256 happened to come
out right, so this was a latent miscompile of anything on x86 gcc
that uses the amalgam, not only MD5. Fix in the GENERATOR
(tools/bearssl_amalgamare.py): the amalgam now starts with
`#define BR_LE_UNALIGNED 0` / `BR_BE_UNALIGNED 0`, i.e. the plain
byte path every platform, the one arm64 always took. Chosen over
adding -fno-strict-aliasing because the vendored file is compiled
from at least four hand-written places (aedilis.stml,
compile_tests.sh, ludus_tessera, the Windows and Linux runners) and
a flag would have to be remembered in each. Not measured: speed of
the byte path on x86 (compilers normally fold it to one load).

FOUR TEST ASSUMPTIONS (BSD userland / macOS), fixed in the tests:
- processus: `dd bs=256m` - GNU dd rejects the lowercase suffix, so
  the "big" child exited at once and was never killed for memory.
  Now `256M` / `8M` (BSD dd takes both).
- pseudoterminale: `stty -f` is BSD, GNU wants `-F`; and a pty is
  /dev/ttysNNN on macOS but /dev/pts/N on Linux.
- aemulator_hospes: `read -d` under /bin/sh - Ubuntu's sh is dash,
  which has no -d. That one command now runs under /bin/bash.
- tls_gradus: looped over three transports including SecureTransport;
  now two off macOS, the convention probatio_tls_servus already had.

NOT BUGS, left red:
- specula, antiphonale_latus: specula_posix.c is a stub ("inotify
  nondum"); the pane test expects the watcher. A real port gap.
- apns_vivum: exit 2, "go deest" - the oracle server needs Go.
- git: fails only on the detached checkout my WSL script makes.

Linux after: sweep 494/500; root tests 478 green / 11 failing / 76
not built (was 472 / 17 / 76). The 11: the three above plus git,
plus the seven shared with Windows (four float digests, generare,
capsula_caudae, flatura_benchmark).

## 2026-12-11 - Linux file watcher (specula) via inotify

lib/specula_posix.c was a stub returning NIHIL; it is now a real
inotify watcher (details in lib/specula.worklog.md). probatio_specula
gained a "rotatio" section (rename + recreate, unrelated file in the
same directory stays quiet, delete while a writer holds the file
open). Linux: probatio_specula and probatio_antiphonale_latus 10 of
10 each. That leaves 9 red root tests on Linux: apns_vivum (no Go),
git (detached checkout of my script), and the seven shared with
Windows. Mac mini: formatter CONFORMIS, examen ACCIPE on the new
file, examen-corpus holds, lint NOVA 0, amalgams verified, root
tests specula, antiphonale (2), vicus (37) green. Windows sweep
464/500 unchanged (the stub branch compiles there).

## 2026-12-11 - reactor on Windows (step 1 of the network stack)

New module fossa (include/fossa.h, lib/fossa_posix.c,
lib/fossa_windows.c; see lib/fossa.worklog.md) and reactor.c moved
onto it. The three reactor tests were converted from raw pipe / read
/ write / close / usleep / gettimeofday to the module; they use
SIGINT and SIGTERM on Windows where POSIX uses USR1 and USR2, and
the alarm() section is POSIX-only. New probatio_fossa.c.

Windows: probatio_fossa, probatio_reactor, _labores, _mutatio green.
Sweep 466/502 (reactor.c unpinned, fossa_posix.c pinned). Root tests
295 green / 8 failing / 263 not built (was 291 / 8 / 266). reactor
is gone from the blocker list; the top blockers are now tls (91),
communio_cliens (58), praeconium (36), mensura (31), diurna (30).
Linux: sweep 496/502; tests 483 / 9 / 74. Mac mini: examen ACCIPE on
the new files, examen-corpus holds, lint NOVA 0, generata sana after
regenerating compile_tests_fontes_generata.sh, amalgams verified,
root 547 of 548 (probatio_fiducia_der), ludus_tessera 8/8, tessera
15/15, briar 20/20, officina 19/19, silva 57/57, gesta 7/7, oratio
19/19.

Trap: my conversion script replaced SIGUSR1 inside the macro it had
just inserted (`#define SIGNUM_PRIMUM SIGNUM_PRIMUM`). Windows never
saw it (other branch); the Mac did.

Next in order: tcp_windows.c, then nomina, then the two poll() calls
in tls.c.

Later the same day: socket pairs were exhausting the machine's
ephemeral ports (found by rerunning the reactor tests back to back);
fixed with SO_LINGER on the read end, see lib/fossa.worklog.md. Full
Windows run after the fix: 295 / 8 / 263 again, and probatio_reactor
20 of 20 in a row.

## 2026-12-11 - tcp on Windows (step 2 of the network stack)

lib/tcp_windows.c, see lib/tcp_windows.worklog.md. Windows: sweep
467/503; root tests 297 green / 10 failing / 259 not built (was 295
/ 8 / 263). The two new failures are tests that now build and need
the ledger daemon binary (gesta/build/tabulariumd), which is not
built on Windows: probatio_cliens_tabularii and
probatio_sententiae_horreum. Linux: sweep 497/503, tests 483 / 9 /
74.

Gate hit on the Mac: the prose vocabulary ceiling (unknown words in
house markdown, 29 %) was at 29.0 % and the fossa worklog committed
in 563cdf66d pushed it over, so the oratio suite was red at that
commit. I had not run that suite with the worklog file present.
Reworded the entry to use fewer raw API names. The ceiling has no
headroom left: this branch's worklogs alone added about seventy
unknown words.

## 2026-12-11 - names on Windows (step 3 of the network stack)

lib/nomina_windows.c, see lib/nomina_windows.worklog.md. The lookup
runs in the process itself and a real name makes the caller wait;
the asynchronous form is a later step. probatio_nomina and
probatio_tcp_incipere build and pass on Windows.

## 2026-12-11 - tls.c compiles on Windows (step 4 of the network stack)

Two waits and a sleep moved onto fossa, see lib/tls.worklog.md.
Sweep 469/504 with the tls.c pin removed. Root tests unchanged at
299 / 10 / 257: every TLS test now stops one layer further on, at
certificate trust (fiducia has no Windows variant), at the
SecureTransport stub, or at the test server helper.

## 2026-12-11 - certificate trust on Windows (step 5)

The Windows trust file and the shared fiducia_catena module, see
lib/fiducia_windows.worklog.md; plus the stub
lib/tls_securetransport_windows.c. Real TLS handshakes work from
Windows by hand. The TLS tests still do not build there: their test
server and certificate generator need child processes.

## 2026-12-11 - machine identity on Windows (step 6)

lib/machina_windows.c and the shared lib/machina.c, see
lib/machina_windows.worklog.md; two filum stubs filled in.

## 2026-12-11 - small POSIX uses in five library files (step 7)

mensura, its context file, diurna, praeconium and herbarium now
compile on Windows. Each needed one small thing: the process id, the
working directory, a full path, setting a variable in the
environment, a directory test. All are behind a Windows branch in
the file itself; the other branch is the old code, unchanged.

One difference to know: on Windows setting a variable to the empty
text removes it, so a child process sees it as absent and computes
the value again. On POSIX the empty value is inherited.

Left alone on purpose: the sync client and the server guard read and
write secret files and check that only the owner can read them.
Windows has no such permission bits, so that needs a decision about
how a secret file is protected there, not a quick substitution.

Found once the tests built: mensura wrote and read its timestamps
through the 'long' type, which is 32 bits on Windows, so every
timestamp was truncated there. It now uses two small 64-bit helpers
of its own that keep the old parsing rules.

## 2026-12-12 - secret files (step 8)

New module secretum, see lib/secretum.worklog.md. The sync client
and the server guard use it and compile on Windows.

## 2026-12-12 - setenv for tests, four more secret files (step 9)

Forty-four test files set environment variables with setenv, which
Windows lacks. The mapping onto the Windows call lived in a header
private to the test framework; it moved into credo.h so every test
gets it. All calls in the house pass "overwrite", which is the only
behaviour the Windows call has.

The other four secret-file copies moved onto secretum, see
lib/secretum.worklog.md.

The prose ceiling went from 29 to 30 percent with Fran's word; the
port worklogs had it exactly at the limit.

Found once the tests built: the database layer hands its file paths
to the read ledger as the database library gives them, which on
Windows is with backslashes, so the ledger held two forms of the
same path. The ledger now turns them to forward slashes on Windows
before it writes a line.

## 2026-12-12 - step 10: child processes on Windows

New lib/processus_windows.c; the library's test now starts itself as
its child, so it needs no shell and is the same on every system.
Details and the list of differences are in
lib/processus_windows.worklog.md. Before this step 30 Windows tests
failed to link on the three process functions.

Windows root tests after the step: 411 green, 18 failing, 139 not
built (before: 403 / 10 / 155). The eight new failures are tests that
link for the first time and then need something this machine lacks or
show a gap of their own; none is in the process library:
- probatio_fiducia, _der, _diffisa start a shell script that makes
  certificates;
- probatio_natura_canones, _glossae, _quaesitor need house programs
  under bin/ that are not built on Windows;
- probatio_git: a path in a work tree's ".git" file comes back in a
  form the test does not expect (not looked into);
- probatio_silex: files come back with "\r\n" line ends, then a
  crash (not looked into).

Two traps met in the test on the Mac. The child's environment cannot
be compared as a whole list: macOS adds variables of its own to a
child, so the mode prints named variables and says which are absent.
And the static checker rejects a section that reaches a writable
file-level array; the two path buffers live inside the set-up
function and sections see them through pointers to constant text.

## 2026-12-12 - probatio_silex and probatio_git on Windows

Both looked like one bug each; they were five.

silex: (1) text-mode opens in filum wrote "\r\n" (see
lib/filum.worklog.md); (2) the test cleaned its work area with
`/bin/rm -rf`, so a second run found the old area - it now calls
`filum_arborem_delere`, which gained a Windows arm. The crash at the
end (0xC0000005) was a consequence of the earlier failures, not a
separate fault: it is gone with them.

git: (3) credo built test areas from TEMP, which has backslashes. The
path library only knows "/", took "C:\Users\..." for a relative path,
joined it to the working directory, and `git_aperire` then climbed to
the real repository - the test was reading this checkout's index
(14724 entries where it expected 2). credo now turns the separators
to "/" on Windows, as `via_directorium_currens` already does. (4) With
a proper "C:/..." path, creating parents failed on the "C:" segment
(filum, above). (5) The large-pack and index failures were the same
wrong repository.

Still true: `via` does not accept backslash paths. Anything that takes
a path from the environment or a Windows API has to convert at the
boundary.

## 2026-12-12 - fabrica builds on Ubuntu

`bin/fabrica` had never been built off the Mac. On Ubuntu every source
compiled at the first try; three things in the build path stopped it,
all in aedilis (see tools/aedilis.worklog.md): the default platform
variant was the Mac's, the link lacked `-lm`, and install scripts ran
the generated bash script with `sh` (dash). With those fixed
`./tools/fabrica_struere.sh` runs unmodified and `fabrica iudicare`
judges the binary fresh. The gates fabrica runs are the next layer and
are untried there.

## 2026-12-12 - compilator on Ubuntu; what fabrica sees there

`./tools/compilator_struere.sh` runs unmodified on Ubuntu. With it,
`fabrica iudicare` judges the whole tree: 1 fresh, 16 stale, 73
unknown, 120 skipped by the quick mode. `fabrica sanare -siccum` lists
77 actions to run. The causes, by kind:

- Tools not built there yet: `bin/capsula_generare` (8 actions),
  `bin/canon_coquere`, and about twenty tools with no manifest.
- `/opt/homebrew/bin/python3` named as an input by five actions. That
  path is the Mac's.
- The three amalgams (silva, officina, tessera) have no closure
  directory yet.
- Ten embedded-data generators (`tools/*_infigere.sh`) gave a different
  file. BSD `od -An` ends with an empty line, GNU `od` does not, and
  the awk after it turned that line into three spaces. The awk now
  skips empty lines and prints that last line itself, so both give the
  bytes that are committed. Checked on the Mac: all ten regenerate to
  no diff.
- Eleven generated source lists (`*_fontes_generata.sh`) differ, and
  this one is structural: the committed lists name the Mac's variant
  files (`fenestra_tempus_macos`), and on Linux the generator now
  lists the POSIX ones. A committed, generated, per-platform list can
  be fresh on one system only. Open question for Fran.

## 2026-12-12 - tool inputs by host (python on Ubuntu)

Five actions declare python as an input by its Mac path
(`/opt/homebrew/bin/python3`), so fabrica on Ubuntu could not seal
them. An `<ingressus>` may now carry an attribute named after the host
(`linux="/usr/bin/python3"`) that replaces `via` there, the same idea
as `<variantes>` in aedilis.stml. Without it nothing changes, so the
Mac seals what it sealed before. Read in `fabrica_declarationes.c`
through `aedilis_hospes()`.

Two more things stood between Ubuntu and the BearSSL amalgam:
`tools/bearssl_amalgamare.sh` ran the Mac path directly (it now falls
back to `python3` from PATH), and the generator's clang call uses
`-std=c99`, under which glibc hides `getentropy`; on Linux only it adds
`-D_DEFAULT_SOURCE`.

Checked on Ubuntu (python 3.12.3): the HTML entity table, the colour
profile tables and both BearSSL amalgam files regenerate byte for byte
equal to the committed ones. Not checked: the toml and xml reference
outputs live under build/ and are not committed, so there is nothing
to compare them with; `xmllint` is not installed in WSL.

## 2026-12-12 - the hooks no longer need jq

The post-edit hooks read their input and wrote their answers through
`jq`, which only the Mac has. A small house tool, `bin/json`, now does
both jobs (read the text at a path; build an object from key=value
arguments), and the nine hook scripts call it. Details and decisions
are in `tools/json.worklog.md`.

On Ubuntu `tools/json_struere.sh` builds the tool unchanged and the
generated-file guard hook answers there. The other hooks still wait
for the house programs they call. On Windows only the tool's test
runs so far.

## 2026-12-12 - house tools on Ubuntu: 18 of 26 build scripts pass

Ran every `tools/*_struere.sh` on Ubuntu (clang 18). Passing with no
change: aedilis, fabrica, compilator, json, auditio, canon, graphis,
imago_photographica, mensor, mundus, natura, negotia, neumae,
plastica, praeco, scaena, statuae.

Four failed on the BearSSL amalgam (arca, manus, mensor_ui, norma).
Upstream, each source that uses x86 intrinsics defines
BR_ENABLE_INTRINSICS before including inner.h. In the amalgam inner.h
is read once, first, so its x86 part was left out and the file did
not compile on x86 unless the caller passed the define by hand (my
Linux and Windows runners did; aedilis does not). The generator now
writes the define at the top, guarded by #ifndef. On arm64 that part
of inner.h is empty, so the Mac object should not change. After it
arca, manus and norma build.

Still failing, by cause:
- windowing: mensor_ui, terminale (no Linux fenestra backend).
- Mac only: clonare (clonatio has only a Mac variant).
- need the root runner first: briar, briar_spectator, silex, stml
  take objects from build/ and bin/capsula_generare, which
  `./compile_tests.sh` makes. That runner names clang, the Mac
  frameworks, -ObjC and sysctl directly, so it has never run on Linux.

## 2026-12-12 - suite scripts no longer need perl or bc for timing

A house tool, `bin/horologium`, reads the clock and does the interval
arithmetic that `perl -MTime::HiRes` and `bc` did in the suite
scripts. Details and decisions are in `tools/horologium.worklog.md`.
`bc` was the one of the two missing on Windows.

Found by the fabrica smoke test while checking this: two schema files
had not followed earlier changes on this branch. `aedificatio.canon`
did not know the per-host path on tool inputs (`linux=`, from the
python change), so smoke check XXXII has failed on main since then;
`aedilis.canon` did not know the per-host `variantes` attributes or
the `hospes` link rule. Both now do. `aedilis.canon` still rejects an
older `oracula` element in `aedilis.stml`; that mismatch was there
before this branch and nothing gates that file.

## 2026-12-12 - compile_tests.sh runs on Ubuntu

The root runner named the Mac directly: the four frameworks on every
link, `-ObjC`, `-Wl,-all_load`, `stat -f`, `sysctl`. New
`tools/hospes.sh` (sourced) holds those per host; on the Mac the
values are word for word what stood inline. `HOSPES_MATHEMATICA` is a
separate value (`-lm` off the Mac, empty on it) for links that never
named the frameworks; `gesta/tabulariumd.sh` uses it, since sqlite's
FTS5 calls `log`.

Off the Mac the runner skips BY NAME, with a yellow line each: the
committed-amalgam check (the amalgams are Mac builds), the JS syntax
and JS logic checks and the QR round trip (they call Apple tools),
and the GUI app builds. The whole-library link there reports and does
not judge: 60 unresolved references on Linux, all from libraries that
call the windowing layer, which has no backend there. Helper tools
(`generare`, `capsula_generare`) link through the archive off the
Mac for the same reason; on the Mac they link every object as before.

One change that also reaches the Mac: `xargs -P N -n 1 -I{}` lost its
`-n 1`. GNU xargs warns that the two exclude each other; with `-I`
each line is one call on both.

Ubuntu, full run through the house runner (clang 18): 516 passed, 14
failed, 22 not built; after the daemon fix three of the 14 pass. My
own Linux runner (gcc 13) stays at 487 / 9 / 74 - the difference is
mostly the 38 test files with gcc-only warnings. The remaining
eleven failures: four float digests (auris, tibia, dithering velox,
glyphae ductae); go absent (apns_vivum, http2_nexus); git (detached
checkout); speculum_fontium (asserts a `.m` source); tls_vectura,
secretum_mittere and vicus_quies not looked at. Not built: 19 need
the windowing layer or a Mac-only module, two test files call
`setenv` under strict C89, one reads `st_mtimespec`.

`tools/stml_struere.sh` now builds on Ubuntu (it needed
`bin/capsula_generare`). Still failing there: `silex` (links every
object in build/, so the windowing references stop it, and names the
frameworks itself), `briar` and `briar_spectator` (want
`briar/compile_probationes.sh` run first; not tried).

## 2026-12-12 - briar suite and bin/briar on Ubuntu

`briar/compile_probationes.sh` and `tools/briar_struere.sh` run on
Ubuntu: suite 20/20, `bin/briar -versio` answers. Three causes:

- The suite's hand-written `RADIX_FONTES` names two Mac variants
  (`memoria_processus_macos`, `fenestra_tempus_macos`). Off the Mac
  the `_macos` suffix becomes `_posix`; what the POSIX variants pull
  in besides (filum) was already in the list. This is the hand-list
  problem again: `oratio`, `tessera`, `ludus_tessera` and `officina`
  stop on Ubuntu at the same two files (officina also at
  `memoria_exsecutabilis_macos`). Not fixed here.
- `tools/nexus_probationis.sh` (the link helper five suites share)
  links with `$HOSPES_MATHEMATICA`, and its signature uses
  `hospes_status`. It used `stat -f`, BSD only: on Linux that failed
  silently, the signature was the flags alone, and a stale test
  binary would have been taken for fresh.
- `tools/briar_struere.sh` adds `$HOSPES_MATHEMATICA` to its link.

`silex` and `briar_spectator` are windowed programs themselves
(`tools/silex.c` calls `fenestra_creare` and `vitrea_creare`), so
they wait for a Linux windowing backend; a change to the silex script
was tried and reverted.

Other suites on Ubuntu, first try: gesta 7/7, silva 57/57; crusta
20/20 tests but its fixture comparison step reports a difference
(not looked at).

## 2026-12-12 - seven of eight subsystem suites run on Ubuntu

`oratio`, `tessera` and `ludus_tessera` got the same treatment as
`briar`: source `tools/hospes.sh`, the `_macos` suffix in the
hand-written `RADIX_FONTES` becomes `_posix` off the Mac, `stat -f`
goes through `hospes_inodi`. `ludus_tessera` links its tests itself
and adds `$HOSPES_MATHEMATICA`; its core count goes through
`hospes_nuclei`.

`crusta`'s fixture step failed for one reason: it filters `git
archive` output with `tar --include`, a bsdtar option. GNU tar wants
`--wildcards`; the script asks `tar --version` which it has.

Ubuntu (clang 18): crusta 20/20 with the fixture step, oratio 19/19,
tessera 15/15, ludus_tessera 8/8, briar 20/20, gesta 7/7, silva
57/57.

`officina` does not run there and was left alone. Two real causes:
`memoria_exsecutabilis` exists only as a Mac variant (the native
backend's executable memory), and the suite compiles the committed
`tessera` amalgam, which is a Mac build (signal and terminal calls
without the POSIX feature macro).

## 2026-12-14 - main merged in (8eea45be5); float digests now agree

GitHub's main had taken the quinta line (34 commits; it had already
merged this branch up to f361c2f76). Merged into porta-windows with
no conflicts and verified on three machines.

The merge brought `-ffp-contract=off` into the house flags
(tools/vexilla.sh) and re-pinned the float digests. Result: the four
float-digest tests that were red off the Mac (auris, tibia,
dithering_exemplaria_velox, glyphae_ductae) pass on Ubuntu AND on
Windows. That closes the open question about per-platform digests:
the cause was fused multiply-add on arm64, not the platforms.

Numbers after the merge: Mac root 551/552 (fiducia_der), all eight
suites green (officina 20/20). Ubuntu through the house runner 523 /
7 / 22 (was 516 / 14 / 22); the seven: apns_vivum and http2_nexus
(go absent), git (detached checkout), speculum_fontium (asserts a
.m source), tls_vectura, secretum_mittere, vicus_quies (not looked
at). Windows sweep 490/514 holds, tests 419 / 12 / 139 (was 415 /
16 / 139).

One Ubuntu regression from the merge: the silva suite, which is a
fabrica gate (`bin/fabrica probare probationes_silva`) and passed
57/57 there before, now stops at 16/57. Fabrica heals the gate's
prerequisites first, `clonare` is now among them, and `clonare`
cannot link on Linux: `clonatio` has only a Mac variant
(clonefile). After the first failed prerequisite fabrica starts
nothing new, so 41 tests are skipped, not failed.

## 2026-12-14 - clonatio on Linux (lib/clonatio_posix.c)

The Linux variant of `clonatio_facere` copies the tree item by item.
Each regular file first tries `ioctl(FICLONE)` (a real copy-on-write
clone on btrfs and reflink xfs) and falls back to copying bytes;
ext4, which WSL uses, always takes the fallback. Mode and times are
kept, owner is not. Symlinks inside the tree stay symlinks; a
symlink given as the source itself is followed, as on the Mac.

Where it differs from clonefile, on purpose:
- not atomic: on a failure the partial destination is removed
  (`filum_arborem_delere`) and the first errno is returned;
- it copies across filesystems, so EXDEV never comes back;
- a fifo, socket or device in the tree gives ENOTSUP;
- a destination INSIDE the source is skipped by device and inode,
  otherwise the copy would descend into itself.

Channel: directories and modes go through filum
(`filum_directorium_creare_cum_modo`, `filum_modum_ponere`). The
reads (stat, lstat, opendir, open) and three writes (the new file,
symlink, utimensat) are raw with a per-site `<tolera>`: a clone
moves a tree, it does not read it, and the photograph must not
become an input in fabrica's ledger. The file compiles to an empty
stub under `_WIN32`, like secretum_posix.c.

Examen first said REICE: its lexicon lacked ENAMETOOLONG, ENOTSUP,
AT_SYMLINK_NOFOLLOW, readlink and utimensat. Added to
silva/fontes/systema_posix.h with value assertions in
officina/auspex_posix.sh (certified on the mini) and four glossary
lines; see silva/fontes/systema_posix.worklog.md.

Result on Ubuntu: `bin/clonare` builds, `probatio_clonatio` passes,
and the silva gate goes from 16/57 back to 52/57. The last five
are still skipped, by ONE prerequisite: `terminale`, a windowed
program in the `installata` composite, cannot link without a
windowing backend. `pecunia_monetae` and the amalgam lists are only
"not started after the first failure", they did not fail.

## 2026-12-14 - fabrica: actions that belong to one host; silva gate 57/57 on Ubuntu

Why the silva gate stopped at 52/57: two tests
(exemplaria_inutilia, exemplaria_obsoleta) walk the whole tree, so
fabrica makes every producer of every file they enumerate a
prerequisite. That pulled in, one behind the other:

1. The windowed tools (terminale, mensor_ui, silex,
   briar_spectator and three install steps). New in fabrica: an
   action may carry `hospes="macos"` (space-separated host names).
   On another host lib/fabrica_declarationes.c does not load it,
   and a praecondicio, post or composite part that names it goes
   quiet. The titles are kept in a small process-wide table,
   because subsystem files name each other's actions.
2. The tessera amalgam did not compile on glibc (`struct
   sigaction` incomplete): the amalgam hoists system headers to
   the top and the feature macro arrived 5000 lines later. The
   tessera and officina amalgamators now emit `_DEFAULT_SOURCE`
   first, as silva's already did.
3. The officina amalgam: a Darwin arm64 fault-context read in
   officina_effugium.c (now guarded; elsewhere the signal passes
   to the previous handler), no executable-memory variant (new
   lib/memoria_exsecutabilis_posix.c: mmap sealed, mprotect to
   write, mprotect back to execute, cache flush), and `-lm` in
   officina/amalgamare.sh.
4. With all that the officina amalgam compiles and links on
   Ubuntu, but its host check says INFIDELIS nine times (regio
   generare, machinula creare, conexio...). The interpreter does
   not come up on Linux x86-64. NOT diagnosed. Fran: "yes, we can
   mark them as mac only for now" - fontes_officina,
   excludenda_officina, amalgama_officina carry `hospes="macos"`.
   Path back: port machinula, remove the three marks.

Also: `machinula_nativum_compilare` refuses on a host that is not
arm64 ("hospes non arm64"), since the backend emits arm64 only.
probatio_memoria_exsecutabilis executed hand-written arm64 words;
it now carries x86-64 words too (mov eax, imm32; ret), so the POSIX
variant is really exercised on this PC: write, seal, call, rewrite,
chosen address and the three fork cases all pass on Ubuntu.

Known and left: on Ubuntu a gate run still regenerates
tessera/amalgama/tessera.c from Linux variants in the working tree
(committed amalgams are Mac builds).

## 2026-12-14 - the three uninvestigated Ubuntu failures

None was a bug in ported library code; each was a Mac assumption.

- `probatio_secretum_mittere`: tools/secretum_mittere.sh read the
  key file's mode with `stat -f %Lp ... || stat -c %a`. GNU `stat
  -f` means "file SYSTEM status": it prints a block of text AND
  fails, so the fallback's answer was appended to garbage and the
  mode check refused a 0600 key. GNU form first now; BSD `stat -c`
  fails with no output. (Same trap as tools/nexus_probationis.sh.)
- `probatio_tls_vectura`: the "meminit" section connects with an
  explicit non-default transport and asked for SecureTransport,
  which exists only on the Mac. Off the Mac it asks for BearSSL.
- `probatio_vicus_quies`: the test sets PATH to its fake-tmux
  directory only and types `sleep 1` into a login `/bin/sh`. On
  macOS /etc/profile runs path_helper, which rebuilds PATH; on
  Ubuntu nothing does, so the shell said "sleep: not found" and the
  foreground group never changed. Found by printing what the pty
  read. The test types `/bin/sleep 1` now. `tcgetpgrp` on the pty
  master works on Linux as on the Mac (probed separately).

## 2026-12-14 - all 67 commit gates run on Ubuntu, first time

Each gate's command from silva.PORTAE, one after another, at
c1dec68b0 (WSL Ubuntu 24.04, clang 18). 30 exit 0, 37 do not. No
gate left the tree dirty. Logs were in
build/porta_linux_wsl/portae/ (not committed). By cause:

OFFICINA / INTERPRETER (another branch works on this - do not fix
here): `officina` (its runner's hand list names
memoria_exsecutabilis_macos), `cursor` and `census-nativus` (link
lacks -lm: log, log10, atan2), `amalgamata` (the COMMITTED
officina.c is a Mac build: libkern/OSCacheControl.h), `generata`
(three officina files "GENERATUM sine iudicio" - a CONSEQUENCE of
the three hospes="macos" marks of 9f390c9fb: the files carry the
GENERATUM line but no action declares them on Linux).

BSD `stat -f` / `sed -i ''` / mktemp in gate scripts: `compilator`,
`vexilla`, `nexus-instrumentorum`, `excubitor` (probably), `aedilis`
(one check), `ios-struere`.

Hand lists naming Mac variants (memoria_processus_macos,
fenestra_macos): `unci`, `credo`, `unitas-percursus`, `villa`,
`instrumenta` (16 of 178), `aedilis` (structure of windowed tests).

Tool or program not on the machine: `xml` (xmllint; 0/12 only for
that), `mensor-suitae` (sqlite3), `pythonica` (zsh),
`pythonica-arboris` (macOS `sample`), `android-struere` (NDK),
`briar-fumus` (bin/fasciculum_instrumentum not built),
`silex-semen` (bin/silex, windowed), `frigida`, `annales` (ledger
not set up), `aequivalentia` (no baseline).

glibc strictness: `bearssl` (getentropy undeclared in the vendored
sysrng.c), `oraculum-silvae` (snprintf in an OLD pinned silva
amalgam).

Real differences worth a look, not diagnosed: `toml` 9/13 (corpus
sections find 0 files judged), `html` 13/14 (a test EXPECTS a
segfault at 50 000 nesting; Linux's stack survives it),
`examen-corpus` (bis-probare did not run; 78 exclusion lines
differ), `diagnostica` (47 checks, examen exits 2),
`fabrica-fumus` and `-vivus` (XLVII a query runs without an index;
LXIII a fixture calls a function glibc does not declare),
`mensor-cursus` (1: pid liveness), `scribe` (1: stdin).

`radix`: 528 pass, 24 "fail" of which about 20 are windowed tests
that do not compile; the rest are the known four (apns_vivum,
http2_nexus need Go; git; speculum_fontium).

## 2026-12-14 - gate scripts off BSD-only commands and Mac variants

Seven gates go green on Ubuntu: unci, compilator, diagnostica,
vexilla, excubitor, credo, unitas-percursus.

- tools/hospes.sh gains `hospes_tempus` (mtime of one file) and
  `HOSPES_VARIANS` ("macos" or "posix": the suffix a hand list
  puts on a library variant file).
- `stat -f` -> hospes helpers: compilator_fumus, vexilla_fumus,
  instrumenta_nexus_fumus, silva/unitas_probare. excubitor.sh
  detects the stat form itself (its smoke test copies it alone
  into a temp directory, so it cannot source hospes.sh).
- `sed -i ''` -> write to a new file and mv: vexilla_fumus,
  aedilis_porta. vexilla_fumus also relied on `\n` in a sed
  replacement, which BSD sed does not expand (it wrote a letter n
  and the check passed anyway); the flag now goes on the same line.
- tools/diagnostica.sh and tools/credo_fumus.sh named
  memoria_processus_macos. This one line was the whole of the
  `unci` and `diagnostica` failures (47 checks). The POSIX variant
  reads /proc through filum, so credo_fumus adds filum.c and
  lectiones.c to its link off the Mac.
- tools/instrumentum_unitas.sh (the unit build behind percursus):
  `md5` -> md5sum off BSD; `-Wl,-dead_strip` -> -ffunction-sections
  -Wl,--gc-sections with the GNU linker; `nm -U` -> `nm
  --defined-only`; the leading underscore is stripped from symbol
  names only on Mach-O (on ELF it would have turned `_recusare`
  into `recusare`); `xcrun llvm-profdata` -> llvm-profdata from
  PATH, with or without a version suffix. unitas_probare reads
  the text size with `size -A` on ELF.

Left: nexus-instrumentorum still fails for fusor, cursor,
interpretare (officina tools; the interpreter branch). aedilis
gate's `sed -i` is fixed but its 37 windowed "structura" failures
remain. ios-struere is Mac-only by nature. villa and instrumenta
need windowing.

## 2026-12-14 - merge of main f6d923be3 (aerarium from quarta)

No conflicts. Three new vault files do not compile under MSVC
(POSIX headers: lib/aerarium.c unistd.h; aerarium_instrumentum.c
and r2_instrumentum.c sys/resource.h) - pinned in
tools/windows/exspectata_msvc.txt, sweep 493/520 holds. Windows
tests 419 / 12 / 142 (three more not built, the new vault tests).
Mac: root 554 of 555 (probatio_fiducia_der, known), eight suites
green, amalgams verified, generated files clean. Ubuntu: root 531
pass, the same 24 as before (20 windowed, 4 known); crusta, oratio,
tessera, ludus_tessera green. The Ubuntu gcc sweep was not rerun.

## 2026-12-14 - the eight undiagnosed Ubuntu gates

- `scribe`: silva/scribe.sh compared inodes with `stat -f %i
  /dev/fd/0`. On Linux /dev/fd/0 is a symlink, so the GNU form
  needs -L. GNU first, BSD second. Fixed.
- `bearssl`: the gate compiles the vendored amalgam with -std=c99,
  under which glibc hides getentropy. -D_DEFAULT_SOURCE on the
  gate's three compile lines. Fixed.
- `fabrica-fumus` LXIII: two fixtures call usleep under -std=c89;
  same macro at their top. Fixed. XLVII (and the same check in
  -vivus) needs the `sqlite3` command, which is not installed in
  WSL: environment, not code.
- `mensor-cursus` XVI: passes when run alone. It leans on a two
  second allowance for a process's age and failed once under the
  load of 67 gates in a row. Flake, not ported code.
- `diagnostica`: fixed in f39276b30 (the Mac variant name).
- `examen-corpus`: the unit-build fix cleared most of it (the
  double-check step now runs: 400 comparisons, 0 differences). TWO
  files remain: briar/probationes/fixa/amalgama/fabrica/lib/
  alpha.c and beta.c are REICE on the Mac (pinned in
  exclusiones.txt) and ACCIPE on Ubuntu. The tree has two
  `alpha.h` (that fixture's own and probationes/fixa/aedilis/
  include/alpha.h) and two `postulata_posix.h`. On the Mac examen
  picks a header under which b32 is unknown; on Ubuntu it picks
  one that works. So the header examen resolves for a quoted
  include appears to depend on directory enumeration order. NOT
  confirmed in the code, NOT fixed: a silva question.
- `toml` 9/13: by design. toml/probationes/fixa/
  silvestria.manifestum lists 1795 live files on Fran's Macs
  (Homebrew, cargo); the tests assert that more than zero exist.
  On Ubuntu none do.
- `html` 13/14: probatio_html_totalitas pins a known crash
  (CREDO_RUIT_CUM SEGV at 50 000 nesting levels). Linux does not
  crash there.

Same day, decided by Fran ("i think those approaches to toml/html
make sense"): the toml tests demand "more than zero" wild files
only on macOS (TOML_CORPUS_SILVESTRIA_POSCUNTUR in
toml/probationes/toml_corpus_ambulare.h; every other assertion on
the wild corpus stays everywhere), and probatio_html_totalitas
asserts its pinned SIGSEGV only on macOS. toml 13/13 and html
14/14 on Ubuntu.

## 2026-12-15 - zsh is no longer needed

One place ran it: `_vexilla()` in pythonica/silva.py, to split the
house flags into lines. It now uses bash. VEXILLA_C89 is a bash
ARRAY, so it must be "${VEXILLA_C89[@]}"; a bare $VEXILLA_C89 would
give the first flag alone and the checks would silently run weak.

The shell started when $SHELL is unset is now
TERMINALE_CONCHA_ORDINARIA (include/terminale.h): /bin/zsh on macOS
as before, /bin/sh elsewhere. Used in terminale.c and twice in
vicus_applicatio.c.

Behind it the same gate stopped at `cp -c`, the fallback used when
bin/clonare is missing. GNU cp has no -c, so off macOS it is now
`cp --reflink=auto -p` (_CP_CLONANS in pythonica/silva.py).

The `pythonica` gate now runs to its end on Ubuntu with one failure,
"mensurae silva: tituli praefixo exuti". It reads this machine's
timing history and finds no `silva.` sessions. The mini's test
checkout fails the same check with and without this change.

## 2026-12-15 - bin/json and bin/horologium became bin/ferramenta

See tools/ferramenta.worklog.md. After pulling, build it once with
./tools/ferramenta_struere.sh; until then the hooks are quiet (the
session hook says so) and suites time in whole seconds. The old
bin/json and bin/horologium can be deleted.

## 2026-12-16 - all 67 commit gates on Ubuntu again (48 green), small fixes

With sqlite3 and xmllint installed: 48 of 67 green (30 the first time),
no gate went from green to red. The run used a detached checkout, which
probatio_git cannot accept: run the gates on a branch.

Fixed here:
- probatio_scrinium, probatio_iter_directoria: postulata_posix.h first;
  st_mtim on Linux, as lib/iter_directoria.c already does.
- oraculum-silvae: the pinned silva.c cannot be edited, so it is compiled
  with -D_DEFAULT_SOURCE; GNU `nm -u` prints "U name", so the isolation
  check takes the last field; `stderr` and `bcmp` (clang's memcmp == 0)
  count as libc. Now sane on Linux: 1149 files, 0 differences.
- pythonica: the check on `silva.` timings read the machine's own
  history. The silva suite has written no such session since it became a
  gradus, so only a machine with old history could pass. The test now
  builds its own small database, and also covers filtered sessions and a
  missing file, which it did not before.
- pythonica-arboris: the `sample` step (Apple's profiler) is skipped by
  name when the command is absent.
- ios-struere: refuses (exit 2) off macOS instead of failing at mktemp.
- compile_tools.sh, gesta/frigida.sh, gesta/tabularium.sh: linked without
  -lm or with -framework. They now use tools/hospes.sh; compile_tools.sh
  links through an archive off macOS, because linking every object asks
  for window functions that have no body there. That turns annales green.

Left:
- examen-corpus: confirmed now. Two FIXTURE headers of the same name
  (alpha.h) have the same grade in silva_includendum_praebere, so the
  filesystem's listing order decides (silva_expandere.worklog,
  2026-12-09). A fix belongs in silva's core.
- radix, aedilis, villa, instrumenta: windowing (about 25 functions of
  fenestra and vitrea). apns_vivum and http2_nexus need `go`.
- officina, cursor, census-nativus, nexus-instrumentorum: the branch
  working on officina.
- silex-semen, briar-fumus, ios-struere, android-struere: Mac or phone
  toolchains; they refuse with a reason. aequivalentia needs a baseline,
  frigida a live ledger.

## 2026-12-16 - more tests on Windows; three library bugs found

Full run before: 433 green, 12 failing, 142 not built (of 587). Of the
not-built ones, 22 only needed small things, now done the house way:

- clock and sleep: fenestra_tempus_ms / fenestra_dormire instead of
  private gettimeofday, usleep and nanosleep copies. Where the calendar
  date is meant (communio's incepta_ms), fenestra_tempus_parietis_ms.
- a guarded memory region (reading one byte past the end crashes): five
  tests carried the same mmap/munmap copy. Now a library,
  memoria_custodita, posix and windows. It forbids the page with
  mprotect instead of unmapping it, because an unmapped page can be
  taken by the next mmap and the guard disappears silently.
- temporary names: moneta_nanoid_plagulae instead of getpid.
- probatio_mcp_servus: files in the test area instead of pipes.

Library bugs this turned up:

1. filum_movere failed when the target existed (filum.worklog).
2. diurna and communio_cliens cut 64-bit times to 32 bits
   (diurna.worklog). The class: `%ld` with a (longus) cast, or strtol,
   on a 64-bit value. The other lib/ uses were read: small counts,
   seconds (fine until 2038), file offsets (fine under 2 GB), and the
   s64 limits in norma_stml / norma_ad_c, which are still wrong on
   Windows for values over 32 bits.
3. Not Windows: probatio_credo reported failure in its child with
   _exit(1), but credo counts any normal exit as a pass, so the check
   could not fail anywhere. Now abort().

Windows facts met on the way:

- connecting to a closed local port takes about 2 s before it is
  refused (the system retries), against an instant refusal on the
  others. probatio_hospitium_dilatum and probatio_communio had shorter
  limits.
- probatio_imago_photographica takes about 6 minutes here by itself (3 on
  the Mac) and exceeded its own 10-minute "stuck" limit when the machine
  was busy. Both that limit and the runner's are now 30 minutes.

Of the 22, still failing on Windows, each for a reason of its own:
- credo, credo_volumina: they use the bare child-process form, which
  credo does not support on Windows outside a suite.
- colloquia_visus: its stand-in program is a shell script, which
  Windows cannot start directly.
- horreum: it refuses key files that others can read, judged by mode
  0600, which Windows does not have. What to check there instead is a
  design question (access lists); arca_anulus and aerarium share it.

Full run after: 453 green, 16 failing, 120 not built (of 589). Nothing
that was green before fails now. Of the 16: the four above; the photo
test (the limit just described; green by itself); and eleven that were
failing before, because they need programs not built or not present here
(openssl, tabulariumd, the natura tools, a shell) or file permission
bits.

## 2026-12-17 - merge of main 58d272530, checked; one fault of mine

The merge (4f4543549) brought documentation only. The silva suite, which
had not been run for 6dd8ef589, then showed two failures with one cause:
lib/status_lector_windows.c included latina.h only inside `#ifdef
_WIN32`, so outside Windows silva met a library file that is not Latin
(probatio_silva_arbor_plagula, probatio_silva_canon_corpus). The house
includes now sit outside the Windows part, as in
lib/moderamen_fons_windows.c. A new *_windows.c should start that way.

Checked after the merge and this fix: Mac root 571 of 571, oratio,
gesta, officina green, silva 55 of 57 and the two green after the fix;
Ubuntu root 550 of 571 (18 windowed, 2 need Go, speculum_fontium wants a
.m file - all known); Windows 454 green, 15 failing, 120 not built,
nothing newly failing (the photo test passes with its longer limit).

## 2026-12-17 - step 1 of the window plan: a window on Windows

lib/fenestra_windows.c (details in its worklog) and the pure
lib/windows_nuntii.c; claves_codex_ex_windows in claves_physicae.c.

- tools/windows/probationes.sh also reads tools/windows/probationes/
  (tests for Windows alone) and skips tests marked facultas="fenestra",
  which wait for a person: once the window links, each would hang until
  its time limit. 14 are skipped, and counted on screen.
- A test there includes systema_windows.h by relative path: lib/ is not
  on the include path.
- A new name in claves_physicae.h makes tessera's exclusion list stale:
  ./tools/amalgama_excludenda_generare.sh tessera, then
  ./tessera/amalgamare.sh, on the Mac.

Checked: Mac root 572 of 572, officina, tessera, saltuarius and the two
silva suites that judge lib/ green, VECTIS TENET, generated files
current, lint NOVA 0. Ubuntu root 550 of 572: 18 windowed, 3 known, and
probatio_git because the checkout was detached (green on a branch).
Windows full run: 465 green, 14 failing, 98 not built of 577 (before:
454 / 15 / 120 of 589; 14 demos now skipped, 2 tests new). Newly green
thanks to the window: communio_applicatio, fenestra_spatium,
ludus_fenestra, ludus_imago, testa and five of pictor (ten). Nothing
that was green fails. probatio_fenestra_windows failed to build in that
run (the include above) and is green since. The compile sweep holds (513 of 540).

## 2026-12-17 - demos and the square

tools/windows/instrumentum_struere.sh takes `probatio_X` as well as a
tool's name, for the demos a person watches. Eight were opened here and
their own windows captured: delineare, elementa, fenestra, gradientum,
imago, navigator, pagina, tempus all draw as they should. combinado and
dithering need the clipboard.

bin/quadratum is the first game on Windows (lib/quadratum.worklog.md).

## 2026-12-17 - pictor

pictor builds and runs: tools/windows/instrumentum_struere.sh now takes
the name of a program under apps/ too. Drawn in with the mouse, closed,
reopened: the picture is kept. probatio_pictor_montatio builds here now
(it used getcwd). To try pictor without touching real data, pass both
-volumen FILE and -servus http://127.0.0.1:9; without them it uses
pictor.volumen in the working folder and the house server, though it
only connects once signed in.

## 2026-12-17 - $world

bin/ambulator is $world as its own program (lib/ambulator.worklog.md).
tools/mundus_volumen.sh makes a world to walk in from the repository,
on both systems. The five tools it needs (plastica, mundus, scaena,
statuae, graphis) built here unchanged.

## 2026-12-28 - the test runner says how far it is

A full run of `tools/windows/probationes.sh` printed nothing between the
compile step and the summary, so a healthy run of an hour was twice taken
for a hang. It now prints `[N/M] name` for each finished test (the queue
thread's version; it also feeds the queue's warning after 30 silent
minutes). Runs of up to 20 tests stay quiet.

It was also slow for a reason that looked like a hang: for each test it
started `dirname`, `sed` and `basename` once per object file. For
`probatio_vicus_navigator` (265 files) that took 59 s on a busy machine,
with no compiler visible. The paths are now built in the shell itself
(under 1 s); the lists were compared and are the same.
