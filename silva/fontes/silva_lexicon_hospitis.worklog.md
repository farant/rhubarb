# silva_lexicon_hospitis worklog

## 2026-12-15 - born (officina M6 stage 1, task I.3)

The system lexicon (systema_posix.h) is Darwin arm64 shaped. This
module composes it with a per-host supplement (systema_linux.h),
section by section. Design points that are not obvious from the
code:

- **Section titles are not unique** in systema_posix.h (`unistd.h`
  six times; `signal.h`, `errno.h` and the base `semper` twice). A
  section is therefore matched by title AND occurrence number.
- **The lists live in the supplement, not in C.** Every common
  section needs an answer there: text (replaces), `eadem`, `abest`,
  or `nondum`. No answer = error naming the section; an answer with
  no common section = error. A bare mark followed by text is refused
  too ("responsum nudum cum textu"), or the text would be dropped
  silently.
- **Block boundaries.** A block runs from the START of the comment
  that carries the mark to the start of the next such comment. The
  older derivation (silva_lexicon_posix_derivare) takes content from
  the END of that comment; here the mark must travel with its
  section so that the composed text still carries `caput=`/`poscit=`
  and the derivation works on it unchanged (tested).
- **Never write the literal mark opener in prose** inside either
  lexicon file's comments: the scan is over raw text and would take
  it for a section. systema_linux.h's header comment avoids it.
- **Return type is `constans character*`**: with no supplement the
  function returns `commune` itself (same pointer), so the Mac's text
  cannot change by a byte.
- **Amalgam traps.** (1) Static helper names must be unique across
  the whole silva amalgam: `_attributum_invenire` collided with
  silva_annotationes.c ("definitio duplicata"); helpers now carry
  the `_hospitis_` prefix. (2) Consumers of the amalgam see
  `SilvaPiscina`, not `Piscina`: the officina tools pass
  `piscina_silvae_ctx`, praeparator passes `p->piscina`. (3)
  silva/amalgama/silva.h is hand-kept: the three declarations were
  added there in vanilla C. (4) Regenerating silva.c makes
  bin/fabrica stale (it is built from it): run
  `./tools/fabrica_struere.sh` before the silva runner.
- Limit: 128 sections per text (systema_posix.h has 53; the older
  derivation's own limit is 64).

Not routed through this module: silva's own tools (examen,
percursus, haruspex, ambigua, renominare, silva_iudicium.c) still
read systema_posix.h by path and judge against the common text on
every host (Fran agreed 12-15).

Not built: a mark for a section that exists only on the other host.

## 2026-12-15 - M6 I.4 group 1: first Linux answers, and three traps

Group 1 (base types, `sys/time.h`, `time.h`, `sys/stat.h`, first
`unistd.h`, second always-on section) plus `postulata_atomica.h`
now have answers in systema_linux.h; 46 sections are still `nondum`.

- **The interpreter predefines no host macros.** Measured with a probe
  through `./officina/interpretare.sh -fons`: none of `__APPLE__`,
  `__linux__`, `__aarch64__`, `__x86_64__`, `__LP64__` is defined.
  House code picks `st_mtim` vs `st_mtimespec` by `#ifdef __linux__`,
  so the Linux file's first always-on section carries
  `#define __linux__ 1`. On the Mac `__APPLE__` stays undefined in the
  interpreter (branches written `#elif defined(__APPLE__) ... #else`
  take the `#else` there; unchanged, not examined further).
- **A comment after a bare answer is "text".** A mark with
  `eadem`/`abest`/`nondum` followed by a comment before the next mark
  is refused ("responsum nudum cum textu"). Put the remark inside the
  mark's own comment, after the mark.
- **gcc and the atomics section.** The common text declares
  `__atomic_load_n` / `__atomic_store_n` under `#ifndef __clang__`.
  gcc has them as built-ins and refuses the redeclaration, so on
  Linux the certifier's gcc run was red before any group-1 shape was
  looked at. The Linux answer repeats the section with the guard
  widened to `!defined(__clang__) && !defined(__GNUC__)`.
