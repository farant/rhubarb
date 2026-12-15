# OFFICINA M6 Implementation Plan, stage 1 — the interpreter on Linux x86-64

> **Execution:** inline, one task per turn, each approved by Fran
> (the house rule). Steps use checkbox (`- [ ]`) syntax. Decisions
> marked PROPOSITA are confirmed or changed with the task's header
> text, before any code.

**Goal:** `officina/interpretare.sh` and the cursor sweep run on
Ubuntu 24.04 (WSL2, x86-64) with the same answers as on the Mac: a
house program interpreted there produces the stdout its native
build produces there. No native code generation in this stage.

**Why this stage first:** an app that carries the interpreter must
run wherever the app runs (Fran, 2026-12-12: "if we have an app that
has the interpreter/compiler built in it would be good for it to
work cross platform"). The interpreter is also the oracle the
x86-64 backend (stage 2) will be measured against, as it was for
arm64.

**Stages of M6 (stage 1 is this plan; 2 and 3 are not planned
here):**
1. Interpreter on Linux x86-64.
2. x86-64 backend, System V calling convention (Rosetta on the Mac
   and WSL2 as test hosts).
3. Native Windows (Microsoft x64 convention, `long` 32 bits, no
   fork).

**Tech Stack:** C89 + latina.h, credo, the officina pipeline
(silva -> demissio -> medulla -> machinula), clang 18 and gcc 13 on
Ubuntu as layout oracle (`officina/auspex_posix.sh`) and as stdout
oracle (`officina/captare.sh`).

**Spec:** project-specs/officina-spec-v2.md ("M6 — x86-64
(Rosetta-testable)"), officina-brainstorm.md DECISUS 2026-07-07.
There is no M6 spec document; the section below stands in for the
grounding document. Ledger: wish 01M9PD5N (M6), note of 2026-12-14.

## Found before the plan (2026-12-14, read-only pass)

State of main at 9f390c9fb. The port session on the Windows box had
already done three things this plan would otherwise contain:

- `lib/memoria_exsecutabilis_posix.c` exists (mmap, mprotect to
  write, mprotect back to execute); its test runs x86-64 words.
- `officina_effugium.c` reads the Darwin arm64 fault context only
  under a host guard; elsewhere the signal goes to the previous
  handler.
- `machinula_nativum_compilare` refuses off arm64 with the text
  "hospes non arm64 (tergum nativum arm64 solum emittit)".

It left one thing undiagnosed: the officina amalgam compiles and
links on Ubuntu, but its host check (`officina/instrumenta/
principalia/hospes.c`) reports INFIDELIS nine times (regio
generare, machinula creare, conexio, ...). Three build actions carry
`hospes="macos"` until that is fixed.

What this pass established:

1. **The architecture is not the problem.** The same host check
   built with `clang -arch x86_64` and run under Rosetta on the Mac
   gives 73 of 77. The four misses are all `indicium ...` (write,
   open, search, count), which touch a file; the check was run from
   a scratch directory, so these are EXPECTED to be a path matter.
   Not proven.

2. **Linux refuses the region.** `regio_generare`
   (officina/fontes/officina_regio.c:86) asks for 64 GB, readable
   and writable, private and anonymous, at the fixed base
   0x300000000000. Measured on the WSL2 machine (16 GB RAM, 4 GB
   swap, `vm.overcommit_memory` 0):

   | request | answer |
   |---|---|
   | 64 GB read-write at the base | ENOMEM |
   | the same with `MAP_NORESERVE` | granted at the asked address |
   | 64 GB with no access | granted |
   | 1 GB read-write | granted |

   macOS grants the first form; Linux's default accounting refuses a
   writable mapping larger than RAM plus swap.

   PROVEN the same day in the second checkout on Ubuntu
   (`~/code/rhubarb-quinta`, 9f390c9fb, amalgam regenerated there
   from the Linux variants). Before: nine INFIDELIS (indicium
   conexio, indicium machinula, indicium scribere, indicium aperire,
   indicium quaerere, indicium numerus, regio generare, machinula
   praeparatio, machinula creare) and then a segmentation fault in
   the host check. With `MAP_NORESERVE` added to the one request at
   officina_regio.c:86-87 and nothing else: `hospes: 81/81 fideles`,
   `amalgamare: VERIFICATUM`. The experiment was reverted; Task 1
   does it properly. The count is 81 there and 77 on the Mac (not
   looked at why).

   Two things the baseline also showed:
   - The host check crashes after a failed region instead of
     stopping (a NULL region is used later). Task 1 owns that.
   - `./officina/amalgamare.sh` refuses on Ubuntu before it starts:
     the committed source manifest
     (officina/instrumenta/principalia/fontes_generata.h) is the
     Mac derivation and names `memoria_exsecutabilis_macos.c`; the
     committed amalgam includes `<libkern/OSCacheControl.h>`. On
     Linux the manifest and amalgam must be regenerated first, which
     dirties the tree. Task 2 owns the question of what is
     committed.

3. **The system lexicon is Darwin-shaped.** Interpreted code sees
   the operating system through `silva/fontes/systema_posix.h`: 1027
   lines, 159 definitions, with macOS arm64 struct layouts and macro
   values (`struct stat` 144 bytes with `st_atimespec`,
   `AT_FDCWD` -2, `AF_INET6` 30, the Darwin field order of
   `addrinfo`, errno, fcntl, socket and wait values). The interpreter
   passes these structs and numbers to the host's libc unchanged. On
   Linux a wrong layout is silent memory corruption. The header is
   certified against the host by `officina/auspex_posix.sh` (two
   translation units, one table of sizes, offsets and values); that
   check has never run on Linux.

   Two facts that shape the fix:
   - The header is already divided into sections named by the system
     header they stand for (`<sectio caput="sys/stat.h"/>`), and
     there is a precedent for a second platform in it: the
     `android/...` sections with their own certifier,
     `officina/auspex_android.sh`.
   - Silva defines no host macro (`__APPLE__`, `__linux__`): it takes
     the neutral arm of every `#if`. Six places load the header by
     path (praeparator.c:416, cursor.c:1037, fusor.c:712,
     interpretare.c:767, census_nativus.c:715, and the vindex test).

4. **The interpreter core has no other host tie that this pass
   found.** Built-in libc calls go through one C channel
   (`_aedificatum_vocare`), the printf family is the interpreter's
   own formatter, and native entry is prepared lazily, so a run that
   never asks for native code never touches executable memory.

5. **Build lists.** `officina/compile_probationes.sh` has a
   hand-written `RADIX_FONTES` naming `memoria_processus_macos`,
   `codificator_a64` and `memoria_exsecutabilis_macos`. Five of the
   twenty officina suites exercise the native backend.

Not looked at: type sizes in the lowering pass beyond LP64
(`long double` is 8 bytes on arm64 macOS and 16 on x86-64 Linux);
which built-in functions exist under another name or not at all in
glibc; the census tool on Linux.

## Decisions for Fran (PROPOSITA)

**D0. Where the work runs.** The code is written and committed in
quinta on the Mac (house gates, `silva.commissio`). It must be RUN
on Ubuntu. Proposal: push the quinta branch to GitHub after each
committed task and pull it into a second checkout inside WSL2 (for
instance `~/code/rhubarb-quinta`), driven from here over
`ssh alien`. This creates a checkout on that machine and pushes a
branch, so it needs Fran's word. The port session's own checkout
(`D:\code\rhubarb`, branch `porta-windows`) is not touched.
Alternative: the Windows-box session does this stage.

**D1. How the lexicon becomes host-aware.** Proposal: a second file,
`silva/fontes/systema_linux.h`, holding ONLY the sections whose
layouts or values differ on Linux (same section names). One loader
function picks, per section, the host's version when there is one
and the common version otherwise; the six load sites call it. The
Mac header stays as it is. Alternative: `#if` arms inside the one
header, with silva told the host; that changes what silva
type-checks everywhere (it takes the neutral arm today, on purpose).

**D2. Native suites off arm64.** Proposal: the five native suites
are not built on x86-64, and the runner prints one line per suite,
`OMISSA: <suite> (hospes non arm64)`, and counts them in its
summary. Never a silent skip, never counted as passed.

**D3. The cursor ratchet on Linux.** Proposal: a second list,
`officina/probationes/fixa/cursor_transitus_linux.txt`, written
from the first full sweep there. The Mac list is not weakened.
Alternative: no Linux ratchet until stage 2.

**D4. Ownership of the lexicon header.** The port session edits
`systema_posix.h` too (six entries added on 2026-12-14). Proposal:
for the length of this plan, new Linux sections go only into the
new file (D1), so the two sessions do not edit the same lines.

## Global Constraints

- House rules as in officina-m5b-plan-2.md "Global Constraints":
  Latin identifiers (`./oratio/vocabula.sh -nova` NOVA 0), latina.h
  macros never identifiers, format the in-tree file before
  regenerating the amalgam, `./silva/examen.sh` ACCIPE, tests first
  and red, one commit per task on Fran's word, tree frozen while
  gates run.
- Nothing in this plan may change an answer on the Mac: officina
  20/20, cursor gate 229/229, census floor 88, auspex CERTIFICATAE,
  all before and after every task.
- A layout or value in a Linux section is accepted only when the
  certifier passes on Ubuntu with BOTH clang 18 and gcc 13. A value
  copied from documentation is not evidence.
- A commit made on the Windows box skips the house gates; anything
  that must be committed there is first verified on the Mac.
- On the remote machine: no elevated steps, no change outside the
  agreed checkout (D0).

## Review Focus

Failure modes the tasks' own tests might not reach, most likely
first; each line names the task that owns its test.

1. A struct the lexicon gets wrong by a few bytes on Linux: the
   program runs and reads garbage. Expected: the certifier refuses
   before any interpreted run (Task 4; plant: one offset changed by
   4 must turn it red).
2. A host that refuses the region for another reason
   (`vm.overcommit_memory` 2, or the base already occupied).
   Expected: `regio_generare` returns NIHIL and the caller names the
   cause and errno; never a region at a different base (Task 1).
3. A section missing from the Linux file while the Darwin one is
   silently used. Expected: the loader has an explicit list of
   sections that are the same on both hosts; a section in neither
   list is an error at load (Task 3).
4. A native suite skipped without a line, so a later "20/20" on
   Linux means fifteen. Expected: the summary shows passed, failed
   and omitted separately (Task 6).
5. A program that passes interpreted on Linux only because both
   sides are wrong the same way. Expected: the sweep compares
   against the NATIVE build's stdout on the same host, and a sample
   of suites is also compared with the Mac's stdout (Task 7).

---

### Task 1: the region on Linux

**Files:** officina/fontes/officina_regio.c (+ worklog);
officina/probationes/probatio_officina_regio.c or the suite that
owns `regio_generare` today (find first); amalgam regenerated.

- [ ] Reproduce on Ubuntu: host check, note the nine INFIDELIS
      lines verbatim in the worklog.
- [ ] Test first: a section that creates a region, writes at the
      first and the last page of each part (globals, stack, heap),
      and destroys it; on Linux red today.
- [ ] `regio_generare`: add `MAP_NORESERVE` to both reservations
      where the host defines it; when mmap fails or returns another
      address, the cause text carries errno. No fallback base.
- [ ] Verify: Mac unchanged (officina 20/20, cursor 229/229);
      Ubuntu host check count recorded; Rosetta host check run from
      the repository root (settles the four `indicium` lines).
- [ ] Commit.

**Done means:** the region test passes on Mac, Rosetta and Ubuntu.

### Task 2: the amalgam on both hosts

After Task 1 the host check is expected green on Ubuntu (the
experiment gave 81/81). What is left is that the committed manifest
and amalgam are the Mac derivation, so a Linux checkout is dirty the
moment it builds.

- [ ] Header text to Fran with the choice (D5, PROPOSITA): the
      amalgam keeps BOTH hosts' variants, each under a host guard,
      and the manifest lists both, so one committed file serves
      both hosts byte for byte. Alternative: per-host committed
      amalgams. Alternative: officina's amalgam stays Mac-only and
      Linux builds from the separate sources.
- [ ] Explain 81 checks on Ubuntu against 77 on the Mac.
- [ ] Test first: the freshness check (`porta 0`) passes on a clean
      Linux checkout; red today.
- [ ] When green on Ubuntu: remove `hospes="macos"` from
      fontes_officina, excludenda_officina, amalgama_officina in
      officina/aedificatio.stml; `./officina/amalgamare.sh`
      VERIFICATUM on both hosts.
- [ ] If a cause turns out to be the lexicon (Task 3-4), stop here,
      record it, and return after Task 4.
- [ ] Commit.

**Done means:** `amalgamare: VERIFICATUM` on Ubuntu and the three
marks are gone.

### Task 3: the host-aware lexicon loader (D1)

**Files:** a new module for the loader (name with the header text);
the six load sites; silva/fontes/systema_linux.h (empty of
sections at first); tests.

- [ ] Header text to Fran: the loader's one public function, the
      rule for choosing a section, the two section lists (differs /
      same on both).
- [ ] Tests first: (a) on the Mac the loaded text is byte-identical
      to today's; (b) with host forced to linux and a fixture pair,
      a section present in the Linux file replaces the common one;
      (c) a section in neither list is an error naming the section.
- [ ] Implement; route the six sites through it.
- [ ] Verify on the Mac: officina 20/20, cursor 229/229, census
      88.3%, examen corpus holds.
- [ ] Commit.

**Done means:** one place decides which lexicon text a host gets,
and the Mac's text has not changed by a byte.

### Task 4: Linux sections, certified

**Files:** silva/fontes/systema_linux.h (+ worklog);
officina/auspex_posix.sh (tables per host); glossary lines as
needed.

Order, each a separate certifier run on Ubuntu (clang and gcc):
1. fundamental types, `struct timespec`, `struct stat`
   (field names differ: `st_atim` on Linux; record how house code
   that says `st_mtimespec` is handled);
2. fcntl, `AT_*`, errno values, access and wait values;
3. dirent, poll, select;
4. signals (`struct sigaction`, `siginfo_t`, signal numbers),
   termios;
5. sockets and name lookup (`sockaddr_*`, `addrinfo`, `AF_*`,
   `ifaddrs`);
6. mmap flags.

- [ ] The certifier takes its tables per host; on the Mac its
      output is unchanged.
- [ ] Per group: table from the real headers, section text, run
      red-then-green on Ubuntu.
- [ ] Plant (Review Focus 1): one offset off by 4 turns the
      certifier red.
- [ ] Commit per group or once, as Fran prefers.

**Done means:** `auspex_posix: CERTIFICATAE` on Ubuntu under both
compilers, and unchanged on the Mac.

### Task 5: the officina suite on Ubuntu (D2)

**Files:** officina/compile_probationes.sh; tools/hospes.sh if a
helper is missing.

- [ ] `RADIX_FONTES` by host, as briar and tessera were done
      (`_macos` -> `_posix` off the Mac; `codificator_a64` and the
      executable memory variant by host).
- [ ] The five native suites off arm64: one `OMISSA` line each,
      counted apart in the summary.
- [ ] Run on Ubuntu; every failing section gets cause, then fix or
      a ledger entry.
- [ ] Mac: 20/20, summary line format unchanged there.
- [ ] Commit.

**Done means:** Ubuntu prints `15 passed, 0 failed, 5 omitted` (or
the real numbers with every failure named in the ledger).

### Task 6: one program, end to end

- [ ] `./officina/interpretare.sh` on a house test that touches
      files (`probatio_filum` or similar) on Ubuntu; stdout equal to
      the native build's there.
- [ ] `long double`: find every place the lowering pass or the
      formatter assumes its size; test with a fixture that prints
      one. Fix or refuse by name.
- [ ] Built-ins: run the built-in table against glibc (every name
      resolves, or is listed as absent with the suites that use it).
- [ ] Commit.

**Done means:** a file-touching suite passes interpreted on Ubuntu,
and the list of absent built-ins is written down.

### Task 7: the sweep and the ratchet (D3)

- [ ] `./officina/captare.sh` and `./officina/cursor.sh -mora 300`
      on Ubuntu; table copied to officina/build/m6/.
- [ ] Classify what is red: lexicon, built-in absent, not built on
      Linux at all (windowed suites), other. Numbers in the
      phase-log.
- [ ] Sample of twenty passing suites: stdout compared with the
      Mac's interpreted stdout (Review Focus 5); differences
      explained or filed.
- [ ] Write the Linux list if D3 stands; the gate script reads the
      host's list.
- [ ] Commit.

**Done means:** a number for Linux next to the Mac's 229, and a gate
that holds it.

### Task 8: RELATIO

- [ ] phase-log entry "M6 gradus I — interpres in Linux: RELATIO":
      per-task table, the sweep numbers, what is left for stage 2.
- [ ] Ledger: close the opera, park what is open, note on the M6
      wish.
- [ ] officina/CLAUDE.md and the spec-v2 M6 line updated.
- [ ] Commit; whole-branch gates; fast-forward on Fran's word.

## Self-review notes

- Coverage: every finding in "Found before the plan" has a task
  (1 -> T1 and T6; 2 -> T1; 3 -> T3 and T4; 4 -> T6; 5 -> T5).
- Tasks 2 and 6 contain investigation whose size is not known; they
  are bounded by "cause first, then stop and report", not by a list
  of fixes.
- The plan does not touch the arm64 backend or the census floor.
- Open before Task 1: D0 (where it runs). Open before Task 3: D1
  and D4. Open before Task 5: D2. Open before Task 7: D3.
