# OFFICINA M5b Implementation Plan, slice 1 — credo in machinula

> **Execution:** inline in this session, one task per turn, each
> approved by Fran (the house rule; it replaces the skill's
> subagent-driven default). Steps use checkbox (`- [ ]`) syntax.

**Goal:** the corpus runner (`officina/cursor.sh`) passes a pinned
set of root credo suites, unmodified, in the interpreter, with stdout
equal to the native run.

**Architecture:**
- machinula gains host built-ins: non-local jumps, directory /
  environment / identity calls, process calls, and a handful of pure
  libc functions. `lib/credo.c` and the suites are not touched.
- The cursor gains a way to run one suite file by path, makes a
  halted forked child die honestly, and pins what passes.
- demissio learns the `sizeof` cases the sweep found; the world keeps
  house code that sits above vendor code.

**Tech Stack:** C89 + latina.h, credo, officina pipeline (silva ->
demissio -> medulla -> machinula), aedilis via bibliothecae, clang as
oracle for layouts (`officina/auspex_posix.sh`) and for stdout
(`officina/captare.sh`).

**Spec:** project-specs/officina-m5b-spec.md. Grounding:
officina-m5b-fundamenta.md (facts cited as F#). Decisions:
officina-m5b-interrogatio.md (cited as A1...D6; PROPOSITUM items are
confirmed or changed with each task's header text).

## Global Constraints

**House rules**
- Latin identifiers (`./oratio/vocabula.sh -nova` -> NOVA 0; prefer
  renaming over glossary). latina.h macros are never identifiers,
  struct fields and locals included.
- i32/i64 are UNSIGNED; chorda is not NUL-terminated; 72-byte lines;
  full warning flags.
- New C files through `./silva/scribe.sh`; each touched C file examen
  ACCIPE and formator back to baseline. Officina source edits:
  formator the fontes BEFORE `./tools/amalgama_excludenda_generare.sh
  officina` and `./officina/amalgamare.sh` (VERIFICATUM).
- Lexicon edits (`silva/fontes/systema_posix.h`,
  `systema_c89.h`): certified by `./officina/auspex_posix.sh`, logged
  in `silva/fontes/systema_posix.worklog.md`.
- New `.c` fixtures: `./silva/examen_vectis.sh -corpus` holds
  (VECTIS TENET) before commit.

**Workflow**
- Each task's HEADER TEXT (new built-in names, halt texts, flags,
  option names, file formats) goes to Fran before code.
- TDD: red first. After green, a COMPILING plant per new assertion;
  sources byte-identical after (cmp), mtime touched.
- Commit only on Fran's word, one commit per task, via
  `silva.commissio(..., opus=<ledger id>)`; deferred gates after.
- After every task: the full cursor sweep, its line recorded in the
  task's phase-log entry (`N praeteritae | ... / 476`).

**Slice boundaries**
- Suites and `lib/credo.c` are not edited (spec IV).
- Stateful built-ins go through the bridge row (`purum` = NIHIL), set
  errno back with `_errno_retro`, and note reads/writes with
  `lectiones_notare` as the existing rows do (F10, F22).
- Every new built-in states its session behaviour: refused by a named
  flag with text `"<nomen> in sessione recusatum"`, or allowed (B3).
- No native work in this slice except refusals that keep native runs
  honest (Task 1).
- Vendor C is not lowered (B4).

## Review Focus

1. **longjmp into a buffer whose frame has returned.** Expected: a
   named VITIUM halt, never a resumed stale frame. Test: Task 1,
   `"saltus obsoletus"`.
2. **A halt inside a CREDO_NON_RUIT child** (a trap, a vitium, a
   sistere). Expected: the assertion fails; never a pass. Test:
   Task 4, fixture `probatio_fixa_proles.c`.
3. **Buffered output across fork.** Expected: each line of a suite's
   stdout appears once (the interpreted `fflush(NIHIL)` before fork
   must flush host stdio; the child must not replay the parent's
   buffer). Test: Task 4, the same fixture's stdout golden.
4. **A natively compiled function that calls setjmp or longjmp.**
   Expected: refused by name and run interpreted, never a native call
   that edits interpreter frames. Test: Task 1, native suite.
5. **`readdir` under `-custodia`.** The entry lives in host memory
   outside the Regio. Expected: `cursor.sh -custodia -sola
   probatio_piscina` passes. Test: Task 2.

---

### Task 1: non-local jumps (setjmp, longjmp)

**Files:**
- Modify: `officina/fontes/officina_machinula.c` (two rows in
  `AEDIFICATA`, two bridge functions, a frame serial in `Machinula`
  and `Tabulatum`), `officina_machinula.worklog.md`.
- Modify: `officina/fontes/officina_dorsum.c` (refusal).
- Create: `officina/probationes/fixa/machinula/saltus.medulla`.
- Test: `officina/probationes/probatio_officina_machinula.c`,
  `probatio_officina_nativum.c`.

**Interfaces:**
- Produces: built-ins `setjmp(jmp_buf) -> s32`,
  `longjmp(jmp_buf, s32)`. The jump record is written INTO the
  caller's buffer (`jmp_buf` is `int[48]`, 192 bytes,
  systema_c89.h:683): frame count, stack cursor, resume instruction,
  destination register, frame serial, a magic word.
