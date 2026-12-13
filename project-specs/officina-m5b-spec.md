# OFFICINA M5b — latitudo

*Designed with Fran 2026-11-14 in quinta, the day M5 closed. Written
from `officina-m5b-fundamenta.md` (three grounding passes) and
`officina-m5b-interrogatio.md`. Fran decided the order of slices (A1),
the two ratchets (A2), vendor code as its own project (B4) and the
slice 3 design (D1, D6). The remaining choices, cited as (B1), (C2),
..., are Claude's recommendations that Fran accepted as a whole
without reviewing each; they return with each task's header text.
Latin names are proposals until then.*

*Fran's direction (2026-11-14): breadth before speed. Make the test
suites runnable, then native calling interpreted code, then the small
refusals.*

## I. Intent

M5 built a native backend that is correct on what it accepts and is
exercised by one suite of its own. M5b makes the rest of the monorepo
exercise it. Two numbers define the work, both measured today
(fundamenta facts 1 and 4):

- **0 of 476** root suites run in the interpreter;
- **85%** of library functions compile natively.

M5b raises both, in three slices. Each slice ends with a measured bar
that becomes a gate.

## II. Goals

1. **Slice 1 - suites run interpreted again.** The cursor passes a
   pinned number of root suites, unmodified, with stdout equal to the
   native run.
2. **Slice 2 - the backend accepts what the library is made of.**
   Narrow-type operations, mutual recursion and the missing host
   functions stop being refusals; a standing census reports the share.
3. **Slice 3 - suites run natively.** Native code can call
   interpreted code, so one refused function no longer keeps its
   callers interpreted, and the cursor gains a native lane. Specified
   after slices 1-2 (D6).

## III. Non-goals

- Optimization of generated code (address folding, adrp): ledger
  01M7DG3Z, waiting for a measurement that asks for it.
- Object files, Mach-O, x86-64, debug info, caching of native code.
- The 280 subsystem suites (`*/probationes/`): the cursor enumerates
  root suites only.
- Asynchronous callbacks (signal, sigaction handlers).
- Running vendor C (sqlite, bearssl) through the toolchain. Fran
  wants it, as its own project (B4; ledger desideratum 01M7DZE7). The
  84 suites behind sqlite and 8 behind bearssl stay red by name in
  M5b and are that project's bar.

## IV. Anti-goals (failure even if it "works")

- **A suite is edited to pass.** The corpus bar is suites UNMODIFIED.
- **A false pass.** A halt inside a forked child that credo reads as a
  clean exit (fundamenta fact 8) is worse than a red suite.
- **A second credo that drifts.** If interpreted runs use a different
  credo than native runs, the differential compares two things.
- **A built-in that breaks replay.** Anything with state bypassing the
  bridge, or a process/time call not covered by the session refusal
  flags.
- **A silent difference** between interpreted and native: every one is
  fixed in both or NAMED, as in M5.
- **A bar that can go down unnoticed.** Both counts are ratchets.

## V. Proposed design

### Slice 1 - credo in the interpreter

- **Bridge, do not fork credo (B1).** Add the host functions credo
  needs as built-ins; `lib/credo.c` is untouched. Proven sufficient
  with 19 trial built-ins (fact 5). The set is trimmed to what is
  necessary and each gets a test.
- **setjmp / longjmp as interpreter built-ins** (fact 6): a jump
  record is (frame count, stack cursor, resume position, destination
  register); longjmp truncates the frame list and resumes. Named
  refusals: a buffer whose frame has returned, a buffer not written by
  setjmp. Halt text for both is decided with the header.
- **Honest process assertions (B2).** In a forked child, an
  interpreter halt ends the child the way the native program would
  have ended: VITIUM raises the matching signal; DECIPULA and SISTERE
  leave with a distinct non-zero exit that credo's parent reads as a
  failure. The rule lives in the cursor's child, not in credo.
- **Sessions (B3).** fork, kill, waitpid and the directory calls are
  refused under the existing session flags.
- **Shared pure built-ins:** memchr, strcat, strrchr, exp, ceil,
  fputs, fgetc and the assert hook, chosen by the two censuses
  (facts 2 and 9). Whether these can be table rows without a
  hand-written bridge is checked first (C5).
- **The NEON path (B6):** the interpreter's world does not define
  `__ARM_FEATURE_SHA2`; sigillum lowers its scalar path.
- **The `sizeof` SISTERE (B5):** demissio evaluates the cases the
  sweep found (45 suites).
