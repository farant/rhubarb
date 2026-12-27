# interpretare — worklog

## 2026-07-10 — natus (instrumenta prima, tool 5 of 5)

The quick-hypothesis loop: `interpretare [-plagulae a,b,c]
<functio> [args...]` — lower the scoped lib/ TUs, generate a tiny
.medulla WRAPPER module (the inline-module pattern from
probatio_officina_machinula), link, run in machinula, print the
result by declared return type. The wrapper is TEXT (-textus dumps
it) — inspectable and reproducible, per sim-1 C3. No new machinula
surface at all.

**Bar met (known-answer smoke, all correct):**
- fasti_est_bissextilis 2024→1, 1900→0 (b32 path)
- fasti_dies_in_mense 2 2024→29, 2 1900→28 (s32 path)
- unda_sinus 0.25 1 1→1, 0.125 1 2→1.41421 (f32 args + return;
  CLI float literals get ".0" appended for the lector; args
  evaluated by PARAM type — the M2c lesson honored)
- ~2s per run with -plagulae scoping (vs the sputnik hunt's ~10min
  of scratch-file + fusor + read loop — the sim's promise held)
- halt report free on non-BENE, confirmed in the wild (instruction
  count + causa printed on the aggregate wild-write before the
  guard existed)

**Two real finds on birth day:**
1. **dilatare, not extendere** — f32→f64 widening is `dilatare`
   in the sealed vocabulary (extendere = INTEGER widening). The
   generator first emitted extendere.f32.f64; the LECTOR ACCEPTED
   IT LENIENTLY and preserved raw bits → f32 bits printed as f64
   denormal (5.26354e-315 = 0x3f800000 exactly). Fixed. NOTE for
   medulla_textus: the lector does not validate suffix pairs
   against the op family — a stricter check is a cheap future
   hardening (would have caught this at parse).
2. **Aggregate returns detected and REFUSED honestly** — the M1 C7
   convention (synthetic %reditus first param) is visible in the
   medulla signature; without the guard, calling fasti_computus
   (→Dies) wild-wrote through a garbage address. v0 refuses with
   the named deferral spelled out. Hex-dump support = the sealed
   deferral's other half, on pull.

**Composition proven during its own testing (organic, not
validation):** nexus found unda_sinus's real home (tempus.c, not
unda*), emitte showed the 3-param signature that explained a
wrong-looking 0, and interpretare's own not-found error suggests
the exact nexus command. The bench answers questions about itself.

**Rough edges (noted at the reach):**
- String-arg path proven via the $forma datum mechanism (identical
  code path); a user-facing char*-taking corpus function is rare
  in a chorda-house — untested live, note only.
- Runs in-process (no fork): a wild deref in the target segfaults
  the tool. Acceptable for a single-shot diagnosis instrument;
  cursor's fork armor exists where sweeps must survive.
- -plagulae filters lib/ only; probationes companions and fixture
  .c files unreachable (scalaria.c's pecunia_exemplum) — named,
  add probationes/ filtering if a real reach asks.

## 2026-07-11 — M3 chunk ②: lineae wired (collect-before-destroy)

_plagulam_demittere (both here and cursor.c — deliberate twins;
shared-loader refactor is a named chunk-⑤ question) gained a
MedullaLineae** out-param: demissio_lineas_colligere runs AFTER
demissio_currere succeeds, BEFORE silva_piscina_destruere — the
only window where the origo chain is walkable. lineae_mundi Xar
parallels moduli_mundi (appended together — indices stay aligned);
after machinula_creare every module gets machinula_lineas_praebere.
Halt reports here now carry [via:linea] call stacks (demo:
piscina_allocare(42,16) → piscina.c:141 ← piscina.c:348 ← main).
The wrapper module is honestly bare (textual medulla, origo NIHIL).

## 2026-11-14 — `-tempus`, and `-fons` with `-plagulae` (M5 T10)

- `-tempus` prints `[tempus  cursus N us  compilatio M us]` on stderr
  before the `[BENE ...]` line. N covers machinula_currere only, M the
  machinula_nativum_compilare call (0 without -nativum);
  CLOCK_MONOTONIC. World building (lowering, linking) is outside both
  on purpose: it is the same for the two modes and many times larger
  than a short run. `officina/mensura_nativa.sh` parses this line.
- `-fons <via> -plagulae a,b`: the given file plus the lib files
  matching the names (same substring scan as plain -plagulae). Before,
  -plagulae was silently ignored when -fons was given. `-plagulae
  fasti` also pulls lib/fasti_fontes.c (substring), harmless here.
- With a native target the instruction count is 3: only the wrapper
  `$main` is interpreted. The launcher test uses that as evidence the
  target really ran native.

## 2026-12-23 - M6 II.7a: -cursus, a program as a child (Windows too)

Plan-2 Task 7, decision D5. The POSIX cursor isolates each program
with fork and ends a hang with alarm; Windows has neither.

- New mode `-cursus <via>...`: the tool starts itself once per program
  with `-infans <via>` through lib/processus. The child loads that one
  file (plus `-plagulae` names), runs its `main`, prints one table row
  and exits with the cursor's codes (0, 40 bad exit, 41 stop, 42 trap,
  43 fault seen by the interpreter, 44 link or region). The parent
  holds the time limit and prints the table.