- Halt texts (VITIUM): `"longjmp: ambitus insanus"` (no magic),
  `"longjmp: ambitus obsoletus"` (frame gone or serial differs).
- Refusal (backend): `"dorsum: saltus non localis non nativus"` for a
  function that calls `$setjmp` or `$longjmp`.

- [ ] **Step 1: Write the failing tests.**
  - machinula `"saltus"`: fixture `saltus.medulla`, `$main -> 42`:
    setjmp returns 0 first; longjmp from the same frame; from six
    frames deeper; value 0 delivered as 1; two jumps to one buffer;
    an arca of the setjmp frame keeps the value written before the
    jump.
  - machinula `"saltus obsoletus"`: a function stores a buffer in a
    global and returns; `$main` then jumps to it -> VITIUM
    `"longjmp: ambitus obsoletus"`. A zeroed buffer -> VITIUM
    `"longjmp: ambitus insanus"`.
  - nativum `"saltus recusatus"`: compiling a function that calls
    `$setjmp` is refused with the text above and the interpreted run
    still returns 42.
- [ ] **Step 2:** run `./officina/compile_probationes.sh machinula`
  and `nativum` -> FRACTA (`decipula vocata: setjmp`).
- [ ] **Step 3:** implement. The algorithm is F6: record at setjmp;
  at longjmp truncate `m->tabulata` to the recorded count, restore
  `stiva_cursor`, write the value into the recorded register, resume
  after the setjmp call. The serial is a counter in `Machinula`
  stamped on each pushed frame.
- [ ] **Step 4:** green; cursor sweep recorded.
- [ ] **Step 5: Plants:** truncation skipped; stack cursor not
  restored; value 0 not turned into 1; serial check removed; backend
  refusal removed. All red, IDEM.
- [ ] **Step 6:** Commit on Fran's word.

### Task 2: directory, environment and identity built-ins

**Files:**
- Modify: `officina/fontes/officina_machinula.c`, its worklog.
- Modify: `officina/auspex_posix.sh` (certify `struct dirent`: size,
  offsets of `d_type` and `d_name`; `DT_DIR`), `systema_posix.h`
  only if the certificate disagrees, `systema_posix.worklog.md`.
- Test: `probatio_officina_machinula.c`,
  `probatio_officina_lanceatores.c`.

**Interfaces:**
- Produces: `getpid`, `lstat`, `opendir`, `readdir`, `closedir`,
  `rmdir`, `setenv`, `unsetenv`. Proposed session behaviour: `rmdir`,
  `setenv`, `unsetenv` refused under
  `MACHINULA_RECUSARE_SCRIPTURAS`; `getpid` under
  `MACHINULA_RECUSARE_TEMPUS` (a value that differs between
  replays); the read calls allowed.
