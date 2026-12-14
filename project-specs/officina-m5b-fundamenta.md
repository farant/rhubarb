# OFFICINA M5b — FUNDAMENTA (grounding synthesis)

2026-11-14, the day M5 closed (quinta 6859944e4). Fran's direction:
breadth before speed - "first make test suites runnable, then native
into interpreted code, then small refusals". This synthesizes three
grounding passes, run before the interview:

- I. **credo in the interpreter** (explorer; a scratch copy of the tree
  with trial built-ins, full cursor sweeps).
- II. **native code calling interpreted code** (explorer; source
  reading, a nesting probe of the escape layer, a call-graph census of
  lowered `lib/`).
- III. **a refusal census of the backend** (Claude; a scratch copy of
  the launcher that compiles every function of the whole world).

Everything was measured on Apple M2, macOS 27, clang 21. Nothing in the
repository was changed by the passes. Reports and probes: §V.

Cite shorthand: `XC` = officina/fontes/officina_machinula.c, `DC` =
officina_dorsum.c, `EC` = officina_effugium.c, `CR` = lib/credo.c,
`CU` = officina/instrumenta/principalia/cursor.c, `BI` =
officina/instrumenta/bibliothecae.c. **PROVEN** = run here;
**DOCUMENTED** = source cited; **INFERRED** = reasoning only.

## I. Load-bearing facts

### The backend today

**1. 85% of the library world already compiles natively (PROVEN).**
Whole world (323 modules), every function with a body tried through
`machinula_nativum_compilare`: 6,754 compiled, 1,172 refused, of
7,926.

**2. Refusals have three root causes (PROVEN).** 949 of the 1,172 are
refused only because a callee is refused. Following each chain to its
root:

| root cause | functions blocked | direct |
|---|---|---|
| calls a host function with no built-in | 617 | 169 callers, 71 names |
| an operation on an 8/16-bit type | 353 | 54 functions |
| mutual recursion | 202 | 53 cycles |

- The narrow operation is `aequalis` in 49 of the 54 (a `char == 'x'`
  compare; DC:964-979 accepts only 32/64-bit and float types), then
  "argumenta nimia" 3, `addere` 1, one unsupported operand.
- Self-recursion is not a cause: no function is refused for calling
  itself (123 self-recursive functions exist in lowered lib/).
- Missing host functions, by functions blocked at the root: close 140,
  memchr 95, vld1q_u32 75, `_systema_assertio_fracta` 58,
  clock_gettime 28, exp 19, qsort 13, opendir 12, pipe 11, strrchr 9,
  strcat 9, getpid 8, poll 8, killpg 8, fputs 7, ceil 7 (full list of
  71 in the census file).
- `vld1q_u32` is not a host function. lib/sigillum.c:128-185 has a
  NEON path under `#if defined(__ARM_FEATURE_SHA2)` and a scalar
  `#else`; the lowering sees the macro as defined.
- `_systema_assertio_fracta` is the house `assert` hook
  (silva/fontes/systema_c89.h:764-774), declared and never bridged.

**3. One refusal text covers two different things (PROVEN).**
"vocat $x interpretatum" is printed both for a callee still being
compiled (DC:3724) and for a symbol that is not a function of the
world at all, e.g. `$qsort` (DC:820).

### credo in the interpreter

**4. Today no suite runs (PROVEN).** `./officina/cursor.sh`: 0 pass,
475 DECIPULA, 1 SISTERE of 476 root suites (41 s). First traps:
getpid 465 (CR:1815), fork 3, setenv 2, signal 1, opendir 1.

**5. Unmodified credo runs once 19 host functions are bridged
(PROVEN).** Trial built-ins in a scratch copy of XC (119-line diff),
credo.c and the suites untouched: 92 pass, 4 bad exits, 45 SISTERE,
312 DECIPULA, 2 VITIUM, 1 RUINA, 20 timeouts (8 s ceiling, under
load). The 19: getpid, lstat, opendir, readdir, closedir, rmdir,
setenv, unsetenv, setjmp, longjmp, fork, waitpid, kill, nanosleep,
_exit, WIFEXITED, WIFSIGNALED, WTERMSIG, WEXITSTATUS. Sufficient, not
shown minimal.

**6. setjmp/longjmp fits the interpreter (PROVEN).** Frames are a Xar
plus a stack cursor, with no C recursion (XC:2391-2465, 3883-3913). A
35-line trial pair (remember frame count, cursor, instruction index
and destination register; truncate and resume) aborts a CREDO_NECESSE
six frames deep; stdout is byte-identical to the clang-built binary.
Untested: a buffer whose frame has already returned.