- A crash of the interpreter itself: the parent reads it from the
  child's end. POSIX: `RUINA (signum N)`. Windows: the exit code is the
  exception number, `RUINA (exceptio 0xC0000005 accessus)`.
- Time: `TEMPUS (>Ns)`. On Windows the job object ends the whole tree.
- The parent side is officina/instrumenta/proles_custodita.{h,c}, host
  neutral, so the Mac gates run the same code Windows runs.
- It lives in interpretare, not in a new tool: the child needs exactly
  interpretare's loading path, and a third copy of the 150-line
  lexicon setup (cursor.c has the second) was the alternative. On
  Windows `officina/cursor.sh` hands over to cursor_windows.sh, which
  maps `-plagula` to this mode and refuses the rest by name.
- Windows, function mode: `-mora` (default 60) cannot use alarm, so
  the tool reruns itself with `-sine-custode` under the same guard.
- The clock uses QueryPerformanceCounter on Windows; bibliothecae.c
  takes getpid from the Microsoft runtime.

Things to know:
- The machinula catches most bad pointers itself (null, low, unknown
  FILE, deep recursion all end as VITIUM). A real crash for the test
  needed a wild HIGH pointer: `(char*)((size_t)1 << 45)`.
- The child's output is captured and printed after it ends: the
  Windows body of lib/processus cannot let a child inherit the
  parent's output. Nothing streams while a program runs.
- The limit covers loading too, not only the run (0.1 s on the Mac).
- The child calls `proles_custodita_silere` so a crash opens no
  system dialog; without it a crashing child under ssh would wait for
  a window nobody sees.
- Measured on the Alienware: pass + crash + 3 s loop in 3.5 s total.
- Ubuntu (WSL2), first run: the crash section was red, the crashing
  child took over 60 s to die and the parent printed TEMPUS. Cause:
  core_pattern is a pipe there and the kernel sends the whole image,
  the reserved region included (the same thing cursor.c met in M6
  I.5). `proles_custodita_silere` now forbids the dump on Linux.

## 2026-12-24 - M6 II.8: replay of child output is binary

On Windows the child (`-infans`) writes its stdout in text mode: LF
becomes CR LF in the captured bytes. The parent then wrote those
bytes with fwrite to its own text-mode stdout and every CR LF became
CR CR LF. Interpreted output could never equal native output.
`_octetos_reddere` sets the stream to `_O_BINARY` for the replay and
restores the mode after. Test: probatio_officina_proles section
"salve" refuses "\r\r" (red on Windows first, 1 of 32).

`officina/scripta_paria.sh` is the consumer: it reads the table line
(`^<via> `, on stderr) for the exit code - PRAETERIIT = 0, `EXITUS n`
= n - and compares it with the native exit code. Three demos exit 1
on purpose (a failed self-check); they are pairs because both sides
exit 1 with the same text.

## 2026-12-25 - M6 II.9: include/ is walked first

Headers are supplied to the preprocessor by bare file name, first
seen wins (`_caput_praebere`, table `visa`). The walk was "." only,
in the order the host's directory listing gives. The tree holds
three files named latina.h; on Windows the fixture copy under
briar/probationes/fixa/ came first and shadowed include/latina.h
(no `enumeratio` there): 520 of 601 root suites failed to parse.
Now `_capita_praeparare(..., "include")` runs before the "." walk.
A header that exists only outside include/ is found as before.

Not solved: two same-named headers both outside include/ still
resolve by host order. cursor.c has the same single "." walk
(ledger park).

How the cause was found: no tool prints why a parse fails here
("[parsura fracta]" only). A probe build on Windows printed the
ERROR nodes' tokens: `typedef` came from a file whose line numbers
did not fit include/latina.h. A parse failure line that named the
first error's file and line would have saved the probe.