- `readdir` returns a pointer the interpreted program may read under
  custodia (Review Focus 5): the entry is copied into region memory
  owned by the open directory.

- [ ] **Step 1: Write the failing tests.**
  - machinula `"aedificata directorii"`: in a fresh temporary
    directory (host side creates two files and one subdirectory) an
    interpreted function counts entries other than "." and ".." -> 3;
    `lstat` distinguishes the subdirectory (`S_ISDIR`); `rmdir` of
    the emptied directory returns 0 and of a missing one returns -1
    with errno ENOENT; `setenv` then `getenv` returns the value,
    `unsetenv` then `getenv` returns null; `getpid` equals the host's
    `getpid()`.
  - machinula `"recusationes sessionis"` (extend the existing
    section): each refused call halts RECUSATIO with its text.
  - lanceatores `"cursor custodia"`: `officina/cursor.sh -custodia
    -sola probatio_piscina` -> output contains `PRAETERIIT`.
- [ ] **Step 2:** -> FRACTA (`decipula vocata: opendir`, ...).
- [ ] **Step 3:** implement the eight rows; extend auspex.
- [ ] **Step 4:** green; auspex certifies; cursor sweep recorded
  (expected: suites move from `getpid` to `setjmp`-free stops, since
  Task 1 is in).
- [ ] **Step 5: Plants:** readdir skips an entry; lstat as stat on a
  symlink fixture; errno not written back; each refusal dropped; a
  wrong `d_name` offset in the lexicon (auspex red). All red, IDEM.
- [ ] **Step 6:** Commit on Fran's word.

### Task 3: process built-ins

**Files:**
- Modify: `officina/fontes/officina_machinula.{c,h}` (rows; a
  `proles` mark; `machinula_est_proles`), worklog,
  `officina/amalgama/` regenerated.
- Test: `probatio_officina_machinula.c`.