- **Bad plant, worth remembering.** Deleting `int __pad0` from the
  Linux `struct stat` does not turn the certifier red: the compiler
  inserts the same four bytes by alignment. Plants that do bite:
  an extra `int` before `st_uid` (offsets +4), `blksize_t` as `int`,
  `CLOCK_MONOTONIC 6`.
- The certifier's `__linux__ == 1` assertion cannot fail under a real
  Linux compiler (predefined); the silva test's text check is what
  pins the line.
- The plan's six groups do not cover all 53 sections. Mac-only ones
  (kqueue, libproc, JIT pthread call, OSCacheControl, NEON, Android,
  util.h ...) need an answer too; planned as a seventh group unless
  one blocks a compiler earlier.

## 2026-12-22 - the C89 header per host (officina M6 II.2)

`systema_c89.h` now carries section marks (16: eight headers, each a
host part and a common part) and has two supplements,
`systema_c89_linux.h` and `systema_c89_windows.h`, found by
`silva_lexicon_hospitis_via_c89`. Same composer, no change to it.
Two titles per header rely on the occurrence number (first = host
part, second = common part).

Why Linux too: one probe compiled against the real headers on all
three hosts showed that stage 1 left the C89 header at Darwin values
on Linux. Differences on Linux: `fpos_t` (16-byte struct), `jmp_buf`
(200 bytes), `clock_t` signed, `BUFSIZ` 8192, `FILENAME_MAX` 4096,
`FOPEN_MAX` 16, `L_tmpnam` 20, `TMP_MAX` 238328, all six `LC_*`.
On Windows: `size_t`/`ptrdiff_t` are long long kinds, `wchar_t`
unsigned 16-bit, `LONG_*` 32-bit, `time_t` long long, `clock_t` 4
bytes, `fpos_t` long long, `jmp_buf` 256 bytes, `BUFSIZ` 512,
`FILENAME_MAX` and `L_tmpnam` 260, `TMP_MAX` 2147483647, `_IOLBF` 64,
`_IONBF` 4, `RAND_MAX` 32767, `CLOCKS_PER_SEC` 1000, `SIGABRT` 22.
The common text had two errors of its own on the Mac, fixed:
`TMP_MAX` was 25 (real 308915776), `clock_t` was signed (real
unsigned long).

Traps:
- never write the literal section tag in a prose comment of these
  three files: the collector takes any occurrence as a section.
- the header says "never compiled by clang", but the composed text
  DOES compile as plain C under clang, gcc and cl, and
  officina/auspex_c89.sh relies on that.
- `jmp_buf` on Windows wants 16-byte alignment; C89 text cannot ask
  for it, ours is `long long[32]` (size right, alignment 8). Only the
  size is certified. Matters the day native code on Windows hands
  the buffer to the real `setjmp`.
- our `struct tm` and `struct lconv` declare the standard fields only
  (36 and 88 bytes; real 56/96 on Mac and Linux, 36/152 on Windows).
  Offsets of the declared fields are certified, sizes are not.

Who composes: the seven officina loaders (interpretare, cursor,
census_nativus, fusor, praeparator, lexicon tool, the vindex test).
silva's own tools read the common text raw; a Windows-hosted examen
would therefore analyse with Darwin's C89 values (not addressed).

## 2026-12-22 — the Windows supplement to the POSIX text (officina M6 II.6)

