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