**Interfaces:**
- Produces: `fork`, `waitpid`, `kill`, `nanosleep`, `_exit`,
  `WIFEXITED`, `WIFSIGNALED`, `WTERMSIG`, `WEXITSTATUS` (the four
  status readers are functions in the interpreter's headers, F10).
- Produces: `b32 machinula_est_proles(constans Machinula* m)` - VERUM
  in a process that is the child side of an interpreted `fork`.
  Task 4 consumes it.
- Proposed session behaviour: `fork`, `kill`, `waitpid`, `_exit`
  refused under `MACHINULA_RECUSARE_SCRIPTURAS`; `nanosleep` under
  `MACHINULA_RECUSARE_TEMPUS`.

- [ ] **Step 1: Write the failing tests.**
  - `"aedificata processuum"`: child `_exit(7)` -> parent `waitpid`
    -> `WIFEXITED` 1, `WEXITSTATUS` 7; child sleeps in `nanosleep`,
    parent `kill(pid, 9)` -> `WIFSIGNALED` 1, `WTERMSIG` 9;
    `waitpid(..., WNOHANG)` on a living child returns 0.
  - `"proles"`: `$main` forks; the child side returns 5 to the host
    test, which leaves at once with `_exit(21)` if
    `machinula_est_proles` is VERUM and `_exit(22)` if not; the parent
    side waits and returns the child's `WEXITSTATUS`. The host test
    asserts 21, and FALSUM in the parent.
  - refusals in a session.
- [ ] **Step 2:** -> FRACTA. **Step 3:** implement. **Step 4:**
  green; amalgam VERIFICATUM; sweep recorded.
- [ ] **Step 5: Plants:** `WEXITSTATUS` unshifted; `kill` ignores the
  signal number; `proles` never set; refusal dropped. All red, IDEM.
- [ ] **Step 6:** Commit on Fran's word.

### Task 4: the cursor - one suite by path, honest children

**Files:**
- Modify: `officina/instrumenta/principalia/cursor.c`, its worklog,
  `officina/CLAUDE.md` (the option).
- Create: `officina/probationes/fixa/cursor/probatio_fixa_saltus.c`
  (a section aborted by CREDO_NECESSE six calls deep, then a section
  with CREDO_NON_RUIT),
  `probatio_fixa_proles.c` (CREDO_NON_RUIT around a null write;
  CREDO_RUIT_CUM for SIGSEGV; CREDO_NON_RUIT around a call to an
  undeclared host function), and their native stdout goldens beside
  them.
- Test: `probatio_officina_lanceatores.c`.

**Interfaces:**
- Consumes: `machinula_est_proles` (Task 3).
- Produces: `cursor.sh -plagula <via>`: run exactly that suite file
  in the world, stdout visible as with `-sola`; exit code 0 only for
  PRAETERIIT.
- Rule (B2): when the run ends in a process where
  `machinula_est_proles` is VERUM and the halt is not BENE, the child
  prints nothing of the cursor's and dies by signal - VITIUM by
  SIGSEGV, every other halt by SIGABRT.

- [ ] **Step 1: Write the failing tests.**
  - lanceatores `"cursor plagula"`: `-plagula
    .../probatio_fixa_saltus.c` exits 0 and its stdout equals the
    golden byte for byte.
  - lanceatores `"cursor proles"`: `-plagula
    .../probatio_fixa_proles.c` -> the suite is FRACTA (exit not 0)
    exactly as the clang-built binary is, stdout equals the golden;
    each line once (Review Focus 3).
  - `./officina/cursor.sh -sola probatio_credo_processus` ->
    PRAETERIIT.
- [ ] **Step 2:** -> FRACTA (`-plagula` unknown; the false pass of
  F8 shows as a stdout difference).
- [ ] **Step 3:** implement. **Step 4:** green; sweep recorded.
- [ ] **Step 5: Plants:** the child exits normally after a halt (the
  false pass); VITIUM mapped to SIGABRT; `-plagula` falls back to the
  full sweep; host stdio not flushed before fork (duplicate lines).
  All red, IDEM.
- [ ] **Step 6:** Commit on Fran's word.

### Task 5: pure libc built-ins and the assert hook

**Files:**
- Modify: `officina/fontes/officina_machinula.c`, worklog.
- Test: `probatio_officina_machinula.c`, `probatio_officina_nativum.c`.

**Interfaces:**
- Produces, pure rows (a libc address in `purum`, so native code
  calls them directly): `memchr`, `strcat`, `strrchr`, `exp`, `ceil`.
  Through the bridge: `fputs`, `fgetc` (stream handles).
- Produces: `_systema_assertio_fracta(expressio, via, linea)` halts
  VITIUM with text `"assertio fracta: <expressio> (<via>:<linea>)"`.
  Named difference: the native program aborts by SIGABRT.

- [ ] **Step 1: Write the failing tests.** machinula `"aedificata
  pura II"`: each function against values computed by the host in
  the test (memchr hit, miss and length 0; strcat onto an empty and a
  non-empty buffer; strrchr of the terminator; exp(0), exp(1);
  ceil(-0.5), ceil(2.0)); fputs then fgetc round trip through a
  temporary file; the assert halt text. nativum `"aedificata pura
  II"`: the same medulla interpreted, compiled, again -> AEQUALE.
- [ ] **Step 2:** -> FRACTA. **Step 3:** implement. **Step 4:**
  green; sweep recorded (expected: the 74 `memchr` stops move).
- [ ] **Step 5: Plants:** memchr ignores the length; strrchr as
  strchr; ceil as floor; assert returns instead of halting. All red.
- [ ] **Step 6:** Commit on Fran's word.

### Task 6: the `sizeof` SISTERE

**Files:**
- Modify: `officina/fontes/officina_demissio.c` (around 3021-3064),
  `officina_demissio.worklog.md`.
- Create: `officina/probationes/fixa/magnitudines.c` and its golden
  `.medulla`.
- Test: `probatio_officina_demissio.c`, `probatio_officina_machinula.c`.

- [ ] **Step 1: Classify before fixing.** `./officina/fusor.sh -causa
  "magnitudo inaestimabilis"` lists the origin lines; group them by
  the form of the operand (F9 names four library sites:
  chorda_aedificator.c:510, lectiones.c:230, chorda.c:1936,
  filum.c:1436). Report the classes and counts to Fran with the
  header text; a class that needs more than a local fix is named and
  left.
- [ ] **Step 2: Write the failing tests.** `magnitudines.c`: one
  function per class returning the `sizeof`; demissio lowers it with
  zero `sistere` causes; machinula returns the values clang prints
  for the same file (computed outside the tree, pinned in the test).
- [ ] **Step 3:** -> FRACTA. **Step 4:** implement. **Step 5:**
  green; fusor's census of this cause is 0 or the named remainder;
  sweep recorded (expected: the 45 stops move).
- [ ] **Step 6: Plants:** one per class (the size off by the element
  count; the fix disabled). All red, IDEM.
- [ ] **Step 7:** Commit on Fran's word.

### Task 7: the world - house code above vendor code, the vector branch

**Files:**
- Modify: `officina/instrumenta/bibliothecae.{c,h}` (the rule at
  256-273), worklog.
- Modify: the officina launchers' lexicon assembly (cursor.c,
  interpretare.c: where systema_c89.h and systema_posix.h are
  concatenated).