**Decision first** (Fran, ledger 01MAGDVN9EKSZS31GRAR435TF2): on
Windows only scripts are interpreted in stage 2, meaning programs
written against the Microsoft C runtime. The house libraries' Windows
bodies are not; declarations for `windows.h` are a later plan (park
01MAGDVRHMG86P2CH8EWDPQ5D6). Measured for that decision: every house
suite runs through credo, whose Windows body calls about 20 Windows
API functions; across lib/ 23 files have Windows branches with about
145 distinct API names. Of our POSIX text the Microsoft runtime has
23 of 149 macros (10 with Darwin's value) and 23 of 122 functions.

**File.** silva/fontes/systema_posix_windows.h. Not named
`systema_windows.h`: lib/systema_windows.h already exists and is the
real Windows headers for the compiler, a different thing.
`silva_lexicon_hospitis_via("windows")` returns it.

**Content.** 53 answers, open count zero:
- own text for 6 sections: the first always-present section (stdint
  types with `long long`, `dev_t` / `ino_t` / `off_t` as the runtime
  has them, `_WIN32` and `_WIN64` defined), `sys/stat.h` (the 48-byte
  `struct stat`, 4-byte `st_size`, 8-byte times), `fcntl.h` (flag
  values), both `errno.h` sections, `stdio.h` (snprintf only);
- `abest` for 47;
- three sections of the host's own: `io.h`, `direct.h`, `process.h`,
  declaring exactly the 12 POSIX names officina's built-in table has
  on Windows, with the runtime's signatures (`read` / `write` take
  `unsigned int` and return `int`; `mkdir` takes no mode; `getcwd`
  takes `int`), plus `_exit`;
- `windows.h` as a host-own section that is absent: named, not
  offered.
The Microsoft runtime has no `S_ISDIR` family and no `mode_t`,
`pid_t`, `ssize_t`; they are not declared.

**Two additions to the composer.**
1. `propria="verum"`: a section only this host has. It is appended
   after all common sections, in the supplement's order. A `propria`
   answer whose title the common text does have is an error
   ("responsum proprium cum sectione communi").
2. The absence mark. When any answer says `abest`, the composed text
   ends with one comment line, `<absentia capita="a.h,b.h,..."/>`,
   listing the titles of the absent sections as written (a title may
   repeat, and may also belong to a live section: the consumer
   subtracts). Without an absent answer nothing is added, so the C89
   compositions and a supplement with no `abest` come out byte for
   byte as before. The LINUX composition gains this line (it has
   absent sections: libproc.h, sys/event.h, util.h, the Android
   ones); it is a comment at the end.
   The old rule test said an absent section leaves no trace at all;
   it now says the section mark is gone and the title stands only in
   the absence mark.

**Trap.** A nude answer (`eadem`, `abest`, `nondum`) may carry no
text up to the next mark's comment, and a banner comment without a
mark counts as text: "responsum nudum cum textu:
sys/system_properties.h (1)". The banner went into the next mark's
own comment.

**Certified** on the Alienware by `cl` 19.52 with
`officina/auspex_posix.sh -textus <composed text>` (new Windows
branch): 49 table rows against the real headers and against our text,
and 13 of our function declarations compiled together with the real
headers (a mismatched redeclaration is a compiler error). A plant
(`O_CREAT` 0x0200, `st_size` as `long long`) went red. `stat` is not
in the third check: the Microsoft header defines it as a static
inline function, so an extern redeclaration is not comparable; its
struct and values are certified, its signature is not. The text is
composed on the Mac and copied over, because officina's tools do not
build on Windows yet.

**Tests.** probatio_silva_lexicon_hospitis: sections "propria" and
"reale windows", and the changed rule assertions; red first against
the old composer (four sections failed).

## 2026-12-26 - M6 2b.2: `windows.h` declared for the core libraries

systema_posix_windows.h: the `windows.h` section is no longer
`abest`. It holds the PART of the header that the Windows bodies of
the core house libraries use (credo.c + credo_windows.h, filum.c,
via.c, iter_directoria.c, lectiones.c, memoria_processus_windows.c):
16 typedefs, 22 constants, 11 structures and two enums, 33 function
declarations. Two more host-own sections: `sys/locking.h` (which also
carries the Microsoft runtime's underscore names: `_open`, `_write`,
`_locking`, `_O_*`, `_S_I*`, 16 functions) and `psapi.h`
(`PROCESS_MEMORY_COUNTERS`, `GetProcessMemoryInfo`).

Not declared, on purpose: `winsock2.h`, `ws2tcpip.h`, `bcrypt.h`.
They have NO section, so they are neither refused as absent nor
answered. lib/systema_windows.h includes them and every core file
includes that header, so marking them absent would refuse the whole
core. A file that uses one of their names gets a baked-in halt
(below) or a trap at the call.

