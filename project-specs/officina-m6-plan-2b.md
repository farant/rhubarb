# OFFICINA M6 Implementation Plan, stage 2b — house libraries interpreted on Windows

> **DONE 2026-12-29:** all seven tasks. Result and what is open:
> officina/phase-log.md "M6 gradus II b ... RELATIO". One question to
> Fran is open (a list of suites that must keep passing on Windows).
>
> **State 2026-12-26:** decisions B1-B5 are DECISA (Fran: "i think
> that plan makes sense"). The tasks below are written and wait for
> Fran's word to start.
>
> **Execution:** inline, one task per turn, each approved by Fran
> (the house rule). Steps use checkbox (`- [ ]`) syntax. A choice
> that a task still has to make is put to Fran with that task's
> header text, before any code.

**Goal:** a house test suite that passes natively on Windows 11 x64
(the Alienware, `cl`) prints the same thing when the interpreter
runs it there, with the house libraries it calls interpreted from
their own Windows bodies. No native code generation.

**Why this next:** stage 2 left Windows with scripts only (decision
A): programs against the Microsoft C runtime. The M6 wish is an app
that carries the interpreter and runs scripts that use house
libraries; on Windows that does not run at all today. Stage 3 (the
x86-64 backend) adds speed, and its Windows half would have only 20
programs to be checked against without this.

**Order of M6:**
1. Interpreter on Linux x86-64. DONE (officina-m6-plan-1.md).
2. Interpreter on native Windows, scripts. DONE
   (officina-m6-plan-2.md).
2b. House libraries interpreted on Windows. THIS PLAN.
3. x86-64 backend. No plan.

**Tech Stack:** as officina-m6-plan-2.md, plus the closure loader
(officina/instrumenta/bibliothecae), `interpretare -cursus` and its
guarded child (officina/instrumenta/proles_custodita), and the
port's native runner `tools/windows/probationes.sh`.

**Spec:** project-specs/officina-spec-v2.md (M6 line). Ledger: wish
01M9PD5N91F07GSG7GQFEA04DJ, park 01MAGDVRHMG86P2CH8EWDPQ5D6 (this
plan), decision A 01MAGDVN9EKSZS31GRAR435TF2.

## Found before the plan (2026-12-26)

Tree 055fe2c28 (main == quinta == origin/main).

### The ceiling: what passes natively on Windows

`./tools/windows/probationes.sh` in `D:\code\rhubarb-quinta`:

    root test files           613
    pass natively             500
    fail natively              19
    not built                  94

Only the 500 can be compared with an interpreted run. Not built, by
first cause: link against POSIX-only functions 28
(`pseudoterminale_posix_creare`, `specula_*`), library sources that
do not compile there 29 (vates, horreum_cliens, manus, canalis_posix,
aerarium, ...), test helpers that do not compile 13, others. Fail
natively (19): cliens_tabularii, clipboard_windows, colloquia_visus,
credo, credo_volumina, fasciculum, fenestra_windows, fiducia,
fiducia_der, fiducia_diffisa, generare, horreum (exit 139),
natura_canones, natura_glossae, natura_quaesitor, pictrix,
pictrix_ordo, sententiae_horreum, statua_pictrix. Causes not looked
at; the port line's work.

### The Windows surface of the house libraries

Counted on the Mac from the merged tree (function-call names in
`*_windows.c` files and inside `_WIN32` regions):

- 45 files carry Windows code; 182 distinct Win32 or Microsoft
  runtime function names.
- By file: fenestra_windows 54, processus_windows 26,
  secretum_windows 25, credo.c 24, filum.c 18, stamen_windows 13,
  clipboard_platform_windows 13, auditus_windows 9,
  fiducia_windows 9, the rest 4 or fewer.
- The core most suites reach (credo, filum, lectiones, via,
  iter_directoria, processus_windows, mensura, vigilia, thesaurus,
  testa, fortuita): 57 names. Files and paths alone (filum, via,
  iter_directoria, lectiones): about 25.
- Structures, constants and typedefs were NOT counted. The park's
  estimate from 2026-12-23 was about ten structures for credo.

### credo on Windows

lib/credo.c lines 1535-2078: no `fork`; the test program becomes a
guardian that re-launches itself as a child and replays recorded
outcomes when the child dies (CUSTOS, credo.worklog.md 2026-12-10).
`CREDO_ISOLATIO=intra` turns the guardian off: assertions run in
process, a real crash ends the suite, and an assertion that expects
a signal is reported as failed by name. On the Mac side 19 root
suites use a crash-expecting assertion and 21 use `CREDO_NON_PENDET`
(counted by grep; which of them are among the 500 is not counted).

### The tools

- `cursor` (cursor.c, 1,672 lines) lowers every lib/ source once,
  then forks per suite; each child has the loaded world for free. It
  includes unistd.h, sys/wait.h, signal.h. On Windows it is refused
  by name.
- `interpretare -cursus` runs each program as a guarded child with
  the time limit in the parent, on every host, and loads NO library
  bodies. Its header supply walks include/ first, then the tree
  (M6 II.9).
- The closure loader exists: `bibliothecae_creare`,
  `bibliothecae_ex_via`, `bibliothecae_ex_textu`,
  `bibliothecae_mundum_totum`; `interpretare.sh <functio>` uses it on
  the Mac (a function's home plus its aedilis closure, sub-second;
  the whole world about 8 s). Its own suite
  (probatio_officina_bibliothecae) passes on Windows. Whether it
  picks `_windows.c` variants and how long a load takes there: not
  measured.
- `windows.h` is declared absent in the Windows lexicon
  (silva/fontes/systema_posix_windows.h, line 227), so a library
  file that includes it is refused by name today
  (`caput <windows.h> in hospite windows abest`).

### The comparison point on the Mac

The same model (library bodies interpreted, host calls as
built-ins) passes 293 of 547 root suites on the Mac (stage 1 sweep).
The rest stop at vendor code (sqlite3, BearSSL: about 112), network,
missing built-ins, or fail an assertion. Expect Windows to land
below its ceiling of 500 by a similar proportion.

## Decisions (DECISA, Fran 2026-12-26)

- **B1 how interpreted code reaches Windows.** The house libraries'
  own Windows bodies are interpreted, and the Win32 functions they
  call become built-ins, as POSIX calls are on the Mac. Not chosen:
  binding the platform-layer libraries natively.
- **B2 crash isolation.** credo runs without its guardian under the
  interpreter (`CREDO_ISOLATIO=intra`); the guarded child of
  `interpretare -cursus` is the isolation. Suites that lose
  something by it are counted in Task 4 and named.
- **B3 loading.** Each child loads only its program's closure, not
  all of lib/.
- **B4 out of scope.** Window, graphics, audio and clipboard
  libraries; vendor code (sqlite3, BearSSL); network. Threads too
  unless Task 6 finds they need no call from native code back into
  interpreted code (that is the parked callback work).
- **B5 the bar.** As in stage 1: every suite that passes natively on
  Windows, interpreted, prints what its native run prints; the
  result is the table. Whether a Windows gate list is kept is asked
  at the end.

Inherited unchanged from plan 2: D2 (sizes from the target record),
D4 (the region), D6 (written on the Mac under the house gates, run
on the Alienware by hand; not a house gate).

## Global Constraints

- House rules as in officina-m6-plan-2.md "Global Constraints":
  Latin identifiers (NOVA 0), latina.h macros never identifiers,
  format the in-tree file before regenerating an amalgam, examen
  ACCIPE, tests first and red, one commit per task on Fran's word,
  tree frozen while gates run.
- Code is written and committed on the Mac and only RUN on Windows.
- A declaration, size, offset or constant in a Windows section is
  accepted only when a program compiled by `cl` on the Alienware
  confirms it.
- No answer changes on the Mac or on Ubuntu: officina 23/23, cursor
  gate 229, Linux list 234, comparison list 20/20 on each host.
- The Windows table is selectable on the Mac
  (`machinula_tabulam_hospitis_ponere("windows")`), so every new
  Win32 name has a test that runs under the house gates, even where
  the call itself can only be made on Windows.
- A thing not supported is refused by name, never skipped silently;
  omitted suites are printed and counted.
- The port line's files are changed only when a house gate or this
  plan's bar needs it, each change named in the commit.
- The port session's checkouts on the Alienware are not touched.

## Review Focus

1. A Win32 structure whose layout our declaration gets wrong by a
   few bytes (`STARTUPINFOA`, `WIN32_FIND_DATAA`,
   `WIN32_FILE_ATTRIBUTE_DATA`, `FILETIME`): the call succeeds and
   the fields read wrong.
2. Handles: `HANDLE` is pointer-sized, `INVALID_HANDLE_VALUE` is -1
   as a pointer, `DWORD` is 4 bytes while `long` is 4 too on this
   host. A built-in that narrows a handle to 32 bits works until an
   address is high.
3. A built-in that takes a pointer the program made up: every
   pointer checked like an interpreted read or write (M5b II.7b
   rule), including output buffers and their stated sizes.
4. A crash inside an interpreted suite without the guardian: the
   table line must name it, and the suites after it in a sweep must
   still run.
5. Both sides wrong the same way: the library body is the same
   source natively and interpreted, so equal output does not prove
   the library right on Windows.

## Tasks

### Task 1: a program's closure loads on Windows (B3)

**Files:** officina/instrumenta/principalia/interpretare.c (the
`-cursus` child), officina/instrumenta/bibliothecae.c if the variant
choice needs it; a script in officina/probationes/fixa/scripta/ that
calls only piscina and chorda; officina/probationes/fixa/
scripta_paria.txt; probatio_officina_proles.c.

- [ ] Measure on the Alienware first: does the closure of a file
      that includes piscina.h and chorda.h resolve there, which
      variant files it names, how long the load takes.
- [ ] Header text to Fran: how `-cursus` decides to load bodies
      (always the program's closure, or by option), what happens to
      a closure member that cannot load (named and skipped as in
      M5b I.7, or the program refused), the measured load time.
- [ ] Tests first, red: a section in probatio_officina_proles runs a
      program that calls `piscina_generare_dynamicum` and a chorda
      function and expects PRAETERIIT; today it stops with
      `decipula vocata`. The new script in the comparison list is
      NON PAR today on all three hosts.
- [ ] Implement. No Win32 built-in is expected here; if piscina
      needs one, stop and put it to Fran.
- [ ] Verify: comparison list 21 equal on Mac, Ubuntu, Windows;
      officina suite unchanged on all three.
- [ ] Commit.

**Done means:** the script dropped from plan 2 Task 8 runs on
Windows, interpreted, equal to native.

### Task 2: `windows.h` declared for the core (B1)

**Files:** silva/fontes/systema_posix_windows.h (the `windows.h`
section stops being absent); officina/auspex_posix.sh (Windows
branch) or a sister certifier; officina_demissio (absent-header
index); tests in probatio_officina_forma_hospitis.c.

- [ ] Measure first: the exact list of types, structures, constants
      and function declarations that filum.c, via.c,
      iter_directoria.c, lectiones.c and credo.c (outside the
      guardian) use from Windows headers. Read from source, then
      confirmed by a `cl /P` or equivalent on the Alienware.
- [ ] Header text to Fran: the list, how the section is organised
      (one section or one per library), what an undeclared Win32
      name does (refused by name at load), and whether the other
      Microsoft headers these files include (`process.h`, `io.h`,
      `direct.h` are offered already) need more.
- [ ] Tests first, red: under the host name "windows" a text that
      includes `windows.h` and declares a `WIN32_FIND_DATAA` loads
      and `sizeof` gives the certified size; today it is refused as
      absent.
- [ ] Implement; certify every row with `cl` on the Alienware; a
      planted wrong size goes red there.
- [ ] Verify Mac and Ubuntu unchanged.
- [ ] Commit.

**Done means:** the core libraries' Windows bodies parse and lower
on Windows; nothing is called yet.

### Task 3: Win32 built-ins for files and paths (B1)

**Files:** officina/fontes/officina_machinula.c (glue and rows under
`#ifdef _WIN32`, the Windows-only name list beside
`NOMINA_POSIX_SOLA`), officina_systema_windows.h;
probatio_officina_monstratores.c, probatio_officina_forma_hospitis.c
(table count per host); fixtures under
officina/probationes/fixa/machinula/; officina/CLAUDE.md "ADDING A
BUILT-IN".

- [ ] Header text to Fran: the names (about 25: `CreateFileA`,
      `ReadFile`, `CloseHandle`, `FindFirstFileA`, `FindNextFileA`,
      `FindClose`, `GetFileAttributesA`, `GetFileAttributesExA`,
      `GetFullPathNameA`, `DeleteFileA`, `MoveFileExA`,
      `RemoveDirectoryA`, `SetFileAttributesA`, `GetLastError`, and
      the `_open` family), how a handle is carried in the machine,
      how `GetLastError` is kept across a built-in, which are
      refused inside a session.
- [ ] Tests first, red: on every host, the Windows table lists each
      name and the POSIX table does not; on Windows a fixture does a
      real create / write / find / attributes / delete round trip
      through the interpreted calls; each built-in refuses a bad
      pointer by name.
- [ ] Implement in groups, one sweep of officina's suite on Windows
      after each group.
- [ ] Verify: a script that calls `filum_scribere_literis`,
      `filum_legere` and a directory walk is in the comparison list
      and equal to native on all three hosts.
- [ ] Commit (one commit per group if the task splits; Fran's word
      each time).

**Done means:** filum, via, iter_directoria and lectiones run
interpreted on Windows from their own Windows bodies.

### Task 4: credo interpreted without its guardian (B2)

**Files:** officina/instrumenta/principalia/interpretare.c (the
child's environment), any built-in credo still needs
(`GetModuleFileNameA`, `GetCommandLineA`, time, `GetCurrentProcessId`
as measured), probatio_officina_proles.c.

- [ ] Measure first: with `CREDO_ISOLATIO=intra` set natively on
      Windows, how many of the 500 still pass and print the same
      thing; which lose a crash-expecting or hang-expecting
      assertion.
- [ ] Header text to Fran: how the mode is set under the interpreter
      (environment in the child, or a credo hook), what the table
      says for a suite that needs the guardian, which credo calls
      remain traps.
- [ ] Tests first, red: `interpretare -cursus
      probationes/probatio_piscina.c` on Windows is PRAETERIIT with
      stdout equal to the native run; a suite with a planted crash
      gives a named line and the next program still runs.
- [ ] Implement.
- [ ] Verify: probatio_piscina, probatio_chorda, probatio_xar,
      probatio_tabula_dispersa and probatio_filum, interpreted on
      Windows, each either equal to native or stopped at a NAMED
      cause; Mac and Ubuntu unchanged.
- [ ] Commit.

**Done means:** the first house suites run interpreted on Windows.

### Task 5: the sweep on Windows (B5)

**Files:** officina/cursor_windows.sh (the full sweep stops being
refused), a native capture step from the port runner's output
(`build/porta_windows/probationes/acta/`), the table writer.

- [ ] Header text to Fran: the sweep's shape (one guarded child per
      suite through `interpretare -cursus`, its closure only), the
      time limit, where native stdout comes from and how
      nondeterministic suites are named, the table's classes (as
      stage 1: pass, equal to native, trap with first name, bad
      exit, fault, refused, over time, needs the guardian).
- [ ] Run the sweep over the 500; write the table and the first-stop
      list (which absent name holds how many suites).
- [ ] Compare the equal-to-native set with the Mac's and Ubuntu's
      interpreted output, with CR LF and the known host differences
      named.
- [ ] Commit.

**Done means:** the numbers exist for Windows as they do for the
Mac and Ubuntu, and the reds are sorted by class.

### Task 6: work down the first-stop list (B1, B4)

- [ ] Header text to Fran, from Task 5's list: the groups in order
      of suites unlocked (expected candidates: processes through
      processus_windows.c, 26 names; time and identity; the
      remaining file calls), what is out by B4, whether threads need
      a call back into interpreted code, and the STOP RULE (for
      example: stop when the next group unlocks fewer than N
      suites).
- [ ] Per group: declarations certified, built-ins with tests first,
      a sweep after it, one commit on Fran's word.
- [ ] Record after each group the row of the table, as M5b did.

**Done means:** the stop rule is reached and every remaining red
suite has a named class.

### Task 7: RELATIO

- [ ] Header text to Fran: whether a Windows gate list for suites is
      kept, and whether it stays hand-run (D6).
- [ ] phase-log RELATIO (table per task, final table, the plan's
      Review Focus answered, open items); officina/CLAUDE.md "THREE
      HOSTS" updated; spec line; ledger (park
      01MAGDVRHMG86P2CH8EWDPQ5D6 closes; decision A gets a note).

## Not verified

- Whether the closure loader chooses `_windows.c` variants on
  Windows, and the load time per suite there.
- The count of structures, typedefs and constants behind the 182
  function names.
- How many of the 500 need credo's guardian.
- Whether any core library reaches a Win32 call through a callback
  or a structure passed by value, which the built-in bridge may not
  carry.
- Why 19 suites fail natively on Windows and 94 do not build; this
  plan takes the 500 as given.
- Whether the Mac's 293 of 547 is a fair predictor: the Windows
  bodies of some libraries are thinner than the POSIX ones.
