# officina_machinula worklog

## 2026-07-10 — natus + vectis M2b (piscina interpretata)

~1700 lines, compiled clean under the flag wall on the first pass.
Dispatch = switch; integer arithmetic in UNSIGNED i64 (defined wrap)
then canonicalized; signed div/mod discriminate + zero/overflow =
honest halt; signed right shift arithmetic (arm64 choice, noted).
Frames on region stiva: [registra][arcae], cursor restored at redde;
arca 16-aligned always. Formatter: directive walk, each via host
snprintf; %s manual (no length cap, precision+width by hand); %.*s
and * widths supported.

THREE first-run finds (fixture contact):
1. SYMBOLUM operands in vocare args ($forma) — _valor_operandi now
   resolves symbol-as-value to sedes address.
2. Vitium during arg eval didn't stop the call — barreled into the
   builtin with a zero pointer (host segfault). Now: currens check
   after arg loop.
3. Infinite recursion filled 4GB stiva legitimately (268M
   instructions before halt) — added 1M-frame depth cap: halts in
   ~2M instructions ("stiva vocationum exhausta (recursio?)").

Parks: decipula-as-DATA reads undetected (legere from a descriptor
address returns its bytes silently — corpus cases are all inside
sistere-parked regions; named for M2c). errno write-back plumbed
(cella_errno captured) but no builtin sets it yet (strtol at M2c).
exit() unwinds NOTHING (no atexit in corpus — grounded); genus BENE.

BAR: probatio_piscina interpreted — exit 0 + stdout BYTE-IDENTICAL
to native. 46,521 instructions, 2,103 calls, 871 builtins, 3 ms.

## 2026-07-10 — M2c wall find: width-sensitive ops must canonicalize
## at READ (Q4 DECISUS refinement)

THE WALL: first Wave-0 sweep — 34 of 73 suites segfaulted the host,
ALL at the same instruction (`tabula_dispersa_inserere
@si_finis_14+4`, callers varied: chorda_internare, lexema creation,
stml/json/xml parsers — everything that hashes).

Root cause (one line of C): `positus_primus_deletum != -1` where the
variable is house-i32 (UNSIGNED). Demissio lowers the variable init
via `movere.i32` (canonical = zero-extended 0x00000000FFFFFFFF) and
the literal via `negare.s32 1` (canonical = sign-extended
0xFFFFFFFFFFFFFFFF), then compares with `inaequalis.i32`. Machinula
compared FULL 64-bit words ("registers read as-is" rule) → unequal →
wrong branch → _invenire_slotum returned -1 → inserere indexed
sloti + 0xFFFFFFFF*40 → ~171GB past the region.

THE PRINCIPLE (Q4 canonicalize-on-write refinement): "read as-is" is
only sound for TRUNCATING ops (addere/subtrahere/multiplicare/
bitalia/scribere — low bits in, low bits out, canonicalize-on-write
heals the top). For WIDTH-SENSITIVE ops the upper bits leak into the
result, so the op suffix must be authoritative at the read:
- comparationes (all 6) — the wall's cause
- dividere/residuum (integer paths)
- dextrorsum (what shifts in from above)
- fluitare (whole value becomes the float)
- redde (return crosses frames; params were already canonicalized
  per signature at _tabulatum_addere — redde now symmetric)

Fix: _valor_canonicus() = _canonicum(_valor_operandi()) at those
five sites (also applied to the shared addere-block reads — provably
identical semantics for truncating ops). _canonicum is total across
types (identity f64/i64/s64, zero-extend f32) so the helper is
unconditional. NOTE: this is NOT a demissio bug — with
suffix-authoritative reads, `inaequalis.i32` on an s32-written
register IS the C implicit conversion, visible in the text. The
alternative (demissio emitting movere conversions per mismatched
operand) would make the IR bigger and keep instruction semantics
history-dependent. Instruction semantics must be self-contained
under the suffix — textual-form-as-thousand-year-surface demands it.

Regression: comparationes.medulla c8 (aequalis.i32 between
i32-canonical and s32-canonical "-1" → must be 1; sum now 7*6=42).

