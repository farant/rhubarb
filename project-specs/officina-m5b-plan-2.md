# OFFICINA M5b Implementation Plan, slice 2 — the oracle repaired, the backend widened

> **Execution:** inline in this session, one task per turn, each
> approved by Fran (the house rule; it replaces the skill's
> subagent-driven default). Steps use checkbox (`- [ ]`) syntax.

**Goal:** the interpreter and the native binary agree on every root
suite that reaches its end, the native backend accepts narrow
operations and recursion groups, the host functions that stop the
most suites and functions are built in, and a standing census pins
the native share as a gate.

**Architecture:**
- First the interpreter as oracle: three causes behind five suites
  whose assertions fail interpreted and pass native (found
  2026-11-30, section "Found before the plan").
- Then the measuring tool (the census), so that the host-function
  tasks are ordered by numbers taken after slice 1.
- Then breadth: host functions through the bridge, narrow operations
  and recursion groups in the backend, the refusal text split.
- Both counts end as ratchets: the cursor list grows, the census
  share becomes a gate.

**Tech Stack:** C89 + latina.h, credo, officina pipeline (silva ->
demissio -> medulla -> machinula -> dorsum), clang as oracle for
layouts (`officina/auspex_posix.sh`), for native stdout
(`officina/captare.sh`) and for the differential suite
(`probatio_officina_nativum.c`).

