# OFFICINA M6 Implementation Plan, stage 2 — the interpreter on native Windows

> **State 2026-12-19:** decisions D0-D6 are DECISA (Fran: "i think
> those proposals all make sense"). The tasks below are written and
> wait for Fran's word to start.
>
> **Execution:** inline, one task per turn, each approved by Fran
> (the house rule). Steps use checkbox (`- [ ]`) syntax. A choice
> that a task still has to make is put to Fran with that task's
> header text, before any code.

**Goal:** a house program interpreted on Windows 11 x64
(the Alienware, Microsoft's compiler `cl`) prints what its native
build prints there. No native code generation in this stage:
`machinula_nativum_compilare` refuses on Windows by name, as it does
off arm64 today.

**Why this stage next:** Fran, 2026-12-19: "it might make sense to
focus on stage 3 first. because in theory this might be useful for
'scripting language' type things in the future". The interpreter is
the part an app must carry everywhere; the native backend only adds
speed.

**Order of M6 after this change (D0):**
1. Interpreter on Linux x86-64. DONE (officina-m6-plan-1.md).
2. Interpreter on native Windows. THIS PLAN.
3. x86-64 backend: System V first (Rosetta and WSL2 as hosts), then
   the Microsoft x64 convention. No plan.

**Tech Stack:** C89 + latina.h, credo, the officina pipeline
(silva -> demissio -> medulla -> machinula); `cl` 19.52 from Git
Bash; `bin/aedilis --varians windows`; the port's runner
`tools/windows/probationes.sh`.

**Spec:** project-specs/officina-spec-v2.md (M6 line). Ledger: wish
01M9PD5N91F07GSG7GQFEA04DJ.

## Found before the plan (2026-12-19)

Tree b134b022a. Sources: the port's worklog
(porta_windows.worklog.md), the audit issues (issues/00638, 00642,
00654, 00663, 00683, 00684, 00711), a read of silva and officina,
and two syntax-only compiles on the Alienware.

### What the Windows port already gives

- Root tests on Windows, 2026-12-17: 465 green, 14 failing, 98 not
  built, of 577 (porta_windows.worklog.md, "step 1 of the window
  plan").
- `bin/aedilis.exe` builds and chooses `_windows.c` variants; a root
  test runner exists (`tools/windows/probationes.sh`).
- silva's `examen` links and runs: 493 of 493 verdicts equal to the
  Mac's. The front end is proven under `cl`.
- credo isolates tests without `fork`: the test binary re-runs
  itself as a child (lib/credo.worklog.md, 2026-12-10).
- No record that officina was ever compiled on Windows.

### Measured: officina under `cl` (syntax only)

Checkout `D:\code\rhubarb-quinta` (its own repository; the port
session's checkouts were not touched). 21 sources: officina/fontes
and officina/instrumenta/principalia.

- 15 compile clean, no warnings at /W3.
- 6 stop at a POSIX header. With empty stand-in headers the names
  each one misses are:

| file | missing |
|---|---|
| officina_regio.c | `mmap`, `munmap`, `MAP_*`, `PROT_*` |
| officina_effugium.c | `sigaction`, `sigaltstack`, `sigsetjmp`, `siglongjmp`, `SIGBUS`, `stack_t` |
| officina_machinula.c | `DIR`, `mode_t`, `getcwd`, `gettimeofday`, `mkdir`; the compiler's 100-error limit hides the rest |
| cursor.c | `fork`, `waitpid`, `alarm`, `pid_t`, the `W*` macros |
| interpretare.c | `alarm`, `clock_gettime` |
| vindex.c | `open`, `dup`, `dup2` |

### Read: where `long` is 8 bytes

On 64-bit Windows `long` is 4 bytes and `size_t` is `unsigned long
long`. The assumption sits in few places:

- silva/fontes/silva_c89_semantica.c: the size table
  (`_formam_primitivi_ponere`, :3695); literal typing
  (`_folium_integer_typus`, :18790); constant truncation
  (`_truncare`, :10775, "64 bit - nihil mutandum"); pointer
  subtraction yields `long` (:19400); `sizeof` yields `unsigned
  long` (:19872, :19885). The mixed-sign conversion rule compares
  sizes and follows the table.
- silva/fontes/systema_c89.h: `size_t`, `ptrdiff_t`, `wchar_t`,
  `fpos_t`, `LONG_MIN` / `LONG_MAX` / `ULONG_MAX`. The per-host
  supplement of stage 1 covers systema_posix.h only.
- officina/fontes/officina_demissio.c:304 and
  officina_indicium.c:678: `long` mapped to a 64-bit slot whatever
  size silva reports.
- Built-in glue in officina_machinula.c is host C with the host's
  own `long` (`strtol`, `ftell`, `%ld`): right on any host. The
  comment at :1773 takes `time_t` for a `long`; on Windows `time_t`
  is 64 bits and `long` is 32.
- officina_regio.c prints addresses through `unsigned long`.

The machine itself computes in 64-bit words by slot type.

### Read: the built-in table against the Microsoft C runtime

112 names (officina_machinula.c). By knowledge of the runtime, NOT
measured: about 20 have no answer or a different one — `fork`,
`waitpid`, `kill`, the `W*` macros, `pipe`, `fcntl`, `poll`,
`nanosleep`, `gettimeofday`, `clock_gettime`, `lstat`, `symlink`,
`opendir` / `readdir` / `closedir`, `setenv` / `unsetenv`, `fsync`,
and `mkdir` (one argument there).

## Decisions (DECISA, Fran 2026-12-19)

- **D0 order.** Windows interpreter before the x86-64 backend, as
  above.
- **D1 the bar.** (a) Broad, as in stage 1: every house suite that
  builds natively on Windows, interpreted, prints what its native
  build prints; a gate list for Windows. (b) Narrow: officina's own
  suite green on Windows plus a named set of programs end to end
  (the "an app runs a script" case). Decided: (b) first, with the
  sweep of (a) as the last task so the numbers exist.
- **D2 the target in silva.** Make sizes a property of a target
  record (host by default, nameable by flag) rather than `#if` on
  the build host. Decided: target record. It lets the Mac judge
  code as Windows sees it, which is the only way a house gate could
  catch the class of issue 00638.
- **D3 POSIX built-ins on Windows.** Absent by name (a program that
  calls `fork` is refused with the name), or emulated where the
  runtime has a near answer (`mkdir`, `getcwd`, `stat`, `open`).
  Decided: near answers go through the house libraries' own
  Windows bodies where they exist; the rest absent by name.
- **D4 the region.** Windows does not overcommit. Reserve 64 GB,
  commit on demand: by a handler on first touch, or in steps as the
  allocator grows. Decided: commit in steps from the allocator; no
  fault handler in the allocation path.
- **D5 the tools.** `cursor` isolates each program with `fork`,
  `alarm` and signals. On Windows: a child process per program
  (lib/processus has a Windows body) with a time limit held by the
  parent. Decided: that, in a variant file, with the POSIX file
  unchanged.
- **D6 where the gate runs.** As in stage 1: written on the Mac
  under the house gates, run on the Alienware over ssh, results
  recorded per commit. Not a house gate.

## Global Constraints

- House rules as in officina-m6-plan-1.md "Global Constraints":
  Latin identifiers (NOVA 0), latina.h macros never identifiers,
  format the in-tree file before regenerating an amalgam, examen
  ACCIPE, tests first and red, one commit per task on Fran's word,
  tree frozen while gates run.
- A commit made on the Windows box skips the house gates: code is
  written and committed on the Mac, pushed to
  `D:\code\rhubarb-quinta`, and only RUN there.
- A size or value in a Windows section is accepted only when a
  program compiled by `cl` on the Alienware confirms it. A value
  copied from documentation is not evidence.
- No answer changes on the Mac or on Ubuntu: officina 20/20, cursor
  gate 229, Linux list 234, certifier CERTIFICATAE, at every commit.
- The port session's checkouts on the Alienware are not touched.
- No new outside dependency on Windows beyond what the port uses
  (Visual Studio's C compiler, Git Bash).
- A thing not supported on Windows is refused by name, never
  skipped silently; omitted suites are printed and counted.

## Review Focus

1. A size that is right on the Mac and wrong on Windows by a few
   bytes: struct layouts with `long` or `size_t` members handed to
   the runtime.
2. A literal or constant that changes type between targets
   (`2147483648`, `1L << 40`) and so changes a value silently.
3. Region commit refused part way (commit limit reached): a named
   refusal, not a fault.
4. A program that hangs: the parent's time limit must end it
   without `alarm`.
5. Both sides wrong the same way: the house's own `long` faults
   (issue 00638) give the same wrong output natively and
   interpreted. Equal output does not prove the program right.

## Tasks

### Task 1: the target record in silva (D2)

**Files:** silva/fontes/silva_c89_semantica.c and .h (+ worklog);
a silva test (the suite that owns `sizeof` and literal typing
today: find first); silva amalgam regenerated.

- [ ] Header text to Fran: the record's fields (sizes of `long` and
      `long double`, which primitive `size_t` and `ptrdiff_t` are,
      the type of an unsuffixed literal past `int`), its three named
      values (Apple arm64, Linux x86-64, Windows x64), how a tool
      names a target, and the default (the build host).
- [ ] Tests first, red: with the Windows target `sizeof(long)` is 4,
      a struct `{ char; long; }` is 8 bytes, `2147483648` is
      `long long`, `(long)0x100000000` folds to 0, pointer
      subtraction is `long long`, `sizeof` is `unsigned long long`.
      With the default target every existing answer is unchanged.
- [ ] Implement: the size table, `_folium_integer_typus`,
      `_truncare`, the two named results read the record.
- [ ] Verify on the Mac: silva suites, officina 20/20, cursor
      229/229, examen corpus holds; Ubuntu officina suite unchanged.
- [ ] Commit.

**Done means:** silva answers for a named target, and the default
target's answers have not changed anywhere.

### Task 2: the C89 header per host

**Files:** silva/fontes/systema_c89.h; a Windows supplement (name
with the header text); silva_lexicon_hospitis.c; a certifier for
Windows (officina/auspex_posix.sh is clang and gcc only: a sister
script under `cl`, find the shape first).

- [ ] Header text to Fran: which lines of systema_c89.h become
      sections (`size_t`, `ptrdiff_t`, `wchar_t`, `fpos_t`, the
      `LONG_*` limits, `time_t`, `clock_t`, `jmp_buf`), and the
      certifier's shape on Windows.
- [ ] Tests first, red: loader with host forced to windows gives
      `size_t` as `unsigned long long` and `LONG_MAX` 2147483647;
      Mac and Linux text byte-identical to today's.
- [ ] Implement; certify the Windows values with `cl` on the
      Alienware; a planted wrong value goes red there.
- [ ] Verify Mac and Ubuntu unchanged.
- [ ] Commit.

**Done means:** every size-bearing line of the C89 header has an
answer for Windows that `cl` has confirmed.

### Task 3: lowering and debug tables read the size

**Files:** officina/fontes/officina_demissio.c (:304),
officina_indicium.c (:678) (+ worklogs); officina tests; amalgam.

- [ ] Header text to Fran with one choice: close the `long double`
      gap of stage 1 by the same change (question
      01MA5Y794SXAB33V6A4J0P5WD3), or leave it named.
- [ ] Tests first, red: a program lowered for the Windows target
      stores a `long` in 4 bytes and sign-extends on load; a struct
      with `long` members has the 4-byte layout.
- [ ] Implement: both tables choose the slot from the type's size.
- [ ] Verify Mac and Ubuntu unchanged (officina, cursor gate,
      census floor).
- [ ] Commit.

**Done means:** no table in officina maps `long` to a width by
name.

### Task 4: the region on Windows (D4)

**Files:** officina/fontes/officina_regio.c becomes host variants
or gains a Windows body (decide with the header text; the amalgam
carries host variants under guards since stage 1); the region test;
the host check tool.

- [ ] Header text to Fran: reserve with `VirtualAlloc(MEM_RESERVE)`
      at the fixed base, commit in steps from the allocator; the
      step size; what the stack and globals parts commit up front.
- [ ] Test first, red on Windows: create, write at the first and
      last page of each part, destroy; a commit refused part way
      gives NIHIL plus a named cause.
- [ ] Implement; addresses printed through a 64-bit form.
- [ ] Verify: Mac, Rosetta, Ubuntu unchanged; region test green on
      the Alienware.
- [ ] Commit.

**Done means:** the region test passes on all four hosts.

### Task 5: officina builds and links under `cl` (D3)

**Files:** officina_machinula.c (built-in table), officina_effugium.c,
officina's amalgam and its manifest; a build script under
tools/windows/ or officina/ (find how the port builds a tool:
tools/windows/instrumentum_struere.sh); tools/hospes.sh if issue
00654 still holds.

- [ ] Measure first: the full list of names machinula misses under
      `cl` (raise the error limit or compile the glue in pieces).
- [ ] Header text to Fran: the table by host, name by name: present,
      through a house library's Windows body, or absent.
- [ ] Tests first: "tabula plena" (every built-in resolves) per
      host; a program calling an absent name is refused with the
      name. Red on Windows.
- [ ] Implement: the split; effugium compiles with no native
      backend on this host; `machinula_nativum_compilare` refuses by
      name.
- [ ] Verify: the host check tool links and runs on the Alienware;
      Mac and Ubuntu unchanged; the amalgam regenerates to the same
      bytes on every host.
- [ ] Commit.

**Done means:** the interpreter links on Windows and its host check
is green there.

### Task 6: the header supplement for Windows

**Files:** a Windows supplement for systema_posix.h's sections;
the certifier of Task 2.

- [ ] Header text to Fran: the 53 sections sorted for Windows
      (absent, same, Windows text), and what interpreted house
      programs include there (the libraries' `_windows.c` bodies
      include `windows.h`: are those bodies interpreted, or reached
      as built-ins? Decide here).
- [ ] Tests first: the open count is zero for Windows; an absent
      header is refused by name.
- [ ] Implement in groups, each certified by `cl`, as stage 1 did.
- [ ] Commit per group.

**Done means:** every section has an answer for Windows; none is
silently another host's.

### Task 7: the tools and officina's suite (D5)

**Files:** officina/instrumenta/principalia/interpretare.c,
cursor.c (a Windows variant: child per program through
lib/processus, time limit in the parent), vindex.c; officina's
suite runner for Windows.

- [ ] Header text to Fran: the child protocol (how a fault and a
      time limit are reported without signals), which suites and
      sections are omitted on Windows and why.
- [ ] Tests first: a planted crash and a planted endless loop under
      `cursor` on Windows end with the named cause; red today.
- [ ] Implement `interpretare`, then `cursor`, then the runner;
      omitted suites printed and counted.
- [ ] Verify: officina's suite on the Alienware, every red either
      fixed or named; Mac and Ubuntu unchanged.
- [ ] Commit.

**Done means:** officina's own suite runs on Windows with no silent
skip.

### Task 8: programs end to end (D1 b)

- [ ] Header text to Fran: the named set (proposal: probatio_piscina,
      probatio_chorda, probatio_xar, probatio_tabula_dispersa,
      probatio_aedilis for files, plus one small "script" program
      that calls house libraries).
- [ ] Capture native stdout on Windows (officina/captare.sh by
      host); run each interpreted; compare byte for byte.
- [ ] Fix or name every difference.
- [ ] Commit.

**Done means:** the named set prints on Windows what its native
build prints there.

### Task 9: the sweep (D1 a)

- [ ] Full sweep on the Alienware; table as in stage 1 (pass,
      native-equal, trap, bad exit, fault, refused, over time).
- [ ] Compare the native-equal set with the Mac's and Ubuntu's
      interpreted output.
- [ ] Header text to Fran: whether a Windows gate list is kept.
- [ ] Commit.

**Done means:** the numbers exist and the reds are sorted by class.

### Task 10: RELATIO

- [ ] phase-log RELATIO; officina/CLAUDE.md "THE SECOND HOST"
      becomes three hosts; spec line; ledger.

## Not verified

- Everything about run time on Windows: nothing of officina was
  linked or run there.
- The built-in classification is from knowledge of the Microsoft
  runtime, not from a compile.
- officina_machinula.c's full list of missing names (error limit).
- Whether silva's amalgam and officina's amalgam regenerate cleanly
  in a Windows checkout.
- Whether `hospes.sh` still gives Windows the POSIX variant (issue
  00654 was written before stage 1 touched that script).
- How much of the 98 not-built root tests would block a broad sweep.