## 2026-12-26 - M6 2b.1: the child loads its program's closure

`interpretare -cursus <via>` without `-plagulae` used to lower the
program alone; the first call into a house library was a trap
(`decipula vocata: piscina_generare_dynamicum`). Now the child reads
the program's text and, if it has a quoted include, asks
bibliothecae for the closure (`bibliothecae_ex_textu`, so the
program may live outside the tree) and lowers those files after the
program (`_clausuram_programmatis_demittere`).

- A program with no quoted include does not start the resolver:
  the 20 libc-only programs of the comparison list pay nothing.
- A closure that cannot be derived (header not found, vendor source,
  `.m` only, source over the size limit) refuses the program: line
  `ONUS RECUSATUM (<causa>)`, child exit 45, and the summary line
  has a new count `onera recusata` (before `nexus fracti`, so texts
  that match the tail of the line still match). Chosen with Fran:
  refuse by name now; the lenient skip-and-name mode that `cursor`
  uses is a question for the sweep task.
- `-plagulae a,b` is unchanged and still wins (file-name substrings
  of lib/, no resolver).

Measured before the change, with `-plagulae` naming each closure
by hand: on the Mac probatio_piscina, chorda, stml and aedilis pass
this way in under a second each, xar in 29 s, filum stops at
`flock`; on Windows a script calling piscina and chorda passed in
342 ms. So whole credo suites already run through this tool on the
Mac; the closure of probatio_piscina is seven files (piscina, credo,
chorda, memoria_processus_posix, chorda_aedificator, filum,
lectiones), which is why no credo suite can run on Windows before
`windows.h` is declared.

Consequence: on the Mac and Ubuntu `interpretare -cursus` on a
house suite now runs it. The II.9 table for the Mac (596 traps at
the first library call) describes the tool before this change.

## 2026-12-26 - M6 2b.2: `-sistentia`, and a library file that will not lower

`interpretare -sistentia <via>` lowers the program and its closure,
runs nothing, and prints every `sistere` instruction in the lowered
world: `[sistere] <file> <function>: <cause>`, then
`<via> SISTENTIA <n> in <m> plagulis`. Why it exists: lowering does
not refuse an undeclared identifier, an access into an incomplete
structure or a form it does not support; it plants a halt that fires
only when that line is reached. A file can "load" and be full of
them. This is the instrument that says whether a library body is
really ready on a host. A file that includes a header the host lacks
shows up as one `caput <x.h> in hospite ... abest` per function.

No line numbers: the instruction's `origo` points into the parse
tree, and the trees are destroyed after lowering. A first version
that walked `origo` crashed on Windows (exit 139) and happened not
to on the Mac, where the test world had no halts.

Also: a closure member that fails to lower now refuses the program
(`ONUS RECUSATUM (bibliotheca demitti nequit: lib/x.c)`). Before, the
file was skipped without a word and its functions were traps later.
No automated test: the resolver only knows the repository's own
roots, so a fixture library that fails to parse cannot be reached.
Checked by hand with a syntax error planted at the end of
lib/chorda_aedificator.c (refused by name; restored, and its
timestamp put back so libradix.a is not seen as stale).

Test: probatio_officina_proles "sistentia" (a clean closure gives 0
in 4 files and runs nothing; a program returning an undeclared
constant gives 1, naming `main` and the cause).

## 2026-12-26 - M6 2b.4: `-cursus` on Windows sets CREDO_ISOLATIO=intra

credo on Windows has no fork: a test program becomes a guardian that
relaunches itself with CreateProcessA and job objects. The interpreter
does not carry those calls and does not need them - the guarded child
of `-cursus` already isolates each program. So `_cursum_parentis` puts
`CREDO_ISOLATIO=intra` into the parent's environment (children inherit
it) unless it is already set. A house test run WITHOUT the variable
(for example `-infans` by hand) stops in the guardian at
`GetCurrentProcessId`... no longer: that name now has a built-in, so
it stops at the next guardian call, `CreateFileMappingA`. That stop
means "the variable is missing", not "a built-in is missing".

Native stored outputs (tools/windows/probationes.sh, acta/) mix stdout
and stderr in one file. `-cursus` gives them back separately. A
comparison against acta/ therefore reports a difference for any test
that writes to stderr while passing (probatio_xar: one line about its
segment table). Task 5's capture has to take stdout alone.