**Spec:** project-specs/officina-m5b-spec.md (V "Slice 2", VI.5-VI.7).
Grounding: officina-m5b-fundamenta.md (F#). Decisions:
officina-m5b-interrogatio.md (C1-C5 are PROPOSITA, confirmed or
changed with each task's header text). Input: officina/phase-log.md
"M5b sectio I ... RELATIO" (the red table); ledger park 01M8QDNV.

## Found before the plan (2026-11-30, read-only pass)

Five suites fail assertions interpreted and pass native. Causes:

1. **`offsetof` in a static initialiser evaluates to 0, silently.**
   The lexicon defines `offsetof(T, m)` as
   `((size_t)&(((T*)0)->m))` (silva/fontes/systema_c89.h:32).
   Inside a function the value is right; as the initialiser of a
   static object (scalar or table field) the image holds 0.
   Reproduced in nine lines (`static const size_t s = offsetof(T,
   c);` gives 0, 8 expected). The scalar branch of
   `_imaginem_scribere` (officina_demissio.c, about :1700-1800)
   has three attempts (integer constant, relocatable address,
   stripped NULL constant); which one yields 0 is not yet known.
   Suites: sonitus (lib/sonitus.c:25, one table), calendarium
   (lib/calendarium_liturgicum.c:927, twenty entries). cantus renders
   through the sonitus parameter table and is EXPECTED to follow;
   not proven.
2. **`HUGE_VAL` is `1e308` in the lexicon** (systema_c89.h:550).
   Native `strtod("1e400")` returns infinity and equals the host's
   `HUGE_VAL`; interpreted, `f == HUGE_VAL` is false. Suite: json
   (lib/json.c:1216).
3. **clang fuses multiply-add on arm64; the interpreter does not.**
   lib/glyphae_ductae.c decides a pixel by `minima < crassitudo /
   2.0` at an exact tie. Proven: the native suite built with
   `-ffp-contract=off` fails the same two assertions the interpreter
   fails. The interpreter follows plain IEEE; the pinned pictures
   depend on the fused result. Suite: glyphae_ductae.

## Global Constraints

**House rules**
- Latin identifiers (`./oratio/vocabula.sh -nova` -> NOVA 0; prefer
  renaming over glossary). latina.h macros are never identifiers,
  struct fields and locals included.
- i32/i64 are UNSIGNED; chorda is not NUL-terminated; 72-byte lines;
  full warning flags.
- New C files through `./silva/scribe.sh`; each touched C file examen
  ACCIPE and formator back to baseline. Officina and silva source
  edits: formator the fontes BEFORE the amalgam is regenerated
  (`./tools/amalgama_excludenda_generare.sh officina` and
  `./officina/amalgamare.sh`; `./silva/amalgamare.sh`, then
  `./tools/aedilis_struere.sh` and `./tools/fabrica_struere.sh`).
- Lexicon edits (`silva/fontes/systema_posix.h`, `systema_c89.h`):
  certified by `./officina/auspex_posix.sh`, logged in
  `silva/fontes/systema_posix.worklog.md`.
- New `.c` fixtures: `./silva/examen_vectis.sh -corpus` holds
  (VECTIS TENET) before commit. A new gate script: `git add -N`
  before commissio, and a row in `pythonica/silva.py` PORTAE.

**Workflow**
- Each task's HEADER TEXT (new built-in names, halt and refusal
  texts, option names, file formats) goes to Fran before code.
- TDD: red first. After green, a COMPILING plant per new assertion
  (`silva.planta`); sources byte-identical after, backups under
  `officina/build/`.
- Commit only on Fran's word, one commit per task, via
  `silva.commissio(..., opus=<ledger id>)`; deferred gates after,
  tree frozen while they run.
- After every task that touches the interpreter or the lexicon: the
  full cursor sweep, its line in the task's phase-log entry, and
  `./officina/cursor_porta.sh` green. A suite the task releases is
  added to `fixa/cursor_transitus.txt` only by Task 10's rule.

**Slice boundaries**
- Suites and `lib/credo.c` are not edited (spec IV). The one
  exception this plan can propose is Task 3's decision; it is Fran's.
- Stateful built-ins go through the bridge row (third field NIHIL),
  set errno back with `_errno_retro`, note reads and writes with
  `lectiones_notare`, and state their session behaviour: refused by
  a named flag with text `"<nomen> in sessione recusatum"`, or
  allowed.
- NOT in this slice: `qsort` and any host function that calls back
  into interpreted code (14 suites; slice 3, or a house sort over a
  plain array beside `xar_ordinare` - Fran's choice, ledger
  01M7DG3J); sockets and name resolution (20 suites); vendor C (105
  suites, ledger 01M7DZE7); speed work for the 22 timeouts beyond
  telling slow from hung (Task 10).

## Review Focus

1. **An address constant in a static initialiser that demissio
   cannot place.** Expected: the right value or a named SISTERE
   ("initiator staticus inaestimabilis"), never a zero in the image.
   Test: Task 1, fixture `adresses.c`, the form
   `(size_t)&((T*)0)->a.b[2]` and a form that must be refused.
2. **A narrow operand at the edge of its type** (255 + 1 in an
   unsigned char, -128 - 1 in a signed char, 65535 * 65535 in
   unsigned short). Expected: native equals interpreted for every
   edge pair. Test: Task 7, the narrow rows.
3. **A recursion group with one member the backend refuses.**
   Expected: the whole group runs interpreted, the refusal names the
   member; never a native caller jumping to an entry that was
   reserved and not emitted. Test: Task 8, fixture `circulus.c`.
4. **A descriptor built-in inside a session** (`open`, `pipe`,
   `fcntl`). Expected: refused by name under the session flag;
   replay never reopens a file on its own. Test: Task 5, session
   section.
5. **`sscanf` with a conversion the built-in does not implement**
   (`%n`, `%[`, a width on `%s` larger than the buffer). Expected: a
   named halt ("sscanf: conversio non sustenta: %x"), never a write
   through a pointer of the wrong width. Test: Task 6.

---

### Task 1: address constants in static initialisers (`offsetof`)

**Files:**
- Modify: `officina/fontes/officina_demissio.c` (`_imaginem_scribere`
  scalar branch) and, if the evaluator is the place,
  `silva/fontes/silva_c89_semantica.c`
  (`silva_c89_constans_aestimare`); amalgams of whichever is touched.
- Create: `officina/probationes/fixa/adresses.c` and its golden
  `adresses.medulla`.
- Test: `probatio_officina_demissio.c`, `probatio_officina_machinula.c`.

**Interfaces:**
- Produces: a static initialiser of the form `&((T*)0)->path`
  (members, `.`, `->` on the null base, constant subscripts), with
  or without an integer cast, is written as the member's offset. Any
  other address constant demissio cannot place stays a named
  SISTERE.

- [ ] **Step 1: find the branch.** With the nine-line reproduction,
  determine which of the three attempts writes 0 and why it reports
  success. Record it in the demissio worklog. If the silva evaluator
  returns success with 0 for `&` on a null-based member path, the
  fix is there (and `sizeof`-style: the oracle pin may need to move;
  say so in the header text before touching silva).
- [ ] **Step 2: Write the failing tests.** Fixture functions with
  clang-fixed values: `f_scalaris` (static `size_t` = offsetof of the
  third float -> 8), `f_tabula` (table of `{name, offsetof, float}`,
  entry 2 -> 8), `f_nidus` (`offsetof(T, a.b[2])` -> the clang
  value), `f_localis` (inside a function -> 8, already right).
  Demissio section `"adresses staticae"`: the image bytes at the
  field offsets. A source that takes `&` of a local in a static
  initialiser -> SISTERE by name.
- [ ] **Step 3:** -> FRACTA. **Step 4:** implement.
- [ ] **Step 5:** green; `cursor.sh -plagula` on probatio_sonitus,
  probatio_calendarium, probatio_cantus: record which pass. If
  cantus does not, read its first failing assertion and report
  before going on (it becomes its own task or a named item).
  `probatio_unitates` ("initiator staticus inaestimabilis"): read
  the initialiser; fix if it is the same family, name it otherwise.
- [ ] **Step 6: Plants:** offset of the first member returned for
  every member; the cast dropped (pointer-typed result); subscript
  ignored; the refusal case accepted. All red, IDEM.
- [ ] **Step 7:** sweep, gate, commit on Fran's word.

### Task 1b: absent external data halts by name (added 2026-11-30)

Added after Task 1 by Fran's decision: Task 1 left a use of an
incomplete object from ANOTHER module uncaught, and the linker gives
every unresolved external a 16-byte trap record among the globals,
which a data read takes for the data (ledger wish 01M7NECY: three
unnamed faults in the sweep, one interpreter crash in slice 1).

**Files:**
- Modify: `officina/fontes/officina_conexio.{c,h}`,
  `officina/fontes/officina_regio.{c,h}`,
  `officina/fontes/officina_machinula.c`,
  `officina/fontes/officina_demissio.c`; `officina/amalgama/officina.h`
  by hand, amalgam regenerated.
- Test: `probatio_officina_conexio.c`, `_machinula.c`, `_demissio.c`,
  `_lanceatores.c`.

**Interfaces:**
- Produces: an unresolved external with no function signature is
  ABSENT DATA: `conexio_numerus_absentium`,
  `conexio_absens_obtinere`; its address lies in a range reserved
  unreadable (`regio_absentiam_reservare`, one 4 GiB slot per
  symbol). Any interpreted read or write through it halts VITIUM
  `datum externum non solutum: <titulus>`. A call to it keeps
  `decipula vocata: <titulus>`.
- demissio does not define a non-static global whose image is
  incomplete (Task 1's rule across modules). The medulla text format
  gains no word.
- Named limit unless cheap: natively compiled code touching absent
  data comes back as the existing unnamed memory fault.

- [ ] **Step 1: Write the failing tests.** conexio `"data externa
  absentia"`; machinula `"datum externum absens"` (read, write, an
  index 5,000,000 bytes in, a second symbol, an untouched function);
  demissio `"imago manca exportata"`; lanceatores `"cursor datum
  absens"` (probatio_speculum).
- [ ] **Step 2:** -> FRACTA. **Step 3:** implement; measure the
  interpreted column of `./officina/mensura_nativa.sh` before and
  after (one more comparison per memory access) and report it.
- [ ] **Step 4:** green; sweep; gate.
- [ ] **Step 5: Plants:** range check off; slots overlapping (second
  symbol named as the first); signature ignored (a function external
  becomes absent data); incomplete exported global still defined.
  All red, IDEM.
- [ ] **Step 6:** commit on Fran's word.

### Task 2: `HUGE_VAL` is infinity

**Files:**
- Modify: `silva/fontes/systema_c89.h` (`HUGE_VAL`),
  `silva/fontes/systema_posix.worklog.md`.
- Test: `probatio_officina_machinula.c`; `officina/auspex_posix.sh`
  if it can certify a floating constant (check; if not, the test
  below is the certification).

**Interfaces:**
- Produces: `HUGE_VAL` evaluates to +infinity interpreted and
  native; `strtod("1e400", 0) == HUGE_VAL` and
  `strtod("-1e400", 0) == -HUGE_VAL` hold.

- [ ] **Step 1:** decide the spelling with the header text. The
  candidates are a constant expression the evaluator folds to
  infinity (`(1e300 * 1e300)`), or a built-in name. Check first what
  demissio does with an overflowing floating constant expression,
  in a function body and in a static initialiser.
- [ ] **Step 2: Write the failing tests.** Machinula section
  `"huge_val"`: the two equalities above; `HUGE_VAL > 1.7e308`;
  a static `double` initialised with `HUGE_VAL` is infinite.
- [ ] **Step 3:** -> FRACTA. **Step 4:** implement; grep the corpus
  for other uses of `HUGE_VAL` and `1e308` in the lexicon
  (`DBL_MAX`, `FLT_MAX` must stay finite and exact - add both to the
  section).
- [ ] **Step 5:** green; `cursor.sh -plagula
  probationes/probatio_json.c` passes.
- [ ] **Step 6: Plants:** `HUGE_VAL` back to 1e308; `DBL_MAX` made
  infinite. Both red, IDEM.
- [ ] **Step 7:** sweep, gate, commit on Fran's word.

### Task 3: fused multiply-add - a decision, then its record

This task starts with a question to Fran, not with code.

**The fact:** clang contracts `a * b + c` to one fused instruction on
arm64 by default. The interpreter (and the native backend, which
takes the interpreter as oracle) does not. A result that depends on
the last bit differs; one suite shows it today.

**Options to put to Fran, with a measurement for each:**
- (a) NAME it: the difference is recorded in the spec's list of
  named differences; probatio_glyphae_ductae gets a line in a new
  named-difference list the cursor prints (`DIFFERENTIA NOMINATA
  (contractio fluitans)`) instead of EXITUS 1. Cheapest; the suite
  stays red by name.
- (b) Build house code with `-ffp-contract=off`
  (`tools/vexilla.sh`): native becomes plain IEEE everywhere, equal
  on any compiler and platform. Cost: every pinned floating-point
  output in the monorepo may move. Measurement before deciding: a
  full `./compile_tests.sh` and the subsystem runners with the flag,
  counting the suites that change.
- (c) Make the one comparison in glyphae_ductae robust to the last
  bit (a library edit, not a suite edit).

**Files (depend on the choice):** (a) `cursor.c`,
`officina-m5b-spec.md`; (b) `tools/vexilla.sh` and whatever moves;
(c) `lib/glyphae_ductae.c`.

- [ ] **Step 1:** run the measurement for (b) in the background and
  report the count with the three options.
- [ ] **Step 2:** Fran decides. **Step 3:** red test for the chosen
  behaviour, implement, plants, sweep, commit on Fran's word.

### Task 4: the census (`officina/census_nativus.sh`)

**Files:**
- Create: `officina/instrumenta/principalia/census_nativus.c`
  (`./silva/scribe.sh`), `officina/census_nativus.sh` (launcher,
  pattern of `cursor.sh`), `officina/census_nativus_fontes_generata.sh`
  (by aedilis).
- Test: `probatio_officina_lanceatores.c`.

**Interfaces:**
- Consumes: `bibliothecae_mundum_totum` (the cursor's world, same
  lexicon via `officina_lexicon_componere`),
  `machinula_nativum_compilare`.
- Produces: `./officina/census_nativus.sh` prints one line per
  refusal root cause, sorted by count, and
  `=== CENSUS NATIVUS: N compilatae | M recusatae / K (P%) ===`.
  `-tsv <via>` writes `modulus<TAB>functio<TAB>verdictum<TAB>causa`.
  `-minimum <P>` exits 1 if the share is below P (Task 10's gate
  uses it). A function refused only because a callee is refused
  counts under the callee's root cause, as F-III did.

- [ ] **Step 1: Write the failing tests.** lanceatores `"census
  nativus"`: the summary line matches the pattern; K is above 7000;
  the tsv has K lines; `-minimum 101` exits 1 and `-minimum 1`
  exits 0.
- [ ] **Step 2:** -> FRACTA. **Step 3:** implement.
- [ ] **Step 4:** green; record the table in the phase-log beside
  the 11-14 numbers (6754 / 7926, roots: built-in absent 617,
  narrow operation 353, mutual recursion 202). The table orders
  Tasks 5 and 6: a host function enters them if it stops at least
  one listed-or-passing suite or at least 5 functions.
- [ ] **Step 5: Plants:** refused counted as compiled; `-minimum`
  compares the wrong way; root cause not propagated. All red, IDEM.
- [ ] **Step 6:** commit on Fran's word.

### Task 5: host functions I - descriptors and processes

**Files:**
- Modify: `officina/fontes/officina_machinula.c` (+ `.h` for any new
  refusal flag), amalgam; `silva/fontes/systema_posix.h` where a
  declaration or constant is missing.
- Test: `probatio_officina_machinula.c`, `probatio_officina_sessio.c`,
  `probatio_officina_nativum.c` (one bridged call from native code).

**Interfaces:**
- Produces built-ins, each a bridge row: `open` (two and three
  arguments), `close`, `read`, `write`, `pipe`, `dup2`, `chmod`,
  `fcntl` (F_GETFL, F_SETFL, F_GETFD, F_SETFD only; another command
  halts by name), `poll`, `system`. The final list is the red
  table's (pipe 23, open 10, chmod 6, poll 3, system 2, fcntl 1)
  plus what Task 4's table adds; names not on either are left out.
- `signal` is NOT added: handlers are asynchronous callbacks (spec
  III). `signal(x, SIG_IGN)` and `SIG_DFL` only, if probatio_manus
  needs no more; a function-pointer handler halts with
  `"signal: tractator in machinula non sustentus"`.
- Sessions: all of the above refused under the descriptor/process
  flags.

- [ ] **Step 1: Write the failing tests.** Machinula section
  `"descriptores"`: a pipe round trip through write and read; open
  of a credo-area file, read back; open of a missing file gives -1
  and errno ENOENT; chmod then stat shows the mode; poll on a pipe
  with data returns 1 and POLLIN; fcntl F_SETFL O_NONBLOCK then a
  read on the empty pipe gives EAGAIN. Session section: each name
  refused by text. Layout rows in `auspex_posix.sh` for `struct
  pollfd`.
- [ ] **Step 2:** -> FRACTA. **Step 3:** implement.
- [ ] **Step 4:** green; sweep; the census again (both numbers in
  the phase-log).
- [ ] **Step 5: Plants:** one per built-in on its return value or
  errno, one on a session refusal. All red, IDEM.
- [ ] **Step 6:** commit on Fran's word.

### Task 6: host functions II - libc

**Files:** as Task 5.

**Interfaces:**
- Produces built-ins: `sscanf` (conversions `%d %i %u %x %ld %lu
  %lld %llu %f %lf %c %s` with optional width and `*`; the count of
  assignments returned; anything else halts with `"sscanf:
  conversio non sustenta: %<c>"`), `clock_gettime` (CLOCK_REALTIME,
  CLOCK_MONOTONIC; session: refused under the time flag like
  `time`), `strncat`, `ungetc`, `log`, `log10`, `atan2` (pure rows),
  `tmpfile`.
- Named, not built: `vfprintf` (a `va_list` crossing the bridge),
  `mmap`, `__atomic_store_n`: one suite each; each gets a line in
  the RELATIO with its cause.

- [ ] **Step 1: Write the failing tests.** Machinula section
  `"sscanf"`: each conversion once, a mixed format, a short input
  (returns the count so far), `%*d`, and the two refusals of Review
  Focus 5. Section `"libc II"`: the others, `clock_gettime` only for
  monotonic non-decrease and a plausible epoch. `struct timespec`
  certified.
- [ ] **Step 2:** -> FRACTA. **Step 3:** implement.
- [ ] **Step 4:** green; sweep; census.
- [ ] **Step 5: Plants:** per conversion family (integer width,
  float width, string width), per pure row. All red, IDEM.
- [ ] **Step 6:** commit on Fran's word.

### Task 7: narrow operations in the backend (C1)

**Files:**
- Modify: `officina/fontes/officina_dorsum.c`, amalgam.
- Create: `officina/probationes/fixa/nativum/angusta.c`.
- Test: `probatio_officina_nativum.c`.

**Interfaces:**
- Produces: compare and arithmetic on 8- and 16-bit operands are
  compiled: operands extended to 32 bits by their signedness, the
  operation done in 32 bits, the result truncated on store, as the
  interpreter does (re-read the interpreter's narrow semantics
  first - AUDIENDA of the spec). The refusal that covered them
  disappears from the census.

- [ ] **Step 1:** read how machinula executes each narrow op
  (compare, add, sub, mul, div, rem, shifts, bitwise) and write the
  rule per op in the dorsum worklog before code.
- [ ] **Step 2: Write the failing tests.** Section `"angusta"`:
  for each op and each of signed/unsigned char and short, all pairs
  from the edge set (0, -1, 127, 128, 255, 32767, 32768, 65535)
  through the differential harness; class AEQUALE required for
  every row; the fixture's functions are no longer refused.
- [ ] **Step 3:** -> FRACTA. **Step 4:** implement.
- [ ] **Step 5:** green; census (the narrow root cause at 0, or the
  remainder named).
- [ ] **Step 6: Plants:** wrong extension (zero for signed), no
  truncation on store, compare done in 64 bits. All red, IDEM.
- [ ] **Step 7:** commit on Fran's word.

### Task 8: recursion groups (C2)

**Files:**
- Modify: `officina/fontes/officina_dorsum.c` (the compile entry and
  the pending mark at :74 and :3694), possibly
  `officina_medulla_fluxus.c` if the group is found there; amalgam.
- Create: `officina/probationes/fixa/nativum/circulus.c`; a new
  refusal example to replace `recusanda.c` in the launcher test.
- Test: `probatio_officina_nativum.c`, `probatio_officina_lanceatores.c`.

**Interfaces:**
- Produces: functions that call each other in a cycle are compiled
  as a group: entries reserved, bodies emitted, calls inside the
  group bound to the reserved entries. If any member is refused,
  no member is installed and the refusal reads `"circulus: $<membrum>
  recusatum: <causa>"`.

- [ ] **Step 1:** decide with the header text how the group is
  found (a call-graph pass in fluxus, or discovery during the
  compile walk using the pending mark).
- [ ] **Step 2: Write the failing tests.** Section `"circulus"`:
  `par`/`impar` mutual recursion for 0, 1, 10, 1001 -> AEQUALE and
  both native; a three-member cycle; a cycle with one member that
  uses a refused construct -> all three interpreted, the text names
  the member; a self-recursive function still compiles as before.
- [ ] **Step 3:** -> FRACTA. **Step 4:** implement.
- [ ] **Step 5:** green; census.
- [ ] **Step 6: Plants:** a group member installed although another
  was refused; a call bound to the wrong entry; the group's refusal
  text without the member. All red, IDEM.
- [ ] **Step 7:** commit on Fran's word.

### Task 9: the refusal text split (C3)

**Files:** `officina/fontes/officina_dorsum.c` (:828, :3741),
amalgam; `probatio_officina_nativum.c`; `census_nativus.c` (the two
root causes counted apart).

**Interfaces:**
- Produces: `"vocat $x interpretatum"` only when `x` is a house
  function that is not native; a host function with no built-in
  gives `"vocat $x: aedificatum deest"`. No refusal carries the old
  text for the second case (spec VI.5).

- [ ] **Step 1: Write the failing tests.** Section `"recusatio
  nominata"`: a function calling an undeclared-as-built-in host
  function -> the new text; a function calling a refused house
  function -> the old text. Census: two separate lines.
- [ ] **Step 2:** -> FRACTA. **Step 3:** implement. **Step 4:**
  green. **Step 5: Plants:** texts swapped. Red, IDEM.
- [ ] **Step 6:** commit on Fran's word.

### Task 10: the ratchets

**Files:**
- Modify: `officina/probationes/fixa/cursor_transitus.txt`;
  `pythonica/silva.py` (PORTAE).
- Create: `officina/census_porta.sh` (gate `census-nativus`, merge
  tier, covers `officina/fontes/*`, `silva/fontes/*`, `lib/*.c`,
  `include/*`), `officina/probationes/fixa/census_minimum.txt` (one
  number).

**Interfaces:**
- Produces: gate `census-nativus` = `census_nativus.sh -minimum
  $(cat census_minimum.txt)`. The pinned number is the measured
  share rounded DOWN to a whole percent; the target is set here from
  the measurement (spec VI.5), not guessed now.
- The cursor list grows by the slice 1 rule (three consecutive full
  sweeps, under 10 s, stdout `idem`). Suites removed, if any, get a
  `#` line with the cause.

- [ ] **Step 1:** three full sweeps and one with `-mora 300`. The
  long one tells slow from hung for the timeouts: each of them gets
  its time or "non finita CCC s" in the phase-log.
- [ ] **Step 2:** rebuild the list; run `cursor_porta.sh`; time it
  on a cold tree (`officina/build/captare_bin` removed by hand) -
  the number slice 1 left unmeasured.
- [ ] **Step 3:** the census gate; a launcher test `"census porta"`
  with a temporary minimum above the share (exit 1) and the real
  file (exit 0). Plants: the comparison inverted. Red, IDEM.
- [ ] **Step 4:** commit on Fran's word.

### Task 11: RELATIO

**Files:** `officina/phase-log.md` (slice 2 RELATIO: both counts
before and after each task; the red table again; what is named),
`officina/CLAUDE.md` (the census, the second gate), the spec's
acceptance VI.5 and VI.6 marked with the measured numbers, the
ledger (park 01M8QDNV updated or closed; what remains filed for
slice 3).

- [ ] **Step 1:** the tables from Task 10's sweeps and the last
  census.
- [ ] **Step 2:** ledger. **Step 3:** every gate green; commit on
  Fran's word; slice 3 is specified from what is left (callbacks:
  `qsort` first).

---

## Self-review notes

- **Spec coverage:**

  | spec item | task |
  |---|---|
  | IV no silent difference | 1, 2, 3 |
  | V narrow operations (C1) | 7 |
  | V mutual recursion (C2) | 8 |
  | V refusal texts (C3) | 9 |
  | V missing host functions | 5, 6 |
  | V the census (C4) | 4 |
  | VI.5 census pinned, target set | 10 |
  | VI.6 differential rows, recursion fixture | 7, 8 |
  | VI.7 gates, plants | every task |

- **Not verified when this was written (carry into the tasks):**
  that cantus follows from Task 1; which demissio branch writes the
  zero; that an overflowing constant expression folds to infinity;
  how many suites move under `-ffp-contract=off`; the present
  census (the 11-14 numbers predate about twenty built-ins); that
  `sscanf`'s listed conversions cover the nine suites that stop
  there (read their formats in Task 6 Step 1); that compiling a
  group fits the one-function compile path (spec AUDIENDA).
- **Order.** 1-3 first because the backend is judged against the
  interpreter. 4 before 5-6 because they are ordered by its table.
  7-9 are independent of 5-6 and of each other; 10 needs all.
- **Size.** Eleven tasks. 5 and 6 are the widest (about ten
  built-ins each); either may be split at its header text if the
  census adds names.