- **The world (B4):** a header is omitted only when its own
  implementation is vendor, macOS-only or too large; house code above
  a vendor library stays and traps by name at the vendor call. The
  suites behind vendor code are listed by name as waiting for the
  vendor project (B4).
- **Stdout lane:** goldens re-pinned with captare; the three named
  exclusions reviewed.

### Slice 2 - backend breadth

- **Narrow operations (C1).** Compare and arithmetic on 8/16-bit
  types are done in 32 bits with the operands extended by their
  signedness and the result truncated on store, as the interpreter
  does. The differential suite gains narrow rows at the edges
  (0, -1, 127, 128, 255, 32767, 32768, 65535).
- **Mutual recursion (C2).** The functions of a recursion group are
  compiled together: entries reserved first, bodies emitted, calls
  inside the group resolved to the reserved entries. If any member is
  refused the whole group is refused, with the member named.
- **Refusal texts (C3).** "vocat $x interpretatum" keeps meaning a
  house function that is not native; a host function with no built-in
  gets its own text.
- **Missing host functions.** The remaining entries of the census
  list (close, open, read, write, clock_gettime, pipe, poll, ...) are
  added through the bridge, in order of functions unblocked, until the
  bar is met. Each is a public surface (session refusals, layout
  certification where a struct is involved).
- **The census (C4):** `officina/census_nativus.sh` prints compiled /
  refused and the root causes, from the same world the cursor uses.

### Slice 3 - native calls interpreted (outline only)

Decided direction (D1, D6), to be specified after slice 2; the
details (D2-D5) are recommendations:
a re-entrant `machinula_vocare`; bridge-style direct calls from
native code to an interpreted callee; each boundary recorded so halt
reports stay ordered; a depth counter with an honest halt; qsort and
bsearch as built-ins with a host comparator; stepping inside nested
interpreted code and custodia on host-stack addresses as named
limits; then `cursor.sh -nativum`.

## VI. Acceptance (the bar)

Numbers marked (measured) are today's. The two counts are ratchets
(A2); each slice's plan sets its target.

1. **Cursor, interpreted:** passing root suites 0 (measured) ->
   at least the 92 of the trial sweep, plus what memchr and the
   `sizeof` fix release; 0 false passes; the count pinned as a
   ratchet.
2. **Stdout lane:** every passing suite has a golden; 0 differ outside
   the named exclusions.
3. **probatio_credo_processus passes interpreted** (the honesty test
   for B2), and a planted halt in a CREDO_NON_RUIT child is red.
4. **setjmp/longjmp:** a suite aborting a section through
   CREDO_NECESSE several frames deep prints the same bytes as the
   native binary.
5. **Census:** 85% (measured, 6,754 / 7,926) -> target set in the
   slice 2 plan; pinned as a ratchet. No refusal with the old ambiguous text.
   MEASURED 2026-12-12 (slice 2 RELATIO): 88.8% (11,614 / 13,068; the
   world grew, so 85% of 7,926 is not comparable; first census run
   77.2%). Pinned at 88 by gate `census-nativus`. "vocat $x
   interpretatum" now only means a refused house function; a callee
   outside the linked world reads "vocat $x: aedificatum deest".
6. **Differential suite:** narrow-type rows and a mutual-recursion
   fixture (the present `recusanda.c` becomes a compiled case; a new
   fixture is needed for the launcher's refusal example).
   MET 2026-12-12: narrow rows at the edges (II.7); `circulus.c`
   compiled as a group (II.8); `recusanda.c` stays the refusal
   example by calling setjmp.
7. **Every gate green** at each commit, plants red for each new
   assertion, as in M5.

## VII. Left to the builder

- The exact built-in list for slice 1 (necessary subset of the 19).
- Latin names of new built-ins' bridge functions, halt texts for the
  jump refusals, the name of the new refusal text.
- Where the jump record lives (inside the caller's `jmp_buf`, which
  is `int[48]` in the interpreter's headers, or beside it).
- How a recursion group is found (the call-graph pass exists in
  officina_medulla_fluxus or is new).
- Task cut. A plan is written per slice.

## AUDIENDA (not verified)

Everything in fundamenta's AUDIENDA applies. In addition:
- that the trimmed built-in set still reaches 92;
- that narrow operations in 32 bits match the interpreter in every
  case (the interpreter's own narrow semantics were not re-read);
- that compiling a group together fits the backend's one-function
  compile path without touching the canonical walk;
- that softening the world's omission rule does not re-introduce the
  link collision fixed in M5 T0.