- Test: `probatio_officina_bibliothecae.c`,
  `probatio_officina_lanceatores.c`.

**Interfaces:**
- Produces: a header is omitted from the whole world only when its
  OWN implementation is vendor, `.m`-only, absent or too large. A
  vendor source in a closure is skipped and listed; the house sources
  stay. Omitted and skipped lists stay sorted and deterministic.
- The vector branch (B6) needs Fran's ruling with the header text,
  because silva's lexicon defines `__ARM_FEATURE_SHA2` on purpose so
  that examen judges the NEON branch (Fran's decree 2026-10-20,
  include/postulata_neon.h). Proposed: officina's worlds append
  `#undef __ARM_FEATURE_SHA2` to their own copy of the lexicon, so
  lowering takes the portable branch and examen is unchanged. Named
  difference: the interpreter runs the portable SHA-256, the native
  binary the vector one. Alternative: the six intrinsics as
  built-ins.

- [ ] **Step 1: Write the failing tests.**
  - bibliothecae: the world contains `lib/volumen.c` and does not
    contain `lib/sqlite3.c`; the omitted-header count drops from 132
    to the count of headers whose own body is vendor, `.m`-only or
    too large (pinned after the first green run, with the list); no
    function is defined twice in the world (the M5 T0 collision).
  - lanceatores: `cursor.sh -sola probatio_sigillum` -> PRAETERIIT;
    a suite that used to stop on `volumen_temporarium` now stops on a
    named vendor function (`decipula vocata: sqlite3_...`).
- [ ] **Step 2:** -> FRACTA. **Step 3:** implement. **Step 4:**
  green; sweep recorded; the suites behind vendor code listed by name
  in the phase log (they are the vendor project's bar, ledger
  01M7DZE7).
- [ ] **Step 5: Plants:** vendor source kept in the list; a header
  with a house body dropped; the `#undef` removed. All red, IDEM.
- [ ] **Step 6:** Commit on Fran's word.

### Task 8: stdout goldens and the ratchet

**Files:**
- Modify: `officina/captare.sh` only if re-pinning needs it;
  `officina/probationes/fixa/stdout_nativa/*` (re-pinned);
  `cursor.c` (the pinned list, the gate verdict).
- Create: `officina/probationes/fixa/cursor_transitus.txt` (one
  suite name per line, sorted).
- Modify: `officina/cursor.sh` (gate annotation),
  `pythonica/silva.py` only if a gate needs registering there.
- Test: `probatio_officina_lanceatores.c`.