How the list was found. Reading the sources gave a first list.
The lowering does NOT refuse an undeclared constant or a member of
an undeclared structure: it emits a `sistere` instruction that only
fires when reached, so "the file lowers" proves nothing. The new
census `interpretare -sistentia <via>` (worklog beside
interpretare.c) lists those instructions per file and function. On
Windows it named six functions; the missing names were
`_O_NOINHERIT`, `_S_IEXEC`, `EACCES`, and the two uses of a nameless
struct (next paragraph). After that: zero halts in every core file
for the closures of probatio_piscina and probatio_via there.

Nameless struct. Microsoft declares `ULARGE_INTEGER` with a struct
member that has no name, so `x.LowPart` works under `cl`. That is
not C89 and silva does not parse it (`[parsura fracta]` on a
five-line probe). Not taught to silva: our text declares only the
NAMED member `u`, which the real header also has, and the two house
uses now say `x.u.LowPart` (lib/credo.c `_credo_ms_nunc`,
lib/lectiones.c `lectiones_mtempus_ns_windows`). Compiles under `cl`
as before.

Measured, not copied. Sizes, offsets and constant values come from a
program compiled by `cl` 19.52 on the Alienware that prints them
(161 rows); the rows went into officina/auspex_posix.sh as they were
printed. The certifier's Windows branch now has 205 table rows and
63 declarations checked against the real headers; new row kinds `P`
(field of a typedef-named structure) and `E` (an expression that
must be true, for `INVALID_HANDLE_VALUE`).

A weakness found in the certifier, older than this task: under `cl`
in C a redeclaration whose PARAMETER type differs is only warning
C4028, and the script looked for `error C` alone. A plant that
changed `DWORD` to `int` in `WaitForSingleObject` passed. Now
`-we4028 -we4029 -we4030 -we4031`. Five plants on the Alienware, all
red: array length in `WIN32_FIND_DATAA`, a constant value, a
parameter type, a pointer level, a return type. The stage 2
declarations pass under the stricter flags too.

Our machine against `cl`. The certifier compiles OUR text under
`cl`; it does not show that silva lays the same text out the same
way. probatio_officina_forma_hospitis "capita windows" now runs a
program under the Windows form, on every host, that checks sizes and
offsets of five structures and ten constants against the measured
values (exit code 1023).

Consequence: these names (`TRUE`, `FALSE`, `MAX_PATH`, `HANDLE`,
`BOOL`, ...) are visible to every interpreted program on Windows,
because the lexicon is one text read before the program. The 21
programs of the comparison list still match native there. A script
that defines one of them itself was not tried.

Word lint: 64 parts of Windows names entered in the glossary as
tolerated foreign words.


## 2026-12-26 - after the 2b.2 commit: two owed gates were red

Commit 21ea27242 went in with its commit-time gates green, but the gates
deferred to the merge then ran red in two places. Both were mine.

1. `silva` 58/59: `probatio_silva_lexicon_hospitis`, section "reale
   windows", asserted that `windows.h` is named in the `<absentia>` mark
   of the Windows projection. Since 2b.2 it has its own section. The test
   now asserts the section exists and that the mark does NOT name it. I
   had run officina's suite and the root suite before the commit, not
   silva's - a lexicon change owes silva's suite too.
2. `oratio` 18/19: `probatio_oratio_oraculum`. The 64 glossary entries
   for parts of Win32 / Microsoft CRT names (`wait`, `handle`, `memory`,
   `information`, ...) are English words the English thesaurus knows; a
   glossary entry shadows the thesaurus entry. EWT dev primary 785 -> 784,
   test 789 -> 787; coverage unchanged. Cause proven alone: with the
   previous glossary the test gives 785 / 789. The names cannot be changed
   (they are Microsoft's), so the pins were lowered, as for `shut`
   (2026-10-22) and `sos` under Fran's rule of 2026-10-06.

`briar-fumus` reported "signum absens" in the same run and is green when
run alone (cause not found; it reruns with the fix commit's gates).

Lesson: adding glossary words owes `./oratio/compile_probationes.sh
oraculum` before the commit, not only the word lint.