Instruments born on this hunt (cursor v2.1): fork-per-suite
isolation (host segfault = one RUINA row, world stays cached in
parent, COW); -custodia flag (regio in-region checks convert wild
derefs into honest VITIUM + flight-recorder position — this is what
turned 34 anonymous signum-11s into ONE named chokepoint);
fusor -textus <substr> (dump one TU's canonical medulla to stdout).
Custodia stays OFF in the standing sweep (alloc poison vs native
fresh-page zero could diverge behavior); it is the diagnosis mode.

## 2026-07-10 — nuntium EXITUS-1: f32 literal as call argument
## (args evaluated by PARAMETER type)

First-ever wrong-exit suite (188/189 asserts; the one failure:
pi through the nuntium wire came back -1.9253e+29). Minimal repro
(cursor -sola + temp probe): memcpy bit-punning was PERFECT both
ways — the breakage was `_identitas(3.14159f)`: an f32 LITERAL in
direct argument position. Cause: vocare evaluated ALL args as
MEDULLA_TYPUS_S64, so an IMMEDIATUM_F materialized the f64 bit
pattern; the callee's frame-entry canonicalization then kept the
LOW 32 bits of the double — the wrong half. Explains the suite's
exact fingerprint: 0.0f passed (low half of 0.0 is 0), -123.456f
passed (unary minus → negare.f32 → REGISTER arg, correct), only
the bare positive literal broke.

Fix: fetch the callee signature BEFORE argument evaluation and
evaluate each arg with its PARAMETER's declared type when known
(interpreted callees); unknown (builtins/decipulae/args beyond
parametra) stay S64 — which is CORRECT for variadic default
promotions (float→double). Register operands are unaffected
(read as-is). Same principle as the day's width fix: the
signature/suffix is the semantic authority at the boundary —
this was its third missing mirror (params in, redde out, now
immediates at the call site). Regression: vocationes.medulla
$proba_f32 (f32 literal arg, bounds check, folded into →42).

Instrument: cursor -sola <substr> (matching suites only, stdout
VISIBLE — plus fflush(stdout) before _exit, which skips stdio
flush; without it the interpreted output died in the buffer).

## 2026-07-10 — performance decomposition (MEASURED, parked)

Fran asked where the interpreter's time goes. Three 10-minute
experiments (probatio_vim, 9,074,881 instructions, scratchpad
builds — NO shipped code changed; speed is explicitly not the
current focus):

| build                            | vim ms | instr/s | vs -O0 |
|----------------------------------|-------:|--------:|-------:|
| shipped (-O0, separate TUs)      |    507 |   ~18M  |   1.0x |
| machinula.o at -O2               |    310 |   ~29M  |   1.6x |
| -O2, ring+counters REMOVED       |    337 |   ~27M  |  noise |
| -O2 + xar.c in the SAME TU       |    139 |   ~65M  |   3.6x |

Findings:
1. **The always-on flight recorder is FREE** (removal was noise —
   the 4096-entry ring is 128KB, L2-hot, stores pipeline behind
   dispatch). The VISIO's always-on provenance costs nothing.
2. **The dominant cost was cross-TU xar_obtinere on EVERY
   instruction fetch** (+ operand access): a non-inlinable function
   call with segment math per step. Compiling xar into the same TU
   (= what the AMALGAM build does naturally, or -flto) let it
   inline: 2.2x on top of -O2, 3.6x total — pure build
   configuration, zero code changes.
3. Remaining headroom (unmeasured, grounded estimates): flat
   instruction arrays frozen at machinula_creare (contiguous
   pointer walk instead of per-fetch segment math) ~1.3-2x;
   dispatch improvements (C89 has no computed goto — GNU
   extension; superinstructions possible) ~1.5x; frame memset +
   vocare overhead visible in call-heavy code. Realistic ceiling
   for a straightforward pass: ~100-150M instr/s (~30-60x slower
   than native). The rest of the gap is interpretation itself —
   closed only by M5 native codegen.

PARKED BY NAME: "cursor -celer build variant" (amalgam-or-LTO +
-O2 objects for the sweep driver) — pull when lapifex-class
blessing runs justify it (would take them ~10-20 min → ~3-5 min).
The standing -O0 build stays: compile speed + debuggability are
the daily-driver virtues.

## 2026-07-10 — time builtin (ISO) + AEDIFICATA_NUMERUS was READING
## PAST THE TABLE

Walked in to add builtin #43 and found `#define AEDIFICATA_NUMERUS
44` over a 42-entry table: the ligatio loop in machinula_creare has
been reading TWO AedificatumNota structs past the end of AEDIFICATA
on every world bind — silent UB that stayed benign only because the
trailing const-section bytes never chorda-matched a decipula name.
Fix: the count is now STRUCTURAL (magnitudo(AEDIFICATA) /
magnitudo(AEDIFICATA[0])) — it can never drift again. Lesson filed:
a hand-maintained count next to a hand-maintained table is two
sources of truth; the sizeof idiom was always the C89 answer.

time itself: _aed_time follows the strtol pointer-write pattern —
host time(NULL) once, write-through via memcpy when the arg is
non-null, return the SAME value (write-through == return is
deterministic within one call, which is what the regression pins;
host time_t = longus = one 8-byte verbum). Regression: inline
tempus.medulla module in probatio_officina_machinula (write-through
equality + post-2020 floor + cross-call monotonicity, → 42,
aedificata == 2). NULL arg arrives as immediate 0 under S64 eval
(decipula has no signature) — correct.

Suite 67/67; amalgama VERIFICATUM; multipart PRAETERIIT solo
(43,038 instr — was DECIPULA time).

## 2026-07-10 — M2d Chunk B: ansae plagularum + aedificata POSIX

Handle table born (DECISUS Q1 honored): FILE* = opaque ansa,
0/1/2 = std streams, fopen scans slots 3..64 for first NIHIL
(fclose vacates — unlimited total opens, 64 concurrent).
_ansam_solvere is the ONE resolution point; fprintf/fflush
rewired through it (fflush 0 = flush-all, ambiguity with stdin
noted and accepted — nobody loses).

15 new builtins (corpus-measured list, not the spec's maximal
one): fopen fclose fread fwrite fseek ftell fgets fputc remove
rename stat mkdir getcwd gettimeofday localtime → 58 total.
stat/gettimeofday write through GUEST pointers with the HOST
struct — sound because auspex_posix certifies our systema_posix
layouts ≡ host layouts (that gate is what makes these builtins
one-liners). localtime returns the host's static tm (outside the
region — custodia would flag it, diagnosis-only); reads of the
9 standard fields are prefix-safe; mktime-with-guest-tm = NAMED
hazard, corpus audited clean (nobody calls it).

Regression: ansae.medulla inline module — full lifecycle
fopen→fputc/fwrite/ftell→fclose→stat (st_size read at offset 96
through the certified layout!)→fopen/fread ('A'+'B'+'C'=198)→
remove→gettimeofday→getcwd, 12 builtins counted, →42.

Suite 71/71 → (post-localtime) green; amalgama VERIFICATUM.
Sweep: 55→66/73 (POSIX-transitive 9 + via + arbor_praeparator +
arbor_quaestio + fasti + sputnik_interpres — the last via the
DEMISSIO paren-conversion find, see officina_demissio.worklog.md).

## 2026-07-11 — M3 chunk ①: congelatio plana (3.2x, first-pass clean)

FunctioPlana (instructiones contiguae + blocci_initia strictly
increasing w/ closing sentinel + operanda plana) frozen as the 4th
machinula_creare pass, AFTER decipulae ligatio (the copy captures
the bound image — order matters). planae[] parallel to the conexio
function table (the index VOCARE/initium already resolve).
Tabulatum.bloccus DELETED — the runtime coordinate is now
(functio, flat index); block identity derived by binary search
over blocci_initia at PRINT time only (halt report). Ring entries
carry plana + flat index. tabulatum_summum cache (Xar element
pointers stable) killed the per-instruction frame re-fetch. The
fetch went from 3 cross-TU xar_obtinere calls to zero.

**MEASURED (seal pairs, -O0 daily build, same config):**
- vim solo: 550 → 171 ms @ 9,075,028 instr = **3.2x** (~16.5M →
  ~53M instr/s)
- sputnik_interpres 1076→395, tabula_characterum 299→92, stml
  163→60 (2.7-3.25x across the board)
- full sweep wall 4:23.98 → 3:45.93; **arbor_formator ESCAPED the
  TEMPUS bucket** (>30s → 15.7s, 673M instr, stdout idem) —
  sweep 75→76 praeteritae, 69 eaedem / 0 DIFFERUNT, tempora 6→5.
- The 1.3-2x grounded estimate undershot because THREE xar layers
  died at once: instruction fetch + top-frame re-fetch + VOCARE
  operand pool. This is ~LTO-experiment territory (3.6x) achieved
  by structure alone in the un-inlined -O0 build.
- Freeze cost: invisible at suite granularity — small suites are
  NET faster (xml 20→7ms includes the freeze). Sim C4's lazy-freeze
  fallback stays unneeded.

**Finds:**
1. medulla_functio_terminata has ZERO callers — the lector never
   validates terminator discipline. Unterminated blocks (possible
   only in hand-written .medulla) preserve today's honest runtime
   "fluxus extra bloccum" via MACHINULA_OP_FLUXUS_CUSTOS, a
   machinula-PRIVATE op (= MEDULLA_OP_NUMERUS; numeri_op array
   oversized by MACHINULA_OPS_PRIVATAE so the counter write stays
   branchless; slot NUMERUS+1 pre-reserved for chunk ④'s PAUSA).
   Guards only on non-terminated blocks → corpus stays exactly 1:1
   with the canonical walk (pact in officina_medulla.h).
2. SALIRE/RAMUS gained an explicit target bounds check (one
   unsigned compare) — today's bad-block honesty came free from
   medulla_bloccum_obtinere returning NIHIL; flat indexing needs
   it explicit. i32-unsigned compare catches negative garbage too.
3. xar_copiare_ad_tabulam was on the amalgamator EXCLUDENDA list
   (first officina use ever) — the standalone gate clamavit
   exactly as documented; one manifest line deleted.
4. sputnik_interpres instruction count moved −2,740 between runs
   (16,161,601 → 16,158,861) with stdout still idem — its
   interpreted workload has a time-dependent path (clock builtin).
   Instruction counts are NOT a determinism invariant for suites
   that read the clock; stdout remains the bar.

Cross-phase note: the pinning probatio (demission-time indices ==
frozen indices) lands in chunk ③ with indicium's side — the freeze
alone has nothing to compare against; blocci_initia strict
monotonicity is asserted implicitly by the parity bar (any drift
= wrong branch targets = instant corpus carnage).

## 2026-07-11 — M3 chunk ④: pausa/gradus/puncta (66/66 first run)

The loop body became machinula_gradus() (one instruction, b32 =
keep going) — wrapped in a block scope so the inherited indentation
reads as intentional. machinula_aperire = the old currere head
(reset + initium); machinula_pergere = resume-from-pausa +
dum(gradus); machinula_currere = exact compat wrapper. New halitus
genus MACHINULA_PAUSA (resumable: position intact, no report, pausa
fires BEFORE executing the instruction).

Puncta by PATCHING the frozen copy (sim C11, DECISUS Q11):
MACHINULA_OP_PAUSA = MEDULLA_OP_NUMERUS+1 (counter slot was
pre-reserved in chunk ①); FunctioPlana.instructiones went non-const
(machinula's own copy — mutability is the point); continue-past =
restore op, gradus once, re-patch, then run. Zero hot-path cost:
run-to-punctum adds NOTHING per instruction. Inspection rows:
positionem_inspicere derives the conexio functio index by POINTER
ARITHMETIC (t->plana - m->planae) — no new frame field;
registrum_legere reads t->registra[n] raw; halitus_codex getter
born (probatio + vindex need the result after pergere).

**Q12 MEASURED (the chunk's named unknown):** vim solo 171 → 190 ms
(+11% — one non-inlined call per instruction at -O0; net vs pre-M3
baseline still 2.9x at 550→190). Sweep wall 3:46.64 → 3:50.20
(+1.6% — dispatch is a minor share of sweep time). ACCEPTED per the
interview posture: one body, no duplication; the amalgam/-celer
builds inline gradus into pergere (same-TU) so blessing runs pay
zero. Fallback stays named (pergere internal loop sharing the
extracted body) if stepping-heavy work ever hurts.

Probatio_officina_puncta (vocationes.medulla): baseline currere 42;
gradus-singuli count == currere instruction count == 42 result;
punctum mid-main (pausa at exact flat index, %t1 == 21 read
mid-pause, resume → same 42); punctum at instruction 0 (nothing
executed before pausa); punctum in CALLEE (frame depth 2, param
%a == 20 read in callee frame, bottom frame = main); punctum
reached through the DESCRIPTOR call path (vocare %f); tollere +
double-tollere; insane bounds refused. Amalgam: excludenda claimed
xar_removere_cum_ultimo (2nd firing of the excludenda gate —
manifest line deleted, gate clamavit as documented).

Ring/report note: a pausa never prints a report (pergere returns
PAUSA; only currere prints on non-BENE — and currere through a
punctum would honestly print a PAUSA report; genera[] gained
"PAUSA" for exactly that path).

## 2026-07-11 — M3 seal-audit corrections (two folds the spec named)

1. machinula.h header claimed the halt report prints "registra" —
   it never has (grounding find, fundamenta §VII). Comment fixed;
   register inspection now genuinely exists via vindex's pane +
   machinula_registrum_legere.
2. The 2026-07-10 perf entry says the ring is 128KB; it is 4096 ×
   16B = 64KB (AnulusFigura is 16 bytes even with the plana pointer
   — functio* + plana* + s32 + i32 = 24B actually, post-freeze:
   4096 × 24B = 96KB). Conclusion (L2-hot, free) unchanged at any
   of these sizes; recorded so the numbers stop drifting.

## 2026-10-14 - getenv aedificatum (examen 96, canalis lectionum)

Examen code 96 refuses raw fopen in house C, including code offered to a
session; the D2 fixture script (sessio_scripta/salutatio.scriptum) now
reads/writes through filum. Interpreted filum calls lib/lectiones.c,
whose lectiones_notare starts with getenv("FABRICA_LECTIONES") - that
trapped ('decipula vocata: getenv') until `_aed_getenv` was added.
KNOWN GAP (not fixed, Fran 2026-10-14: colloquium is an untouched spike,
nothing runs it under fabrica yet): with FABRICA_LECTIONES SET,
lectiones_notare goes on to open/write/close (unbridged) and
`magnitudo(_via_aperta)` (static `character _via_aperta[IV * MXXIV]`),
which demissio's MAGNITUDO_EXPRESSIONIS lowering cannot size ->
'magnitudo inaestimabilis' (officina_demissio.c ~2760). Bridges for
open/write/close were drafted and backed out (no test could exercise
them until the sizeof gap is fixed). Ledger park filed.

## 2026-11-03 - M5 T2: arca as a static slot (E14)

ARCA used to bump `stiva_cursor` every time it ran, so an arca inside a
loop (a struct-return temporary, a by-value aggregate argument copy)
grew the frame by its size per iteration until the function returned.
Test "arca in ansa": the peak went from 112 bytes after 1 iteration to
16096 after 1000 (16 per iteration). Native code (Task 3+) needs a fixed
frame, so the IR contract is now one static slot per arca instruction.

Layout: `_arcas_disponere` runs at freeze time, per function. Each ARCA
whose magnitudo and ordinatio are immediates (every demissio emitter
passes immediates) gets an offset into the frame's arca region (s32,
parallel to the flat instructions; -1 = no slot), with the same rule as
before (alignment at least 16). The plana records the region's size and
largest alignment. `_tabulatum_impellere` puts the region right after the
registers, in the same bump (aligned, rounded to 16), and stores
`t->basis_arcarum`; ARCA is now `stiva_basis + basis_arcarum + offset`,
with no cursor movement. A hand-written arca with a register size halts
"arca sine magnitudine immediata" instead of growing silently. Arca
memory is not zeroed, as before. Recursion: every frame gets its own
region (test "arca recursio": write before the recursive call, read
after it, 5 levels deep).

## 2026-11-13 — signed division overflow now halts for s32 too

`dividere.s32` / `residuum.s32` of INT_MIN by -1 used to wrap silently
(INT_MIN, remainder 0); only the s64 case halted with "divisio:
superfluxus". Cause: the check compared canonical 64-bit words against
the 64-bit minimum, and an s32 INT_MIN is sign-extended, so it never
matched. Found while writing the native backend's division checks (M5 T7
step 3): the spec's E16 says "signed INT_MIN / -1" and the plan's test
expected the halt. Nothing had tested the overflow halt in the
interpreter before.

Fran's ruling (2026-11-13): the interpreter is the stricter referee - fix
it rather than have the backend copy the gap. Now: sb == -1 and sa equal
to the minimum OF THE TYPE (s32 or s64) -> VITIUM "divisio: superfluxus",
for both operations. s8/s16 unchanged: C promotes to int before dividing,
so nothing overflows (reasoned from C; whether demissio ever emits a
narrow-typed division was not checked).

The native backend emits the same check at the type's width. Tests are in
probatio_officina_nativum "dorsum divisio" (interpreted side asserted
first, then parity): minimum_breve, residuum_minimi_brevis halt;
prope_minimum_breve (INT_MIN / 1, -5 / -1, unsigned INT_MIN / UINT_MAX)
does not. Plants: s32 clause removed in machinula -> FRACTA; backend check
64-bit only -> FRACTA; backend's 32-bit minimum constant wrong -> FRACTA.

Consequence to watch: lib code that divides a 32-bit minimum by -1 now
halts under interpretation. Not measured - the cursor's differential lane
is dead until credo runs.

## 2026-11-13 — fluitare to f32 rounded twice (fixed)

`fluitare.<int>.f32` converted the integer to f64 first and then cast
that to f32. For 32-bit sources this is exact; for a 64-bit integer
with more than 53 significant bits it rounds twice and can land on a
different f32 than C's `(float)x`. Example: 2^60 + 2^36 + 1 is above
the f32 tie, so C gives 2^60 + 2^37; via f64 the +1 is lost, the value
sits exactly on the tie and rounds to even, 2^60.

Found while writing the native backend's conversions (M5 T9 step 1):
the backend converts in one step (scvtf/ucvtf straight to S), so the
two disagreed. Following the 2026-11-13 division ruling (the
interpreter is the referee, fix it rather than copy the gap), the f32
case now casts the integer directly. Not asked of Fran beforehand -
reported with step 1.

Test: probatio_officina_nativum "dorsum fluitantia", `$rotundatio`
asserts the C value on the interpreted run, then parity. Plant (old
double cast restored): FRACTA.

## 2026-11-14 — the native gap is measured (M5 T10); the "30-60x" above was a guess

The headroom note above says "~100-150M instr/s (~30-60x slower than
native)". Neither number had a source. Measured with
`./officina/mensura_nativa.sh` (Apple M2, launcher -O0, median of 5,
machinula_currere only):

- interpreter speed: 107 M instr/s (call-heavy loop), 124 M (pure
  integer kernel), 108 M (struct moves in memory);
- native (the M5 backend) against it: 25.4x, 34.3x, 54.7x.

The ratio is against the M5 backend, which loads addresses as
constants and folds nothing; against optimized native code the gap
is larger and unmeasured. Table and context: phase-log, "M5 RELATIO".

## 2026-11-14 — setjmp / longjmp as interpreter built-ins (M5b I.1)

credo v2 aborts a section with longjmp, so no root suite ran in the
interpreter. The two are now rows in `AEDIFICATA`.

The jump record is six 64-bit words written into the caller's
`jmp_buf` (`int[48]`, 192 bytes): frame count, stack cursor, index of
the `vocare` that called setjmp, its destination register, the
frame's serial, a magic word. longjmp truncates the frame list to the
count, restores the stack cursor, writes the value into the register
and resumes after the setjmp call.

Non-obvious points:

- **Why a serial.** "Frame count <= current count" does not prove the
  setjmp frame is still alive: it may have returned and a different
  frame may sit at the same depth. Each pushed frame gets
  `Tabulatum.series` from `Machinula.series_proxima`, which is never
  reset (not even by `machinula_aperire`), so a buffer from an
  earlier run on the same machinula is stale too.
- **Why a flag and not an index adjustment.** The built-in call site
  writes the result register and does `t->instructio += I` after the
  bridge returns, on its own `t`, which after a jump may be a popped
  frame (or, in a same-frame jump, the target itself). The trial code
  compensated with "minus one if same frame". Instead longjmp sets
  `saltus_factus`; the call site sees it, clears it and touches
  nothing.
- **Interpreter only.** The bridges edit the interpreter's frame
  list. Native code has no frame there, so the backend refuses any
  function that calls them ("dorsum: aedificatum interpretis
  solius"), through `machinula_aedificatum_interpretis`. When native
  code can call interpreted code (slice 3), a longjmp across a native
  frame must be decided there; today it cannot happen.
- **Named difference.** After a jump the setjmp frame's registers
  hold their values from the time of the jump, not from the time of
  setjmp. C says modified non-volatile locals are indeterminate;
  memory (arca) is exact.

Halts (VITIUM): "longjmp: ambitus insanus" (no magic word, or a
record whose instruction / register is out of range), "longjmp:
ambitus obsoletus" (count too high, or serial differs).

## 2026-11-14 — directory, environment and identity built-ins (M5b I.2)

Eight bridge rows: `getpid`, `lstat`, `opendir`, `readdir`,
`closedir`, `rmdir`, `setenv`, `unsetenv`. With these (and I.1) the
cursor goes from 0 to 92 of 476 root suites.

- **The directory handle is a region block; the host `DIR*` is not in
  program memory.** `readdir` in libc returns a pointer into libc's
  buffer, which a program under custodia may not read. So `opendir`
  allocates a `struct dirent` block in the region and hands its
  address to the program as the `DIR*`. The host handle lives in a
  host-side node (`DirectoriumApertum`, piscina, chained off
  `Machinula.directoria`, free nodes reused). A handle is valid only
  if a live node points at it, so a garbage pointer, a null and a
  twice-closed handle all halt ("readdir: ansa insana" / "closedir:
  ansa insana") and the program can never corrupt a host pointer.
- **`readdir` copies `d_reclen` bytes, not `sizeof(struct dirent)`.**
  The host entry sits in a packed buffer and can be shorter than the
  struct; copying 1048 bytes could read past the buffer.
- **Leftover directories are closed by `machinula_ansas_claudere`**,
  not at the start of the next run: like `fopen` handles they must
  survive between runs of one machinula (a session turn may open,
  a later one read).
- Session behaviour: `rmdir`, `setenv`, `unsetenv` refused under
  `MACHINULA_RECUSARE_SCRIPTURAS`; the read calls allowed and noted
  to lectiones (opendir D / A, lstat X / A). `getpid` is allowed for
  now; its refusal comes with the process flag in I.3 (Fran's ruling).
- `struct dirent` was already certified by auspex_posix (size 1048,
  all offsets, `DT_DIR`), so no lexicon change.

Found on the way: `getenv` returns a host pointer, unreadable under
custodia (same class as readdir; `localtime` too). Not fixed here -
desideratum 01M7EKXS9M9VPZBE0Z7EGT0AQ8.

Test lesson: an "errno is written back" assertion must use an error
code different from the previous call's, or a stale cell passes it.
Two plants survived for that reason (lstat, rmdir) until the cases
used ENOTDIR and ENOTEMPTY.

## 2026-11-16 — process built-ins and the child mark (M5b I.3)

Nine bridge rows: `fork`, `waitpid`, `kill`, `nanosleep`, `_exit`,
`WIFEXITED`, `WIFSIGNALED`, `WTERMSIG`, `WEXITSTATUS`; one public
predicate, `machinula_est_proles`; one new session flag,
`MACHINULA_RECUSARE_PROCESSUS` (VIII).

- **The child mark is a field of the machine, set on the child side
  of an interpreted `fork` and never cleared** (not by `currere`, not
  by `aperire`; a child's child is a child too). It is per machine,
  not per process: a second `Machinula` in the same child process
  reports FALSUM. The cursor has one machine per suite, which is the
  consumer (I.4).
- **`_exit` has two behaviours.** In a child it is the host `_exit`
  at once, no flush - what the native program does, and what keeps a
  child from replaying the parent's stdio buffer. Outside a child it
  is a BENE halt with the code, exactly like `exit`: a real `_exit`
  there would end the cursor or the test runner mid-report. NAMED
  difference from native (no "skip the atexit handlers and the
  flush" meaning outside a child).
- **`fork` does not flush.** Native `fork` does not either; credo
  calls `fflush(NIHIL)` first and that row already reaches host
  stdio. The duplicate-line test is I.4's.
- **`kill` passes pid and signal straight to the host.** The
  interpreter is not a sandbox; sessions refuse the row entirely
  (Fran's ruling 11-16, with the alternative "only pids this machine
  forked" declined).
- **`waitpid` checks the status pointer BEFORE the host call** (null
  allowed), so a bad pointer halts without reaping the child.
  `nanosleep` checks both (second may be null).
- The four status readers are macros in libc, so they are bridge
  rows without a `purum` address; pure arithmetic, allowed in
  sessions.
- Session behaviour: `fork`, `waitpid`, `kill`, `_exit`, `getpid`
  refused under the new PROCESSUS flag (the plan said SCRIPTURAS;
  Fran's ruling in I.2 was a flag of its own, and `getpid` joined
  it); `nanosleep` under TEMPUS. `sessio.c` and `hospes.c` set the
  new flag. The amalgam's public `officina.h` is HAND-WRITTEN: the
  flag (arabic 8) and the predicate's prototype were added there by
  hand, amalgamare does not carry them.
- From native code the rows go through the bridge like any stateful
  built-in; a compiled function that forks and waits gives the same
  result as interpreted, and `_exit` outside a child halts through
  the bridge as `exit` does (nativum suite, "processus nativus").

Test note: every test that forks compares `getpid()` with the pid
taken before the run and leaves with `_exit(99)` if it finds itself
in a child. Without it a broken built-in lets the child side fall
back into credo and run the rest of the suite a second time.

## 2026-11-16 — pure built-ins II and the assert hook (M5b I.5)

Eight rows. Pure (interpreter function plus the libc address in
`purum`, so compiled code calls libc directly): `memchr`, `strcat`,
`strrchr`, `exp`, `ceil`. Bridge rows: `fputs`, `fgetc` (stream
handles through `_ansam_solvere`, so streams 1 and 2 follow the
machine's redirect), `_systema_assertio_fracta`.

- **A failed assert halts SISTERE, not VITIUM** (the plan said
  VITIUM; Fran approved the change 11-16). The native program dies
  by `abort` (SIGABRT). The cursor turns a VITIUM in a forked child
  into SIGSEGV and every other halt into SIGABRT (I.4), so with
  SISTERE a `CREDO_RUIT_CUM(assert(0), SIGABRT)` sees the same
  signal both ways. Text: `"assertio fracta: <expressio>
  (<via>:<linea>)"`; expression and path are cut at 200 characters
  each. Both pointers are checked first (a null one is the ordinary
  memory VITIUM). Cost: failed asserts are counted in the cursor's
  "sisterae" column beside the lowering refusals; the text tells
  them apart.
- **C5 of the spec (pure built-ins as bare table rows, no hand
  function) does not hold with the table as it is.** The interpreter
  side needs a function per signature to unpack the argument words
  (pointer, s32 canonical form, f64 bit pattern); every existing
  pure row has one. Not built here; a signature-coded generic row
  would be its own piece of work.
- `fgetc` on stream 0 in a session is refused with the same text as
  `fgets` ("lectio stdin in sessione recusata - dilatio nominata
  (acta)"); everything else is allowed in sessions.
- The tests for both suites read one fixture,
  `officina/probationes/fixa/machinula/pura_altera.medulla`.

## 2026-12-01 — M5b II.5: descriptors, chmod, system

Ten built-ins, all bridge rows (third field NIHIL): open, close,
read, write, pipe, dup2, fcntl, poll, chmod, system. Each sets errno
back (`_errno_retro`).

- **Descriptors are the host's own.** The number an interpreted
  program holds is a descriptor of the interpreter's process (0, 1, 2
  are the interpreter's streams). A program that closes one the
  interpreter relies on hurts the interpreter; same stance as `kill`
  ("interpres non est carcer"). Sessions refuse the family.
- **New refusal flag `MACHINULA_RECUSARE_DESCRIPTORES` (16)** for the
  eight descriptor functions: a raw descriptor is state a replay
  cannot reproduce, and none of the four older flags says that. chmod
  is under SCRIPTURAS, system under PROCESSUS. sessio.c and hospes.c
  set the new flag with the others; officina.h (hand-written amalgam
  header) mirrors the value.
- **Buffers and arrays are probed before the host call**
  (`_memoriam_probare`): read/write the whole range, pipe the two
  ints, poll numerus * sizeof(struct pollfd), open/chmod/system the
  first byte of the path. A bad pointer is a halt, never a host write
  into foreign memory. Without custodia the probe only catches null,
  low and absent-range pointers (as everywhere else).
- **open**: the mode is read only when a third argument is present
  (`n >= III`). The read channel notes a write if the flags write or
  create, else a read (or ABSENS when it failed).
- **fcntl**: F_GETFL, F_SETFL, F_GETFD, F_SETFD only. Another command
  halts VITIUM `fcntl: mandatum non sustentum: <n>` - other commands
  take a different third-argument shape (struct flock, a pointer),
  and guessing would pass garbage.
- **poll**: struct pollfd's layout was already certified in
  auspex_posix.sh; the array goes to the host directly.
- **system** flushes nothing (native does not either); a NULL command
  is allowed.
- examen: of the raw calls only `open` (channel, 96) and `chmod`
  (write, 97) need a `<tolera>`; read and write on a descriptor are
  not flagged, and a tolera there is reported as rotten.

Tests: fixture officina/probationes/fixa/descriptores.c (plain C with
its own declarations - demissio fixtures include no system headers),
golden descriptores.medulla pinned by the demissio suite and run by
machinula "descriptores" / "descriptores recusati"; sessio "recusationes
(B3)" with a POSIX session (a plain session does not declare `close`
at all); nativum "dorsum descriptores" (pipe, write, read, close
through the bridge from compiled code). The fixture gets its
temporary directory through a global the test fills
(`conexio_sedes_quaerere("via_areae")`).

Plants: 15, all red, sources IDEM - one inside each built-in (value
or argument), errno write-back of open, the descriptor flag ignored,
fcntl 99 let through, read's probe inverted, sessio.c not setting the
flag. A first cut that swapped table rows did not compile (the real
function became unused).

Found on the way, not fixed: the native backend refuses a data symbol
passed directly as a call argument (`i64 $verbum` -> "dorsum:
operandum non sustentum"); the interpreter takes it. Lowered C never
produces that form (it emits `locus` first), so only hand-written
medulla meets it.

## 2026-12-01 — M5b II.6: libc II (sscanf, clock_gettime, calloc, ...)

Eleven built-ins. Bridge rows: `sscanf`, `clock_gettime`, `calloc`,
`ungetc`, `tmpfile`, `fsync`. Pure rows (native code calls the host
function directly): `strncat`, `strpbrk`, `log`, `log10`, `atan2`.
`calloc`, `fsync` and `strpbrk` are not in the plan; the Task 4/5
tables asked for them.

`sscanf` is our own scanner, not the host's with a rebuilt va_list:
every write goes through a pointer whose width was probed
(`_memoriam_probare`) BEFORE the input is read. Conversions d i u x
(with l / ll), f (with l), c, s; width; `*`; `%%`; literals;
whitespace. Numbers: the token is copied (to the width, a space, or
127 characters) into a local buffer and the host's strtol / strtoul /
strtod decides how much of it is a number - so base prefixes, signs
and exponents are the host's rules, not a second copy of them.
Decisions:
- anything else halts: "sscanf: conversio non sustenta: %<c>" (`%n`,
  `%[`, `%h`, `%p`, `%L`; `%lc`, `%ls`, `%llf` report `%l`);
- `%s` with no width halts ("sscanf: %s sine latitudine") - stricter
  than C, an unbounded write; `%*s` is allowed. With a width, width + 1
  bytes are probed. The interpreter knows mapped ranges, not object
  sizes, so a width larger than a small buffer inside mapped memory is
  NOT caught (ledger wish 01M8T354, checked memory);
- fewer pointers than conversions halts ("sscanf: argumenta desunt")
  where C reads a garbage pointer; the bridge knows the count;
- result -1 only when the input ends before the first assignment.
Not done: a number token longer than 127 characters is cut there.

`clock_gettime` hands any clock id to the host (an unknown one comes
back -1 / EINVAL) and lets the host write the 16-byte timespec in
place; refused under the time flag. `fsync` is under the descriptor
flag, `tmpfile` under the write flag. `calloc` returns 0 when
count * size overflows.

Tests: fixture `fixa/libc_altera.c` (golden pinned by demissio),
machinula "sscanf" and "libc II", sessio B3, nativum "dorsum libc
altera" (green from birth - the bridge and the pure-row call are
generic). Integer and float targets sit between sentinels so a write
of the wrong width fails.

Plants: 28, all red, source IDEM. Two were green at first and found
weak tests: calloc without the memset (fresh region memory is already
zero - the test now dirties and frees a block first) and calloc
without the overflow check (2^32 * 2^32 wraps to exactly 0, which the
allocator refuses anyway - the test now also uses a product that
wraps to 2).

## 2026-12-02 — M5b II.6b: qsort (a built-in that calls back)

First built-in that calls back into interpreted code. Added outside
the plan with Fran's word (20 suites stopped at the qsort trap).

How it works. `_aed_qsort` runs the HOST qsort over the guest array
(same order of equal elements as the clang build; the test compares
64 pairs with tied keys against the host's own result). The host
comparator `_ordinationis_comparator` is a thunk: the host qsort has
no context argument, so the current sort sits in the static
`_ordinatio` and is saved and restored around the call (a comparator
may itself call qsort). The thunk calls `_functionem_revocare`, which
handles all four descriptor kinds:

- INTERPRETATUM: push a frame, remember its `series` in
  `m->revocatio_series`, and step `machinula_gradus` until REDDE sees
  that series, stores the value in `m->revocatio_fructus` and pops.
  The prior series is restored, so callbacks nest.
- NATIVUM: `_nativum_vocare` directly (all arguments i64, s64 back).
- AEDIFICATUM: `_aedificatum_vocare` (strcmp as a comparator works).
- DECIPULA: halt "decipula vocata: <name>", genus DECIPULA.

Things that are not obvious:

- The host qsort cannot be interrupted. After a halt in the
  comparator the thunk sets `defecit` and answers 0 (equal) to every
  further comparison without calling anything, and `_aed_qsort`
  returns FALSUM once the host returns. For an interpreted comparator
  the halted machine would refuse to step anyway; for a NATIVE
  comparator it would run and fault again on every comparison - the
  flag is what stops that (test: counter `ictus` must be 1).
- longjmp out of a comparator would unwind interpreter frames under a
  host qsort that is still on the C stack. Detected after each step
  (frame depth below the callback frame, or a different series at
  that depth) and halted by name: "qsort: longjmp ex comparatore".
- A pause point (PAUSA) inside the comparator is stepped over: pausing
  would leave the host qsort half done.
- The whole array is probed before the host touches it, and
  numerus * mensura is checked for overflow ("qsort: mensura
  superfluens") - otherwise a wrapped product probes 2 bytes and the
  host sorts the real size.
- Native code may not call qsort: the escape mechanism holds ONE
  pending call, and a callback from inside a built-in would need a
  second. `machinula_aedificatum_interpretis` is true for qsort, so
  the backend refuses the CALLER by name ("dorsum: aedificatum
  interpretis solius") and it stays interpreted; the comparator
  itself may be native. Census: 56 functions refused for this reason.

Speed: the REDDE path gained one compare (`t->series ==
m->revocatio_series`). Measured back to back on a quiet machine,
median of 5: 185.0 / 1014.5 / 1063.4 ms before, 180.7 / 1015.8 /
1051.0 ms after. No measurable cost.

Plants: 13, all red, source IDEM. The road there found three weak
tests and one mistake of mine:

- The nested-sort fixture could not see "inner comparator left in
  place": both orders agreed. Rows are now {4,9,8} {5,3,6} {7,2,9}
  {8,9,0}: ascending by first element, descending by minimum. (My
  first rewrite had tied minimums and a wrong expectation; the suite
  went red on a correct interpreter and 11 plants ran against a red
  baseline - void, all rerun.)
- "Array not probed" was green: the comparator read its arguments
  BEFORE counting the call, so "zero calls" held either way. The
  fixture now uses a comparator that counts first.
- "Halt in the comparator not remembered" was green: see the first
  bullet above; only a native comparator shows it. New native test.

A hang worth knowing. One plant made `_functionem_revocare` return
FALSUM with no halt recorded. The test binary then spun for 3 h 45
min (224 CPU minutes) until killed. No real path does this - every
FALSUM today follows a `_vitium` - but a future built-in that returns
FALSUM and forgets the halt would hang the interpreter instead of
stopping with a message. Not fixed here (outside the task); filed as
a wish. The plant was replaced by one that skips the call.

Not built: bsearch (no callers in the sweep).

## 2026-12-04 — M5b II.7b: built-ins check their pointers

Found through `probatio_compilator` crashing the sweep (signal 11).
The built-in `strstr` passed its pointers straight to libc; the suite
reached `strstr(NULL, "/blobi/")` after an interpreted compile failed
and `chorda_ut_cstr` of an empty chorda returned NULL. Deterministic
once reached; it LOOKED flaky because reaching it depended on a
timing race with a forked child (whether the parent got past the
`select` trap). The crash reports in ~/Library/Logs misled: every one
was `_prolem_finire` (an honest child copying a signal), none was the
real crash.

It was a class: 45 built-ins handed pointers to the host unchecked
(39 string, memory, file and path functions, the four printf
variants through the formatter, getenv and localtime).

Rule now: a pointer given to a built-in is checked as an interpreted
load or store of the same bytes would be (`_memoriam_probare`), so a
bad one is a named VITIUM and the interpreter keeps running.

- String read: first byte only (`_catenam_probare`). The region is
  one 64 GB mapping whose untouched pages are zero, so a string that
  starts inside ends inside; scanning twice would slow strlen/strcmp
  for nothing.
- Sized buffer: first and last byte (`_octetos_probare`); size 0
  never touches the pointer, so memcpy(NULL, NULL, 0) stays legal. A
  size that wraps the address is refused before `_memoriam_probare`
  (start + size - 1 would land back inside the region).
- String written: range from the source length (strcpy, strcat,
  strncat).
- fread/fwrite: size * count overflow is its own halt ("fread:
  mensura superfluens"), as qsort already had.
- sprintf/snprintf: the formatter runs TWICE - first counting only
  (which also checks the format and every %s), then the destination
  is checked for the bytes that will really be written (not the
  declared capacity: snprintf(buf, huge, "abc") is legal), then the
  real pass. No partial write before a fault.
- Where C allows NULL it still does: time(NULL), the end pointer of
  strtod/strtol/strtoul, gettimeofday(NULL), printf("%s", NULL)
  prints "(nihil)" as before.

Host-owned results now live in the region:

- getenv copies the value into a region block, kept per variable
  name on the machinula (`AmbitusExscriptus`). Unchanged value = same
  pointer; changed value = new block, the old one is NOT freed (the
  program may still hold it).
- localtime copies the host's static tm into ONE region block per
  machinula, rewritten by the next call (as the host's static is).
  tm_zone inside it is still a host pointer.
- Both left the PURE list: native code now goes through the bridge
  and gets the same region pointer the interpreter gets. Before,
  native code got a host pointer that an interpreted callee could
  not read.

Not covered, by design: native code calls the PURE built-ins
(strstr, strlen, ...) in libc directly; a bad pointer there is the
native fault handler's business (effugium), not these checks.

The check order is: session refusal first, then handle, then
pointers - except fopen, which checks its two strings first because
the refusal test reads the mode string.

Test: new suite probatio_officina_monstratores. A table lists all
110 built-ins: 60 with the kind of each argument, 50 with no pointer
handed to the host. The suite fails if a built-in is in neither or
both, so a new built-in cannot be added without declaring its
pointers. `machinula_aedificatum_titulus(index)` was added for that
enumeration.

Plants (2026-12-08): 57 against probatio_officina_monstratores, all
red, source IDEM: one per built-in with its check deleted (39), plus
18 by hand (size-0 shortcut, wrapped range, fread overflow, format
and %s checks, sprintf/snprintf destination, snprintf capacity versus
bytes written, one right-hand string, time(NULL), four on the getenv
cache, two on localtime, getenv back on the pure list, the
enumeration's end). One of mine was badly made: it returned failure
from the formatter without recording a halt, and the interpreter
looped for 4 days 9 hours until I killed my own test process (the
known halt-less FALSUM trap; wish 01M8V3W2, third hit). Rewritten to
fall through to the host call, then red.

Speed, interpreted, median of 5, quiet machine: 176.1 / 988.8 /
1012.5 ms before; 180.3 / 985.6 / 1016.9 ms after (two runs
averaged). Within noise.

## 2026-12-08 — M5b II.7c: a built-in that fails must have halted

Every call site of `_aedificatum_vocare` treats FALSUM as "halt
already recorded" and breaks out without moving the instruction
pointer. If the built-in returned FALSUM WITHOUT a halt, `m->currens`
stayed VERUM and the outer loop re-entered the same call for ever.
No honest built-in does this, but a plant did (`_formare` returning
-1 for a null format with no `_vitium`): the suite hung for 4 days.

The channel now checks the contract: pons returned FALSUM and
`m->currens` is still VERUM -> `_vitium` "aedificatum sine halitu
defecit: <titulus>". `_aed_exit` is not affected: it returns FALSUM
after a BENE halt, so `currens` is already FALSUM. A longjmp returns
VERUM with `saltus_factus`. On the native path (`_pons_aedificati`)
FALSUM leads to the escape jump as before, now with a fault recorded.

When writing a new built-in: every `redde FALSUM` needs a halt before
it. Forgetting one is now a named fault, not a hang.

## 2026-12-18 - ferror builtin; fixtures must speak the host's numbers (M6 I.5)

`ferror` was missing from the builtin table and nobody noticed on
the Mac: the only caller on credo's path is `filum_octeti_legere`
(lib/filum.c:523), reached through `memoria_processus_legere`,
whose Mac variant uses Mach calls and whose POSIX variant reads
/proc through filum. On Linux every credo suite under the cursor
trapped ("decipula vocata: ferror"). Any interpreted program
calling ferror would have trapped on the Mac too.

Adding a builtin: probatio_officina_monstratores counts the table
(PROBATA + SINE_MONSTRATORIBUS must equal it) - list the new name
there or "tabula plena" goes red.

The machinula passes host structures and flags through untouched
(struct stat, struct dirent, open flags, errno). So test fixtures
cannot carry Darwin numbers: text fixtures take offsets from the
real headers at run time (`_signa_hospitis_supplere`), compiled
fixtures have a second golden per host (`*.linux.medulla`, chosen
by `FIXURA_HOSPITIS`, pinned by the lowering suite with
`#define HOSPES_LINUX 1` put before the source).

## 2026-12-18 - symlink builtin (M6 I.6)

`symlink` joins the table: a write (refused under
MACHINULA_RECUSARE_SCRIPTURAS), the NEW path (second argument) is
what goes in the read ledger. Listed in probatio_officina_monstratores
PROBATA with two string arguments. `probatio_filum` under the cursor
now gets past symlink and traps on `flock` next.

## 2026-12-22 - M6 II.5: officina builds and links under `cl`; the built-in table per host

**Measured first** (`cl` 19.52 on the Alienware, syntax only, empty
stand-in POSIX headers): of 30 officina sources 24 were clean.
officina_machinula.c missed 31 function names; officina_effugium.c is
POSIX signals throughout; the tools cursor, interpretare, vindex and
bibliothecae miss `fork`, `alarm`, `waitpid`, `clock_gettime`,
`open`, `dup`, `getpid` (left for plan-2 Task 7). A second probe,
linked, showed which POSIX names the Microsoft C runtime declares.

**The table on Windows** (112 rows on POSIX, 91 on Windows):

- C standard library and house hooks, 79 rows: unchanged.
- 12 POSIX names the runtime carries with the same name and meaning:
  `getcwd`, `rmdir`, `unlink`, `getpid`, `open`, `close`, `read`,
  `write`, `dup2`, `chmod`, `stat`, `mkdir`. The glue is shared;
  only argument forms differ (macros `HOSPES_MKDIR`,
  `HOSPES_NUMERUS_IO`, `HOSPES_NUMERUS_VIAE`): `mkdir` takes no
  mode there, `read` / `write` take `unsigned int`, `getcwd` takes
  `int`; a larger count is clamped to INT_MAX (a short read is
  legal).
- 21 names with no answer in the runtime: `fork`, `waitpid`, `kill`,
  `WIFEXITED`, `WIFSIGNALED`, `WTERMSIG`, `WEXITSTATUS`, `pipe`,
  `fcntl`, `poll`, `lstat`, `symlink`, `opendir`, `readdir`,
  `closedir`, `setenv`, `unsetenv`, `nanosleep`, `gettimeofday`,
  `clock_gettime`, `fsync`. Their glue and rows sit under
  `#ifndef _WIN32`. (The header text to Fran said 19 and 81; the
  count is 21 and 79.)

**Absent by name** needed no new mechanism: a function no module and
no table row defines links as a trap, and calling it halts with
`decipula vocata: <name>` (exit kind MACHINULA_DECIPULA). A program
that only contains the call still runs.

**Nothing is emulated** (Fran's word). Reason found while measuring:
the house libraries' Windows bodies do not call POSIX names; they
call the Windows API and the underscore runtime names (`CreateFileA`,
`FindFirstFileA`, `_open`). Emulating `opendir` would serve a script
written for POSIX, not the house suites. Six have a short answer if
a real program asks: `setenv`, `unsetenv` (`_putenv_s`), `fsync`
(`_commit`), `nanosleep` (`Sleep`), `gettimeofday`, `clock_gettime`.

**The Windows table on every host.**
`machinula_tabulam_hospitis_ponere("windows")` hides the 21 names in
`machinula_aedificatum_quaerere` (process-wide; machines created
afterwards see it), so the Mac's gates see what Windows sees. On
Windows the rows do not exist, and asking for "macos" or "linux" is
refused. The list (`NOMINA_POSIX_SOLA`) and the guards are two
statements of one fact; the test pins both against the same 21 names
and the count 91, on the Mac under the switch and on Windows
natively.

**Bug met.** The binding loop in `machinula_creare` now goes through
`machinula_aedificatum_quaerere`. I stored its result in an `i32`,
which is UNSIGNED in this house: `-1 >= 0` was true, every unbound
trap became built-in number 4294967295, and the first call crashed
(bus error on the Mac, access violation on Windows). The host check
did not see it (81/81): it has no trap left unbound. Fixed with an
`s32`.

**effugium.** officina_effugium.c keeps its POSIX body under
`#ifndef _WIN32` and gains a Windows body with the same surface:
`officina_effugium_parare` returns false with the cause "hospes
Windows: tergum nativum deest". `machinula_nativum_compilare` already
refuses earlier on any non-arm64 host. New
lib/memoria_exsecutabilis_windows.c gives the executable-memory
surface so clients link; `reservare` refuses by name.

**Windows system headers.** New officina_systema_windows.h (the
pattern of lib/systema_windows.h): the one place that includes
`<windows.h>`, `<io.h>`, `<direct.h>`, `<process.h>`, empty off
Windows, included first after postulata_posix.h. The formatter
refuses a system include before a house include, so a house wrapper
is the conforming form.

**The amalgam** (detail in silva/instrumenta/silva_amalgama.worklog.md):
the amalgam tool now keeps a `_WIN32` condition when it lifts an
include to the prologue; "windows" is a named amalgam host. The
officina amalgam compiles under `cl` at /W3 with no warning (with
`_CRT_SECURE_NO_WARNINGS` and `_CRT_NONSTDC_NO_WARNINGS`).

**Run on Windows** (files copied over uncommitted, checkout restored):
both amalgams compile; the host check links and prints `81/81
fideles`. Through the port's runner, built from the separate sources:
probatio_officina_forma_hospitis 634 checks (the four host-form
sections of Task 3 and the new table section: interpreted programs
ran on real Windows for the first time here), probatio_officina_regio
132, probatio_officina_amalgama 19.

**First look at the whole suite on Windows** (not this task's bar; a
starting point for Task 7): 11 green, 4 red (demissio, lanceatores,
monstratores, vindex), 7 not built (bibliothecae, sessio: `getpid`
in bibliothecae.c; legatus, machinula, nativum, renovatio: a missing
include in the test; vindex_visum: tessera) of 22. None investigated.

**Not covered.**
- `stat` on Windows fills the runtime's 48-byte `struct stat` with a
  4-byte `st_size`; our POSIX header text has no Windows supplement
  yet (Task 6). `open` flag values differ there (`O_CREAT` 256).
- Text mode: the runtime's `open` and `fopen` translate line ends
  unless told otherwise. Native and interpreted do the same thing,
  so equal output proves nothing about it.
- A count above INT_MAX in `read` / `write` is clamped, untested.

## 2026-12-24 - M6 II.8: seven built-ins from real programs

setbuf, feof, labs, acos, srand, rand, rewind - each one a DECIPULA
that stopped a knotapel standalone program or a Task 8 script. Tests
in fixa/machinula/pura_altera.medulla (red first), table 112 -> 119.
- setbuf: validates the handle, otherwise does nothing. The machine's
  streams are the host's FILE; changing their buffering under a
  capture would only reorder output.
- labs: the argument is cut to the HOST's long (4 bytes on Windows),
  as the host function would.
- srand / rand: the host's generator and state, shared with the
  interpreter process itself. Nothing in officina calls rand, so the
  program sees the sequence its native build sees on that host.
- acos carries its pure pointer (native backend can call it); the
  others are NIHIL like their neighbours.

## 2026-12-26 - M6 2b.3: 22 Windows-only built-ins (files and paths)

- Rows for Windows-only names stand on every host; only the host call
  is under `#ifdef _WIN32`. Order inside each glue: session refusal,
  pointer checks, then the host call or, off Windows,
  `_hospes_alienus` (RECUSATIO, "<nomen> in hoc hospite abest"). Keep
  that order: the bad-pointer tests on the Mac depend on the checks
  coming before the host branch.
- `machinula_aedificatum_quaerere` hides `NOMINA_WINDOWS_SOLA` on a
  POSIX host unless the table "windows" is set. On Windows nothing is
  hidden (the POSIX-only rows do not exist there).
- `machinula_aedificatum_titulus(n)` still enumerates ALL rows on
  every host, hidden or not. probatio_officina_monstratores counts
  with it, so its four lists must cover every row on every host.
- The glue block must sit after `_descriptores_recusati` and
  `_aed_mkdir`; I first put it beside closedir and the amalgam
  generator answered with "nomen inclassificabile: _aed_commit_windows"
  - that message was only the echo of an implicit-declaration error.
- `FORMA_INVENTI_WINDOWS` 320 and `FORMA_ATTRIBUTORUM_WINDOWS` 36 are
  the certified sizes; on Windows a negative-array typedef fails the
  build if the real headers disagree.
- `_error_retro` right after the host call, before `lectiones_notare`
  (the note may touch files and change the host's last error).
- `long` is 32 bits on Windows: `_lseek` offset and `_locking` count
  are read as S32.
- A script lesson: `printf("%d %d", f(), g())` with side effects
  prints differently under `cl` (right to left). The comparison list
  compares outputs, so such a script reports NON PAR for a reason
  that is not the interpreter's.

## 2026-12-28 - six built-ins from the Windows sweep (M6 2b.6)

`tan`, `tanh`, `asin`, `strspn` (pure, every host, called directly by
the native backend) and `QueryPerformanceCounter` /
`QueryPerformanceFrequency` (Windows only; both refused in a session
that refuses time, checked pointer of 8 bytes, real call only under
`_WIN32`). `fscanf` was left out: one suite needs it and it wants a
scanner over a file handle.

## 2026-12-28 - starting other programs on Windows (M6 2b.6, group 2)

24 built-ins, everything lib/processus_windows.c and
lib/memoria_processus_windows.c call. Decisions:

- HANDLES. The program holds the real host handle, but the VM accepts
  only handles it gave out itself (chain `ansae_windows`). An invented
  number could close one of the interpreter's own handles or kill an
  unrelated process, so it halts by name ("CloseHandle: ansa
  insana"). This is stricter than Windows, which would answer FALSE.
  `machinula_ansas_claudere` closes what is left, and a job with
  KILL_ON_JOB_CLOSE then takes its tree with it.
- ATTRIBUTE LIST. It lives in the program's own memory in a layout
  only Windows knows, so its address is noted (`indices_windows`) and
  only a noted address may be changed, deleted or handed to
  CreateProcessA. Only the HANDLE_LIST attribute is carried; each
  handle in it is checked.
- CreateProcessA reads the start-up record first: three stream
  handles, the list, and the environment block string by string up to
  the empty one. A Unicode environment is refused.
- Order in every row: session, pointers, handles, host call,
  `_error_retro`.
- OpenProcess takes any process id, like `kill` on POSIX.
- `ReadFile` with OVERLAPPED and `CreateFileA` with a template halt by
  name: nothing in the house uses them.
- `strerror` (every host) came with them: five suites reached it right
  after the first child process ran. The host's text is copied into the
  region, one block per error number, so an earlier message stays valid
  after a later call (the library keeps such pointers). The copying
  part of `getenv` is now shared (`_textum_exscribere`).

## 2026-12-29 - BCryptGenRandom (M6 2b.6)

System generator only (algorithm handle NULL); a handle cannot be
opened, so any other value halts. Refused in a session like the clock:
the result cannot be repeated. The `#pragma comment(lib, "bcrypt")`
sits beside the glue so that no build script has to name the library.