**Interfaces:**
- Produces: `cursor.sh -porta`: runs the sweep and exits 0 only if
  every suite named in `cursor_transitus.txt` is PRAETERIIT with
  stdout equal to its golden. A passing suite not in the file is
  reported as `NOVA` and does not fail the gate; a listed suite that
  does not pass is `REGRESSA` and does. This is the ratchet of A2.
- A suite is listed only if it passed in three consecutive sweeps and
  ran under 10 s interpreted (timeouts under load must not make the
  gate flaky).
- Gate name `cursor`, merge tier.

- [ ] **Step 1:** re-pin goldens with `./officina/captare.sh`; read
  the differences against the old 67 before blessing; suites captare
  finds nondeterministic become named exclusions with a cause.
- [ ] **Step 2: Write the failing tests.** lanceatores `"cursor
  porta"`: with a temporary list naming one passing and one
  non-existent suite, `-porta` exits non-zero and prints `REGRESSA`;
  with the real list it exits 0.
- [ ] **Step 3:** -> FRACTA. **Step 4:** implement; build the list
  from three sweeps.
- [ ] **Step 5:** green; the gate runs in `fusio_probare`.
- [ ] **Step 6: Plants:** a listed suite's golden altered (gate red);
  REGRESSA not counted; NOVA counted as failure. All red, IDEM.
- [ ] **Step 7:** Commit on Fran's word.

### Task 9: RELATIO

**Files:** `officina/phase-log.md` (slice 1 RELATIO with the sweep
line after each task and the final histogram of first stops),
`officina/CLAUDE.md` (the cursor is alive again: options, the gate,
how to add a built-in), spec corrections found on the way
(officina-spec-v2.md:13-17 "ZERO setjmp/longjmp"), the ledger.

- [ ] **Step 1:** final sweep three times; the table of what is still
  red and why, grouped (vendor, missing built-in by name, timeout,
  other), becomes the input list for slice 2.
- [ ] **Step 2:** ledger: parcum 01M6H28D closed with the numbers;
  new entries for classes left open.
- [ ] **Step 3:** every gate green; commit on Fran's word; the slice
  2 plan is written from the table.

---

## Self-review notes

- **Spec coverage:**

  | spec item | task |
  |---|---|
  | V slice 1: bridge credo's calls | 1, 2, 3 |
  | setjmp/longjmp, named refusals | 1 |
  | honest process assertions (B2) | 3, 4 |
  | sessions (B3) | 2, 3 |
  | shared pure built-ins, assert hook | 5 |
  | NEON path (B6) | 7 |
  | `sizeof` SISTERE (B5) | 6 |
  | the world (B4) | 7 |
  | stdout lane; VI.1-VI.4 | 4, 8 |
  | ratchet (A2) | 8 |
  | VI.7 gates, plants | every task |

- **Changed from the spec:**
  - C5 (pure built-ins as table rows without a hand bridge) is moved
    to slice 2: slice 1 adds five pure functions, each a few lines,
    and the generic path would need the native entry layer prepared
    in every host.
  - The spec says the honesty rule "lives in the cursor's child";
    the plan adds one small public predicate in machinula
    (`machinula_est_proles`) so that any host can apply it.
  - The spec's target "at least 92" is not restated per task; each
    task records its sweep, and Task 8 pins what actually passes.
- **Decisions returned to Fran with header texts:** session flags for
  the new built-ins (Tasks 2, 3); the vector branch (Task 7); the
  halt and refusal texts (Tasks 1, 5); the list rule of the ratchet
  (Task 8).
- **AUDIENDA carried forward:**
  - The trial set of 19 was shown sufficient, not minimal; a built-in
    no test needs is dropped at its task.
  - CREDO_NON_PENDET (the kill path) was not seen running under the
    interpreter; Task 4's sweep is the first evidence.
  - Whether softening the world's rule changes interpretare's
    whole-world fallback time (about 8 s today).
  - Task 6 may find a class of `sizeof` that is not local to
    demissio.