**7. What credo needs, by use (DOCUMENTED).** On every v2 suite's
path: getenv, gettimeofday (both built-ins already), getpid, lstat,
mkdir, setenv/unsetenv, opendir/readdir/closedir, rmdir, setjmp,
memoria_processus_legere (the posix variant returns FALSUM on macOS,
so memory reads as zero). Only for some suites: the fork family
(CREDO_NON_RUIT / NON_PENDET / RUIT_CUM: 27 root files, 37 in all),
longjmp (reachable from 241 root suites through CREDO_NECESSE), the
verdict TSV (fputs; only with CREDO_VERDICTA). credo calls neither
signal nor alarm.

**8. Process assertions are not honest under the interpreter
(PROVEN + INFERRED).** Host fork works (piscina's CREDO_NON_RUIT
passes). But a null write in the child is a VITIUM halt, not SIGSEGV,
and the child leaves through the cursor's reporting code with a
normal exit: probatio_credo_processus fails on it. INFERRED from
CR:1395-1402: any interpreter halt inside a CREDO_NON_RUIT child
would read as a pass.

**9. After credo, the blockers are not credo (PROVEN, same sweep).**

| suites | first stop | cause |
|---|---|---|
| 84 | volumen_temporarium | headers whose closure reaches vendor sqlite are omitted from the world whole (BI:256-273) |
| 74 | memchr | missing built-in (lib/stml.c:389, 1894) |
| 45 | SISTERE "magnitudo inaestimabilis" | a `sizeof` demissio cannot evaluate (chorda_aedificator.c:510, lectiones.c:230, chorda.c:1936, filum.c:1436, ~12 suites' own code) |
| 20 | timeout at 8 s | default ceiling is 30 s; not re-run |
| 17 | pipe | lib/processus_posix.c:979 |
| 16 | vld1q_u32 | fact 2 |
| 8 + 8 + 7 | hospitium_creare, exp, strcat | omitted header (bearssl); missing built-ins |

Omitted headers are 132 today: sqlite 58, bearssl 38, macOS-only 33,
too large 3.

**10. Built-ins and variants (DOCUMENTED / PROVEN).** 61 built-ins
(XC:1892-1988): 32 pure (a libc address; native code calls them
directly), 29 through the bridge. A row is `{name, bridge function,
libc address or NIHIL}`; arguments are 64-bit words, pointers are host
pointers. The interpreter's system headers already declare everything
credo needs (the `W*` macros as functions). Library variants are a
file-name convention in aedilis (lib/aedilis.c:631-690); a scratch
`lib/credo_machinula.c` was picked by `--varians machinula,posix`
with no configuration change. The world uses the fixed string "posix"
(BI:212).

**11. The stdout goldens are stale (PROVEN).** probatio_piscina
interpreted equals native byte for byte, but against the 67 pinned
goldens: 0 same, 32 differ, 58 have none. They predate credo sections.

### Native code calling interpreted code

**12. The interpreter keeps no run state in C locals (DOCUMENTED).**
Everything is in `struct Machinula` (XC:113-155) except a 32-word
argument array (XC:3331); interpreted calls push a frame, no C
recursion (XC:4028-4042).

**13. Four things block a nested run (DOCUMENTED).**
`machinula_aperire` wipes frames, stack cursor and halt
(XC:3247-3254); a run ends when the ABSOLUTE frame count is 1
(XC:3900); a return with no caller register is dropped
(XC:3909-3912); one `currens` flag means both "halted" and
"finished" (XC:4233).

**14. The escape layer already nests (PROVEN).** Probe: native -> C
-> nested `officina_effugium_vocare`, five levels; an inner fault
stays inner, and a jump from C under native frames reaches the
nearest enclosing call. One global jump buffer, saved into a C local
per call (EC:486-500). The repository tests do not cover nesting.
Trap found: after a nested jump a normal result carries stale
codex/pc/fp (`_redditum` is one static, EC:49, 493); harmless today.

**15. The bridge is a template for DIRECT calls only (DOCUMENTED).**
`machinula_pons_nativus` already goes native -> host C -> halt ->
jump out (XC:2619-2644, 2762-2774; DC:2611-2714), in the
interpreter's own convention. It does not fit INDIRECT calls: the
arguments are already in AAPCS64 registers before the kind check
(DC:3378-3398). Direct calls bake the callee's absolute entry
(DC:3403-3428), so they cannot be re-pointed later.

**16. Function pointers (DOCUMENTED / PROVEN).** A function-pointer
value is the address of a 16-byte data descriptor in the read-write
region (officina_conexio.h:60-66). A function has no native entry
until compiled. No built-in takes a function pointer; `qsort` halts
"decipula vocata: qsort".

**17. Mixed stacks would report wrongly (INFERRED).** Native frames
are rebuilt from the x29 chain at halt time and appended
(XC:2657-2735). For interp -> native -> interp -> native the order
and count come out wrong unless each boundary is recorded.

**18. The debugger is the hardest part (INFERRED).** vindex steps by
calling `machinula_gradus` and comparing frame counts
(vindex.c:267-342) and never compiles natively. A breakpoint inside
nested interpreted code cannot return to it without abandoning or
suspending the native frames.

**19. Two further conflicts (INFERRED).** custodia refuses addresses
outside the Regio (XC:2543-2551) and native locals live on the host
stack, so an interpreted callee of native code would halt under
custodia (on in CU:985). A fault in host code (pc outside the code
area, EC:279) kills the process, and native <-> interpreted recursion
consumes host stack (PROVEN lower bound 896 bytes per level).

**20. Demand (PROVEN, lowered lib/, 12,287 functions).**

| quantity | count |
|---|---|
| indirect call sites / all call sites | 901 / 70,076 (1.3%) |
| functions containing an indirect call | 588 |
| functions reaching one through direct calls | 3,285 (27%) |
| mutual-recursion groups / functions / largest | 33 / 148 / 25 |
| functions whose address is taken | 1,110 |
| call sites of qsort / signal / sigaction / atexit / bsearch | 24 / 12 / 9 / 1 / 0 |

The sharpest cost of today's rule: compiling a caller that contains
an indirect call turns a working program into a run-time halt
whenever the pointed-to function is not native.

**21. Mutual recursion needs no re-entrant interpreter (INFERRED).**
Both entries of a group can be known before either runs; the group is
compiled together.

**22. Constraints a design must respect (DOCUMENTED).** Suites run
unmodified (officina/CLAUDE.md, VISIO: it speaks of the suites, not
of credo.c). Exit code is the judgment, stdout the second bar. The
canonical walk pact; x18 untouched; halt texts byte-identical; every
native/interpreted difference fixed or NAMED; Apple AAPCS64
throughout; stateful built-ins through the bridge so capture, errno,
session refusals and the planned record/replay keep working; one
Regio at a time at a fixed base; one live OfficinaDorsum per code
area; credo links without filum; new built-ins with a struct layout
are certified by auspex_posix. Full table with sources: report II §6.

## II. Readings (INFERRED)

- **The three slices overlap less than their names suggest.** The
  credo slice is mostly built-ins. The "small refusals" are one
  compare, a table of built-ins and a group compile. Only native ->
  interpreted calls need new architecture.
- **Built-ins are the shared currency.** memchr, strcat, getpid,
  opendir, exp and friends serve credo, ordinary suites AND the
  backend census at once.
- **Measured order for green suites:** credo (0 -> 92), vendor sqlite
  in the world (84), memchr (74), the `sizeof` SISTERE (45).
- **Measured order for native coverage:** narrow compare (353), close
  + memchr + the assert hook (293), the NEON macro (75), mutual
  recursion (202).
- **A cheaper way to add pure built-ins may exist.** Since M5,
  machinula can call a host C function at an arbitrary address
  through a typed call site (the native suite calls clang-compiled
  host functions through descriptors). A pure libc function might
  therefore need only a table row with its address, no hand-written
  bridge. Not verified for the interpreted (non-native) call path.
- **The native lane for suites is a different problem from the
  interpreted lane.** A native credo cannot use a jump that edits
  interpreter frames; it would call libc's real setjmp directly, and
  either every section function is native too or native calls back
  into interpreted code.

## III. Questions for the interview

Each has Claude's recommendation; none is decided.

**A. Order and cut**
- A1. Order of slices. Recommended: (1) credo runnable in the
  interpreter with the shared built-ins, (2) backend breadth (narrow
  operations, mutual recursion, the misleading text), (3) native ->
  interpreted calls and the cursor's native lane. This differs from
  the order first named only in moving the small refusals before the
  re-entrant interpreter: they are cheap, measured, and raise the
  share of code the third slice has to care about.
- A2. The bars. Recommended: slice 1 = a pinned count of passing
  suites in the cursor with a re-pinned stdout lane; slice 2 = a
  pinned census share (85% today); both as ratchets that only go up.

**B. credo in the interpreter**
- B1. Bridge the calls (proven), an interpreter variant of credo, or
  a platform seam under one credo.c. Recommended: bridge. A variant
  still needs most of the bridges or drops 241 suites that use
  CREDO_NECESSE, and the interpreted run would no longer exercise the
  credo the native run exercises.
- B2. Process assertions. Recommended: a child that halts inside a
  forked interpreter ends itself with the matching signal (VITIUM ->
  SIGSEGV, timeout unchanged), so credo's judgment stays true; a trap
  or sistere in a child is a failed assertion, never a pass.
- B3. `fork` and the directory calls in sessions (record/replay).
  Recommended: refused by the existing session flags, allowed in the
  cursor.
- B4. Vendor sources (84 suites behind sqlite, 8 behind bearssl).
  Options: lower the vendor C like house code; keep vendor code host
  compiled and bind its API as built-ins; leave those suites named
  exclusions. Recommended: decide after slice 1 with numbers; first
  soften the omission so a header is dropped only when its OWN
  implementation is vendor.
- B5. The `sizeof` SISTERE (45 suites). Recommended: in scope for
  slice 1, as a demissio fix.
- B6. The NEON path in sigillum. Recommended: the interpreter's world
  does not define `__ARM_FEATURE_SHA2`, so the scalar path is
  lowered.

**C. Backend breadth**
- C1. 8/16-bit operations. Recommended: support compare and
  arithmetic on narrow types by extending to 32 bits, as C's integer
  promotion already implies.
- C2. Mutual recursion. Recommended: compile a recursion group
  together.
- C3. Split the refusal text: "vocat $x interpretatum" for a house
  function, a new text for a host function with no built-in.
- C4. The census as a standing tool. Recommended:
  `officina/census_nativus.sh`, with the share pinned.
- C5. Pure built-ins by table row instead of hand bridges (reading
  above). Recommended: verify first; adopt if it holds.

**D. Native -> interpreted**
- D1. Which design: (A) a re-entrant `machinula_vocare` plus
  bridge-style direct calls; (B) an AAPCS64 entry for every function
  through one generic inverse thunk, which also serves indirect calls
  and libc callbacks; (C) no interpreted callees, close the graph
  instead. Recommended: A first, with the indirect-call halt removed
  by B only if slice 2's census shows it still matters.
- D2. Stepping inside interpreted code that was called from native
  code. Recommended: a named limit.
- D3. custodia against host-stack addresses. Recommended: name the
  difference; do not move native locals into the Regio.
- D4. Host stack exhaustion across transitions. Recommended: a depth
  counter with an honest halt.
- D5. qsort and bsearch. Recommended: built-ins with a host
  comparator that re-enters through D1.
- D6. Whether slice 3 is specified now or after slices 1-2.
  Recommended: after; its facts will have moved.

## IV. Corrections to earlier documents

- The phase log's "127 omitted headers: 92 vendor sqlite" was the
  vendor total at T0; today 132, sqlite 58 and bearssl 38.
- The ledger park's list of what credo imports includes `signal`;
  credo does not call it (one suite's own code does).
- officina-spec-v2.md:13-17 "ZERO setjmp/longjmp in the monorepo" is
  stale since credo v2.
- "8/16-bit arithmetic refused" (M5 RELATIO) is, in the corpus,
  almost entirely one case: `==` on a narrow type.
- "Mutual recursion refused" does not need the re-entrant
  interpreter it was filed next to.

## V. Explorer artifacts

In the session scratchpad,
`/private/tmp/claude-501/-Users-francisarant-Documents-projects-rhubarb/e70c1844-689a-4b85-85a0-00afb0db9030/scratchpad/m5b/`:

| report | evidence |
|---|---|
| `explorator_credo.md` | `cursor_piscina.txt`, `cursor_totus.txt` (today); `exp/` scratch tree, `exp_machinula.diff` (the 19 trial built-ins), `exp_totus.txt`, `exp_histogramma.txt`; `probatio_zzsaltus.c` and stdout pairs |
| `explorator_reentrans.md` | `sonda/nidus.c` (nesting probe); `lib.medulla` (lowered lib/), `scripta/census.py`, `clausura.py`, `monstratores.py` |
| (census, this file) | `census.c` (launcher copy), `census.sh`, `census.tsv` (module, function, verdict, cause) |

Ledger: parcum 01M6H28D (credo not interpretable); desiderata
01M7DG3J (callbacks), 01M7DG3N (re-entrant machinula), 01M7DG3S
(cursor native lane), 01M7DG3W (sessio caching), 01M7DG3Z (backend
leftovers).

## AUDIENDA (not verified)

- Whether each of the 19 trial built-ins is necessary.
- The native backend on any credo path: no suite was compiled
  natively; libc setjmp called from native code is untested.
- CREDO_NON_PENDET and CREDO_RUIT_CUM with a real signal under the
  interpreter; CREDO_VERDICTA; CREDO_ORDO and CREDO_SECTIO filters.
- The 20 timeouts at the default 30 s ceiling and without load.
- The 280 subsystem suites: the cursor does not enumerate them.
- Whether an extra `lib/credo_<v>.c` would break tools that glob
  `lib/*.c`.
- No probe ran with a real Machinula nested under native code; facts
  13 and 17-19 are reasoning from source.
- Whether a jump across libc's qsort frames is safe.
- The call-graph census is name-based over a lib-only world; the
  refusal census is over the whole world but resolves functions by
  name (file-static names are module-qualified).
- The table-row idea for pure built-ins (§II).
- sessio and colloquium with native code or nesting were not read.
