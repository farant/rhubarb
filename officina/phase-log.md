# officina — phase log

Append-only. INTENTIO opens a phase, RELATIO closes a chunk/milestone;
full-log audit at milestone boundaries. Chronology is the re-entry reader's
map — never insert, only append.

## NATIVITAS (2026-07-09)

Officina's books are born (interview Q14: milestone narrative lives here;
silva's phase-log gets pointer entries when silva code changes). Prior
history lives silva-side and in project-specs: M0 semantica CLOSED
2026-07-08 (M0a+M0b, silva/phase-log.md) — demissio's input contract
{typus naturalis, typus conversus} FROZEN, haruspex 4,801/0, auspex
3,753/0, coverage 100.00%. Design arc for M1: officina-simulatio-3.md
(pretend-build, complications C1-C9) → officina-m1-interview.md (15
DECISUS) → officina-m1-spec.md (the plan) → vocabularium-medullae.md
(the SEALED vocabulary).

## M1a — INTENTIO (2026-07-09): silva exports + medulla core

**Bar: byte-identical textual round-trip on golden fixtures
(dump(parse(t)) == t); suite green; officina amalgam VERIFICATUM.**

Sealed decisions this milestone leans on (spec §I): modulus-per-TU
(conexio at M2; internal-linkage naming pre-sealed: `$<file-stem>.<name>` /
`$<functio>.<name>`); vocabulary per vocabularium-medullae.md (house
suffixes .s/.i/.f, sigils %/$/@, et/vel/aut/complementum, named conversion
family, sistere, arca); dump defines canonical form, strict parser.

**Chunk A — silva export package** (silva-side; hospes call per row; silva
phase-log pointer entry on landing):
1. Nexus symbolorum: semantica records use-site→symbol during analysis
   (typationes parallel-table pattern); public row proposal
   `silva_c89_symbolum_nodi(sem, nodus)`, canonical-aware.
2. `silva_c89_constans_aestimare(sem, nodus, &valor)` — expose the
   existing aestimator.
3. `silva_c89_chorda_decodere(piscina, nodus)` — escape-decoded string
   bytes (wraps _fugam_decodere; do NOT reimplement).
4. Declare `silva_oraculum_responsa_vacare` in silva.h (one line; it
   already exists with external linkage).
Amalgamare after; suite + hospes green.

**Chunk B — medulla structs + builder**: modulus/functio/blocci/
instructiones with TAGGED operands (registrum | immediatum | symbolum |
datum-ref; per-functio operand pool for vocare arity — sim C2); origo on
every instruction (in-memory always — sim C3); arca frame-slot model;
MedullaDatum {imago, relocationes} (sim C8); builder enforces terminator
discipline. Unit suite (probatio_officina_medulla.c).

**Chunk C — textual form + amalgam birth**: dump + strict parser
(vocabularium §VII); hand-written canonical .medulla fixtures in
probationes/fixa/; round-trip harness = THE BAR; amalgama/officina.c +
hand-written officina.h born (shared silva_amalgama mechanism), hospes +
VERIFICATUM gates.

Then: M1a RELATIO + audit → M1b INTENTIO (demissio; bar: corpus lowers,
0 ruinae, sistere classified, fusor green, every dump round-trips).

Known risks carried from simulatio-3: C2 operand shape is the most-copied
struct (get it right in B before C pins goldens); C4 binding-table is the
largest export (semantica change, not a header line); goldens pin AFTER
the vocabulary — never before (it is already sealed, so safe).

### M1a CHUNK A — RELATIO (2026-07-09): exporta demissionis SHIPPED

All four export-package items landed silva-side (detail:
silva/fontes/silva_c89_semantica.worklog.md 2026-07-09):

1. **Nexus symbolorum** — `silva_c89_symbolum_nodi` + `nexus_numerus`.
   Bindings recorded at BOTH resolution sites (identifier expression +
   vocatio callee — implicit synthesized callees bind too:
   `symbolum_nodi(callee)->est_implicitum` works). Canonical-aware and
   canonical-RELATIVE like typatio.
2. **`silva_c89_constans_aestimare`** — existed in fontes with the exact
   proposed signature; the gap was the silva.h row only (cheaper than
   the sim priced).
3. **`silva_c89_chorda_decodere`** — decoded bytes into a caller piscina;
   fragments concatenated, embedded NUL safe, NO trailing NUL
   (acies.numerus = octeti+1 carries it; demissio zero-fills from the
   type). FINDING: the L-string park is PRE-PARSER (`L"ab"` does not
   parse) — decodere's L guard is defensive armor, not a live path.
4. **`silva_oraculum_responsa_vacare`** — declared in silva.h (existed
   in silva_commissio.h all along).

Gates: semantica suite 308/308 (+22 asserts: nexus identity through the
index, implicit-callee binding, decode with \x/\0/fragments,
invalid-escape FALSUM); silva 29/29; amalgam VERIFICATUM (hospes 28/28,
all five rows called with content asserts); percursus corpus sweep
UNCHANGED on every baseline (0 errores, coverage 100.00%, 399
diagnostica / 31 plagulis, 305 indecisa) — nexus recording is invisible
to every existing gate.

**NEXT: Chunk B — medulla structs + builder** (officina/fontes/
officina_medulla.{h,c}: modulus/functio/blocci/instructiones, tagged
operands + per-functio operand pool (sim C2 — the most-copied struct,
settle before goldens pin), origo on every instruction, arca slots,
MedullaDatum {imago, relocationes}, terminator discipline enforced by
the builder; probatio_officina_medulla.c; officina
compile_probationes.sh born).

### M1a CHUNK B — RELATIO (2026-07-09): medulla structurae + fabrica SHIPPED

First officina code. officina/fontes/officina_medulla.{h,c} +
probatio_officina_medulla.c (72 asserts, green) + compile_probationes.sh
born (saltuarius template; silva amalgam as object from day one).

Shape as INTENTIO'd, three refinements recorded in the worklog:
- **Operand held at 16 bytes** (sim C2): sistere causae are module-level
  INTERNED chordae (dedup — the same diagnostic repeats thousands of
  times corpus-wide); operand carries an index (new genus CAUSA).
- **Three fixed operands (a/b/c) + stiva**: ramus and copia need exactly
  three; only vocare's arguments overflow to the per-functio operand
  pool. The common instruction is self-contained.
- **Conversion suffix order pinned**: typus = FONS, typus_secundus =
  FINIS (matches `extendere.s32.s64` reading order).

Everything is index-referenced (blocci/registra/symbola/causae) with
names riding along for the dump. Terminator discipline lives in
medulla_emittere (positive + negative tested). MedullaDatum ships with
imago (zero-filled) + relocationes and bounds-checked writes (sim C8).
Register auto-names "tN"; the C parser should treat register names as
an opaque namespace (worklog note).

Latina landmine SEVENTH firing: `magnitudo` as field/param name
(→ magnitudo_octetorum, TypusC89 precedent).

**NEXT: Chunk C — textual form + amalgam birth**: dump + strict parser
per vocabularium §VII (dump defines canon; float-immediate canonical
form is C's one open decision — worklog note on exactness vs
readability); hand-written canonical .medulla fixtures in
probationes/fixa/; round-trip harness = THE M1a BAR
(dump(parse(t)) == t); amalgama/officina.c + officina.h born (shared
silva_amalgama mechanism) + hospes + VERIFICATUM gates; then M1a
RELATIO + audit.

### M1a CHUNK C — RELATIO (2026-07-09): forma textualis + amalgama nata SHIPPED

**THE M1a BAR IS GREEN: dump(parse(t)) == t byte-identical** — the
fabrica-built $summa dumps byte-identical to the COMMITTED fixture
(fixa/summa.medulla pins the scriptor); both canonical fixtures
round-trip byte-identical; the commented fixture holds the idempotence
bar; floats are bit-exact through the cycle (%.17g, DECISUS mid-chunk
with the comment-skip policy — vocabularium §VII updated to settled).

Shipped: officina_medulla_textus.{h,c} (scriptor canonicus + lector
strictus line-based; blocks pre-scanned per functio for forward ramus
targets; medulla_emittere doubles as the lector's validator — the
fabrica discipline catches double terminators and bad registers for
free); fixa/{summa,omnia,commenta}.medulla;
probatio_officina_textus.c (37 asserts: golden, round-trip,
idempotence, float bits, error lines). Suite 2/2 (109 asserts total).

**Amalgama nata**: amalgama/officina.{c,h} (hand-written vanilla
officina.h — ALL Medulla structs transparent, consumers build
instructions; OfficinaXar is a transparent layout-exact copy, the
TesseraChorda pattern one size up), manifest amalgamator.c (tessera
exemplar; chorda excludes 44/45 functions), hospes.c 25/25 (pollution
+ golden equivalence + round-trip through the PUBLIC surface, every
public row called), amalgamare.sh — **VERIFICATUM (standalone +
hospes + nm-intersectio 0)** on birth day. Finds in the textus
worklog: Xar typedef-unit vs Piscina split-tag cadenda behavior;
MEDULLA_TYPUS_NIHIL token-identity; the i32-unsigned slip's officina
debut.

## M1a — RELATIO MILLIARII (2026-07-09)

**M1a CLAUSUM. Silva exports + medulla core: the IR exists, builds,
prints, parses, and ships as a verified amalgam.** Bars, all met:
**byte-identical textual round-trip** (canonical fixtures + goldens;
idempotence for commented files); suite green (2 suites, 109 asserts;
silva side: semantica 308/308, silva 29/29); **VERIFICATUM** for BOTH
touched amalgams (silva.h grew 5 rows, hospes 28/28; officina.{c,h}
born, hospes 25/25, nm-intersectio 0).

Three chunks, one day: A silva export package (nexus symbolorum +
constans_aestimare row + chorda_decodere + responsa_vacare decl —
two of four were header-rows-only, cheaper than the sim priced);
B medulla structs + fabrica (tagged operands 16B with causa
interning, a/b/c + stiva, terminator discipline, MedullaDatum
{imago, relocationes}); C textual form + amalgam birth.

**AUDITUS (full officina phase-log re-read; young book, all entries
this milestone):** INTENTIO items all delivered; carried risks all
closed (C2 operand shape settled in B BEFORE goldens pinned in C;
C4 binding table landed as a semantica feature; goldens pinned after
the sealed vocabulary — zero op renames needed during
implementation, the ceremony held). Vocabulary refinements during C
were STRUCTURAL only (float form, comment policy — Fran DECISUS'd
mid-chunk; vocabularium §VII updated from proposed to settled).
Parks, named with owners: textual provenance attribute → M3
(indicium is the consumer; in-memory origo already carried);
partial-octeti tolerance = documented non-canonical convenience;
big-zero datum images materialized in full (optimization note, on
measurement); symbol/causa interning linear (fusor measures, then
tabula if hot).

Latina landmine counter: magnitudo fired in B (seventh); the
i32-unsigned slip made its officina debut in C.

**NEXT: M1b — demissio.** Bar: every corpus TU lowers, 0 ruinae,
N sistere all classified; fusor sweep green; every corpus dump
round-trips byte-identically; golden dumps pinned for lowering
fixtures. Chunks per officina-m1-spec.md §III: A driver + expressions
+ statements → B calls + aggregates + address-taken → C static data
→ D fusor + close. Consider the INTENTIO after Fran's commit.

## M1b — INTENTIO (2026-07-09): demissio

**Bar: every corpus TU lowers — 0 ruinae, N sistere ALL classified
(per-causa counts, the percursus-diagnostics discipline); fusor sweep
green; every corpus dump round-trips byte-identically through the
textus lector; golden .c→.medulla dumps pinned for lowering
fixtures.**

Design is ALREADY PAID: simulatio-3 pretend-built this pass
(complications C4-C9 all have shipped answers), the interview sealed
trap policy + module model + static naming, and every input demissio
reads is public and frozen ({typus, conversio}_expressionis,
symbolum_nodi, constans_aestimare, chorda_decodere, formam_computare,
symbolum->valor/repositio/est_implicitum, membra[].offset). No new
simulation; this INTENTIO is execution planning.

**Boundary decisions (recorded now):**
- officina_demissio.{h,c} consumes silva THROUGH amalgama/silva.h
  ONLY (house rule). officina.h refers to silva types TAG-ONLY
  (`struct SilvaParsura*`, `struct SilvaSemantica*` — both tags
  verified present in silva.h) so officina.h stays include-free;
  the amalgam officina.c #includes "silva.h" as its ONE documented
  external dependency (officina is downstream of silva BY
  ARCHITECTURE; amalgamare.sh compiles with -Isilva/amalgama and
  hospes links both amalgams — the saltuarius dual-host pattern).
- Entry (proposal): `MedullaModulus* demissio_currere(Piscina*,
  const SilvaParsura*, const SilvaSemantica*, OfficinaChorda
  titulus_moduli)` — takes the POST-FLIP parsura + sem₂ (the
  canonical-relative contract); the two-pass driver is the CALLER's
  (fusor copies percursus; probationes use a small local driver).
- Internal-linkage mangling implemented here per the sealed scheme:
  file statics `$<file-stem>.<name>` (stem from modulus titulus),
  function statics `$<functio>.<name>`.
- RESEQUENCING from spec §III (reason recorded): the address-taken
  pre-pass moves from Chunk B INTO Chunk A — scalar identifier
  lowering needs register-vs-arca residency on day one, the pre-pass
  is one small walk (sim design: base-object chain, `&s.a[i].x`
  marks s; aggregates/arrays always arca), and splitting residency
  across chunks would churn every golden at B.

**Chunk A — demissio nata: driver + expressiones + sententiae.**
officina_demissio.{h,c}; address-taken pre-pass (pointer-keyed side
table, M0b creare_chorda pattern); functio definitions → medulla
(params, register-resident scalars, arca for addressed/aggregates);
_ut_valor/_ut_locus expression pair — conversus annotation → the
conversion-op family, ZERO UAC logic; all operators (compound
assignment pre-chewed; shifts LEFT-promoted as annotated; &&/||/
ternary naive block materialization); statements si/dum/fac/per/
commutatio (compare-chain)/salta/frange/perge/redde/sententia;
sistere for anything unlowerable (NEVER crash — tree-sitter posture
inherited); golden fixtures fixa/*.c + .medulla pairs (scalar
arithmetic, control flow, goto/switch); manifest + officina.h rows
+ hospes when the entry lands; probatio_officina_demissio.c with a
local parse+analyse driver.

**Chunk B — vocationes + aggregata.** Direct/indirect/variadic calls
(args pre-converted; arity tolerated); builtin routing is NOT here
(conexio/M2 — symbols stay EXTERNUM); aggregate return = explicit
destination parameter (C7); member access via membra[].offset after
formam_computare; subscript scaling by element size; struct
assignment = copia; goldens grow (vocatio, structurae).

**Chunk C — data statica.** Globals → MedullaDatum (aestimator
staticus wrapping constans_aestimare; address constants → relocatio
pieces — strings HIGH-VOLUME, fn-addresses rare, same mechanism);
string literals → anonymous data via chorda_decodere (bytes; NUL
from acies.numerus zero-fill); congeries direct correspondence
(elision measured ZERO); union initializers first-member; tentative
definitions; function-scope statics mangled; goldens grow (tabulae,
chordae).

**Chunk D — fusor + clausura.** instrumenta/principalia/fusor.c +
fusor.sh: the percursus two-pass copied verbatim (parse w/ contextus
+ systema lexicon → sem₁ → augere → responsa_vacare → recanonicare →
sem₂ → demissio) over every corpus TU; report functiones/
instructiones/data/sistere per causa (classified, the honest bar);
round-trip every dump through the lector (byte-identical); timing +
apex memoriae (cost-curve history, cultura rule); publica complete +
hospes; M1b RELATIO + FULL phase-log audit (milestone rule) + M1
SEALED (spec-v2 §XI actuals; memory).

**Named risks:** the corpus meets a NEW consumer again — budget a
real-bugs day (the M0b lesson: three real bugs on first corpus
contact; classify by CAUSE before theorizing, the 20-minute
diagnostic-spike instrument); POSIX-incomplete plagulae (~31) are
the KNOWN sistere class — anything beyond them gets classified, not
papered over; arca-vs-register residency decisions are demissio's
first place to silently diverge from C semantics (goldens +
differential eyeballs on fixtures); dump volume on generated-table
TUs (arbor2_glr_tabula: MBs of octeti lines) — fusor round-trips in
memory, never writes corpus dumps to disk.

### M1b CHUNK A — RELATIO (2026-07-09): demissio nata SHIPPED

officina_demissio.{h,c} (~1,600 lines) — driver, expressions,
statements, residency — compiled CLEAN under the full flag wall on
the first try, and both lowering fixtures (scalaria.c: arithmetic/
conversions/pointers/increments; fluxus.c: switch/while/do/goto/
labels/break/continue) lower with **ZERO sistere** (asserted), all
functiones terminated, dumps byte-identical through the lector,
goldens pinned AND inspected. Suite 3/3.

Detail in officina_demissio.worklog.md; headlines:
- The frozen M0b contract pays exactly as designed — demissio has
  ZERO promotion logic, just annotation obedience; conversions dump
  as the named op family.
- Declarator binding needed NO new silva export: the public symbol
  index carries lexema tokens → one pointer-keyed map per TU.
- Pre-pass = one generic recursion over public nodus->loci; arca
  ops in the entry block; captured params respilled.
- **FIND: byte-identity is not genus identity** — %.17g dumped
  100.0 as "100", which reparses as an INTEGER immediate; the
  round-trip bar could not see it; golden INSPECTION caught it.
  Scriptor now appends ".0" to unmarked floats. Golden blessing is
  a real gate.
- Nested case labels are flat siblings in silva's tree — the
  two-pass switch lowering handles `case 1: case 2:` fallthrough
  with no special case.
- Amalgam: demissio folded in; officina.c gained its ONE documented
  external include (silva.h); hospes is now a dual-amalgam host
  (28/28: parse→semantica→demissio→golden text through the public
  surfaces of BOTH amalgams); manifest vendors tabula_dispersa +
  friatio. VERIFICATUM (standalone + hospes + nm-intersectio 0).
- Emendatio: demissio_currere takes NON-const sem (forma pigra +
  aestimator mutate tables on query; INTENTIO said const).

**NEXT: Chunk B — vocationes + aggregata**: vocatio (direct/
indirect/variadic; args pre-converted; symbols stay EXTERNUM —
routing is conexio's), accessus via membra[].offset, subscriptio
scaling, copia for struct assignment, aggregate params/returns
(explicit destination convention), the three "nondum (M1b B)"
causae retired; goldens grow.

### M1b CHUNK B — RELATIO (2026-07-09): vocationes + aggregata SHIPPED

The three "nondum (M1b B)" causae retired: vocatio (direct $symbolum /
indirect register — (*f)(x) collapses to f(x) for free), accessus
(membra[].offset; incomplete access keeps its classified sistere =
the POSIX causa), subscriptio (scaled, commutative). Aggregate
convention (C7) end-to-end and VISIBLE in the goldens: $duplicare is
`(i64 %reditus, i64 %p) -> vacuum` with `copia %reditus, %f, 8`;
by-value args copy into caller temps; by-value params flip sedes to
arca (the incoming register IS the address). Struct assignment and
aggregate initializers = copia. Nested-call stiva contiguity solved
by local-buffer-then-one-append (rotunda pins it).

aggregata.c (calls, variadic call, fn-ptr param, arrays, struct
by-value round trip) lowers with ZERO sistere; golden pinned +
blessed; suite 3/3; amalgam VERIFICATUM hospes 28/28. Worklog: the
variadic arg-width note (machinula M2 convention, not a medulla
change) + three v1.1 polish notes.

**NEXT: Chunk C — data statica**: globals → MedullaDatum (aestimator
staticus wrapping constans_aestimare; address constants → relocatio;
strings via chorda_decodere), congeries locals + statics, function-
scope statics ($functio.nomen mangling), tentative definitions;
"nondum (M1b C)" causae retired; goldens grow (tabulae, chordae).

### M1b CHUNK C — RELATIO (2026-07-09): data statica SHIPPED

Globals, tentative definitions, string literals, function-scope
statics ($functio.titulus per the sealed mangling), local congeries
(hybrid: constant → one $congeries_N image + copia; mixed → $zeri_N
+ element stores; char-array strings → padded $chorda_N + copia).
**Relocatio settled ADDITIVE** (prior slot bytes = addend —
&acies_plena[1] pins it in the golden; vocabularium §VI updated; no
new MedullaRelocatio field needed). decodere's SilvaPiscina need
resolved by a transient demissio-owned piscina (no API churn). Float
images via a small demissio-side evaluator (public aestimator is
integral-only). File-scope failures _notare (module-level causa —
the honesty bar covers file scope without a functio context).

statica.c lowers with ZERO sistere; golden blessed byte-by-byte
(LE images verified by hand). Suite 3/3; amalgam VERIFICATUM
(hospes 28/28); silva untouched green. All "nondum" causae now
RETIRED — demissio has no named holes left.

**NEXT: Chunk D — fusor + clausura**: the corpus sweep instrument
(percursus two-pass copied verbatim), sistere classification
per-causa over all TUs, round-trip every dump through the lector,
timing + apex memoriae, publica complete, M1b RELATIO + FULL
phase-log audit + M1 SEALED (spec-v2 §XI actuals; memory).

### M1b CHUNK D — RELATIO (2026-07-09): fusor + corpus SHIPPED

The sweep instrument lives (instrumenta/principalia/fusor.c +
fusor.sh — the percursus two-pass exscriptus through the PUBLIC
surface, with -v per-file attribution and -causa origo-line probes).
FIVE real finds on first corpus contact, all fixed same-day (worklog:
ambiguus-canonica-is-an-INDEX; sizeof-locals vs closed scopes;
incomplete arrays completed by initializers; NULL-initialized static
pointers vs the aestimator; float binarium initializers). The
classification table IS the instrument — genus-numbered causae +
origo probes turned each row into a cause in minutes.

## M1b — RELATIO MILLIARII (2026-07-09)

**M1b CLAUSUM. Demissio: arbor typata -> medulla, corpus totum.**
Bars, all met:
- **571/571 plagulae lowered, 0 ruinae** (571 = every findable .c
  minus 2 over-tectum; percursus's 750 counts .c+.h — a PARSER's
  corpus; demissio's corpus is TRANSLATION UNITS, delta by design).
- **11,289 functiones; 106,717 data; 1,153,305 instructiones.**
- **sistere 2,870 in 102 plagulis — 16 causae, ALL classified with
  owners**: POSIX faces (accessus structurae incompletae 1,160 +
  locals — systema_posix park, pulled by M2 Wave 1), nested-chain
  park (unflipped forks: vocatio sine typo 205 + downstream poison
  ~870 — the M0a park's demissio face), stb_image vendored (forma
  rows in imago.c), semantica-diagnosed identifiers (126), small
  named tails (16).
- **Circuli 571/571 byte-idem** — every corpus dump reparses and
  re-dumps identically through the lector.
- Goldens: 4 fixture pairs pinned + blessed (scalaria/fluxus/
  aggregata/statica).
- Tempus: arbor 99s | demissio 5s | circulus 207s. Apex 9.7 GB
  (demo_52, data-dense; dump ~3x in memory — on-measurement park).
- VERIFICATUM (hospes 28/28 dual-amalgam) after every change.

Four chunks, one day. Emendationes recorded: addr-taken resequenced
into A; sem non-const; est_implicitum routing (M1a). Eight real
finds across M1b (three in A-C, five in D) — the "new consumer meets
the corpus" law now has three data points (M0b: 3, M1b: 8).

**AUDITUS PLENUS (phase-log totum relectum):** all INTENTIO items
delivered or emended-with-reason; carried risks closed (C2 operand
shape settled before goldens; C4 binding table landed silva-side at
M1a; vocabulary held END TO END — zero op renames from ceremony to
corpus). Parks with owners: variadic arg-width convention → M2
builtin bridge; jump tables → M2-if-profiled; &&/|| naive
materialization → M5-if-ever; textual provenance attribute → M3
(indicium); float-evaluator scope + notae tails (3+5+4+1) → named,
-causa instrument makes each a 5-minute look; .h-not-lowered =
principled corpus definition; dump-memory 3x → on-measurement.

**M1 SEALED.** Medulla + demissio shipped: the IR exists, prints,
parses, round-trips byte-identically, and the WHOLE MONOREPO lowers
through the frozen M0b contract with every stop classified.
**NEXT: M2 — machinula + builtins** (corpus bar: credo suites pass
interpreted, Waves 0+1; piscina suite first — the memory-model
gate; conexio design opens the milestone: module merging, EXTERNUM
resolution, builtin routing = definition-absent, the additive
relocation loader, variadic arg-width convention).

### ADDENDUM ANTE COMPACTIONEM (2026-07-09) — M2 engine hints

Nothing in-flight (M1 SEALED, gates green); accumulated hints for
whoever designs M2 machinula, recorded before they evaporate:

- **M2 opens with CONEXIO design** (named in the M1b RELATIO), and
  the proven arc applies: consider simulatio-4 → interview →
  INTENTIO — machinula has REAL unknowns (region allocator layout,
  value representation, builtin bridge mechanics, module loading).
  Conexio's job list: merge moduli (symbol union by name; internal-
  linkage names already globally unique via the sealed $-prefixes);
  EXTERNUM resolution = definition-present → link, absent → builtin
  table, neither → honest failure; the ADDITIVE relocation loader
  (slot = symbol address + slot's prior 8 bytes as addend).
- **Named convention to DECISUS at M2 design**: register width
  semantics — registers are 64-bit words; define whether sub-64
  values sit sign-/zero-extended (affects legere/scribere/movere
  and the variadic builtin bridge: stiva operands are 64-bit slots,
  printf-family reads widths from format directives).
- **Corpus bar mechanics are pre-researched** (spec-v2 §III):
  exit-code only, CWD = repo root, piscina suite FIRST (the
  memory-model gate: pointer identity + 16-byte alignment +
  indeterminate malloc + union aliasing), Waves 0+1 = v1 (~80
  suites), Wave 0 builtin floor in §IV, qsort-as-builtin dissolves
  the only trampoline.
- **The 2,870 sistere sites are LOADED, not defused**: Wave 0/1
  suites should never EXECUTE one; if one fires at runtime, that is
  the honest signal (likely = the systema_posix pull, the NAMED
  Wave-1 prerequisite — filum needs struct stat).
- **sistere at runtime**: halt printing the causa + position;
  origo is in-memory only (textual provenance still parked → M3).
- M2's instrument analog: the corpus-bar runner (per-suite: lower
  all TUs → conexio → run principale → exit code) + differential
  spot-checks (same test native vs interpreted, byte-for-byte).
  Fusor remains the standing lowering gate.
- Re-entry: officina/CLAUDE.md → this phase-log tail (M1b RELATIO +
  AUDITUS + this addendum) → officina-spec-v2.md §III/§IV/§V/§VIII →
  vocabularium-medullae.md → demissio/medulla worklogs. NEVER
  implement from a compaction summary alone.
- **Diagnostic investments pre-mapped (2026-07-09, post-compact):**
  project-specs/officina-m2-diagnostica.md — six ranked investments
  (flight recorder w/ origo backtraces, deterministic mmap base,
  poison-fill guards, classification-table runner, dispatch counters,
  -vestigium trace) + the origo→(fons,linea) distillation item (=
  indicium's line table born early). Feeds simulatio-4 + M2 INTENTIO.

## M2 — INTENTIO (2026-07-09): machinula + conexio + builtins

**Bar (per chunk, sealing at M2d): M2a the world LINKS (all cached
lib moduli + test modulus, 0 load failures, trap stubs counted+named,
$main found, relocations patched, hand-written .medulla loads) →
M2b probatio_piscina GREEN interpreted (exit 0 + stdout
byte-identical to native — the memory-model gate) → M2c Wave 0 GREEN
(~65 suites, classification table honest) → M2d Waves 0+1 GREEN
(~80 suites) = M2 SEALED = officina v1 execution shipped.**

Design is ALREADY PAID: three grounding agents (loader surface, libc
reality, suite composition) ran BEFORE simulatio-4; the sim
pretend-built the pass (C1-C12 all have shipped answers); the
16-DECISUS interview sealed every fork (officina-m2-interview.md);
officina-m2-spec.md is the plan; officina-m2-diagnostica.md's six
instruments are ADOPTED as first-class deliverables. This INTENTIO is
execution planning.

**Boundary decisions (recorded now):**
- THREE new fontes modules + one instrument: officina_regio (owned
  region), officina_conexio (linker/loader), officina_machinula
  (interpreter + builtins), instrumenta/principalia/cursor.c +
  cursor.sh (corpus runner; SEPARATE from fusor, which stays the
  standing lowering gate). Vocabulary adds NOUNS ONLY (regio,
  descriptor, ansa, cursor, vestigium, custos) — the sealed op
  surface is untouched.
- SILVA BOUNDARY: regio/conexio/machinula never touch silva types.
  The origo→(fons,linea) distillation needs SilvaNodus descent + the
  SilvaExpansio, so it lives SILVA-FACING-SIDE as a demissio-adjacent
  helper producing a pure medulla-side line table (structure defined
  in officina_medulla.h, no silva types) — consumed by machinula's
  flight recorder without front-end coupling. Distillation runs while
  the front-end is alive; per-TU pipeline = parse → sem → demissio →
  distill → FREE front-end arenas (the 9.7GB-apex answer; moduli +
  line tables resident, ~100MB-scale).
- CONEXIO MODEL (sim C1-C6): global symbol table (tabula_dispersa +
  friatio, names interned length-aware into a conexio piscina) + one
  translation array per module; moduli IMMUTABLE (no instruction
  rewriting). LINK THE WORLD (no per-suite manifests exist or are
  computable — grounded). Lazy trap stubs for unresolved symbols
  (fault-if-CALLED, sistere's posture at the link seam;
  classification gains "builtin deest"). Function DESCRIPTORS: 16B
  region-resident {s64 tag; functio ref} per functio — descriptor
  address IS the fn-ptr value; tag = the M5 native seam. Extern-data
  cells: stdin/stdout/stderr as opaque ansae (0/1/2; fopen returns
  3+) + errno with bridge write-back (errno is on the WAVE-0 path —
  entitas).
- MACHINULA CONVENTIONS: width DECISUS = canonicalize on write (every
  op writes a full 64-bit word extended per op-suffix signedness; f64
  bit-pattern; reads take low bits — variadic bridge reads plain
  words). Switch dispatch (C89 forbids computed goto; ceiling until
  M5). Explicit stack check at vocare (breach = honest halt). exit =
  halt-flag unwind; main's redde = process status. Builtins: STATIC
  table, ALL calls through ONE chokepoint (the named v2 record/replay
  seam — nothing built); public registration row deferred to M4.
- REGIO: one large fixed-base mmap reservation (lazy commit), areas
  globals|stack|heap; region-malloc = free-list, bases >=16-aligned
  (piscina asserts real-pointer %16 == 0), malloc stays INDETERMINATE
  (poison-fill under debug flag makes it recognizable, never zero);
  in-region + alignment guards under the same flag. Deterministic
  base = diffable runs = time-travel brick one.
- DIAGNOSTICS FIRST-CLASS (diagnostica note): flight recorder ALWAYS
  ON (fixed ring: functio/bloccus/instr-index; halt report = position
  + registers + call stack + ring tail, file:line via line table, to
  stderr); dispatch counters (per-op/per-functio/builtin-frequency/
  memory high-water — the jump-table park's evidence); -vestigium
  full trace as escalation; cursor rows = praeteriit | exitus
  dissimilis | sistere(causa) | vitium VM | builtin deest(symbolum) |
  tempus, PLUS the standing stdout byte-diff column vs pinned native
  capture (pass-path proven deterministic; nondeterministic suites
  get named exclusions).

**Chunk M2a — regio + conexio + loader.** officina_regio
(reservation, areas, region-malloc + guards); officina_conexio
(global table + translations, placement per ordinatio, ADDITIVE
relocation patching, descriptors, trap stubs, extern-data cells,
line-table intake); distillation helper (silva-facing side);
lector-fed loading of hand-written .medulla; per-op-family fixture
suite BEGUN (~8-12 files — loading asserted here, execution at M2b);
probatio_officina_regio.c + probatio_officina_conexio.c; manifest +
officina.h rows + hospes per standing rule.

**Chunk M2b — machinula core + Wave-0 floor.** Dispatch loop (all 35
ops, width convention); frames + arca + stack check; flight recorder
+ halt report + counters; sistere runtime (halt w/ causa + position);
exit/redde plumbing; builtin chokepoint + floor (malloc free strlen
strcpy memcpy memset snprintf printf exit; %zu in the directive set;
ansa cells wired; errno write-back mechanism); .medulla fixture suite
COMPLETE + green (exit-value asserts); summa.medulla executes = the
walking skeleton. BAR: probatio_piscina GREEN interpreted.

**Chunk M2c — cursor + Wave-0 sweep.** cursor.c/cursor.sh
(lower-once-cache-all pipeline, world-link per suite, classification
+ timing + stdout-diff columns, native capture pinning); remaining
Wave-0 builtins AS THE TABLE PULLS THEM (strtol family + errno,
fabs/sin/cos/pow/fmod/ldexp, atoi/atof/strtod, ctype,
sprintf/fprintf); named exclusions recorded. BAR: Wave 0 GREEN.

**Chunk M2d — Wave 1 + systema_posix + clausura.** File builtins
(fopen family via ansa table, stat/mkdir/getcwd); the systema_posix
pull (struct stat layout — the NAMED prerequisite; the 1,160
POSIX-classified sistere sites are the honest signal); CWD = repo
root + results/ + /tmp write paths verified; Wave-1b/2/3 + GUI +
benchmark deferrals restated by name; M2 RELATIO + FULL phase-log
audit (milestone rule) + M2 SEALED (spec-v2 §XI actuals; memory).

**Parks updated at this INTENTIO:** variadic arg-width park
DISSOLVED (canonicalize-on-write answers it); qsort-as-builtin
re-parked to a knotapel wave (grounded: ZERO sites in Waves 0+1);
jump tables await M2c counter data; descriptor enrichment → M5/vindex
on real need; builtin record/replay → v2 (chokepoint is the door).

**Named risks:** the corpus meets a THIRD new consumer — the
corpus-contact law's data points are 3 (M0b) and 8 (M1b); budget the
days at M2c, classify by CAUSE before theorizing. The seams law says
surprises land at conexio↔medulla and machinula↔host-libc boundaries,
not in the designs above — the classification table + flight recorder
exist to make them cheap. snprintf bridge fidelity policed
continuously by the stdout-diff column. Indeterminate-malloc
divergence (a test accidentally depending on native garbage) = a
CORPUS bug, surfaced honestly, poison makes it recognizable.
arbor2_glr wall-clock: accept minutes, measure, no optimization
before M2c data.

### M2a — RELATIO (2026-07-10): regio + conexio + nexus mundi SHIPPED

**BAR GREEN: THE WORLD LINKS.** cursor v0 (link-only; grows into the
full runner at M2c): 113 lib TUs lowered once into a cached-moduli
piscina (trees destroyed per TU) + probatio_piscina.c → ONE conexio:
**0 load failures; 11,863 global symbols; 2,799 functiones nexae;
8,898 data placed + relocations patched; 164 decipulae COUNTED +
NAMED; $main found — descriptor 0x3000000c7c90, BYTE-IDENTICAL
ACROSS RUNS** (fixed-base determinism observed in the wild). Nexus
itself: 3 ms.

Shipped: officina_regio (fixed-base 64GB reservation, globalia|
stiva|acervus, LIFO-deterministic free-list malloc PINNED in
probatio, 16-aligned bases, poison custodia, validating liberare;
62 asserts) + officina_conexio (global table + per-module
translations, immutable moduli, ADDITIVE relocation patching
memcpy-safe, 16B descriptors signum-tagged, lazy decipulae, extern
cells stdin/stdout/stderr ansae + errno, duplicate = honest fractura
w/ named symbol; 105 asserts incl. 9 machinula fixtures loading) +
per-op-family .medulla fixtures (fixa/machinula/, 9 files, expected
exit values documented — M2b executes them) + demissio_lineas_
colligere + MedullaLineae (origo→(via,linea) distilled while the
front lives; proto-indicium) + cursor.c/cursor.sh. Amalgam: 5
capita/corpora, VERIFICATUM, **hospes 57/57** (was 28 — every new
row called). Suite 5/5. Fusor full-corpus gate GREEN after the
stem-mangling change: **576/576 plagulae** (corpus grew 571→576),
0 fractae, 0 ruinae, **circuli 576/576 byte-idem**, 1,160,432
instructiones; sistere 2,912 in 105 plagulis — same classified
causa rows, deltas consistent with corpus growth.

**THE CORPUS-CONTACT LAW: 4th data point — THREE real finds on
first world-link contact** (all at the conexio↔medulla seam, as the
INTENTIO predicted):
1. **Demissio stem-mangling gap** — $chorda_0 and file statics
   collided across modules (M1b's single-TU lowering couldn't see
   it). The SEALED vocabulary already prescribed $<stirps>.<name>;
   fixed at ONE chokepoint (_titulum_symboli: definitions AND
   references share the path). Goldens re-pinned + BLESSED (pure
   renames; extern names correctly bare).
2. **REAL CORPUS BUG** — include/coloratio.h + include/biblia.h had
   bare `enumeratio {...} Nomen;` (nomen MISSING): tentative-
   definition GLOBALS in every including TU, silently merged by
   native common-linking for months. FILE-FILUM class. Three
   typedefs repaired (names appear only in comments — intent
   unambiguous).
3. **Conexio duplicate-handling desync** — early-return corrupted
   moduli/translationes parity → downstream crash. Now collects ALL
   duplicates coherently (the collision CENSUS is the instrument);
   nectere refuses while fracturae > 0.

Emendationes (recorded, reasons in worklogs): cursor.c born at M2a
in link-only form (the world-link bar needed the driver; INTENTIO
listed it at M2c — it grows there); MedullaLineae's public table
field is void* (TabulaDispersa = anonymous-struct typedef, no tag —
the Xar landmine's sibling, solved by conversion not copy). Named
notes: decipulae contain ~70 BARE LOCAL NAMES (st/tv/stb internals)
= the POSIX/stb park's linker face → M2c classification row; only
2 cellae bound (errno may be reaching demissio via lexicon, not
symbol — CHECK at M2b errno write-back design); biblia_dr.c
over-tectum → biblia_* decipulae cascade (M2c: raise tectum for the
world). Latina 8th firing: externus.

**NEXT: M2b — machinula core + Wave-0 floor** (dispatch loop all 35
ops w/ canonicalize-on-write; frames + arca + stack check; flight
recorder ALWAYS ON w/ line-table backtraces + counters; sistere
runtime; exit/redde plumbing; builtin chokepoint + floor: malloc
free strlen strcpy memcpy memset snprintf printf exit + %zu; ansa
cells wired; errno write-back mechanism; the 9 fixtures EXECUTE with
asserted exit values; summa.medulla = walking skeleton). BAR:
**probatio_piscina GREEN interpreted** (exit 0 + stdout
byte-identical to native — the memory-model gate).

### M2b — RELATIO (2026-07-10): machinula core + pavimentum SHIPPED

**BAR GREEN: probatio_piscina INTERPRETATA — exitus 0 ET stdout
BYTE-IDEM nativo.** Porta modelli memoriae clausa: identitas
monstratorum trans reficere, ordinatio XVI per valores veros, reusus
arenae — omnia interpretata asserta. 46,521 instructiones, 2,103
vocationes, 871 aedificata, 3 ms. Fistula TOTA clausa: fons C89 →
silva → semantica → demissio → conexio → MACHINULA → mores
observabiles identici clang nativo.

Shipped: officina_machinula.{h,c} (~1700 lineae, compilatio prima
munda): dispensatio commutatione 35 operationum; CANONICUM-IN-
SCRIPTURA (DECISUS Q4) — arithmetica integralis in i64 insignato
(involutio definita), divisio honesta; tabulata in stiva regionis
(cursor per redde restauratus, arca probata, tectum 1M tabulatorum);
recordator volatus SEMPER ACTIVUS (anulus 4096 + relatio halitus:
positio + stiva vocationum + cauda anuli, via:linea per lineas
distillatas); numeratores (per-op/vocationes/aedificata/apex);
CANALIS UNUS aedificatorum (sedes v2) + ligatio in-situ
(decipulae→AEDIFICATUM, signum solum); pavimentum 14 aedificatorum
(malloc/free/realloc/str*/mem*/fabs/exit/printf-familia) + formator
plenus (%.*s, latitudo *, %zu/%lld); ansae stdout/stderr; cella
errno capta (scriptura-retro M2c). Fixturae 9 EXSECUTANTUR (omnes
→42); halitus honesti probati (sistere causa, decipula, exit 7,
recursio, functio absens). probatio_officina_machinula 63 asserts;
cursor exsecutionem crevit (diagnostica→stderr, stdout purus pro
diff). Amalgama: hospes 61/61 VERIFICATUM; suite 6/6.

Inventa primi contactus (fixturae): SYMBOLUM ut argumentum vocationis
(_valor_operandi sedem resolvit); vitium in argumentis vocationem
non sistebat (ruina hospitis — probatio currens addita); recursio
infinita 4GB stivae legitime implebat (tectum profunditatis).

**NEXT: M2c — cursor + Unda 0** (tabula classificationis + columna
stdout-diff + tempus per plagulam; aedificata residua Undae 0 dum
tabula ea trahit: strtol+errno, mathematica, ctype, atoi/strtod;
exclusiones nominatae; tectum biblia_dr). BAR: Unda 0 VIRIDIS (~65
suites). Lex contactus corporis: 5 puncta data (3/8/3/3) — dies
inventorum computa.

## M2c — INTENTIO (2026-07-10): cursor + Unda 0

**BAR: Unda 0 VIRIDIS (~65 suites purae) per tabulam
classificationis.**

Consilium (spec-v2 §III/§IV + relatio M2b):
- **cursor v2 = cursor multi-suite**: mundus demittitur SEMEL
  (moduli cachati, IMMUTABILES); tum PER SUITE: regio+conexio
  recentes (generare/destruere — basis fixa una), addere mundum +
  modulum probationis, nectere, machinula, currere $main. Columna
  per suite: PRAETERIIT(0) | EXITUS(n) | SISTERE(causa) |
  DECIPULA(symbolum) | VITIUM(nuntius) | tempus ms | instructiones.
  Summa in fine = tabula classificationis (fusor exemplar).
- **Selectio suitarum**: omnes probationes/probatio_*.c PRAETER
  exclusiones nominatas (Unda 1 filesystem: arbor2_file_roundtrip,
  arbor2_expandere, arbor, arbor_formator, arbor_index,
  entitas_repositorium, filum, iter_directoria, macho, generare,
  eventus_inspector; Unda 1b/2: uuid, tempestivum, actor*,
  tcp*, tls, reactor, http(vivum); GUI 11 + benchmark + biblia_dr
  consumers). Lista IN cursor.c (nominata, non tacita).
- **Aedificata Undae 0 residua DUM TABULA TRAHIT** (non ante):
  strtol/strtoul+errno-scriptura-retro, atoi/atof/strtod, abs,
  ctype (isalpha/isdigit/islower/isupper/isspace/iscntrl/tolower/
  toupper), mathematica (sin/cos/pow/fmod/ldexp), fflush, memmove,
  strchr/strcmp/strncmp/strstr/strncpy, qsort NON (knotapel solum).
- **Tectum biblia_dr**: -omnia modus (mundus completus).
- Columna stdout-diff: infra POST primam sweep viridem (captura
  nativa pinnata — instrumentum separatum); vectis M2c = exitus.
- Lex contactus: 5 puncta data — MURUM exspecta prima sweep; per
  causam classifica, -causa/origo probes, NUMQUAM theoriza ante
  tabulam.

### ADDENDUM IN CURSU (2026-07-10) — M2c prima sweep: status

IN FLIGHT (compactio imminens; codice INCOMMISSO post m2b commit):
- Aedificata 14→44 (str*/mem*/atoi/strtod/strtol+errno-retro/ctype/
  mathematica/fflush) — suite machinula VIRIDIS.
- cursor v2 = sweep multi-suite SCRIPTUS ET CURRIT: mundus cachatus
  semel (moduli_mundi Xar), per suite regio/conexio recentes + tabula
  classificationis (PRAETERIIT/EXITUS/SISTERE causa/DECIPULA/VITIUM/
  ms/instr) + exclusiones nominatae (~34) in cursor.c.
- PRIMA SWEEP: classificat recte (arbor2_glr → SISTERE "magnitudo
  inaestimabilis" @arbor2_glr_initializare_tabulas, 32k instr — sedes
  M1b onerata EXSECUTA, signum exspectatum!) tum SEGFAULT medio
  sweep, suite ignota (stderr buffered peribat — lectio per-suite
  superstes in scratchpad/unda0.txt).
- PROXIMUM: (1) suitem ruinae invenire (echo ante quamque / binaria
  quaesitio; suspecti: formator %s in regionem non probatus, aut
  vitium in aedificato novo, aut memoria trans suites — regio
  destruere inter suites sed piscina_ctx machinularum CRESCIT);
  (2) murum classificare per causam (fusor exemplar);
  (3) reficere per causam — "magnitudo inaestimabilis" = classis
  semantica-parcae, fortasse plures suites eadem causa.
- Re-entry: officina/CLAUDE.md → hic → M2c INTENTIO supra →
  officina-m2-spec.md → worklogs machinula/conexio. NUMQUAM ex
  compendio compactionis solo.

### ADDENDUM (2026-07-10, post-compactionem) — MURUS FRACTUS:
### latitudo suffixi auctoritas in lectura

Instrumenta nova (cursor v2.1, eadem die):
- **fork-per-suite**: mundus SEMEL demissus in parente (COW), pullus
  per suitem — ruina hospitis = versus RUINA unus, non mors sweep.
  Suspecti addendi superioris OMNES dissoluti gratis (memoria pulli
  cum pullo perit).
- **-custodia**: regio-probationes in omni accessu — 34 signum-11
  anonyma → 34 VITIUM honesta cum positione. NON standing (venenum
  allocationis contra paginas recentes nativas divergere posset);
  modus diagnosis.
- **fusor -textus <substr>**: medulla canonica unius TU ad stdout.
- **-mora <n> / TEMPUS**: alarm() in pullo, SIGALRM → versus TEMPUS
  (lapifex interpretatus 351s ante sistere suum ardebat; tectum 30s).
- Filtrum suitarum: suffixus .c requisitus (toml intrusum).

INVENTUM MURI (34/73 suites una causa): omnes ad EANDEM
instructionem cadebant — tabula_dispersa_inserere @si_finis_14+4.
Origo: `positus_primus_deletum != -1` (i32 domus = INSIGNATUS):
movere.i32 canonicum zephyro-extensum vs negare.s32 canonicum
signo-extensum; inaequalis.i32 verba PLENA comparabat ("registra
ut-sunt") → ramus falsus → reditus -1 → sloti+0xFFFFFFFF*40 →
extra regionem. REFINITIO DECISUS Q4: lectura ut-sunt sana est
SOLUM pro operationibus amputantibus; operationes latitudini
sensibiles (comparationes, dividere/residuum, dextrorsum, fluitare,
redde) operanda ad latitudinem suffixi canonicant (_valor_canonicus,
quinque sedes). Semantica instructionis per suffixum SE CONTINET —
demissio NON mutata (suffixus IPSE conversio implicita visibilis
est). Fixtura c8 in comparationes.medulla. Vide worklog machinulae.

Classes residuae (per -causa probas + tabulam):
- "vocatio sine typo functionis" (~10 suites: friatio, url, commandi,
  ...): CAST cum operando parenthesato `(typus)(expr)` ut VOCATIO
  parsatus, oraculum non vertit — **opus silva/oraculi**, classis
  maxima residua (etiam lapifex verisimiliter).
- "forma localis ignota" (fasti, sectio, symbola, macho_deps,
  entitas): sedes in plagulis propriis (fasti.c...), classis
  demissionis/semanticae.
- "magnitudo inaestimabilis" (arbor2_glr/scribere, compound, utf8):
  residuum classis sizeof.
- "accessus sine inscriptione basis" (calendarium, toml);
  "forma elementi ignota" (flatura); "monstrator nullus/humilis"
  (capsula, libri — VITIUM verum, investigandum).
- DECIPULAE nominatae: time, getcwd, persona_scribere, fopen
  (arbor_praeparator — filesystem, Unda 1).
- TEMPUS: suites lapifex (labor verus interpretatus, minuta; -mora
  600 pro cursu benedictionis).

TABULA POST REFECTIONEM (sweep secunda, eadem die):
**31 praeteritae | 0 exitus mali | 31 sisterae | 4 decipulae |
2 vitia | 0 ruinae | 5 tempora / 73 suites.** Viridis 16→31 una
refectione (lex causarum: una causa, quindecim suites). NOTA BENE:
**exitus mali ZEPHYRUM** — omnis suite quae ad finem currit, RECTE
currit. Murus residuus = sistere semantica-parcae (19 "vocatio sine
typo" = cast-ut-vocatio, opus oraculi silvae — vectis maxima:
verisimiliter etiam 5 tempora lapifex post eam cadunt), non vitia
machinulae. PROXIMUM: (1) oraculum cast-cum-parenthesi (silva),
(2) "forma localis ignota" (5), (3) capsula/libri monstrator nullus
(investigatio), (4) tunc columna stdout-diff.

### ADDENDUM (2026-07-10, serius) — SANATIO CATENARUM: 31 → 45/73

Vectis maxima TRACTA (opus silvae; detail:
silva/fontes/silva_c89_oraculum.worklog.md + silva phase-log):
classis "cast-ut-vocatio" = parca resolutoris M0a nominata
("catenae nidificatae"). Regula trivalens DUALIS (typus notus in
positione expressionis = lectio impossibilis) + fluxus victoris
solius per furcas interiores in situ resolutas. Portae silvae:
suite 29/29, percursus indecisa 305→9 / coopertura 100.00% /
fideles 759/760 (deferral pasta), **auspex 3,753/0**, amalgama
VERIFICATUM.

TABULA TERTIA: **45 praeteritae | 1 exitus malus | 16 sisterae |
4 decipulae | 2 vitia | 0 ruinae | 5 tempora / 73 suites.**
Fusor: sistere "vocatio sine typo" → 1 instructione toto corpore;
summa 2,912→2,659 in 105→68 plagulis; circuli 578/578.

Murus residuus (classes):
- "forma localis ignota" 9 (cursus, entitas, fasti, layout,
  macho_deps, sectio, servitium, sputnik_interpres, symbola) —
  nunc classis maxima; suites trans murum veterem PROGRESSAE.
- "magnitudo inaestimabilis" 4 (arbor2_glr/scribere, compound,
  utf8); "accessus sine inscriptione basis" 2 (calendarium, toml);
  "vocatio sine typo" 1 (arbor_quaestio — residuum verum).
- **nuntium EXITUS 1 — primus exitus malus**: suite ad finem
  currit, assertum fallit. Classis investigationis NOVA (semantica
  interpretata divergens? datum reale?). INVESTIGA PRIMUM — porta
  fiduciae machinulae.
- capsula/libri VITIUM monstrator nullus (investigatio);
  decipulae fopen/time/getcwd/persona_scribere (Unda 1 / parvae);
  lapifex 5 TEMPUS — cursus -mora 600 in fundo currens.

### ADDENDUM (2026-07-10, serius adhuc) — nuntium SANATUM: 46/73

nuntium EXITUS-1 investigatum PRIMUM (porta fiduciae) et SANATUM
eodem die: litera f32 ut argumentum vocationis (IMMEDIATUM_F sub
S64 → figura f64, dimidium falsum in parametro f32; 0.0f et
-123.456f casu praeteribant — negare.f32 per registrum!). Refectio:
argumenta per typum PARAMETRI aestimata ubi signatura nota (idem
principium diei: signatura auctoritas ad limitem — tertium
speculum absens: parametra intro, redde retro, nunc literae ad
sedem vocationis). Regressio in vocationes.medulla ($proba_f32).
Instrumenta: cursor **-sola <substr>** (suites congruentes solae,
stdout visibile + fflush ante _exit — _exit stdio non effundit!).
Vide worklog machinulae.

TABULA QUARTA: **46 praeteritae | 0 exitus mali | 16 sisterae |
4 decipulae | 2 vitia | 0 ruinae | 5 tempora / 73 suites.**
Hospes 61/61; suite 6/6.

INVENTUM lapifex: c89_decl TEMPUS etiam @600s — obice sublato
labor verus interpretatus ENORMIS est (native ~2-4s × 100-200
tarditas interpretis ≈ 10-20 min per suitem). NON vitium —
quaestio posturae undae (exclusio nominata? -mora ingens in cursu
benedictionis? celeritas machinulae = opus posterius M5/numquam
per mandatum). FRAN DECERNAT.

PROXIMUM M2c: (1) "forma localis ignota" classis (9 suites — sedes
per fusor -causa in plagulis propriis: fasti/sectio/symbola...);
(2) capsula/libri monstrator nullus; (3) "magnitudo inaestimabilis"
4; (4) decipulae parvae (time/getcwd — aedificata trivialia?);
(5) columna stdout-diff post murum sisterarum.

### ADDENDUM (2026-07-10, nocte) — TABULA RESIDUI COMPLETA
### (omnes 27 suites non-viridis classificatae per sedem)

Investigatio per relationes recordatoris (unda3) + fontes — quisque
halitus ad SEDEM UNAM reductus:

1. **POSIX transitivum (9)**: cursus/entitas/layout/servitium/
   sputnik_interpres → uuid_c._tempus_milliseconds (structura
   timeval!); macho_deps/sectio/symbola → filum_legere_totum;
   fasti → fasti_dies_hodie (timeval). "forma localis ignota" TOTA
   = parca POSIX per dependentias transitivas. NON vitium — opus
   systema_posix (M2d) aut reclassificatio undae. FRAN DECERNAT.
2. **magnitudo aciei completae (5-6)**: arbor2_glr/scribere/
   compound/utf8 ("magnitudo inaestimabilis" — idioma
   sizeof(acies)/sizeof(acies[0]) in aciebus [] completis) +
   capsula (EXITUS 1 via "initiator staticus inaestimabilis" —
   capsula_assets.mensura = magnitudo(acies completae) → 0 →
   aperire NIHIL). UNA radix: completio aciei per initiatorem non
   in typatione. DUAE viae: (A) sanatio radicis in SEMANTICA
   (typus symboli completur — C89 3.5.7; aestimator/typationes/
   demissio omnes sanantur; portae auspex/percursus/suite parata)
   aut (B) demissio-fallback tribus sedibus (_mensura_completa
   consulta). QUAESTIO STRATI — Fran consulendus.
3. **accessus membri in rvalore aggregato (2)**: calendarium/toml —
   `fasti_differentia(...).dies_totales` (membrum in fructu
   vocationis). Lacuna demissionis vera, refectio contenta
   (temporarium reditus iam allocatur — locus deest).
4. **intptr_t ignotum (1)**: arbor_quaestio — (intptr_t)(i+1),
   typus C99 extra systema ISO → supplementum systematis (M2d).
5. **tectum (1)**: libri — book_assets/capsula_libri.c 12.8MB
   (tertius locus comitum!) super tectum 4MB. Cum biblia_dr in
   ordine "gravia" nominando.
6. **decipulae (3)**: multipart→time, via→getcwd,
   arbor_praeparator→fopen. time = ISO (aedificatum parvum);
   getcwd/fopen = Unda 1.
7. lapifex TEMPUS (5) — parca nominata (velocitas mensurata).

INSTRUMENTUM: cursor v2.2 — COMITES probationum in mundum
(probationes/*.c non-probatio_: capsula_assets, persona_gen —
compile_tests.sh eas nominatim nectit, mundus noster nunc quoque).
Parca M2b "lectio decipulae-ut-datum tacita" IN AGRO CONFIRMATA
(capsula: octeti descriptoris ut CapsulaEmbed → monstrator 2).
Effectus: nuntium_rotunda VIRIDIS (persona_scribere soluta),
capsula VITIUM→EXITUS-1 (nunc classis 2 supra). **47/73.**

Maximum realisticum post refectiones 2+3: ~53-54/73; residuum =
POSIX/tectum/tempus/velocitas — materia M2d aut ordines nominati.

### ADDENDUM (2026-07-10, nocte serius) — COMPLETIO ACIEI: 52/73

Classis 2 (magnitudo aciei completae) SANATA via (A) — radix
semanticae (C89 3.5.7 ad litteram; vide silva phase-log +
silva_c89_semantica.worklog.md). Portae: suite 29/29, percursus
100.00%, **auspex 3,753/0**, amalgama VERIFICATUM; fusor sistere
2,659→2,604 in 68→53 plagulis (initiator staticus EVANUIT).

TABULA QUINTA: **52 praeteritae | 0 exitus mali | 12 sisterae |
3 decipulae | 1 vitium | 0 ruinae | 5 tempora / 73 suites.**
Quinque exspectatae verterunt (arbor2_glr **101M instructiones**
VIRIDIS!, arbor2_scribere 51M, compound 18M, utf8, capsula — TOC
+ inflatio gzip tota interpretata) + BONUS: flatura ("forma
elementi ignota" quoque forma aciei completae erat).

Residuum 21 — OMNE in ordine nominato: POSIX-transitivum 9 |
calendarium/toml 2 (membrum-in-rvalore, UNICA refectio demissionis
residua) | arbor_quaestio 1 (intptr_t) | libri 1 (tectum) |
decipulae 3 (fopen/time/getcwd) | lapifex 5 (TEMPUS parca).
PROXIMUM: membrum-in-rvalore (→~54) → decipula time (ISO, vilis)
→ tunc M2d materia (systema_posix trahit 10+).

### ADDENDUM (2026-07-10) — MEMBRUM IN RVALORE: 54/73

Ultima refectio demissionis vera CLAUSA. Classis "accessus sine
inscriptione basis" (`fasti_differentia(...).dies_totales`) sanata
in _ut_locum ramo `.`: locus basis deest ET typus aggregatus →
`inscriptio_basis = _ut_valor(basis)` — NON casus specialis sed
conventio domus visibilis facta (**valor aggregati EST inscriptio
eius**: _vocationem reddit arca_reditus, assignatio aggregati
"valor = inscriptio", argumenta valore COPIA ex _ut_valor).
Catenae f().a.b componuntur; evaluatio duplex nulla (_ut_locum in
vocatione invalidum SINE emissione reddit).

Regressio: aggregata.c membrum_fructus (offset +4 ADDERE + offset
0 via celeris + copia valore ex rvalore) — aureum re-pinnatum et
BENEDICTUM. Suite 69/69; amalgama VERIFICATUM (hospes 61/61).

Effectus corporis: fusor sistere 2,476 in 36 plagulis (2,604/53
antea) — SEPTENDECIM plagulae purgatae (forma per consumptores
fasti ubique, non 2 suites solae). Causa residua 9 OMNES in parca
stb_image (imago.c, lineae expansae) — causa in corpore vivo
EXSTINCTA. Circuli 578/578 byte-idem.

TABULA SEXTA: **54 praeteritae | 0 exitus mali | 10 sisterae |
3 decipulae | 1 vitium | 0 ruinae | 5 tempora / 73 suites.**
calendarium PRAETERIIT (124/124 credo, computus paschalis totus
interpretatus, 233,828 instr) + toml PRAETERIIT. Residuum 19 =
POSIX-transitivum 9 + intptr_t 1 + decipulae 3 (fopen/time/getcwd)
+ tectum libri 1 + lapifex 5 (parca).

PROXIMUM: decipula time (ISO, vilis → multipart) → tunc M2d
(systema_posix trahit 10+; getcwd/fopen ibi).

### ADDENDUM (2026-07-10) — AEDIFICATUM time: 55/73 + INVENTUM
### LIGATIONIS (lectio extra tabulam!)

Aedificatum #43 addendo INVENTUM: `#define AEDIFICATA_NUMERUS 44`
super tabulam 42 introituum — ansa ligationis in machinula_creare
DUAS AedificatumNota structuras extra tabulam legebat in OMNI
nexu mundi (UB tacitum, benignum solo fortuito: octeti sequentes
nomen decipulae numquam congruerunt). Sanatio: numerus nunc
STRUCTURALIS (magnitudo/magnitudo) — drift impossibilis. Lectio:
numerus manu iuxta tabulam manu = duo fontes veritatis.

time ipsum: _aed_time per formam strtol (scriptura-per-monstratorem
memcpy; time_t hospitis = verbum 8 octetorum; scriptura == fructus
in vocatione UNA = determinatum). Regressio: modulus tempus.medulla
in probatione machinulae (aequalitas scripturae + solum post-2020 +
ordo monotonus → 42). Suite 67/67; amalgama VERIFICATUM.

TABULA SEPTIMA: **55 praeteritae | 0 exitus mali | 10 sisterae |
2 decipulae | 1 vitium | 0 ruinae | 5 tempora / 73 suites.**
multipart PRAETERIIT (43,038 instr). RESIDUUM 18 — OMNE materia
M2d aut parca nominata: POSIX-transitivum 9 (forma localis ignota)
+ intptr_t 1 + fopen/getcwd 2 (Unda 1) + tectum libri 1 + lapifex
5 (parca). **M2c AD SOLUM NOMINATUM PERVENIT** — nihil restat quod
sine machinis M2d verti potest.

PROXIMUM: decisio sigilli M2c (columna stdout-diff = vectis
sequens per ordinem barrae) → M2d (systema_posix trahit 10+,
fopen/getcwd ibi).

### ADDENDUM (2026-07-10) — COLUMNA STDOUT VIVA (deliverable M2c
### ultimum): 50 eaedem | 0 DIFFERUNT | 5 exclusae

Vectis secundus permanens nunc stat. Mechanica:
- **captare.sh natus** (fixatio capturarum nativarum): suites undae
  ex `cursor -enumerare` (UNUS fons veritatis exclusionum — tabula
  in cursor.c sola), obiecta ex compile_tests.sh EXTRACTA (fons
  unus ibi quoque), quisque suitem BIS nativam currit — effusiones
  differentes = NONDETERMINISTA (non figitur), aequae = aureum in
  fixa/stdout_nativa/ (67 plagulae, 280K). generare NON curritur
  (paritas: cursor plagulas ut-sunt demittit).
- **cursor v2.3**: pullus effusionem in build/capturae/ scribit
  (freopen pro /dev/null); versus pulli sine novissima linea —
  parens post waitpid columnam appendit (idem | DIFFERT | sine
  aureo | exclusa (causa)); alarm(0) post cursum (SIGALRM medio
  versu vetitum); linea STDOUT sub TABULA; vectis: exitus != 0 si
  quaevis DIFFERT. Aedes deduplicatae: exclusiones_undae in gradum
  plagulae levatae (-enumerare + cursus eaedem).
- **Exclusiones nominatae 6** (causa recordata in cursor.c):
  arbor2_glr/arbor2_scribere/compound (monstratores DEBUG %p —
  ASLR), commandi (purgamentum pre-init consulto impressum),
  entitas (UUIDv7 tempus+fors), multipart (limes ex semine
  time(NULL)).

INVENTUM COLUMNAE PRIMO CURSU: multipart DIFFERT — cursus duplex
nativus in SECUNDO EODEM cadit (3ms), semen time(NULL) idem bis;
interpretatum secundo alio = limes alius. Fovea "secundi eiusdem"
in captare.sh nunc clausa (somnus 1s inter cursus). NON vitium
machinulae — machina fideliter limitem alium ex semine alio
computavit. Latina landmine 10ma: "nomen" ut parametrum (typedef!).

STATUS: 50/50 suites virides comparabiles OCTETIM IDENTICAE
nativae. TABULA immota: 55 | 0 | 10 | 2 | 1 | 0 | 5 / 73.
**OMNIA deliverables M2c completa** (cursor + sweep + builtins +
capturae fixae + exclusiones recordatae). Sigillum M2c = decisio
Franis. Post sigillum: M2d (systema_posix trahit 10+).

## 2026-07-10 — M2d INTENTIO (Unda 1 + systema_posix)

Vectis M2d (spec §III): **Undae 0+1 VIRIDES (~80 suites) = M2
SIGILLATUM = executio officinae v1 missa.** Chunks:

**A — systema_posix + certificatio formarum.** Plagula nova
silva/fontes/systema_posix.h (C89 vanilla, exemplar systema_c89.h):
typi (intptr_t, mode_t, off_t, dev_t...), formae VERAE hospitis
(structura timespec/timeval/stat — forma stat = praerequisitum
NOMINATUM; 64-bit-inode arm64), declarationes (stat/mkdir/getcwd/
gettimeofday/remove/rename), macra valoris/functionis per canalem
LEXICON (S_ISDIR = probatio prima macri functionis in canale!).
Mechanismus: CONCATENATIO textuum in parsuram UNAM apud oneratores
(cursor + fusor SOLI - silva-latus intactum, API immutata,
plagula ISO pura manet). PORTA NOVA: auspex_posix - clang formas
asserit (sizeof + offset omnium camporum contra capita vera; forma
falsa = corruptio memoriae tacita interpretata).
Effectus mensurandus: classis "forma localis ignota" (129) solvitur.

**B — ansae + aedificata plagularum.** Tabula ansarum in machinula
(FILE* = ansa opaca; 0/1/2 = flumina norma, DECISUS M2): fopen ->
ansa nova; fclose invalidat; fread/fwrite/fseek/ftell/fgetc/fgets/
ungetc/feof/ferror/fputc/fputs per ansam -> FILE* hospitis;
fprintf ansae verae (non 1/2) scribenda. + stat/mkdir/getcwd/
gettimeofday/remove/rename. Regressiones in probatione machinulae
(plagula temporaria sub officina/build/).

**C — Unda 1 in cursum.** Exclusiones trimmatae: filum,
entitas_repositorium, arbor_formator, arbor2_file_roundtrip, macho
(+ singillatim: arbor/arbor_index/arbor2_expandere/
eventus_inspector); iter_directoria + generare = Unda 1b NOMINE
(system+opendir); uuid/tempestivum = Unda 2 NOMINE. captare
recurritur (aurea nova), viae scripturae (results/, /tmp)
verificatae, dilationes 1b/2/3 nomine restitutae.

Lex suturarum vigilat: suturae machinula<->libc hospitis (ansae!)
et lexicon<->macra functionis = sedes exspectatae inventorum.

### ADDENDUM (2026-07-10) — M2d CHUNK A CLAUSUS: systema_posix

- silva/fontes/systema_posix.h NATA (C89 vanilla; intptr_t + typi
  POSIX Darwin; timespec/timeval/stat formis VERIS; stat/mkdir/
  getcwd/gettimeofday; S_IS*/S_I*USR macra). Insidiae mensuratae:
  st_mode/st_nlink 16-BIT, tv_usec 32-bit (suseconds_t = int!),
  stat 144 octeti (inodus 64-bit).
- **PORTA NOVA auspex_posix.sh VIRIDIS**: duae TU (capita vera |
  plagula nostra) eandem tabulam assertionum compilant - sizeof +
  offset omnium camporum + valores macrorum ≡. Forma falsa =
  corruptio tacita; porta ante machinulam stat.
- Oneratores cursor+fusor: textus ISO+POSIX CONCATENATUS in
  parsuram unam (silva-latus intactum - baselines immotae; API
  semantica immutata).
- Effectus: fusor sistere 2,476→2,426 in 36→30 plagulis; "forma
  localis ignota" in lib/ SOLUM in parcis nominatis restat
  (imago/stb 76, tcp_posix/Unda-3 10); "vocatio sine typo" (intptr_t)
  SOLUTA. Suites POSIX nunc DEMITTUNTUR et ad decipulas honestas
  perveniunt (fasti: DECIPULA gettimeofday 8ms) - Chunk B eas vertet.

### ADDENDUM (2026-07-10) — M2d CHUNK B CLAUSUS: 66/73, 0 sisterae

Tabula ansarum (FILE* = ansa opaca, 0/1/2 flumina; fopen locellos
3..64 scrutatur, fclose vacat) + XV aedificata nova (lista corpore
mensurata): fopen/fclose/fread/fwrite/fseek/ftell/fgets/fputc/
remove/rename/stat/mkdir/getcwd/gettimeofday/localtime → 58.
stat/gettimeofday DIRECTE per monstratores hospitis scribunt -
sanum QUIA auspex_posix formas ≡ certificat. Regressio
ansae.medulla (vita tota, st_size @96 per formam certificatam, 42).

**INVENTUM DEMISSIONIS (sputnik pecunia)**: PARENTHESIS in
_expressionem redde directum faciebat - conversionem ANNOTATAM
nodi ipsius (cauda) praetermittens. (s64)(a*b) et `s64 x = (a*b);`
ambo conversionem perdebant - fructus f64 crudus in parametrum
s64. Vectis rotundi-circuli caecus erat (forma non significatio -
lectio secunda). Sanatio 2 lineae; regressio scalaria
pecunia_exemplum (ambae formae); aureum re-pinnatum benedictum.
Detail: officina_demissio.worklog.md.

TABULA OCTAVA: **66 praeteritae | 0 exitus mali | 0 sisterae |
1 decipula | 1 vitium | 0 ruinae | 5 tempora / 73.**
STDOUT: 60 eaedem | 0 DIFFERUNT | 6 exclusae. Residuum 7 OMNE
nominatum: cursus (fenestra_tempus_* = Tier-2 .m, extra corpus
per DECISUM), libri (tectum 4MB), lapifex 5 (TEMPUS parca).
UNDA 0 AD TECTUM VERUM.

PROXIMUM (Chunk C): exclusiones Undae 1 trimmandae (filum,
entitas_repositorium, arbor_formator, arbor2_file_roundtrip,
macho + singillatim ceterae), captare aurea nova, viae scripturae
verificatae, dilationes 1b/2/3 restitutae nomine → vectis
M2: Undae 0+1 VIRIDES = M2 SIGILLATUM.

### ADDENDUM (2026-07-10) — M2d CHUNK C: UNDA 1 INTRAVIT — 74/80

Exclusiones trimmatae: IX suites filesystem in undam (filum,
entitas_repositorium, arbor_formator, arbor2_file_roundtrip,
macho, arbor, arbor_index, arbor2_expandere, eventus_inspector);
unda 73→80. Dilationes RESTITUTAE NOMINE in tabula ipsa cum
causis: Unda 1b (iter_directoria/generare — system+opendir),
Unda 2 (uuid/tempestivum/actor*), Unda 3 (rete), cursus (Tier-2
.m fenestra_tempus_*), libri (gravia 12.8MB > tectum, ordo cum
biblia_dr).

Auditio aedificatorum intrantium: UNUM solum deerat (unlink, 6
sedes) + clock (roundtrip) → 60 aedificata. captare recucurrit
(somnus 1s vim probavit: multipart nunc SE detexit!); aurea 73;
arbor2_file_roundtrip nondeterministicum (monstratores DEBUG
arbor2 eaedem causae) → exclusio 7ma.

**VIII ex IX suites intrantibus VIRIDES PRIMO CONTACTU** —
effusionibus octetim identicis. arbor2_file_roundtrip post clock:
PRAETERIIT 30.4M instr (plagulae verae per ansas scriptae lectae
deletae!). TABULA NONA: **74 praeteritae | 0 exitus mali |
0 sisterae | 0 decipulae | 0 vitia | 0 ruinae | 6 tempora / 80.**
STDOUT: 67 eaedem | 0 DIFFERUNT.

Residuum 6 = TEMPUS OMNE (arbor_formator lapifex-classis + 5
lapifex): labor verus interpretatus ultra 30s — NON vitia.
**CURSUS BENEDICTIONIS IN VOLATU (-mora 1800)** = vectis M2
ultimus: si VI virides → UNDAE 0+1 VIRIDES = M2 SIGILLANDUM
(caerimonia Franis).

### ADDENDUM (2026-07-10) — BENEDICTIO -O0: 75/80; CELER IN VOLATU

Cursus benedictionis -mora 1800 (-O0): **TABULA DECIMA: 75
praeteritae | 0 exitus mali | 0 sisterae | 0 decipulae | 0 vitia |
0 ruinae | 5 tempora / 80.** STDOUT: 68 eaedem | 0 DIFFERUNT |
7 exclusae. **arbor_formator BENEDICTUS: 673,181,933 instructiones
in 44s, effusio IDEM** (recordum novum, 6.6x prius). Lapifex V
etiam @1800s TEMPUS — labor verus >32 miliardis instructionum
quaeque; parca "cursor -celer" TRACTA (nominata ad hoc ipsum):
cursor.sh -celer = -O2+LTO in build/celer/ (3.6x mensuratum,
obiecta numquam mixta).

Instrumentum novum: cursor **-census** — numeri_op per suitem in
build/census/ (machinula_numerus_op + medulla_op_titulus publici
iam erant). Datum quaestionis dispatch parcatae: superinstructiones
ex mensura, non fide (spec: "decision falls out of timing data").

**CURSUS CELER IN VOLATU** (-celer -census -mora 3600, tabula
plena LXXX): si lapifex V virident → UNDAE 0+1 VIRIDES = vectis
M2 impletus → SIGILLUM (caerimonia Franis: relectio phase-log
plena + auditum). Cursus -O0 cotidianus manet.

Domus: officina/CLAUDE.md refectum (norma nova: milestone currens
= cauda phase-log, NUMQUAM hoc documentum; instrumenta omnia
documentata; decompositio celeritatis in worklog machinulae
indicata ante OMNE opus velocitatis).

### ADDENDUM (2026-07-10, nocte) — VECTIS M2 IMPLETUS: 80/80

Cursus benedictionis celer (-celer -census -mora 3600):

**TABULA UNDECIMA: 80 praeteritae | 0 exitus mali | 0 sisterae |
0 decipulae | 0 vitia | 0 ruinae | 0 tempora | 0 nexus fracti /
80 suites.**
**STDOUT: 73 eaedem | 0 DIFFERUNT | 0 sine aureo | 7 exclusae.**

Lapifex V benedicti: quaeque ~72.8 MILIARDA instructionum, ~21 min
apud -celer (~58M instr/s — praedictio 3.6x confirmata), effusio
quaeque IDEM. Summa cursus: **365.2 miliarda instructionum
interpretatarum, omnes suites virides, omnes effusiones
comparabiles octetim identicae.**

Census messis: build/census/ 80 plagulae (numeri_op per suitem).
Gustus (lapifex_c89_decl): movere 14.4G | ramus 13.5G | addere
9.0G | legere 6.7G | salire 5.2G — datum quaestionis dispatch
parcatae, nunc mensuratum.

**UNDAE 0+1 VIRIDES = VECTIS M2 IMPLETUS.** Dilationes nominatae
in tabula exclusionum cum causis (1b system+opendir | 2
tempus/entropia | 3 rete | Tier-2 .m | gravia). SIGILLUM =
caerimonia Franis: relectio phase-log plena + auditum (regula
limitis milestonis), tum M2 CLAUSUM et executio officinae v1
MISSA.

Post sigillum (consilium cum Frane statutum): instrumenta prima
(project-specs/instrumenta-simulatio-1.md — custos latinae,
nexus/emitte, interpretare; 4-5 dies, linea sectionis nominata) →
M3 (indicium + vindex).

### ADDENDUM (2026-07-10, ante compactionem) — STATUS: SIGILLUM PENDET

Vectis M2 IMPLETUS (vide TABULA UNDECIMA supra); libri omnes
scripti; nihil in volatu praeter ipsum SIGILLUM. Sessio sigilli
(post compactionem) faciat IN ORDINE:
1. RELECTIO PLENA huius phase-log (regula limitis milestonis —
   non ex compendio compactionis!).
2. AUDITUM: quaeque parca/dilatio adhuc nominata cum domino?
   quodque inventum in worklog suo? tabulae metricae rectae?
3. RELATIO M2 scripta (exemplar: M0a/M1 relationes supra) +
   sigillum = decisio Franis.
4. Tum: instrumenta prima (project-specs/instrumenta-simulatio-1
   + -2, DECISUS quinque sigillata: censor/emitte/origo/nexus/
   interpretare) → M3.
Non commissum: project-specs/instrumenta-simulatio-2.md.

## M2 — RELATIO MILLIARII (2026-07-10)

**M2 CLAUSUM. Machinula + conexio + aedificata: EXECUTIO OFFICINAE
v1.** Fistula tota vivit: fons C89 → silva → semantica → demissio →
conexio → machinula = mores nativi, octetim ubi comparabile.

Bars, all met:
- **TABULA UNDECIMA (cursus benedictionis -celer -census -mora
  3600): 80/80 praeteritae | 0 exitus mali | 0 sisterae |
  0 decipulae | 0 vitia | 0 ruinae | 0 tempora | 0 nexus fracti.**
- **Vectis secundus permanens: 73/73 effusiones comparabiles
  OCTETIM IDENTICAE capturis nativis fixis; 7 exclusiones nominatae
  cum causis recordatis** (3+1 monstratores DEBUG/ASLR, purgamentum
  pre-init, UUIDv7, semen time(NULL)).
- Porta modelli memoriae (M2b): probatio_piscina interpretata
  exitus 0 + stdout byte-idem nativo.
- Benedictio: lapifex V quaeque ~72.8 MILIARDA instructionum
  (~21 min @ ~58M instr/s; -celer 3.6x confirmatum); arbor_formator
  673M; summa cursus **365.2 miliarda instructionum
  interpretatarum**.
- Portae stantes die sigilli RECURSAE: suite 6/6; hospes 61/61
  VERIFICATUM; fusor circuli 578/578 byte-idem, sistere 2,426 in
  30 plagulis — OMNES in parcis nominatis.

Quattuor chunks, UNO DIE (2026-07-10; INTENTIO pridie): M2a regio +
conexio + nexus mundi (11,863 symbola, 3 ms) → M2b machinula
(dispensatio 35 op, canonicum-in-scriptura, recordator volatus
SEMPER ACTIVUS, pavimentum 14 aedificatorum) → M2c cursor + Unda 0
(aedificata 44, murus latitudinis fractus, sanatio catenarum silvae,
completio aciei semanticae, membrum-in-rvalore, columna stdout) →
M2d systema_posix + ansae + Unda 1 (aedificata 60, auspex_posix
porta certificationis, VIII/IX intrantes virides primo contactu).

**Lex contactus corporis — puncta data nunc 3/8/3/3 + ~10 (M2c+d)**:
murus latitudinis (34 suites, instructio UNA); cast-ut-vocatio
(oraculum silvae, 19 suites; indecisa 305→9 toto fronte); completio
aciei C89 3.5.7 (semantica, 6 suites); membrum-in-rvalore (17
plagulae); litera f32 per typum parametri; AEDIFICATA_NUMERUS extra
tabulam legens; PARENTHESIS conversionem devorans; vitia corporis
VERA (coloratio.h/biblia.h enumerationes sine nomine); multipart
secundum-idem; capsula decipula-ut-datum in agro. TRIA inventa
refectiones silvae/semanticae erant — frons tota melior facta.
Tabularium caecitatum vectium: 2 (fluitans "100"; PARENTHESIS
byte-idem-sed-falsum) — benedictio aureorum + vectes morum, non
formae.

**AUDITUS PLENUS (phase-log totum relectum + systema plagularum):**
- INTENTIO omnia praestita aut emendata-cum-ratione (cursor natus
  M2a link-only; campus tabulae MedullaLineae void*; arithmetica
  undae 73+9−2=80 — cursus/libri ex ordinibus in exclusiones
  nominatas moti; captare somnus-1; -celer varians).
- Tabulae metricae contra systema plagularum VERIFICATAE: cursor
  -enumerare = 80; census = 80 plagulae; aurea 75 = 73 comparabilia
  + 2 fixa stantia (cursus, libri — pinnata dum in unda erant,
  retenta pro tractionibus suis nominatis).
- Quodque inventum in worklog suo (machinula 7 introitus, demissio
  7, conexio 1 — capita inspecta).
- Actuales contra spec-v2 §XI: vectis dixit "~80 suites, dilationes
  nominatae" → ACTUALE exacte 80, omnes virides, dilationes IN
  TABULA cum causis, PLUS vectis stdout stans 73/73.

**Parcae cum dominis (restitutae ad sigillum):** Unda 1b
(system+opendir) | Unda 2 (tempus/entropia) | Unda 3 (rete) |
cursus Tier-2 .m | libri gravia (cum biblia_dr) — omnes IN tabula
exclusionum cursoris cum causis. Velocitas: -celer benedictioni
sufficit; acies instructionum planae = apertura M3 (~1.3-2x super
celer); dispensatio/superinstructiones = EX DATIS census (messis
in build/census/, 80 plagulae); ultra → M5. Lectio decipulae-ut-
datum tacita: in agro confirmata, -custodia = instrumentum
diagnosis (NON stans — venenum allocationis), ditatio → M5/vindex.
Registratio aedificatorum publica → M4; record/replay aedificatorum
→ v2 (canalis unus = ianua); qsort-ut-aedificatum → unda knotapel;
provenientia textualis → M3 (indicium); parca stb_image vendita
(imago.c, sistere 76) + tcp_posix (10, cum Unda 3); mktime
periculum nominatum + auditum-purum; aurea stantia cursus/libri
notata.

**M2 SIGILLATUM (Fran, 2026-07-10) = EXECUTIO OFFICINAE v1 MISSA.**
NEXT: **instrumenta prima** (censor/emitte/origo/nexus/interpretare;
DECISUS quinque sigillata; specs = instrumenta-simulatio-1+2.md;
~4-4.5 dies, linea sectionis censor+emitte+origo) → **M3 indicium +
vindex** (apertura: acies instructionum planae; ad clausuram:
auditum praedictionis usus instrumentorum, sim-2 §5).

## INSTRUMENTA PRIMA — INTENTIO (2026-07-10)

Five dogfood CLIs, design ALREADY PAID (instrumenta-simulatio-1.md
C1-C5 + A1-A2; -2.md episodes 1-3; DECISUS quinque sigillata in
sim-2). CLI-before-MCP stands. Homes: silva/instrumenta/principalia/
(censor, emitte, origo, nexus) + officina/instrumenta/principalia/
(interpretare). Shell wrappers per percursus.sh precedent. Books:
worklog entry per tool; this phase-log; sim docs get the RELATIO.

Order + bars:
1. **censor** (~1d) — latina lint. Check = origo EXPANSIO +
   nomen_macro ∈ latina-set, in NAME-BINDING slots ONLY (slot
   inventory derived MECHANICALLY from the generated accessor table
   — hand list forbidden, the AEDIFICATA lesson); per-TU
   latina.h-inclusion awareness (knotapel English-C can't fire).
   Wired into officina/silva compile-script gates DAY ONE;
   full-corpus on-demand until FP rate measured on one run. BAR:
   the ~10 historical firings × `git show` pre-fix blob = the credo
   corpus — censor finds ALL of them at their recorded lines.
2. **emitte** (~0.5d) — single-TU byte-exact definition dump,
   `[via:linea-linea]` header. BAR: byte-diff vs source extent on
   10 symbols incl. probationes files.
3. **origo** (~0.5d) — expansion story of the token at
   via:linea:columna (invocatio → nomen_macro → corpus per layer);
   shares emitte's loader skeleton. Promoted by sim-2 (M3
   macro-stepping asks it constantly). BAR: known macro sites
   report full chains.
4. **nexus** (~1d) — nexus_percursus sweep → build/nexus.tsv
   (DISPOSABLE, never committed, mtime-staleness warning; explicit
   pre-acta scaffolding) + nexus CLI (grep the tsv, group-by-file
   w/ counts, definition site marked, WHOLE repo). BAR: spot-check
   vs grep on 10 symbols.
5. **interpretare** (~1-1.5d) — wrapper-module generator over
   cursor guts (inline-module pattern from probatio machinula);
   -plagulae manual scoping; scalars + string literals v0
   (aggregates = named deferral); halt report prints free on
   non-BENE. BAR: the sputnik pecunia repro + →42 fixtures smoke.

Cut line if sprawl: censor + emitte + origo ship first. The
falsifiable usage prediction (sim-2 §5: emitte >> nexus >
interpretare > origo in counts; origo highest leverage-per-call)
gets audited at M3 close.

### ADDENDUM (2026-07-10) — CENSOR NATUS ET IN PORTIS (tool 1/5)

**Bar MET same day**: silva/instrumenta/principalia/censor.c +
silva/censor.sh. Corpus sweep: **762 plagulae / 528 cum latina /
0 flagrationes — FP rate 0.00 primo contactu** (the two sealed
exceptions principale+FILUM exactly sufficient). Gates wired DAY
ONE per DECISUS: porta 6 CENSURA in BOTH amalgamare.sh (silva:
regression probe 13/13 + ~77-file sweep ~12s; officina: ~25-file
sweep ~4s); both VERIFICATUM "+ censura" green.

Mechanics as simulated, both no-hand-list pledges kept: slot
inventory RUNTIME-derived from SILVA_C89_REGISTRUM ("tok_titulus"
slots; tok_valor/tok_destinatio consciously excluded); latina set
from the expander's macro journal (fons basename = latina.h), no
word list in the tool; BFS worklist walker (no depth cap); origo
chain walked through all layers.

**FINDING (sim assumption killed)**: git has NO pre-fix landmine
blobs — every historical firing was fixed within its session
before commit (tessera has 2 commits total). Validation corpus is
SYNTHETIC: probationes/fixa/censoris/flagrationes.c (classis A, 13
blessed rows incl. position-discrimination proof) +
fragores.c.fragor (classis B — suffix keeps percursus/-corpus
away from deliberate parse errors). Ledger audit: only exire (#4)
was ever SILENT; the other ~9 firings were loud-but-cryptic →
classis B rows list DISTINCT latina macros per ERROR node
('integer', 'nomen', 'redde' → the culprit jumps out), cap VIII
with explicit ", ..." marker.

Detail: silva/instrumenta/principalia/censor.worklog.md. Named
deferrals there (standing corpus sweep = Fran's promotion call now
that FP=0 is measured; B-lane ranking; basename collisions).
**NEXT: emitte** (single-TU byte-exact definition dump,
[via:linea-linea] header; ~0.5d).

### ADDENDUM (2026-07-10) — EMITTE NATUS, VECTIS 10/10 (tool 2/5)

silva/instrumenta/principalia/emitte.c + silva/emitte.sh.
**BAR MET: 10/10 symbola octetim identica extractioni sed** —
fontes officinae/silvae/lib, capita (Xar/MedullaLineae), staticum
gradus plagulae, DUAE probationes, unum caput knotapel anglicum.
Mechanica communis censori (loci tok_titulus e registro; corpora
functionum in ambulatione congruentiae praetermissa — usus = opus
nexus).

Duo inventa vera, AMBO per compositionem vectis ipsius capta:
(1) valor lexematis = textus EXPANSUS — "principale" in arbore
"main" est; congruentia nunc valor AUT valor radicis originis
(scriptum ET expansum inveniunt); (2) tag-slots in USIBUS
congruebant (quaerens Xar etiam XarIterator emittebat) — tags
ligant solum cum membra definiunt (_tag_definit, registro-genericum).
Detail + asperitates notatae: emitte.worklog.md.

**DEBRIEF INSTRUMENTORUM (praxis nova Franis, exemplar primum —
dies censor+emitte):** *adhibita*: censor 6× (fixturae, corpus,
portae), emitte 12× (vectis + usus proprius in structuris silvae
legendis — iam in die natali suo pro grep+Read adhibitum!), fusor
0×, cursor 0× (dies sine tactu officinae). *fructus*: vectis
emitte duo lacunas veras cepit (radix-valor, tag-refs); sweep
censoris FP=0 mensuravit. *asperitates* (in worklogs ad momentum
notatae): ordo blocorum emitte = ordo inventionis non linearum;
praeparatio capitum ~1s per invocationem (pretium initii frigidi,
notum, acta/M4 respondet). *desiderata*: nulla nova — nexus iam
in ordine (blast-radius quaesitum bis hodie manu factum est).
**NEXT: origo** (CLI fabulae expansionis; ~0.5d, sceletum emitte
communicat).

### ADDENDUM (2026-07-10) — ORIGO NATUS, VECTIS IMPLETUS (tool 3/5)
### + DESIDERATUM PRIMUM: bibliotheca similitudinis

silva/instrumenta/principalia/origo.c + silva/origo.sh. Simplius
emitte: NULLA ambulatio arboris — fluxus expansus + catenae
originis insertae SUNT fabula. `origo <plagula> <linea>[:<col>]`;
quaestio per lineam solam CONSULTO (relationes halitus machinulae
via:linea dant, columna absente). **VECTIS IMPLETUS: sedes
macrorum notae catenas plenas referunt** — `'if' <- si`;
`'NULL' <- NIHIL <- CREDO_NON_NIHIL` (profunditas 2!); brachium
chordae `'"p"' <- CREDO_NON_NIHIL (chorda #)`; `'34' <- __LINE__
(chorda #)` (canalis M0b visibilis); argumenta ad positionem SUAM
scriptam attribuuntur. Asperitates in worklog (capita gregum
iterata in lineis macro-functionum; solum plagula princeps v0).

**DESIDERATUM PRIMUM PHASIS (Fran, conversatione post-debrief):**
bibliotheca parva similitudinis nebulosae (fzf-genus: congruentia
subsequentiae + punctatio limitum verborum, ~150 lineae C89 super
chordas + suite credo). Signum demandae IAM HODIE accensum (vectis
emitte: symbolum male coniectum in scrutinium.h → circuitus grep).
Consumptores visibiles tres: emitte via "non inventum" (nomina
ligaminum IAM ambulata — "fortasse: ..."), nexus -similis (12k
symbola, vis bruta sufficit), saltuarius type-jump (v0.1 backlog).
CONSILIUM SIGILLATUM cum Frane: origo primum (factum), tum
bibliotheca similitudinis ANTE nexum (emitte "fortasse" + nexus
-similis simul nascuntur). TITULUS = caerimonia Franis (candidati:
similitudo / rete / chorda_similitudo). "Fixing the little
frictions adds up" — Fran.
**NEXT: bibliotheca similitudinis (titulus Franis) → nexus.**

### ADDENDUM (2026-07-10) — SIMILITUDO NATA (titulus Franis) +
### emitte "fortasse:" VIVUM

lib/similitudo.{c,h} + probatio_similitudo (20 asserta, viridis
primo cursu; in SOURCE_FILES compile_tests.sh). Congruentia
subsequentiae avara (limes +16 / continuum +8 / casus +1 / hiatus
−3/−1), functiones purae super chordas, sine allocatione; DP
alineationis optimae = dilatio nominata (API immutata maneret).

emitte "fortasse:" VIVUM eodem die: nomina ligaminum in ambulatione
congruentiae gratis collecta → similitudo_optima → V suggestiones
distinctae in stderr. **Fractura natalis replicata et sanata:**
`scr_signatura_computare` → "fortasse: scr_signatura_ex,
scr_signatura_libera, scr_signatura_aequalis".

**INVENTUM (hora prima cibi canini): directio subsequentiae in
casu did-you-mean INVERTITUR** — nomen totum male coniectum
subsequentia nullius est. Sanatio = politica CONSUMPTORIS (emitte
quaestionem a dextra decurtat donec candidati appareant, solum
III), bibliotheca pura manet; regula duorum ante promotionem in
API. Detail: lib/similitudo.worklog.md.

Consecutio: probatio_similitudo undam cursoris sponte intravit
(80→81) — bibliotheca nova INTERPRETATA in machinula die natali
suo curritur (captare aurea nova; verificatio -sola infra).
**NEXT: nexus** (sweep totius repositorii → build/nexus.tsv
disponibile + CLI grep; -similis gratis nunc).

### ADDENDUM (2026-07-10) — DEBRIEF SESSIONIS (rogatu Franis):
### duo data pro auditu M3

1. **Caveat validationis**: usus instrumentorum novorum hodie
   maxima parte SE PROBANTES erant (vectes, fixturae, replicationes)
   — non organici. Numeri organici veri incipient cum nexus +
   interpretare exsistant et M3 aperiatur; auditum praedictionis
   sim-2 §5 hoc discrimen servet (validatio ≠ demanda).
2. **Datum nexus (ex grep-numeratione sessionis)**: dimidium fere
   grep-quaestionum mearum erat "in QUA plagula est X?" — quaestio
   quam emitte respondere NON potest (plagulam poscit!) et cuius
   responsum nexus est. Confirmat: nexus = instrumentum desideratum
   maximum residuum; group-by-file + sedes definitionis signata
   (pins sim-2) recte sculpta sunt.

### ADDENDUM (2026-07-10) — UNCI VIVI (canalis push) + silva-lsp
### FUTURUM NOMINATUM

Ex conversatione adoptionis cum Frane ("infundibulum
venditationis": omnis sessio recens = usor novus; regulae
memorandae = frictio quae conversionem perdit; visio-doc §XIV
novum). Duo unci in .claude/settings.json (+ .claude/hooks/):

- **censor-custos.sh** (PostToolUse, Write|Edit): censor in
  plagulam .c/.h modo scriptam (~0.9s; .md etc 17ms praetermissa);
  SILENS cum pura (FP=0.00 rem sustinet), flagrationes solae
  additionalContext iniciunt (exemplar clangd — informatio, non
  obex). Exclusa: censoris/, scratchpad/, build/.
- **generata-custos.sh** (PreToolUse, Write|Edit): editiones
  manuales plagularum GENERATARUM VETAT — mechanicum per signum
  capitis (GENERATUM + NE MANU EDITES / NOLI MANU MUTARE), nulla
  lista viarum; plagulae generatae futurae se sponte protegunt.
  Regeneratio libera (generatores per Bash scribunt).

Probati V casibus (nega/permitte/silens/flagra/praetermitte) per
JSON simulatum; VIVI a sessione proxima (unci ad initium sessionis
capiuntur). **silva-lsp = futurum nominatum** (visio-doc §XIV):
servus LSP silvae quattuor dilationes unit (daemon/cold-start,
vehiculum laneae censoriae, tractio incrementalitatis, superficies
editorum); post phasim + M3. NEXT: nexus (cum sculptura per datum
debrief confirmata).

### ADDENDUM (2026-07-10, nocte) — NEXUS NATUS, VECTIS X/X (4/5)

nexus_percursus.c (sceletum percursus duo-passus + corpus fusionis:
sedes symbolorum per indicem + usus per ambulationem
FOLIUM_IDENTIFICATOR super symbolum_nodi; sem2 post recanonicare —
tabula ligaminum canonicae-RELATIVA) → build/nexus.tsv
(DISPONIBILE per DECISUM, 45MB, 640,032 ordines, 769 plagulae,
133s) → nexus.c CLI (TSV purum sine silva, ~0.15s: greges per
plagulam, sedes primum, -omnia localia, -similis, fortasse).
Simplificatio M1a persoluta: vocati impliciti in folio vocati
ligant — brachium VOCATIO non necessarium.

**VECTIS X/X**: fasti_differentia (radius displosionis membri:
15 usus/2 plagulae statim); similitudo_optima (nexus SE IPSUM
indexavit — nexus.c horarum aetatis inter consumptores!); malloc
(quaestio auditus aedificatorum M2: 134 usus/29 plagulae);
chorda_aequalis_literis 332 semantici vs grep 414 crudi (delta =
commenta — praecisio semantica); MedullaLineae sedes typedef;
localia cum genere+profunditate; -similis; fortasse; CAUTIO
vetustatis. Inventa: viae capitum sub DUOBUS nominibus (basename
praebitum vs via plena) → ordines basename praetermissi, dedup
176k→3.4k. **DILATIO NOMINATA: usus typorum absunt** (typus-
nominatus extra tabulam ligaminum M1a; tractio = exportum
silva-side cum saltuarius type-jump rogat). Detail:
nexus.worklog.md. **NEXT: interpretare** (ultimum, ~1-1.5d) →
RELATIO phasis + debrief.

## INSTRUMENTA PRIMA — RELATIO PHASIS (2026-07-10, nocte)

**PHASIS CLAUSA. Quinque instrumenta + bibliotheca + duo unci +
praxis debrief — UNO DIE (aestimatio erat 4-4.5).** Omnes vectes
impleti; linea sectionis numquam necessaria; promotio origonis
(sim-2) validata.

Vectes, omnes impleti:
- **censor**: FP 0.00 / 762 plagulae primo contactu; porta 6 in
  AMBOBUS amalgamare.sh; corpus regressionis syntheticum (XIII
  ordines benedicti + fragores classis B).
- **emitte**: 10/10 symbola octetim identica extractioni sed;
  "fortasse" suggestiones (similitudo).
- **origo**: catenae plenae (profunditas 2, brachia omnia, canalis
  __FILE__/__LINE__ visibilis).
- **similitudo** (desideratum #1, titulus Franis): 28 asserta
  nativa ET interpretata die natali (unda cursoris 80→81).
- **nexus**: 10/10 probationes punctuales (640k ordines, 133s
  sweep, CLI ~0.15s; malloc 134 usus/29 plagulis).
- **interpretare**: sex responsa nota recta (b32/s32/f32; unda_sinus
  1.41421!); recusatio aggregatorum honesta; relatio halitus
  gratis; ~2s cum -plagulae (venatio sputnik erat ~10 min).
- **unci** (.claude/): censor-custos push ~0.9s silens-cum-purus +
  generata-custos DENY (signum-ductus); vivi a sessione proxima.

**Inventa vera phasi (lex contactus etiam pro instrumentis):**
git sine blobs prae-sanationum (corpus validationis syntheticum);
solum exire umquam SILENS fuit (classes A/B); valor lexematis =
textus EXPANSUS (radix quaerenda); tag-slots in usibus; inversio
directionis subsequentiae (did-you-mean); viae capitum sub duobus
nominibus; usus typorum extra tabulam ligaminum (dilatio nominata);
dilatare non extendere pro f32→f64 + LECTOR CLEMENS in paribus
suffixorum (duritia futura vilis); conventio %reditus in signatura
visibilis (recusatio aggregatorum).

**DEBRIEF PHASIS (praxis nova, exemplar plenum):**
- *adhibita*: emitte ~20× (12 vectis + 8 organici), nexus ~15×
  (10 vectis + 5 organici — instrumenta quaestiones FRATRIS SUI
  responderunt: sedes unda_sinus, signaturae fasti), censor 7×,
  origo 4×, similitudo (per emitte/nexus), interpretare 12×;
  grep/Read basis adhuc gravis in constructione ipsa.
- *fructus*: vectes ceperunt lacunas veras (radix-valor, tag-refs,
  dilatare); nexus quaestionem "in qua plagula" delevit; explorator
  superficialis censoris consilium melioravit (acta macrorum).
- *asperitates* (in worklogs ad momentum): initium frigidum ~1-2s
  per invocationem (acta/M4 respondet; silva-lsp futurum);
  fortasse nexus localia filtrata suggerit (confusio -omnia);
  lector clemens; ordo blocorum emitte.
- *desiderata*: similitudo NATA ET SOLUTA intra phasim (circulus
  desiderati ~2 horae); nulla alia nova.
- Auditus praedictionis sim-2 §5 ad clausuram M3 sigillatus manet
  (cave: numeri huius phasis maxima parte VALIDATIO, non demanda).

**AUDITUS**: INTENTIO omnia praestita; parcae nominatae cum
dominis (usus typorum → exportum silva cum type-jump; hex-dump
aggregatorum → in tractione; duritia lectoris → vilis futura;
sweep corporis censoris standing → decisio Franis, FP=0 mensurata;
silva-lsp → post M3). Sim docs (instrumenta-simulatio-1/2)
RELATIONE hac clausi — praedictiones formae C1-C5 omnes tenuerunt,
duo suppositi mortui (git-blobs; "afternoon" lint).

**NEXT: M3 — indicium + vindex.** Apertura: acies instructionum
planae (~1.3-2x super celer, datum census paratum). On-ramp
probatus: exploratores fundantes → simulatio → interrogatio →
spec. Instrumenta parata: origo pro gressu macro-conscio, emitte/
nexus pro constructione, interpretare pro verificatione morum,
census pro dispatch. Sigillum phasis = commissio Franis.

### ADDENDUM (2026-07-10, post RELATIONEM) — STRATUM PRAESENTATIONIS

Auditus praesentationis (rogatu Franis: quid agens recens videt?)
lacunam MEAM invenit: instrumenta nova in NEUTRO CLAUDE.md erant,
et tabula symptomatum (promissa in conversatione §XIV) numquam
scripta. SANATUM: (1) tabula "dolor → mandatum" in MEMORY.md
(superficies SEMPER onerata); (2) gradus 6 "Warm the bench" in
AMBOBUS protocollis re-introitus (silva + officina CLAUDE.md) —
idea Franis: singula instrumenta semel currere post compactionem,
mandata parata cum scopis notis-bonis; experientia in-contextu >
catalogus lectus; (3) sectio bench in Build/test utriusque.
NB: CAUTIO vetustatis nexus in calefactione ipsa docet -renovare
— pars rituali, non vitium.

## M3 — INDICIUM + VINDEX: ON-RAMP APERTUM (2026-07-11)

### GRADUS 1/4 — EXPLORATORES FUNDANTES (facti)

Quattuor exploratores paralleli (machinula / origo-catena / RDI /
consumptores vindicis); synthesis integra in
**project-specs/officina-m3-fundamenta.md** (SEDES RE-INTROITUS pro
M3 — lege ante simulationem/spec). Quinque facta portantia:

1. Provenientia MEMORIA-SOLA est (origo = SilvaNodus*; forma textus
   NIHIL scribit, lector NIHIL restituit) — indicium coquendum est
   tempore compilationis, numquam ex .medulla reficiendum.
2. Tabula linearum hodierna sedem SCRIPTURAE (definitio macronis)
   registrat, non sedem EXPANSIONIS — halt in credo.h monstrat, non
   in linea probationis. Ambae sedes in catena originis recuperabiles
   (silva_token_radix + profunditas + nomen_macro per gradum) — sed
   solum dum parsura vivit.
3. Fistulae linearum EXSISTUNT sed numquam datum verum portaverunt:
   interpretare arborem destruit sine colligere (interpretare.c:179);
   machinula_lineas_praebere semel tantum vocatur, cum NULL
   (hospes.c:444). Primus filus M3 = collige-ante-destrue + praebe.
4. Pausa VM vilis est: index instructionis in Tabulatum (structura,
   non locale) — machinula_gradus() = extractio corporis ansae;
   limites vocationum gratis recte gradiuntur.
5. Coordinata plana instructionum NON exsistit (scopi ramorum =
   indices bloccorum; 3× xar_obtinere per fetch; rami ~26% executionis
   bis solvunt). Congelatio plana in machinula_creare (passus 4us,
   IR IMMUTABILE manet) coordinatam creat quam ET velocitas ET
   breakpoints poscunt.

Instincta RDI adoptata (directorium sectionum per genus-indicem,
chorda-in-disco, tabulae linearum binae ordinatae, sedes macronum =
introitus consecutivi eodem indice — exemplar inline-site eorum) et
complexitas praetermissa (bytecode locorum, ingestus PDB/DWARF,
compressio) in fundamenta §V. Decem quaestiones apertae pro
interrogatione in §VI (unitas coctionis per-TU vs per-mundum; quis
scribit quando; mensa variabilium v0; typi; profunditas aciei
macronum; TITULUS = caerimonia Franis; sedes vindicis; UX gradus;
ordo aperturae; hex-dump aggregatorum).

NEXT: gradus 2/4 = SIMULATIO (contra codicem veram, more sim-3/4);
tum interrogatio; tum spec. Correctiones parvae notatae (fundamenta
§VII): commentum machinula.h:14 "registra" mendax; anulus 64KB non
128KB; census in officina/build/census/.

### GRADUS 2/4 — SIMULATIO ⑤ (facta, 2026-07-11)

**project-specs/officina-simulatio-5.md** — C1-C13 schemate quadripartito.
NULLA reversio; apertura (congelatio plana) CONFIRMATA et promota:
structura quae breakpoints possibilitat (C11 — patching in exemplari
congelato LICITUM, quia exemplar machinulae proprium est, IR intactum),
non solum velocitas. Inventa maiora: C5 pactum ambulationis canonicae
(indices demissione cocti == indices congelatione computati — probatio
figenda, non suppositio); C7 inscriptio per-functio voff globalem RDI
NECAT (VM functio numquam obliviscitur — UnitVMap/ScopeVMap/renumeratio
omnia supervacua; coctio per-modulum fit possibilis); C9 extenta
variabilium in v0 DISSOLVUNTUR (demissio omnia localia in introitu
collocat — "omnia registra tabulati" VERITAS est, non approximatio).
Duae quaestiones §VI dissolutae (acies macronum sine fine; extenta),
duae novae natae (Q11 sententia-op pausae = caerimonia; Q12 pretium
gradus() sub -O0 = mensurandum). Ordo chunkorum: ① congelatio →
② lineae+distillator → ③ modulus indicii → ④ pausa/gradus/breakpoint →
⑤ probatio-vectis sine TUI → ⑥ TUI (exemplar saltuarii).
NEXT: gradus 3/4 = INTERROGATIO Franis (quaestiones in simulatio-5
"Effect on the interview" — Q1/Q2/Q4/Q6/Q7/Q8/Q11/Q12 vivae).

### GRADUS 3/4 + 4/4 — INTERROGATIO + SPEC (facti, 2026-07-11)

Interrogatio: XII quaestiones, tres circuli —
**project-specs/officina-m3-interrogatio.md** (transcriptum crudum
ante spec, more domus). DECISUS maiora: **TITULUS SIGILLATUS =
indicium** (.indicium; magica capitis "INDICIUM"); coctio per-MUNDUM
v0 (per-modulum = futurum nominatum); productores = vindex solum
(coque-scribe-RECLUDE); typi v0 = chorda typi + tag medullae; sedes
vindicis = instrumenta/principalia; superficies v0 = nucleus + fini
+ tabula memoriae + tabula anuli + puncta per-functionem; sententia
pausae = MACHINULA_OP_PAUSA machinula-privata (medulla.h +
vocabularium INTACTA); UX macronum = monstratio-sola (acies in linea
positionis, gressus per lineam RADICIS); **lineae in memoria =
SEMPER-VIVAE in omnibus consumptoribus** (relationes halitus ubique
[via:linea] radicis lucrantur); sigillum M3 = probatio-vectis SINE
capite (formalis) + TUI cotidie-agibilis; sigillum congelationis =
paritas + mensura-et-nota (sine limine); lingua imperiorum = claves
+ linea ':' latina.

Spec: **project-specs/officina-m3-spec.md** — sex chunki, quisque
sigillabilis: ① congelatio plana (+ PACTUM AMBULATIONIS CANONICAE
primum — probatio figens indices demissionis == congelationis) →
② lineae ubique (distillator radicis + filum numquam-exercitum) →
③ indicium (sectiones, X-macro schema, scriptor/lector, circuitus
probatione) → ④ pausa/gradus/puncta (patching exemplaris congelati;
mensura gradus sub -O0) → ⑤ VECTIS: probatio sine capite per
plagulam SOLAM → ⑥ TUI (exemplar saltuarii; pingere per snapshot,
numquam Machinula* viva). Dilationes nominatae cum dominis in §IX.

**ON-RAMP COMPLETUS (4/4 uno die).** NEXT: recensio Franis + commissio
(sigillum on-rampi), tum chunk ① congelatio plana.

### CHUNK ① — CONGELATIO PLANA: INTENTIO (2026-07-11)

Sigillum on-rampi commissum (Fran). Aperitur chunk ① per spec §III:
FunctioPlana (instructiones contiguae + blocci_initia + operanda
plana) ut passus 4us machinulae_creare POST ligationem decipularum;
planae[] parallela tabulae functionum conexionis (index quem VOCARE
iam solvit); Tabulatum.bloccus DELETUR (flat index unicus; bloccus
derivatur quaestione binaria ad tempus imprimendi solum); anulus fert
plana + indicem planum; cache tabulatum_summum (monstratores Xar
stabiles). PACTUM AMBULATIONIS CANONICAE in medulla.h; probatio
trans-phasica figens (indices demissionis == congelationis) DIFFERTUR
ad chunk ③ ubi latus indicii exsistit — congelatio sola nihil habet
quocum comparet; auto-constantia (blocci_initia stricte crescentia)
probatur hic. INVENTUM praevium: medulla_functio_terminata numquam
vocatur (lector NON validat) → blocci non-terminati servant
honestatem hodiernam per CUSTODEM machinula-privatum
(MACHINULA_OP_FLUXUS_CUSTOS = MEDULLA_OP_NUMERUS, sedes privatae
post NUMERUS in acie numeratorum) appensum solis bloccis
non-terminatis — corpus (semper terminatum) manet 1:1 cum ambulatione
canonica. Vectis: paritas sweep (stdout octetim) + suites virides +
mensurae notatae (vim ANTE: 550ms/9,075,028 instr in -sola; sweep
ANTE in cursu). NULLA superficies publica nova (hospes intactus).

### CHUNK ① — CONGELATIO PLANA: RELATIO (2026-07-11)

**CLAUSUS, primo transitu purus sub muro vexillorum. VECTIS IMPLETUS
ET SUPERATUS: vim 550 → 171 ms (3.2x; aestimatio fundata erat
1.3-2x) @ 9,075,028 instructionibus identicis; paritas TOTA (69
eaedem / 0 DIFFERUNT); arbor_formator e sinu TEMPUS EVASIT (>30s →
15.7s, 673M instr, idem) — sweep 75→76 praeteritae, tempora 6→5,
murus 4:24 → 3:46.** Aestimatio superata quia TRES strata xar simul
mortua: fetch instructionis (3 vocationes → 0) + re-fetch tabulati
summi (cache, monstratores Xar stabiles) + stiva operandorum VOCARE.
Pretium congelationis invisibile (suites parvae NET celeriores: xml
20→7ms). Amalgama VERIFICATUM (hospes 61/61; xar_copiare_ad_tabulam
ex EXCLUDENDA deletum — porta standalone clamavit sicut documentum).

Inventa (detail: officina_machinula.worklog.md 2026-07-11):
custos fluxus pro bloccis non-terminatis (lector numquam validat —
inventum INTENTIONIS); scopi SALIRE/RAMUS nunc explicite probati
(honestas quae gratis veniebat fit explicita); numerus
instructionum sputnik_interpres inter cursus movetur (−2,740, via
horologii — stdout manet vectis, non numerus). Probatio figens
trans-phasica → chunk ③ (latus indicii deest adhuc).

DEBRIEF INSTRUMENTORUM: *adhibita* — nexus 1× + emitte 1× + origo
1× (calefactio ad scopum verum: machinula_currere), grep/Read
gravia in constructione, diagnostica clangd VIVA per uncos
(progressum editionum meum vestigavit — sedes 'bloccus' reliquae
enumeratae post quamque seriem); censor per uncum SILENS (purus).
*fructus* — calefactio emitte dedit lectionem ansae dispensationis
ANTE laborem; clangd-push = lista laborum viva. *asperitates* —
nullae novae. *desiderata* — nulla nova.

**NEXT: commissio Franis (sigillum chunk ①) → chunk ② lineae
ubique** (distillator radicis silva_token_radix in _lineam_colligere
+ filum collige-ante-destrue in interpretare/cursor +
machinula_lineas_praebere semper). Praemium visibile: relationes
halitus cum [via:linea] radicis UBIQUE.

### CHUNK ② — LINEAE UBIQUE: INTENTIO (2026-07-11)

Per spec §IV. Tria: (1) DISTILLATOR RADICIS — _lineam_colligere
(officina_demissio.c) ambulat silva_token_radix (iam in amalgama,
silva.h:254) ad sedem INVOCATIONIS pro sede scripturae; halt in
brachio CREDO monstrabit lineam plagulae probationis, non credo.h.
(2) FILUM COLLIGE-ANTE-DESTRUE — _plagulam_demittere in AMBOBUS
(interpretare.c + cursor.c, exemplaria separata — refactor oneris
communis = quaestio chunk ⑤) parametrum exitus MedullaLineae**
accipit, collectio ante silva_piscina_destruere; Xar lineae_mundi
parallelus moduli_mundi; suita = index post mundum. (3) PRAEBERE
SEMPER (DECISUS 9) — post machinula_creare, quisque modulus suas
lineas accipit. Vectis: relatio halitus VITII coacti monstrat
[via:linea] RADICIS per cursor ET interpretare (probatio effimera,
delenda post demonstrationem); paritas sweep immutata; suite +
amalgama VERIFICATUM. Pretium collectionis (semel per TU, ~ms)
notandum in mensuris sweep.

### CHUNK ② — LINEAE UBIQUE: RELATIO (2026-07-11)

**CLAUSUS. VECTIS IMPLETUS AMBOBUS CONSUMPTORIBUS:** probatio
effimera (lectio insana in CORPORE macronis) rettulit
[probatio_m3_lineae_scratch.c:23] — lineam INVOCATIONIS, non :11
definitionis (distillator radicis probatus); cauda anuli
credo_aperire per lib/credo.c:73-76 lineatim ambulavit; interpretare
(piscina_allocare(42,16)) stivam positionatam plenam dedit
(piscina.c:141 ← :348 ← main nudum honeste — involucrum textuale).
**Primum datum verum per machinula_lineas_praebere UMQUAM** — filum
numquam-exercitum nunc in omni cursu cursoris/interpretare vivit
(DECISUS 9). Paritas: 76 praeteritae / 69 eaedem / 0 DIFFERUNT / 5
tempora — figura post-congelationem exacta. **Pretium semper-vivum:
+0.7s muri sweep TOTI** (115 moduli mundi + 81 suitae; 3:45.93 →
3:46.64) — intra strepitum. Suite 6/6; amalgama VERIFICATUM.
Probatio effimera DELETA. Detail: officina_demissio.worklog.md +
interpretare.worklog.md (gemini consulto — refactor oneratoris
communis = quaestio nominata chunk ⑤).

DEBRIEF INSTRUMENTORUM: *adhibita* — grep/sed lectio gravis
(regiones ligationis); diagnostica clangd per uncos ITERUM viva
(unum verum: signatura credo_aperire in probatione effimera capta
ante compilationem!); censor silens. *fructus* — clangd in plagulis
probationum (viae inclusionis verae) vitium ante muri vexillorum
cepit. *asperitates/desiderata* — nullae novae.

**NEXT: commissio Franis (sigillum chunk ②) → chunk ③ INDICIUM**
(modulus officina_indicium.{c,h}: scriptor demissione + lector
plana; sectiones per X-macro; acies expansionis PLENA in tabulam
prorsam; tabula retro per lineas RADICIS; VARIABILIA; probatio
circuitus + PROBATIO FIGENS trans-phasica pacti ambulationis).

### CHUNK ③ — INDICIUM: INTENTIO (2026-07-11)

Sigilla ①+② commissa (Fran). Recognitio pre-constructionis probavit:
NIHIL silva-latus mutandum — unio SilvaOrigo TOTA publica in
amalgamate (silva.h:192-215: expansio.invocatio/pasta.sinister/
stringificatio.primus + nomen_macro per brachium — ambulatio aciei
plenae officina-latere possibilis); SemanticaSymbolum.typus +
TypusC89 plene ambulabilis (redditor typi parvus officina-latere
scribendus — typi RESOLUTI monstrantur: "unsigned int" non "i32",
honestum, notandum); SilvaNodus.pater publicus (probatio ancestriae
pro variabilibus). DECISA constructionis: (a) emissio ordine
CONEXIONIS — scriptor colligit per-TU clavibus monstratorum
functionum (exemplar clavium MedullaLineae), scribere post nexum
iungit → functio_idx indicii == index functionis conexionis ==
index planae (nulla translatio ad tempus cursus); (b) INDEX_CURSUS
OMISSUS v0 — omnis lista variabilis unum solum consumptorem habet,
cursus in sectionibus typatis inline vivunt (piscina communis =
dilatio cum duo consumptores); (c) mensa variabilium tempore
COLLECTIONIS (registra nominata × symbola semanticae, probatio
ancestriae per pater; umbrae x_37 sine typo = lacuna honesta
interrogatione benedicta; registratio tempore demissionis = ascensus
nominatus); (d) probatio figens = numerus instructionum per functio
(indicium ex ambulatione collectionis == plana machinulae ex
ambulatione congelationis; ordo iam vinctus per paritatem sweep —
scopi ramorum falsi = strages corporis) per ordinem publicum novum
machinula_numerus_instructionum_planarum (+ hospes). Vectis (spec
§V): probatio circuitus — plagula scripta, reclusa, quaesita
(prorsum acervata cum macro/retro/variabilia/asserta magnitudinum
X-macro) + determinismus (bis scripta, memcmp aequalis). Sectiones:
CHORDAE_DATA/OFFSETA (chorda-in-disco), VIAE, MODULI, FUNCTIONES,
LINEAE_INDICES (+introitus claudens per functio), LINEAE_RES
{via,linea,profunditas,nomen_macro}, RETRO_LINEAE/INTERVALLA/SITUS,
VARIABILIA {titulus,registrum,typus_medulla,typus_scriptus}. Magica
"INDICIUM" 8 octeti, versio dure reiecta, endian hospitis, sectiones
8-ordinatae, indices u32 ubique.

### CHUNK ③ — INDICIUM: RELATIO (2026-07-11)

**CLAUSUS. Probatio circuitus 51/51** (acies macronum acervata:
linea 15 radix + linea 4 GEMINARE profunditate 1; retro; variabilia
typata "int"/"unsigned int"/"char*" cum tags medullae; determinismus
bis-scriptus memcmp; magica corrupta reiecta; asserta magnitudinum
numerica) **+ PROBATIO FIGENS pacti ambulationis VIVA BIS** (probatio
+ hospes "indicium pactum ambulationis" — ambulatio collectionis ==
congelatio machinulae per ordinem publicum novum
machinula_numerus_instructionum_planarum). Suite 7/7; hospes 61→73
fideles (XII ordines novi); amalgama VERIFICATUM; paritas sweep
EXACTA (76/69/0 DIFFERUNT/5 tempora).

**INVENTUM CAPITALE: MedullaFunctio.origo NUMQUAM assignatum** —
locellus provenientiae designatus, vacuus ab M1; omnes VI fracturae
primi cursus (congruentiae variabilium semanticae omnes) UNAM
causam habuerunt (probatio ancestriae ad scopum NIHIL). Sanatio
una linea in _functionem; _lineam_colligere quoque meliorescit.
Cursus primus: 45/51 — fistula tota (acies/retro/determinismus/
pactum) recta primo ictu.

Firmationes latinae II novae: magnitudo + registrum ut CAMPI
structurarum in .h (clangd-push + censor suspecta ANTE compilationem
ceperunt; campi identificatores quoque sunt) + `nomen` classicum in
probatione. Lectiones amalgamatoris II novae: statica duplicata
trans TU concatenatum (_ind_ praefixum IV); **campus 'chorda'
VETITUS in fontibus amalgamatis** (renominatio typorum per signa
campum rescripsit — spatium nominum camporum = spatium signorum).
Deltae consilii (in INTENTIONE notatae): INDEX_CURSUS omissus v0;
X-macro → exemplar domus (superficies manu speculatae + asserta
numerica). Detail: officina_indicium.worklog.md (natus).

DEBRIEF INSTRUMENTORUM: *adhibita* — recognitio per grep/sed gravis
(silva.h superficies, exempla probationum); emitte 0/nexus 0 hoc
chunk (quaestiones erant "quid superficies publica continet" — grep
in capite amalgamatis directior); diagnostica clangd + censor
suspecta = trio firmationum latinarum statim captarum; PORTAE
amalgamatoris = co-fabricator (III captiones distinctae trans
chunks: excludenda ①, statica duplicata ③, campus chorda ③).
*fructus* — porta standalone erroris cuiusque genus recte nominavit.
*asperitates* — nullae novae in subsellio. *desiderata* — selecta
(parcata) iterum desiderata semel ("quae functiones officina.h
declarat" = quaestio structurae).

**NEXT: commissio Franis (sigillum chunk ③) → chunk ④
pausa/gradus/puncta** (MACHINULA_PAUSA halitus; machinula_gradus +
machinula_pergere extractione corporis ansae; puncta per patching
exemplaris congelati MACHINULA_OP_PAUSA = NUMERUS+1; mensura
oneris gradus sub -O0 = Q12).

### CHUNK ④ — PAUSA/GRADUS/PUNCTA: INTENTIO (2026-07-11)

Superficies VM pro vindice (spec §VI): (1) genus halitus novum
MACHINULA_PAUSA — resumabile, sine relatione, positio intacta
(pausa ANTE exsecutionem instructionis). (2) Extractio corporis
ansae: machinula_gradus (instructio UNA, b32 = pergendum) +
machinula_aperire (status + tabulatum primum, ex capite currere) +
machinula_pergere (usque ad halitum/pausam; resumptio ex pausa =
restitue-grade-repone punctum sub cursore); machinula_currere =
involucrum compatibile EXACTUM (aperire + pergere + relatio +
exitus). (3) Puncta per PATCHING exemplaris congelati (sim C11;
DECISUS Q11 machinula-privatum): MACHINULA_OP_PAUSA =
MEDULLA_OP_NUMERUS+1 (sedes numeratoris iam reservata ①);
FunctioPlana.instructiones fit non-constans (exemplar machinulae
proprium — mutabilitas est punctum); punctum_ponere/tollere per
(index functionis conexionis, index planus). (4) Inspectio minima
pro vecte ⑤: tabulata_numerus + positionem_inspicere (index
functionis derivatur t->plana - m->planae, SINE campo novo) +
registrum_legere. VIII ordines publici novi → hospes + officina.h.
Vectis: probatio nova (fixtura .medulla textualis — puncta per
indices, lineae non necessariae): pergere sine punctis == currere;
punctum tactum → PAUSA positione recta; registrum lectum in pausa;
pergere iterum → BENE 42 idem; tollere; gradus-singuli numerati.
MENSURA Q12: vim solo ante (171ms) / post — pretium vocationis
gradus sub -O0; postura: structura vincit, fallback nominatum =
ansa interna pergere.

### CHUNK ④ — PAUSA/GRADUS/PUNCTA: RELATIO (2026-07-11)

**CLAUSUS. Probatio 66/66 PRIMO CURSU** (fundamentum currere 42;
gradus singuli numerati == numerus instructionum cursus == 42 idem;
punctum medio-main → PAUSA indice plano exacto ANTE exsecutionem,
%t1 == 21 lectum in pausa, resumptio → 42 idem; punctum instructione
0 → nihil exsecutum; punctum in VOCATO → profunditas 2, %a == 20 in
tabulato vocati, imum = main; punctum per iter DESCRIPTORIS (vocare
%f); tollere + tollere iteratum; fines insani reiecti). Extractio
corporis ansae primo transitu pura (clausura blocci indentationem
servavit honeste). Suite 8/8; hospes 73→77 (aperire/gradus/positio/
puncta+resumptio); amalgama VERIFICATUM (excludenda clamavit iterum:
xar_removere_cum_ultimo — firmatio secunda portae); paritas sweep
EXACTA (76/69/0/5).

**Q12 MENSURATUM (incognitum nominatum chunki):** vim 171 → 190 ms
(+11% — vocatio non-inlineata per instructionem sub -O0; NET contra
fundamentum prae-M3 adhuc 2.9x: 550→190); murus sweep +1.6% solum
(3:46.64 → 3:50.20 — dispensatio pars minor temporis sweep).
ACCEPTUM per posturam interrogationis: corpus UNUM sine
duplicatione; aedificationes amalgamatis/-celer gradus in pergere
inlineant (TU eadem) → cursus benedictionis nihil solvunt; fallback
manet nominatum (ansa interna pergere) si labor gressuum umquam
dolet. IX ordines publici novi (aperire/gradus/pergere/punctum
ponere+tollere/halitus_codex/tabulata_numerus/positionem_inspicere/
registrum_legere) — index functionis derivatur t->plana - m->planae
SINE campo novo. Detail: officina_machinula.worklog.md.

**NEXT: commissio Franis (sigillum chunk ④) → chunk ⑤ VECTIS
FORMALIS M3** (probatio sine capite: mundus probatio_piscina per
viam oneris interpretare, indicium coctum-scriptum-RECLUSUM, punctum
per lineam RETRO, pergere → pausa, inspectio per NOMEN FONTIS e
VARIABILIA, gradus-super-lineam cum custode profunditatis, fini,
perge → BENE stdout intacto — OMNIA per plagulam solam).

### CHUNK ⑤ — VECTIS FORMALIS M3: INTENTIO (2026-07-11)

Sigillum ④ commissum. probatio_officina_vindex.c = SIGILLUM FORMALE
M3 (spec §VII; DECISUS 10): onerator proprius (exscriptum
interpretare — TRES gemini nunc, refactor oneratoris communis
PARCATUM nominatim, tractio viva), mundus scopo dato {piscina,
chorda, chorda_aedificator, credo} + probationes/probatio_piscina.c;
collectio indicii IN oneratore (disciplina C12: coque in via
oneris); scribe → RECLUDE → ab eo puncto LECTOR SOLUS. Phases:
(1) punctum per RETRO ("probationes/probatio_piscina.c", linea 37 —
linea CREDO!) → pergere → PAUSA situ exacto; ACIES MACRONUM in situ
pausae ≥2 (radix 37 prof. 0 + framea CREDO_AEQUALIS_I32 → credo.h)
= "macro-aware" litteris vectis; variabile "usus" per NOMEN FONTIS
e VARIABILIA → registrum_legere == 0; pactum ambulationis pro main.
(2) gradus-super-lineam (radix mutatur ∧ profunditas ≤ introitus) →
linea 39 (piscina_destruere). (3) punctum trans-modulum
(lib/piscina.c:407 in piscina_summa_usus) → pergere → PAUSA
profunditate 2 (vocatio lineae 54), imum = main; FINI (gradus dum
profunditas < 2) → summum iterum main. (4) tollere ambo → pergere →
BENE codex 0 (probatio_piscina interpretata perfecta stdout
fluente), summa instructionum > XL milia (testis "probationis
verae"). Effusio interior fluit in stdout probationis (exemplar
cursor -sola) — vectis octetim maneat cursoris officium.

### CHUNK ⑤ — VECTIS FORMALIS M3: RELATIO (2026-07-11)

**CLAUSUS — VECTIS M3 IMPLETUS. probatio_officina_vindex 69/69,
quattuor phases omnes; probatio_piscina intra eam INTERPRETATA
perfecta (60/60 OMNIA PRAETERIERUNT, effusio fluens, codex 0,
>40k instructiones) — punctum/gradus/inspectio PER PLAGULAM
INDICII SOLAM.** Linea CREDO 37 per RETRO → PAUSA situ exacto cum
ACIE MACRONUM (radix :37 + framea CREDO_AEQUALIS_I32 — clausula
"macro-aware" vectis litteris demonstrata in probatione vera);
"usus" per NOMEN FONTIS → 0; gradus-super-lineam → :39; punctum
per-functionem TRANS-MODULUM + FINI; pactum ambulationis iterum.
Suite 9/9; hospes 77/77; amalgama VERIFICATUM; paritas sweep
EXACTA (76/69/0/5).

**VECTIS DUO INVENTA VERA CEPIT (ambo sanata eodem die):**
(1) machinula_gradus ex VM pausata FALSUM reddidit — chorea
resumptionis in pergere sola vivebat, sed GRESSUS ex pausa panis
debuggeris est; sedes resumptionis IN GRADUM mota (pergere =
`dum (gradus)` nudum — sedes una, consumptores ambo). (2) nullus
accessor publicus IndiciumLinea.via → chorda solvebat (index in
VIAE, non in tabulam chordarum — impressio debug 'unsigned long'
pro via monstravit!); indicium_via_chorda natus (fontes + vanilla
+ ordo hospitis). Probatio chunki ③ viam tabulae prorsae numquam
solvit — VECTIS consumptor primus verus campi fuit. Vectes
inveniunt quod validatio non invenit (lex e phasi instrumentorum
iterum confirmata).

Onerator = geminus TERTIUS (interpretare/cursor/vectis) —
**tractio refactoris oneratoris communis VIVA (tres exemplaria);
nominata pro chunk ⑥** (TUI eundem oneratorem poscit — extrahe
TUNC, consumptore quarto vero in mensa). DEBRIEF: *adhibita* —
diagnostica clangd (trio in probatione ipsa capta ante murum);
grep/sed pro recognitione; instrumenta subsellii 0 hoc chunk
(quaestiones = superficies propriae recentes). *desiderata* —
nulla nova. Detail: officina_indicium.worklog.md.

**M3 STATUS POST ⑤: VECTIS FORMALIS SIGILLATUS (DECISUS 10 pars
prima). Restat chunk ⑥ = vindex TUI (cotidie-agibilis, polituram
non obstante) → tum RELATIO MILLIARII M3 plena + auditus
praedictionis sim-2 §5.**

**NEXT: commissio Franis (sigillum chunk ⑤) → chunk ⑥ VINDEX TUI**
(officina/instrumenta/principalia/vindex.c + vindex.sh; exemplar
saltuarii: pingere per snapshot numquam Machinula* viva; tabulae
fons/registra/stiva/memoria/anulus/puncta; claves + linea ':'
latina; probationes cellularum sine capite per tessera_pons_
memoriae; refactor oneratoris communis HIC).

### CHUNK ⑥ — VINDEX TUI: INTENTIO (2026-07-11)

Sigillum ⑤ commissum. VINDEX = app super amalgamata TRIA (officina
+ silva + tessera; exemplar aedificationis saltuarii — plagulae
fontium amalgamatorum CONSULTO absentes, limes amalgamatis = API),
sedes = instrumenta officinae (DECISUS 5). Partes:
(1) **officina/instrumenta/vindex_onerator.{c,h}** — EXTRACTIO
oneratoris (consumptor 4us): systema+capita+demittere(lineae+
indicium)+nectere super superficies PUBLICAS (officina.h+silva.h).
NOTA ARCHITECTURAE: familiae oneratorum DUAE sunt — fontes-latus
(cursor/interpretare/vectis, typi domus) et app-latus (vindex nunc,
REPL M4 mox); extractio app-latus catenam geminorum novam praevenit;
gemini fontes-lateris migrant tactu proximo (dilatio nominata).
(2) **officina/instrumenta/vindex_visum.{c,h}** — CONSPECTUS
(snapshot purum: lineae fontis, positio+acies macronum, tabulata,
variabilia, anulus, puncta, memoria, modus/imperium) + pingere
super tessera.h — NUMQUAM Machinula*/lector (sutura saltuarii;
probationes cellularum sine capite). (3) **vindex.c** (principalia)
— onerator → machinula → indicium coque-scribe-RECLUDE (positio
omnis per LECTOREM, numquam per lineas memoriae — forma-primum
visibiliter); ansa eventuum; auxilia gressuum = ansae vectis ⑤
(radix-mutatur ∧ custos profunditatis). Claves: g gradus / s super
/ i intra / f fini / p perge / v-a-u-m tabula dextra inferior /
q exi / ':' linea imperii latina (:punctum via:linea aut functio,
:dele, :memoria hex, :curre). (4) **officina/vindex.sh** + modus
**-imago <via>:<linea>**: pons memoriae, punctum, pergere, UNA
effigies picta → stdout ut textus (fumus sine terminale — pars
verificationis meae; sessio viva = pars Franis). (5) Ordo publicus
NOVUS machinula_anulum_inspicere (tabula anuli; + vanilla + hospes).
(6) compile_probationes.sh dilatatur (amalgama tesserae + obiectum
visus) pro probatio_officina_vindex_visum (cellulae fixturae).
Vectis ⑥ (DECISUS 10): probationes cellularum virides + fumus
-imago + SESSIO VERA FRANIS (cotidie-agibilis; politura non
obstat). Post ⑥: RELATIO MILLIARII M3 plena + auditus sim-2 §5.

### CHUNK ⑥ — VINDEX TUI: RELATIO (latus meum, 2026-07-11)

**CONSTRUCTUM ET FUMATUM. Probatio cellularum 24/24 PRIMO CURSU;
fumus -imago DUPLEX vivus:** (1) probatio_piscina.c:37 — TUI
plena picta: signa */> linea 37, STIVA, VARIABILIA cum valoribus
VIVIS tabulati pausati per plagulam ("usus unsigned long 0";
"piscina struct Piscina*" cum monstratore regionis vero; p_1..p_N
umbrae honeste sine typo — lacuna benedicta, visibiliter strepitosa:
filtrum = candidatus v0.1, arbitrium Franis); linea positionis cum
acie macronum. (2) piscina_summa_usus (punctum per-functionem):
pausa TRANS-MODULUM, tabula fontis sponte ad lib/piscina.c mutata,
stiva bi-tabulata posita. Suite 10/10; hospes 78/78 (ordo novus
machinula_anulum_inspicere — anulus erat privatus, tabula anuli
consumptor externus primus); amalgama VERIFICATUM; paritas sweep
EXACTA (76/69/0/5).

Partes: vindex_onerator.{c,h} (EXTRACTIO oneratoris app-lateris —
familiae DUAE notatae: fontes-latus exemplaria tenet, migratio
tactu proximo; REPL M4 = consumptor app-lateris secundus),
vindex_visum.{c,h} (conspectus purus + pictura — sutura saltuarii
honorata, probationes cellularum id probant), vindex.c (positio
OMNIS per LECTOREM — numquam lineae memoriae: forma-primum
visibiliter), vindex.sh (amalgamata TRIA; officina.c cum
-Isilva/amalgama — dependentia externa unica documentata),
compile_probationes.sh dilatatum (tessera + visum obiecta stantia).
Inventum notatum: acies positionis "…:37 per CREDO <- …:37" (via
eadem bis) cum instructio pausata argumentum macronis aestimat —
rectum, non vitium (corpus macronis credo.h monstrat); in worklog
ne mirum videatur. Detail: vindex.worklog.md (natus).

**RESTAT (vectis ⑥ pars Franis): SESSIO VIVA cotidie-agibilis**
(`./officina/vindex.sh probationes/probatio_piscina.c -plagulae
piscina,chorda,credo,friatio` in terminale vero; politura non
obstat — asperitates in worklog notandae). Post sessionem +
commissionem: RELATIO MILLIARII M3 plena + auditus praedictionis
sim-2 §5 (numeri organici nunc exsistunt).

### CHUNK ⑥ — SESSIO VIVA FRANIS: VECTIS IMPLETUS (2026-07-11)

**Fran vindicem VIVUM egit — duo inventa vera, ambo eodem die
sanata, tum "working perfectly":** (1) linea positionis iterata
(framea argumenti macronis eadem via:linea — compressio in strato
picturae, forma intacta); (2) **PHANTASMATA VOLUMINIS** (cum
imagine photographica!): printf mundi interpretati in TERMINALE
IPSUM scribebat — volumen physicum quod diff tesserae nescit;
lineae duplicatae accumulatae quoque gressu super lineam
imprimentem. Sanatio: captura fd 1+2 circum exsecutionem VM
(_vm_capere/_vm_solvere, dup2 → officina/build/vindex.stdout;
stderr quoque — relationes halitus eodem via; -imago consulto
sine captura). Tessera ipsa INNOCENS probata (purgare + diff
recte spatia emittunt — solae scripturae externae in tty
phantasmant). Vectis cotidie-agibilis: probationes cellularum
virides + fumus -imago + sessio vera + inventa-sanata-iterum-acta.
**CHUNK ⑥ CLAUSUS. Sex ex sex.**

**NEXT: commissio Franis (sigillum ⑥) → RELATIO MILLIARII M3**
(relectio phase-log TOTA + auditus regulae milliarii; auditus
praedictionis sim-2 §5 cum numeris organicis; parcae omnes cum
dominis; sigillum M3 = commissio + RELATIO).

## M3 — RELATIO MILLIARII (2026-07-11)

**M3 CLAUSUM. Indicium + vindex: DEBUGGER OFFICINAE.** Punctum/
gradus/inspectio in probatione credo vera PER PLAGULAM FORMAE SOLAM,
cum tabulis linearum macro-consciis per originem tokenorum — vectis
spec-v2 §XI ad litteram impletus, et Fran in vindice vivo sessionem
veram egit ("working perfectly" post duo inventa eodem die sanata).

**Vectes, omnes impleti (sex chunks, DUOBUS DIEBUS — on-ramp
2026-07-11 mane usque ad sessionem vivam eodem die sero):**
- **① Congelatio plana**: paritas EXACTA + vim 550→171 ms (3.2x —
  aestimatio 1.3-2x superata: TRIA strata xar simul mortua);
  arbor_formator e TEMPUS evasit (>30s→15.7s); sweep 75→76.
- **② Lineae ubique**: distillator RADICIS (silva_token_radix);
  relationes halitus ubique [via:linea] sedis invocationis; filum
  numquam-exercitum (lineas_praebere semel-cum-NULL) nunc vivum
  omni cursu; pretium +0.7s sweep TOTI.
- **③ Indicium**: probatio circuitus 51/51 (acies macronum acervatae
  more RDI; retro per lineas radicis; variabilia typata; determinismus
  memcmp; magica reiecta; asserta magnitudinum); PACTUM AMBULATIONIS
  fixum BIS (probatio + hospes).
- **④ Pausa/gradus/puncta**: 66/66 primo cursu; puncta exemplar
  congelatum patchant (pretium viae calidae ZEPHYRUM); Q12 mensuratum
  (gradus -O0: vim +11%, sweep +1.6% — ACCEPTUM, net 2.9x).
- **⑤ VECTIS FORMALIS**: probatio_officina_vindex 69/69 — punctum
  lineae CREDO per RETRO, acies macronum in pausa, "usus" per NOMEN
  FONTIS == 0, gradus-super-lineam, punctum trans-modulum + fini,
  BENE codex 0 cum probatio_piscina 60/60 INTERPRETATA intus.
- **⑥ Vindex TUI**: cellulae 24/24 primo cursu; fumus -imago duplex;
  SESSIO VIVA FRANIS (duo inventa vera → sanata → "perfectly").
Portae die sigilli: suite 10/10; hospes 78/78 VERIFICATUM; paritas
sweep 76/69/0 DIFFERUNT/5 tempora (figura stans tribus mensuris).

**Lex contactus corporis, puncta nova (vectes inveniunt quod
validatio non invenit — BIS hoc milliario):** MedullaFunctio.origo
NUMQUAM assignatum ab M1 (VI fracturae primi cursus, causa UNA, sanatio
una linea); machinula_gradus ex pausa FALSUM (sedes resumptionis in
gradum mota, pergere = ansa nuda); accessor via→chorda deerat (vectis
= consumptor primus verus campi); medulla_functio_terminata sine
vocatoribus (custos machinula-privatus); phantasmata voluminis stdout
(inventum Franis cum imagine — captura fd circum VM); linea positionis
iterata (compressio strato picturae); campus 'chorda' in fontibus
amalgamatis VETITUS (renominatio per signa); firmationes latinae
XII-XIII (magnitudo/registrum ut CAMPI, nomen in probatione); porta
excludenda bis clamavit (copiare_ad_tabulam, removere_cum_ultimo);
numerus instructionum suitarum horologium legentium NON invariabilis
(sputnik −2,740 — stdout manet vectis).

**AUDITUS PLENUS (phase-log totum relectum, 2,200 lineae):**
- INTENTIO omnium sex chunkorum praestita aut emendata-cum-ratione
  (emendationes ③: INDEX_CURSUS omissus v0 — consumptor unus per
  sectionem; X-macro → exemplar domus speculi manualis + asserta
  numerica. Emendatio ⑥ post sessionem: compressio positionis —
  stratum picturae, forma intacta).
- XII DECISUS interrogationis omnes honorati (titulus SIGILLATUS
  indicium; per-mundum v0; vindex-solum productores; typus chorda +
  tag; instrumenta-sedes; superficies UX quattuor-extra; sententia
  machinula-privata; UX macronum monstratio-sola; lineae semper;
  sigillum vectis+TUI; paritas+mensura; claves+linea latina).
- Sim-5 C1-C13 contra rem: C1 planae[index] verificatum; C2 stiva
  operandorum congelata; C3 quaestio binaria tempore imprimendi;
  C4 pretium congelationis invisibile (fallback pigrum non tractum);
  C5 pactum fixum bis; C6 radix in MedullaLineae + acies in indicio;
  C7 inscriptio per-functionem (voff globalis mortuus — per-modulum
  possibilis manet); C8 retro per radices trans-modulum; C9 extenta
  dissoluta (veritas allocationis); C10 fread+cast, endian hospitis;
  C11 patching legitimum; C12 coque-scribe-RECLUDE in oneratore;
  C13 cache tabulati summi. NULLA reversio — simulatio integra tenuit.
- Duo folds nominata (fundamenta §VII) INVENTA NON FACTA — auditus
  ipse ea fecit (commentum machinula.h registra; nota anuli worklog).
  Classis auditus: "parva nominata pro transitu" trans-sessionem
  evaporant; folds nominatos IN CHUNK facere, non differre.

**AUDITUS PRAEDICTIONIS SIM-2 §5 (numeri organici M3):** praedictio
"emitte >> nexus > interpretare > origo numeris crudis; origo maxima
vi-per-vocationem in opere macro-gressuum". ACTUALE M3: vocationes
CLI organicae prope NULLAE (emitte 1-2, nexus 1-2, origo 1 — calefactio
ad scopum; interpretare 0). ORDO fere rectus, MAGNITUDO longe infra.
TRES causae (recalibratio methodi): (1) canales PUSH (uncus clangd +
censor) demandam viae-erroris absorbuerunt quae tractiones pull
pepererat (~5 errores ante compilationem capti hoc milliario) —
victoria §XIV, non defectus subsellii; (2) demanda originis REALIS
erat sed ut REUSUS MACHINAE (silva_token_radix intra distillatorem +
indicium — machina instrumenti facta est codex producti), non ut CLI;
(3) M3 = constructio superficiei NOVAE (grep in capitibus amalgamatum
directior quam quaestiones de corpore veteri) — praedictiones usus
per GENUS OPERIS calibrandae (venatio-corporis vs constructio).
Sim-2 §5 CLAUSUM.

**Parcae cum dominis (restitutae ad sigillum):** per-modulum indicium
+ manifestum (tractio: incrementalitas); fusor -indicium (tractio
prima vera); gradus-in-macrum (post monstratio-sola demandam);
nodi typorum C89 pleni + ambulatio membrorum (aera M4; subsumit
hex-dump interpretare); extenta variabilium (opus liveness futurum);
lector mmap (POSIX, ad mensuram); vigiliae/puncta condicionalia
(tractiones vindicis post-v0); tabula effusionis in TUI (cauda
capturae — responsum gdb-TUI); filtrum umbrarum p_N in VARIABILIA
(v0.1, arbitrium Franis); congelatio pigra (fallback si mensura
mordet — non momordit); migratio geminorum fontes-lateris ad
oneratorem communem (tactu proximo cuiusque; app-latus iam unus:
vindex + REPL M4); duritia parium suffixorum lectoris (vilis);
selecta quaestio-CLI (silva-latus, tractio QB = 3); silva-lsp
(post-M3 = NUNC eligibilis, arbitrium Franis); superinstructiones
ex datis census (build/census/ 82 plagulae).

**Correctiones spec-v2 eodem sigillo:** §XI M3 actuales; quaestio
aperta 3 (titulus) SOLUTA = indicium; quaestio 6 (sedes vindicis)
SOLUTA = instrumenta officinae.

**M3 SIGILLATUM = commissio Franis huius RELATIO.** Fistula nunc:
fons → silva → semantica → demissio → conexio → machinula →
INDICIUM → VINDEX. **NEXT: M4 — REPL** (+ cursor #!; vectis spec-v2
§XI: sessio interactiva bibliothecas monorepo agens; vindex_onerator
= consumptor app-lateris alter iam paratus; arcus probatus:
exploratores → simulatio → interrogatio → spec). Roadmap: M4 → M5
aarch64 → v2 iter-temporis.

### ADDENDUM POST SIGILLUM (2026-07-11) — ORDO M4: LAMINA
### EXSECUTIONIS ANTE REPL (colloquium, nondum INTENTIO)

Fran ordinem M4 recte quaesivit: REPL sine iudicio typorum =
"decipula cum prompto" — corpus numquam iudicium egebat (clang
annis pre-validaverat), sed initus INTERACTIVUS = codex invalidus
casus COMMUNIS. Consilium colloquii: **M4a = lamina exsecutionis**
(silva-latus; relatio compatibilitatis, politica severitatis,
diagnosticum ditius, corpus invalidum, modus recuperationis — omnia
nominata ab M0b; est_implicitum + sedes sistere = semina posita) →
**M4b = REPL** (thema unum: milliarium interactivum; exemplar
M1a/M1b). Vectis M4a proponendus more domus: differentialis
ACCIPE/REICE contra clang (praecedens haruspicis/auspicis extensum
a "typos eosdem computamus" ad "iudicia eadem facimus"); corpus
verum 100% acceptum; corpus invalidum syntheticum cum positionibus
diagnosticorum fixis. Consumptores TRES parati: REPL + silva-lsp
(lamina diagnostica = polus longus substitutionis clangd, colloquium
scopi eodem die) + honestas codicis recentis. TITULUS laminae =
caerimonia Franis ad interrogationem M4a (cave: iudicium ~ indicium
confusabile; candidatus primus: examen). Substrata communia M4b+lsp
notata (mundus vivus incrementalis; vindex_onerator = onerator).
compile_flags.txt sanatum eodem die (radices officinae aberant —
strepitus instrumentorum tota sessione explicatus). Sigillum
ordinis = INTENTIO M4 (sessio proxima; arcus probatus).

### ADDENDUM (2026-07-11) — ORDO M4 DECISUS: M4a/M4b

Fran consilium benedixit: **M4a = lamina exsecutionis → M4b = REPL**
(colloquium supra promotum ad decisum; spec-v2 §XI emendatum cum
ratione plena). Processus consilii M4a = arcus probatus SESSIONE
RECENTI (integritas arcus M3 ex gradibus non fractis venit):
exploratores IV (taxonomia constrictionum C89 + quid semantica iam
decidere possit; CAECITATES annotatoris — ubi codex invalidus
annotationes plausibiles tacite accipit, sedes ipsae iudicii;
machinamentum diagnosticorum + postura recuperationis; vectis
differentialis — CALIBRATIO clang ut oraculi: -std=c89
-pedantic-errors, declarationes implicitae LEGALES C89, taxonomia
severitatis triplex violatio/licitum-sed-suspectum/lint-domus) →
simulatio-6 (classes contra corpus + fixturam fractam; exspectata:
iudicium in arboribus ambiguis/canonicis-relativis, synthesis
corporis invalidi) → interrogatio (politica severitatis, ambitus v0,
profunditas recuperationis, forma diagnostica, censura-vs-iudicium,
LIBRI silva-latere per praecedens M0, TITULUS — examen candidatus)
→ spec cum vectibus. compile_flags.txt radices officinae accepit
(strepitus clangd instrumentorum sanatus — pretium minimum, Tier 0
colloquii lsp). Sessio haec: documentatio solum; on-ramp M4a =
sessio proxima, re-entry per hunc addendum + spec-v2 §XI.

## M4a ON-RAMP — GRADUS I: EXPLORATORES FUNDANTES (2026-07-11)

Quattuor exploratores paralleli (taxonomia constrictionum / caecitates
annotatoris / diagnostica+recuperatio / calibratio oraculi) →
synthesis in **project-specs/officina-m4a-fundamenta.md** (13 facta
portantia, inventarium superficiei, 13 quaestiones ad interrogationem,
6 correctiones). CORRECTIO PORTANTISSIMA (tres exploratores
independenter): "semantica iudicium NULLUM habet" FALSUM est — ~44
sedes diagnosticorum, ~40 nuntii iam flagrant; M4a = signum exsistens
PERFICERE (severitas, positiones, politica, relatio compatibilitatis,
corpus invalidum), non creare. Inventa maiora: `_ad_finem_annotare`
(semantica c:3338, 5 sedes vocationis) = SEDES UNA pro familia tota
finis-contextus, quae hodie tacite cadit ET conversus FALSOS fabricat
(int*→int** observatum — sanatio partim SUBTRACTIVA); recuperatio
HEREDITATUR (parser numquam fallit, venenum sine cascata); canonicum
furcae = lectio EXPRESSIONIS (iudicium durum solum in arboribus
solutis; lexicon ante iudicium); oraculum clang-16 in AMBAS partes
calibrandum (chorda operans probata in fundamentis; initiatores
designati PERFLUUNT -pedantic-errors; pinnae per (linea,
warning-group) non columnas; versio semper scribenda); vectis
secundarius corpori nativus = sistere semantica-diagnosticata → 0.
Experimenta vera: explorator II XVI fixturas invalidas per effusorem
proprium egit; explorator IV POC pinnarum operans construxit.
SEQUENS: simulatio-6 (gradus II arcus).

## M4a ON-RAMP — GRADUS II: SIMULATIO-6 (2026-07-11)

**project-specs/officina-simulatio-6.md** — ~2.5 horae simulatae,
quattuor chunki (A diagnosticum v2 → B relatio compatibilitatis →
C sedes → D effusor + vectis differentialis), C1-C11, **NULLA
reversio**. Probationes codicis veri tres: corpus sedis
(c:3338-3364 — commentum ipsius "Compatibilitas profunda = lint"!),
residuum 245 OMNE classificatum (silva phase-log:6345), demissio
conversum absentem = nulla conversio (demissio.c:291-296).
Inventa maiora: cauda tacita sedis assignationem aggregatam LEGALEM
continet (C4 — reiectio integra vectem 100% frangeret; iudicium
trifidum necessarium); compatibilitas membrorum structurarum in v0
DISSOLVITUR (C2 — nominalis per declarans intra TU unum); probatio
regressionis sanationis subtractivae IAM EXSTAT (C5 — fusor circuli
byte-idem); severitas non semper sedi-intrinseca (C1 — classis
LEXICON_DEEST); vectis acceptationis = zephyrum-VIOLATIO non
zephyrum-diagnostica (C9 — residuum 245 iam classificatum in tabula
worklog M0b). Quaestio interrogationis 8 DISSOLUTA; quaestio nova:
caerimonia vocabularii laminae (locus? iudicium? nomina graduum
severitatis?). SEQUENS: interrogatio (gradus III arcus).

## M4a ON-RAMP — GRADUS III+IV: INTERROGATIO + SPEC (2026-07-11)
## — ARCUS COMPLETUS, TITULUS SIGILLATUS: **EXAMEN**

Interrogatio XV quaestionum (omnes commendationes acceptae) →
**project-specs/officina-m4a-interrogatio.md** (crudum) +
**project-specs/officina-m4a-spec.md** (spec cum vectibus).
DECISUS maiores: TITULUS **examen** (iudicium reiectum — confusio
cum indicio); linea violationis = **C89-STANDARD-STRICTA** (K&R +
vocationes implicitae in gradum domesticum); gradus severitatis =
**violatio / suspectum / domesticum** (suspectum continuat usum
censoris); lvalue = **locus** (locus mutabilis); diagnosticum v2 =
{severitas, codex, positio, socius} (extenta ad tractionem lsp);
ambitus v0 = nucleus simulatus; postura **SEMPER-ACTIVA** (praecedens
linearum M3); ambigui = **nota provisionalis**; chorda oraculi
SIGILLATA + percursus fugarum ante benedictionem; vectis secundarius
= mensura scripta; corpus invalidum silva/probationes/fixa/examinis/
cum notis EXSPECTA; porta stans = columna verdicti in percursu;
effusor = exemplar censoris (silva/examen.sh, -machina TSV, lexicon
ISO ordinarius / -posix / -nudum). Quattuor chunki A-D in spec,
quisque cum vecte suo; vectis M4a = differentialis (corpus verum
100% ACCIPE + corpus invalidum REICE ad pinnas). LIBRI silva-latere
per praecedens M0 — INTENTIO chunki A in silva/phase-log.md
incipiet. SEQUENS: commissio Franis horum quattuor documentorum =
sigillum on-rampi; deinde chunk A.

ADDENDUM EIUSDEM DIEI (synthesis lacunarum, Fran petente): ambitus
v0 CRESCIT duabus sedibus (redeclaratio typo-compatibilis + compat
finium monstratorum ad sedes operatorum — ambae consumptores
relationis chunki B, ~5 sedes; operatores tollunt inconsistentiam
vectis differentialis: clang eas REICIT). Vectis D conditionem 5
accipit: classes dilatae = ordines EXCLUSIO in vecte (praecedens
tabulae stdout) — nulla caecitas tacita. NATUM:
**project-specs/c89-lacunae.md** — tabularium stans integritatis C89
totius fistulae (lexer/pp, iudicium, demissio, machinula/libc,
trans-TU; PARCATUM/AUDIENDUM/MORTUUM cum fontibus et tractionibus;
regula: renovatur cum parca aperitur/clauditur; NON index operum —
ordines per tractionem graduantur).

## 2026-07-11 — M4a EXAMEN CLAUSUM — pointer entry

Narrativa in silva/phase-log.md (LIBRI silva-latere per praecedens
M0): quattuor chunki UNO DIE (A diagnosticum v2 → B relatio
compatibilitatis → C sedes → D effusor + vectis). VECTIS TENET:
corpus invalidum XIV/XIV REICE ad pinnas + oraculum consentiens;
fugae 0/12; corpus verum 743/782 ACCIPE + 39 exclusiones pinnatae
(classes lexici, diff = porta stans); cursor figura stans EXACTE
(sedes in codice valido invisibiles, per exsecutionem). INVENTUM
CORONAE: divergentia differentialis prima die primo — classis
aciei-qualium in relatione nostra (118→3). Instrumenta nova:
./silva/examen.sh (effusor iudicii), ./silva/examen_vectis.sh
(vectis), columna verdicti + censum codicum in percursu. Roadmap:
M4b REPL → M5 aarch64 → v2 iter-temporis.

### ADDENDUM (2026-07-11) — ORDO M4b: on-ramp nominatus (ante compactionem)

M4b = REPL (+ cursor #!). Vectis (spec-v2 §XI): sessio interactiva
bibliothecas monorepo agens. Hereditates paratae: iudicium ante
demissionem (examen vivum — REICE ante demissionem = gratis);
vindex_onerator = onerator app-lateris; machinula_currere IAM
iterabile (status purgatur, GLOBALIA PERSISTUNT — designatum M2);
mundus conexionis cachetur (cursor). ON-RAMP = arcus probatus,
SESSIONE RECENTI, exploratores IV nominati:
1. **Modus initus incrementalis**: quid silva pro fragmentis
   praebet (VISIO: "snippets parse with API-injected context" —
   canalis oraculi/typedef); parsura lineae unius; quid est
   "turnus" (declaratio vs expressio vs sententia).
2. **Mundus vivus**: TU novum in mundum conexum addere (conexio
   post-nexum?); machinula trans aestimationes (globalia persistunt
   — probatum?); redefinitio functionis inter turnos (tabulae
   congelatae! planae[] parallela — quid mutatur?).
3. **Reconciliatio symbolorum**: implicita→realis inter turnos
   (fundamenta M4a fact 6); redeclaratio inter turnos; scopus
   sessionis (quid vivit ubi).
4. **Superficies producti**: ansa lecti (tessera? nudum stdin?);
   impressio valorum (praecedens interpretare + recusatio
   aggregatorum); #! cursor; historia/erratum-recuperatio UX.
Deinde simulatio-7 → interrogatio → spec. Re-entry: hic addendum +
spec-v2 §XI + silva/phase-log.md M4a RELATIO MILLIARII.

## M4b ON-RAMP — GRADUS I: EXPLORATORES (2026-07-11)

Quattuor exploratores paralleli per ADDENDUM ORDO M4b (modus initus
incrementalis / mundus vivus / reconciliatio symbolorum / superficies
producti), OMNES cum experimentis veris (probae compilatae contra
amalgamata extra repositorium; fragmenta nuda per examen acta;
gubernator bi-turni contra silva.c). Synthesis in
**project-specs/officina-m4b-fundamenta.md** (17 facta portantia,
inventarium superficiei, 17 quaestiones ad interrogationem, 8
correctiones).

CORRECTIO PORTANTISSIMA (exploratores I et III independenter): ianua
fragmentorum IAM APERTA — grammatica elementa liberalis (sententiae/
declarationes/definitiones in summo gradu, c89.stml:156-171), et
canalis SYSTEMATIS reconciliationem trans-turnos IAM praestat
(experimentum: turnus 2 functionem structuramque turni 1 adhibens,
turno 1 ut systema → diagnostica 0, symbolum visibile ex_systemate).
Quod deest = FISTULATIO (limes systematis unius parsurae; arbores
priores vivae tenendae — onerator arenam silvae per TU delet;
praeseminatio oraculi typedef situs-0), non facultas. recanonicare
NON est vehiculum trans-turnos (intra-parsuram solum).

PROBLEMA CENTRALE NOMINATUM (explorator II): mundus crescens et
mundus statum servans PUGNANT — conexio sigillata post nexum
(conexio.c:159,258,401) + regio basi fixa coexistentiam negans
(proba-verificatum, regio.c:80-91) + nectere imagines initiales
semper recopians (conexio.c:304-313) → turnus symbolum addens
continuitatem globalium/acervi perdit. Quaestio designi PRIMA M4b;
nullum documentum prius eam nominat.

Inventa maiora cetera: redefinitio SINE symbolis novis = permutatio
loculi (descriptor→index→planae parallelae; vocationes numquam corpus
figunt — architectura congelata redefinitioni AMICA); persistentia
machinulae (globalia/acervus/ansae trans currere) proba-verificata
SED sine probatione regressionis — scribere-N/legere-N+1 in vectem
M4b; exemplar cursoris NON transfertur (furca!); linea #! active
delenda (directiva ignota = nodus erroris syntaxis → REICE; sanatio
verificata: prima linea spatiis oblita, \n servato — positiones
exactae manent); tessera editorem linearum NON habet et TTY requirit
(fgets = via v0 + via #!); interpretare = praecedens impressionis
PARTIALE (scalaria soluta, memoria informis, aggregata recusata);
sutura tags mordet SOLUM redefinitionem-cum-corpore + valorem
transeuntem (TU crescens eam vitat, parsura-per-turnum eam heres).

SEQUENS: simulatio-7 (gradus II arcus).

## M4b ON-RAMP — GRADUS II: SIMULATIO-7 (2026-07-11)

**project-specs/officina-simulatio-7.md** — ~2¾ horae simulatae,
quattuor chunki (A sessio + documentum + iudicium → B vita mundi +
replicatio → C captura + umbra → D superficies + transcriptum),
C1-C12, **NULLA reversio designi replicationis**. Probationes codicis
veri: _aed_printf stdout fixum (machinula.c:888) SED ansae[1] iam
sedes stdout (:128-130) — sutura capturae = LINEA UNA; tabula
aedilium = ordines nomen→functio (:1546); MachinulaExitus.codex =
"valor redditus" (machinula.h:53) — impressio hospitis-lateris cum
typo semanticae; machinula_creare piscinam vocantis accipit (:61).

CONFIRMATUM CAPITALE: simplificatio semper-reparsare TENET — opus
silva-latere v0 collabitur ad probam `;` (C1) + transformationem
involucri et mappam positionum (C3) + filtrationem intervalli (C2);
NULLA fistulatio systematis, NULLUM oraculum trans-turnos, NULLA
sutura tags. Determinismus TER ut argumentum correctitudinis (via
celeris ≡ replicatio; recuperatio per reaedificationem veteris;
comparatio historiae mutatae) — paries portans designi.

INVENTA: acceptatio ≠ ostensio (C2 — redefinitio violat in linea
turni VETERIS; verdictum = documentum totum, ostensio = intervallum
novum + socius); textus duplex (C3 — documentum ostensionis vs
demissum, iudicare INVOLUTUM = legalitas contextus sententiarum
GRATIS); dialectus servandi (C4 — exportatio C89 stricta cum
principale synthetico = clang compilat!); ordo transactionis (C8 —
iudica ANTE demolitionem; divergentia replicationis = reaedificatio
duplex, rara); mundus sordidus post haltum viae celeris (C9 —
vexillum + reaedificatio pigra). REVERSIO UNA (gradus, non designum):
umbra v0 = GRADUS I recusatio-per-nomen (C11 — pretium verum =
semantica FILE* super quadris, non interceptio); sutura navigat, umbra
= tractio v1 nominata. Regula scriptorum #!: principale si adest,
alioquin ordo sententiarum summi gradus = SCRIPTA C cum codice summi
gradus (productum novum, C12). Lista verificandorum V1-V5 in
documento. SEQUENS: interrogatio (gradus III arcus).

## M4b ON-RAMP — GRADUS III+IV: INTERROGATIO + SPEC (2026-07-11)
## — ARCUS COMPLETUS, NOMINA SIGILLATA: **SESSIO + COLLOQUIUM**

Interrogatio XV quaestionum (omnes commendationes acceptae) →
**project-specs/officina-m4b-interrogatio.md** (crudum) +
**project-specs/officina-m4b-spec.md** (spec cum vectibus).
DECISUS maiores: machina = **sessio** (bibliotheca sine UI,
instrumenta/), binarium = **colloquium** (superficies linearis ET
cursor #! — modus scripti: recusationes DESUNT, iudicium ADEST);
vestigia = **acta** (Acta Diurna); praefixum involucri =
**turnus_N** (+ probatio collisionis); umbra RESERVATA non aedificata
(tractio prima post-v0). Politica: reparatio+echo; echo
declarationis `nomen : typus`; impressor v0 = scalaria + praevisus
char* (chorda = sequela nominata); notitia quieta historiae mutatae;
SEMPER-REAEDIFICARE v0 (via celeris = optimizatio prima nominata);
initus -plagulae; recusationes sessionis = scripturae + tempus/
fortuna + stdin (omnes tres); `:serva` liberalis + `-strictum`
(exportatio C89 stricta cum principale synthetico — clang compilat);
regula scripti = principale-si-adest alioquin ordo sententiarum;
historia = documentum ipsum. VECTIS M4b = transcripta aurea (per API
machinae, byte-comparata, cum scenariis redefinitionis/recusationum/
circuli serva-aperi) + scriptum #! agens ≥2 bibliothecas + probatio
regressionis persistentiae globalium. Quattuor chunki A-D in spec
(A nucleus sine mundo → B vita mundi + replicatio + captura → C
impressor + superficies → D via #! + sigillum), quisque cum vecte;
lista V1-V5 chunkis assignata. Exploratio codicis pro spec-v2 IAM
FACTA (fundamenta + probae sim-7 = ipsa exploratio). SEQUENS:
commissio Franis horum documentorum = sigillum on-rampi; deinde
chunk A, sessione recenti aut hac.

## M4b CHUNK A — INTENTIO (2026-07-11): sessio nucleus (sine mundo)

**Vectis A: probatio_officina_sessio — classificatio, reparatio-echo,
circuitus positionum (iudicata→ostensa), scenaria verdicti documenti
totius (incl. redefinitio-reicit-ad-lineam-veterem); sine machinula.**

Aedificanda: officina/instrumenta/sessio.{h,c} (praecedens
vindex_onerator: amalgamata SOLA) + probatio. Fluxus turni: parsura
CLASSIFICATIONIS (documentum + initus NUDUS — grammatica liberalis;
reparatio `;` C1 hic) → transformatio involucri (sententiae/
expressiones → `vacuum turnus_N(vacuum){…}`, tabula offset linearum
per turnum) → parsura IUDICII (textus involutus, receptum examinis:
bis-analysis) → verdictum documenti totius (violatio non-provisionalis
UBIVIS reicit; ostensio = intervallum novum + extra_turnum notae C2)
→ appende.

V1 RESOLUTUM: frange/perge extra ansam NON probantur in semantica
(54 codices, nullus ansae) — iudicium involutum tacet; demissio
possidet honestatem deorsum; ordo novus in c89-lacunae.md.

DECISIONES SPEC-TEMPORIS (Fran vetare potest):
① **Turnus = elementum UNUM** (aut directiva una); initus
multi-elementorum reicitur cum monitu "involve { }" — fuga honesta
pro glutinatis (corpus compositum = sententia una, localia licita).
Mixta decl+sententia semantica ambigua (localis vs globalis) —
regula simplex docibilis.
② **Religatio = substitutio turni IN LOCO** (non appensio): turnus
declarans/definiens nomen UNUM quod turnus prior unicus declaravit →
textus turni prioris substituitur (ordo declarationis-ante-usum
servatur; definitio mota ad finem vocationes priores implicitas
faceret). Nomina multa aut nulla congruentia → appensio simplex,
iudex loquitur. `int x=5;` → `int x=6;` = substitutio (semantica
documenti: religatio = historia initii mutata). Directivae numquam
substituuntur.
③ Genus quintum **DIRECTIVA** (initus incipiens `#`): sine
involucro, sine reparatione, verbatim — #include/#define inter
turnos naturales per canalem praebendarum.

## M4b CHUNK A — RELATIO (2026-07-11): sessio nucleus VIRIDIS

**VECTIS A TENET: probatio_officina_sessio 85 assertiones, PRIMO
TRANSITU viridis** (dentes probati: fractura consulta → FRACTAE →
reversio → viridis). Suita officinae plena 11/11 (sessio.o in omnes
nexus); censor PURUS ×3; examen_vectis -corpus TENET (exclusiones
40 — sessio.c classis lexici eadem ac vindex_onerator: ambulatio
dirent, POSIX Wave-3).

Praestita: **officina/instrumenta/sessio.{h,c}** (~1100 lineae; API
opaca sine typis silvae in capite — quattuor consumptores nominati) +
probatio + ordo in compile_probationes.sh (2c). Fluxus turni totus:
directiva (`#`) → classificatio (parsura ostensi liberalis, receptum
examinis bis-analysis) → reparatio `;` C1 (tentamen secundum, echo
per r.reparatum/r.textus) → regula elementi UNIUS (fons_princeps +
intervallum novum; fuga corporis compositi) → religatio in loco
(titulus declaratus unicus congruens → substitutio; probatio:
`integer y=5;`→`integer y=6;` substituit, documentum "y = 5" NON
continet) → involucrum `void turnus_N(void)` (collisione vitata) →
iudicium textus involuti documenti TOTIUS → acceptatio ≠ ostensio C2
(scenarium redefinitionis: arity-violatio ad lineam turni VETERIS,
extra_turnum + turnus_vetus recte; documentum revolutum; religatio
compatibilis postea ACCIPITUR) → positiones iudicatae→ostensae per
tabulam offset (linea III exacta in turno tri-lineari). Macro trans
turnos (#define → usus) et #include per praebenda VIVUNT.

INVENTA: ① **decipula credo claudere-tum-interrogare** — claudere
statum REFICIT; interrogare post = semper VERUM; suita quae fallere
non potest; capta SOLUM per probationem dentium (fractura consulta).
Ordo canonicus in lib/credo.worklog.md. ② V1: frange/perge extra
ansam NON probantur (ordo novus c89-lacunae §II). ③ sessio.c in
exclusiones examinis (40; classis onerator eadem — dirent).
④ `x = x+1;` classificatur EXPRESSIO (sententia-expressionis) —
assignationes valorem imprimet chunk C (norma consolis JS; nota UX).

Parcae chunki: echo typi (`x : s32`) postulat impressorem nominum
typorum — chunk C (impressor valorum eum quoque vult); optimizatio
parsurarum (2-4 per oblationem, ms-scala, mensura ante);
arena-per-oblationem iam disciplinata (piscina effimera destructa),
relata in piscina sessionis crescunt — chunk B generationes plenas.

Instrumenta debrief: adhibita nexus/emitte (navigatio API amalgami
~8 vices), examen -posix (auto-iudicium; classis lexici agnita),
censor (×3 PURUS), grep silva.h (accessores). Fructus: emitte in
machinula_currere signaturam; percursus generum silva.h. Asperitas:
NULLA nova — subsellium suffecit. Desideratum: impressor nominum
typorum semanticae publicus (chunk C eum construet — tractio jam
secunda post lsp-visionem).

SEQUENS: chunk B (vita mundi + replicatio + captura). Commissio
Franis = sigillum chunki A.

## M4b CHUNK B — INTENTIO (2026-07-11): vita mundi + replicatio + captura

**Vectis B: probatio multi-turnorum per API machinae (aedifica/
replica/reice/reaedifica-veterem C8) + PROBATIO REGRESSIONIS
PERSISTENTIAE (scriptio-N/lectio-N+1 globalis + acervi — lacuna
mundi-exploratoris) + captura effusionis per turnum + recusationes +
historia mutata. Suita plena viridis; amalgama VERIFICATA; cursor
paritas stans (machinula tacta!).**

Aedificanda: ① machinula — printf→ansae[1] (correctio semantica
LINEA UNA, sutura capturae; V4 percursus stdout fixorum),
machinula_ansam_ponere + machinula_recusationes_ponere (ordines novi
+ hospes), custodes recusationum (scripturae plagularum [fopen non-r,
remove...], tempus/fortuna, initus stdin) → halitus VITIUM honestus
"recusatus in sessione". ② sessio — cfg.plagulae (bibliotecae
demissae SEMEL in piscinam perennem, receptum oneratoris);
generationes (piscina officinae generationis + regio + conexio +
machinula, demolitio ordine RIGIDO: ansae>2 claudere → regio_destruere
→ piscina); replicatio = turni involuti ordine per machinula_currere
in machinula UNA (persistentia globalium trans currere = ipsa
probatio); captura per turnum (tmpfile in ansae[1]/[2], relectum in
acta); comparatio actorum → historia mutata (notitia quieta);
C8 = iudica ante demolitionem, halitus replicationis in turno vetere
→ reiectio + reaedificatio veteris.

DECISIO SPEC-TEMPORIS ④: initiator globalis NON-constans (`Piscina*
p = piscina_generare_dynamicum(…)`) reicitur ad limen sessionis cum
nuntio claro "initiator non constans — divide declarationem et
assignationem" (constans_aestimare M1a; demissio sisteret cryptice
alioquin; scissio automatica = parca nominata, tractio ergonomiae).
Probatio chunki A (#include) emendanda: `Piscina* p = NIHIL;`
(constans nulla — licita).

V2 (arenae) et V4 (stdout percursus) resolvendae in opere.

## M4b CHUNK B — RELATIO (2026-07-11): vita mundi + replicatio VIRIDIS

**VECTIS B TENET: probatio 129 assertiones (A 85 + B 44) viridis;
suita plena 11/11; amalgama VERIFICATA ×2 (hospes 78/78); censor
PURUS ×5; CURSOR PARITAS STANS: 76 praeteritae / 0 mali / 69 eaedem
/ 0 DIFFERUNT (correctio printf in corpore invisibilis - sicut
decet).** PROBATIO REGRESSIONIS PERSISTENTIAE VIVIT (B1: g=7 →
g=g+35 → printf "42\n" trans tres currere in machinula una — lacuna
exploratoris mundi clausa).

Machinula (fontes + amalgama + hospes): genus halitus
**MACHINULA_RECUSATIO** (politica, non defectus) + vexilla
RECUSARE_{SCRIPTURAS,TEMPUS,INITUM}; ordines novi
machinula_ansam_ponere (sutura capturae — _ansam_solvere locelli
0/1/2 redirectiones) / machinula_recusationes_ponere /
machinula_ansas_claudere (hygiene C6); printf → ansae[1] (correctio
semantica); custodes VIII (fopen-scribens, remove, rename, mkdir,
unlink, time, clock, gettimeofday, fgets/fread-stdin); tabulae
generum halitus extentae (latens: PAUSA iam ultra tabulas
interpretare/cursor legisset!).

Sessio: bibliothecae demissae SEMEL (piscina perennis; receptum
oneratoris) + generatio per turnum (demoliri ordine rigido:
ansas_claudere → regio_destruere → piscina) + replicatio cum captura
per turnum (tmpfile in ansae[1]/[2]) + acta conditae + historia
mutata (B4: redefinitio f → "turnus 1 mutatus" recte) + C8 (B5:
vocatio implicita iudicium transit, DECIPULA in replicatione →
reiectio + restitutio mundi ex documento — determinismus) + custos
initiatoris globalis (B6; vide infra) + exit non fatale (B2: currere
per turnum halitum reficit — timor veneni documenti DISSOLUTUS).

**INVENTUM CAPITALE (B7, worklog sessio.worklog.md): lexicon
contextus = CANALIS MACRORUM SOLUM.** Typedefs systematis per
systema_parsura + oraculum fluunt, NON per lexicon. Latina ut
lexicon separatum custodem LATINA_H definivit → inclusio vera
piscinae.c tacuit → typedefs latinae (memoriae_index!) evanuerunt →
Piscina incompleta → SISTERE "forma localis ignota" in
piscina_generare_dynamicum+0. Venatio: interpretare = differentiale
noti-boni; bisectiones confusae (turni latini lexicon egent);
instrumentum discriminans = effusio diagnosticorum in
_bibliothecam_demittere (68 → 0). SANATIO: latina.h in TEXTUM
SYSTEMATIS concatenata (exemplar ISO+POSIX; ordo portans — size_t
ante memoriae_index). Lex contactus corporis, punctum novum.

INVENTA CETERA: ① demissio initiatorem globalem non-constantem NON
reicit — TACITE zephyrat (experimentum B6) → custos ad limen
sessionis (vocatio aut lectio variabilis in initiatore → reiectio
cum nuntio "divide declarationem et assignationem"; licent: &x,
magnitudo, congeries — clementia maiorum nominata pro &a[i]).
② cfg crescens: probationes veteres structuram novam sine memset →
plagulae_numerus purgamentum → ruina (disciplina zephyri-initus).
③ piscina.c POSIX est (mmap) — sessiones bibliothecas agentes
cum_posix volunt. ④ probationes/fixa/roundtrip/latina.h = fossile
ante-M0b (#define FILE FILUM inversum!) — innocuum (praebenda
identica vincit), notatum.

Instrumenta debrief: adhibita interpretare (differentiale
noti-boni — VENATIONEM DECIDIT), cursor (paritas), censor, grep/
emitte (~10), amalgamare ×2, recordator volatus (stiva halitus =
sedes sistere exacta). Fructus: interpretare + effusio
diagnosticorum = via ad radicem; volatus stiva
"piscina_generare_dynamicum+0" venationem angustavit. Asperitates:
bisectio lexici confusa per dialectum turnorum (dependentia
circularis probationum); relatio volatus in stderr probationum
strepitosa (capienda? — nota UX chunk C). Desideratum: effusor
"quid in hoc modulo sistere?" (fusor -causa per modulum unum —
prope exsistit).

SEQUENS: chunk C (impressor + superficies colloquii). Commissio
Franis = sigillum chunki B.

## M4b CHUNK C — INTENTIO (2026-07-11): impressor + superficies

**Vectis C: suita transcriptorum aureorum v1 (initus scriptus per
API machinae, effusio formata byte-comparata: echo reparationis,
echo declarationis, valor:typus, nuntii recusationum, notitia
historiae mutatae).**

Aedificanda: ① redditor typorum (TypusC89 → textus latinus C-stili:
integer, character*, insignatus longus…; aggregata → recusatio
impressionis nominata); ② turni expressionis involucrum TYPATUM
(classificatio typum dat → involucrum `<typus> turnus_N(void) {
return <expr>; }` → codex fert valorem; V3: f64 per codex ut figura
bitorum verificanda); ③ impressor hospitis-lateris (signati %ld,
insignati %lu, fluitantia %g, monstratores 0x… + praevisus char*
limitatus ex memoria regionis — fines verificandi); ④ echo
declarationis `nomen : typus` (symbolum → typus → redditor); ⑤
**sessio_relatum_formare** (formator transcripti in machina — sine
UI, probabilis byte-exacte); ⑥ **colloquium** (instrumenta/
principalia + colloquium.sh): ansa fgets + continuatio librarum +
imperia `:monstra`/`:effusio k`/`:exi` (aperi/serva = chunk D).
Aggregata expressionum: involucrum void manet, valor non impressus
(nota honesta). Typus ostensus = structuralis latine (s32 exempli
interrogationis = illustrativum; typedef-nomina non servantur in
typis structuralibus semanticae — nota).

## M4b CHUNK C — RELATIO (2026-07-11): impressor + superficies VIRIDIS

**VECTIS C TENET: transcripta formata byte-comparata (147
assertiones totales; suita plena 11/11; censor PURUS ×4; colloquium.c
examen ACCIPE purum — sine exclusione).** Sessio viva probata:
`x : integer` (echo declarationis) / `… x * 8;` + `40 : integer`
(reparatio + valor) / **`2.5 : duplex` (V3 VIVUM: f64 per codex ut
figura bitorum — reinterpretatio hospitis)** / `0x… "ave maria" :
constans character*` (praevisus ex memoria regionis per
regio_continet) / `[halitus RECUSATIO] … (turnus 8)` / religatio in
:monstra visibilis.

Praestita: ① redditor typorum (TypusC89 → latine C-stili;
primitiva + monstratores + quales + tags + enumerationes; acies/
functio/aggregata nuda = irreddibilia → impressio tacet, recusatio
nominata); ② involucrum TYPATUM expressionum (`<typus> turnus_N
(void) { return\n<textus> }` — `return` linea propria, mappa
linearum pura; typus_textus in recordis pro reaedificationibus); ③
impressor hospitis (signati %lld / insignati %llu / f32-f64 per
uniones figurarum / monstratores 0x + praevisus char* limitatus
LXIV octetis, fines per regio_continet, fuga non-imprimibilium); ④
**sessio_relatum_formare** (formator transcripti IN MACHINA — sine
UI, byte-probabilis; echo/effusio/valor/exitus/historia/diagnostica/
halitus); ⑤ **colloquium** (instrumenta/principalia + colloquium.sh,
familia fontes-lateris): ansa fgets cocta (fistulis operatur!),
continuatio librarum, :monstra/:effusio/:exi.

INVENTA: ① nexus symbolorum sedes USUS solas notat — declaratores
absunt → echo declarationis per PARSURAM-PROBAM (usus syntheticus
`nomen;` appensus, typus_expressionis in eo; parsura extra per
declarationem, ms) — eadem via definitio→"functio" unificatur; ②
radix elementa LEXICI quoque continet — "ultimum elementum" sine
filtro fons_princeps CONDITIONALIS lexici erat (filtrum iam tertium
locum postulavit — exemplar); ③ printf("salve!\n") == VII non VI —
probatio errabat, machina recta (numeratio!); ④ nota v0: religatio
typum turnorum veterum expressionis NON retypat (involucrum vetus
typum vetustum servat; conversio redditus legalis — cosmetica,
parca).

Instrumenta debrief: adhibita colloquium ipsum (effusio viva =
instrumentum diagnosis — od -c byte-exactum), grep/sed silva.h
(~8), censor, examen (colloquium purum). Fructus: colloquium-fistula
= ansa diagnosis rapidissima (typare-videre secundis). Asperitates:
NULLA nova. Desideratum: nullum — subsellium + superficies nova
suffecerunt.

SEQUENS: chunk D (via #! + :serva/:aperi + SIGILLUM M4b). Commissio
Franis = sigillum chunki C.

## M4b CHUNK D — INTENTIO (2026-07-11): via #! + emissores + SIGILLUM

**Vectis D = VECTIS M4b (spec §V): transcripta aurea (incl. stdin
recusatio + circulus serva/aperi + -strictum sub vexillis domus
compilat) + scriptum #! agens ≥2 bibliothecas monorepo cum
scripturis VERIS (recusationes DESUNT) + probatio persistentiae
(vivit ex B) + suitae omnes virides + portae amalgamatis.**

Aedificanda: ① **sessio_scriptum_offerre** (findere scriptum in
turnos: linea #! spatiis oblita [\n servato]; parsura principis →
extensiones elementorum per octetos fons-principis; lineae
directivarum per scannerum textus [extra extensiones elementorum —
directivae INTRA elementa cum eis vehuntur]; oblatio seriatim; primus
REICE sistit). NOTA v0: commenta inter turnos in findendo pereunt
(circulus serva/aperi textum codicis servat, trivia non — parca
nominata). ② **sessio_functionem_currere** (principale post scriptum
— C12: principale-si-adest; flumina directa sine captura; tractio
vindex-eval futura). ③ **sessio_documentum_strictum** (involutum +
`#include "latina.h"` praepositum + principale syntheticum vocans
turnos ordine — NISI usor principale definivit). ④ colloquium:
modus batch (argv = via scripti; recusationes desunt; effusio sola
imprimitur, non echines; exitus = codex principalis) + imperia
:serva [-strictum] <via> / :aperi <via>. ⑤ probatio D: scriptum
fixum (piscina + chorda + scriptura vera), circulus, strictum-clang,
stdin-recusatio.

## 2026-07-11 — M4b SESSIO+COLLOQUIUM: RELATIO MILLIARII (auditus + sigillum)

**QUATTUOR CHUNKI UNO DIE (on-ramp eodem die praecedente). VECTIS
M4b INTEGER TENET:**
① transcripta aurea: probatio_officina_sessio **178 assertiones**
(scenaria nominata OMNIA: genera turnorum quinque; echo reparationis
"… x + 2;"; turnus REIECTUS documento absens; redefinitio-reicit-ad-
lineam-veterem [extra_turnum+turnus_vetus]; redefinitio cum notitia
"turnus 1: effusio mutata"; familiae recusationum TRES [scripturae/
tempus/stdin]; circulus serva/aperi [documenta byte-aequalia +
sessio pergit: x; → 10]; exportatio -strictum sub vexillis domus
COMPILAT [system clang == 0]);
② scriptum #! bibliothecas II agens (piscina + chorda) cum
scripturis VERIS (plagula scripta et relecta), exitus 0 — et per
machinam (D2) et per colloquium batch VIVUM;
③ probatio persistentiae globalium (B1, scriptio-N/lectio-N+1);
④ suitae 11/11; censor PURUS; examen colloquium ACCIPE purum;
amalgama VERIFICATA (B); cursor paritas 69/0 (B; machinula post
intacta); vectis corporis TENET (40 exclusiones).

**AUDITUS (spec/interrogatio/sim-7 contra rem):**
- DECISUS XV omnes honorati; decisiones spec-temporis ⑦ omnes in
  INTENTIONIBUS scriptae. SILVA FONTES INTACTAE TOTO MILLIARIO —
  simplificatio semper-reparsare promissum tenuit (fistulatio
  systematis, oraculum trans-turnos, sutura tags: nullae aedificatae,
  nullae necessariae).
- V1-V5 clausae (V3 vivum: "2.5 : duplex"; V5 numquam flagravit).
- Sim-7 C1-C12: NULLA reversio in aedificatione. C2/C3/C8 exacte ut
  simulatae; C11 gradus-reversio tenuit (sutura sine umbra).
- EMENDATIONES (rationibus in libris): ① principale = macro latinae
  → symbolum verum "main" (lex emitte iterata; superficies
  "principale" honorat, machina "main" currit); ② echo declarationis
  per PARSURAM-PROBAM (nexus sedes usus solas notat); ③ latina in
  textum systematis concatenata (inventum capitale chunki B); ④
  **UNA SESSIO EXSECUTANS uno tempore per processum** (regio basi
  fixa sursum fluit; documentatum sessio.h; probatio D3 ordinem
  docuit); ⑤ custos initiatoris ad limen (demissio tacite zephyrat
  — experimentum); ⑥ commenta inter turnos in findendo scripti
  pereunt (parca nominata: trivia in circulis); ⑦ involucra typata
  in exportatione (spec "void" illustrativum erat).
- INVENTA D: extensiones elementorum per RADICEM originis (lexemata
  expansa synthetica — macros latinae ubique; tertium exemplar
  radicis); segmenta directivarum extra elementa (directivae intra
  elementa cum eis vehuntur).

**PARCAE NOVAE (→ spec §VII et c89-lacunae ubi decet):** resolutio
bibliothecarum automatica (#include → plagulae; onus-pigrum);
conservatio triviorum in findendo; retypatio involucrorum veterum
post religationem (conversio legalis, cosmetica); umbra/:committe
(prima post-v0, sutura parata); via celeris; impressio chordae
(aggregata); argv scriptorum; subsellium tessera; vindex-eval.

**DEBRIEF INSTRUMENTORUM MILLIARII:** adhibita — colloquium ipsum
(ansa diagnosis vivae: typare-videre-secundis; od -c byte-exactum),
interpretare (differentiale noti-boni chunki B — venationem
decidit), recordator volatus (stiva halitus = sedes sistere),
censor/examen/cursor/amalgamare (portae), nexus/emitte/grep (~25
reaches). Fructus maximus: SUPERFICIES NOVA UT INSTRUMENTUM SUI —
colloquium fistulatum vitium suum demonstravit (D principale/main)
et paritatem probavit. Asperitates: bisectiones confusae per
dialectum (chunk B — dependentia circularis lexici et probationum);
relatio volatus in stderr strepitosa pro REPL (nota UX). Desideratum:
effusor sistere-per-modulum (fusor -causa unius moduli — prope
exsistit); instrumentatio salta-finis manualis erat (probatio
apparatus-viarum nominata parca).

**M4b SIGILLATUM = commissio Franis huius RELATIO. COLLOQUIUM
VIVIT:** sessio interactiva bibliothecas monorepo agens (bar
spec-v2 §XI ad litteram), scripta #! cum C top-gradu, documentum =
veritas replicata, iudicium ante demissionem, acta captae, historia
mutata quieta. Consumptores sequentes nominati: subsellium tessera
(documentum+consolatorium+gradarium), vindex-eval (VARIABILIA
tractio), umbra. ROADMAP: **M5 aarch64** (compile-to-memory primum)
→ M6 x86-64 → v2 iter-temporis (acta-visio substratum).

## INTERLUDIUM POST-M4b, PARS I (2026-07-13): colloquium agitatum

Agitatio cotidiana colloquii (propositum interludii: tractiones
sentire ante M5). SESSIO CHORDAE VERA nunc fluit integre:
`chorda s = chorda_ex_literis("ave maria", p);` → scissio; `s;` →
nota aggregati; `s.mensura;` → `9 : insignatus integer`; `s.datum;`
→ `0x… "ave maria" : insignatus character*`.

TRACTIONES QUAE FLAGRAVERUNT (sessione prima!) ET SANATIONES:
① **SCISSIO AUTOMATICA** (parca nominata M4b — tractio flagravit
statim): `chorda s = f(...)` = exemplar REPL naturalissimum, C89
initiatorem vetat → machina nunc dividit (`chorda s;` +
`s = f(...);`), echo "≡ divisum"; declaratio pendens post
assignationem fractam = nota v0. ② **relatio volatus REPL inundabat**
— machinula relationem per ansae[2] nunc scribit (captura sessionis
absorbet; NIHIL = stderr ut prius — cursor/vindex immoti; amalgama
VERIFICATA). ③ nota aggregatorum honesta ("aggregatum : structura
chorda (impressio parcata)") — SESSIO_VALOR_AGGREGATUM. ④ suffixum
"(turnus N)" halitus solum pro turnis VETERIBUS. ⑤ **VITIUM LATENS:
chorda_sectio(s, initium, FINIS) non (initium, mensura)** —
_praecisa caudam praecidebat quotiens initus spatio incipiebat
(numquam in probationibus flagravit — nulla probatio spatio
incipiebat!); et scissura assignationis vacua erat. ⑥ tituli
declarationum NUDARUM (`integer x;`) nunc extracti (religatio +
echo; scissio eos postulabat).

VITIUM PROPRIUM IN OPERE: regex purgationis debug enunta VERA
comedit (conditio + r_decl assignatio) → r_decl inexpletum →
verdictum 10 phantasma. Lectio: purgatio per notas /*DBG*/ non per
regex trans multa enuntiata. Suita 11/11; censor PURUS.

PARS II SEQUENS: migratio geminorum oneratorum (quinque exemplaria;
classis canalis-macrorum in exemplaribus divergentibus vivit).

## INTERLUDIUM PARS II — INTENTIO (2026-07-13): migratio geminorum

Quinque exemplaria recepti oneratorum (percursus, examen,
vindex_onerator, interpretare/cursor, sessio); classis vitii
canalis-macrorum in exemplaribus DIVERGENTIBUS vivit (probatum
chunk B). Ambitus = quod vindex_onerator.h ipse nominavit: familia
APP-LATERIS extrahitur (**officina/instrumenta/praeparator.{h,c}**
— ① lectio plagularum ② systema texere ISO[+POSIX][+latina] +
lexicon + parsura/semantica systematis ③ capita praebere ④ receptum
bis-analysis), consumptores sessio + vindex_onerator MIGRANT;
fontes-latus (cursor/interpretare/examen/percursus) tactu proximo
cuiusque — cursor = vectis stans, non tangitur hodie. Migratio
SERVANS MORES: onerator sine latina (cum_latina=0), sessio cum.
Portae: suita plena; vindex.sh -imago (via oneratoris);
colloquium fumus; censor; exclusio examinis pro praeparator.c
(dirent); examen_vectis -corpus.

## INTERLUDIUM PARS II — RELATIO (2026-07-13): migratio geminorum VIRIDIS

**officina/instrumenta/praeparator.{h,c} NATUS** (396 lineae; C89
vanilla in capite): ① praeparator_plagulam_legere ② systema texere
ISO[+POSIX][+latina] + lexicon + parsura/semantica systematis (cum
sanatione latinae-in-systemate — sedes canonica UNA nunc) ③ capita
praebere (dirent, basename primus-vincit) ④ praeparator_analysare
(receptum bis-analysis integrum). CONSUMPTORES MIGRATI: sessio +
vindex_onerator — **473 lineae deletae, 44 insertae** (moribus
servatis: onerator sine latina, sessio cum). Scripta tria renovata
(compile_probationes 2c, colloquium.sh, vindex.sh).

PORTAE: suita plena 11/11; vindex.sh -imago main IMAGO PLENA per
oneratorem migratum (paritas: punctum via:linea non-positum =
mores PRAE-migrationis, stash-probatum); colloquium fumus; censor
PURUS ×4; **examen_vectis -corpus TENET — exclusiones 40→39**:
sessio.c et vindex_onerator.c nunc ACCIPE PURI (classis dirent in
praeparator.c SOLO continetur — migratio superficiem caecitatis
iudicii MINUIT, non auxit).

INVENTA: ① lacuna honestatis chunki D capta — fixum scripti
salutatio.c in corpus intraverat (#! = nodus erroris → REICE non
pinnatum; porta -corpus post D non recurrit). Lex corporis
sui-referentis TERTIO: → salutatio.scriptum (suffixum extra
corpus; probatio renovata). ② discrepantia ordinis solius in
exclusionibus (instrumenta/p-r-a ante principalia — lista ordine
asciibetico tenenda). ③ vindex -imago quoque "main" non
"principale" postulat (lex latinae iterum).

Fontes-latus (cursor/interpretare/examen/percursus) migrat tactu
proximo cuiusque — praeparator paratus (silva-latus [examen/
percursus] quaestionem contextus aedificandi habet: fontes vs
amalgama; tactu suo decidetur).

### ADDENDUM (2026-07-13) — ORDO PROXIMUS: furca M5 / silva-lsp (ante compactionem)

Interludio sigillato, furca aperta (casus ambo in sessione
2026-07-13 expositi; Fran decidit). QUIDQUID eligitur: arcus
probatus (exploratores IV → simulatio → interrogatio → spec),
sessione recenti. Subiecta exploratorum PRO UTROQUE nominata:

**M5 aarch64** (compile-to-memory primum, mach-o secundum):
1. mappa medulla→aarch64: cooperculum op-um, registra linearia →
   physica (linear scan), suffixa latitudinum → instructiones;
2. mechanica compile-to-memory in macOS: MAP_JIT + W^X +
   pthread_jit_write_protect_np (constrictio VERA Apple Silicon —
   exploranda ante designum!);
3. limen ABI: pons aedilium ex codice nativo (AAPCS64, vocationes
   hospitis), descriptores = valores fn-ptr (sutura M5 iam in M2
   designata);
4. vectis differentialis: nativum vs machinula (exemplar cursoris
   extensum; acta-visio semina — comparatio effusionis + status).

**silva-lsp** (substitutio clangd; casus: lamina diagnostica
engine-completa post M4a, redditor typorum ex M4b, sessio = mundus
calidus, uncus examen-custos = calibratio viva):
1. superficies LSP minima: initialize/didOpen/didChange/
   publishDiagnostics — JSON-RPC super stdio (status lib/json.c);
2. daemon calidus + incrementalitas: praeparator/sessio reuti
   (spec-v2 §XI: sessio designata sciens silva-lsp mundum communicare
   velle);
3. positio→nodus + extenta (parca M4a: _extentum_valoris promovenda);
4. integratio clientis: registratio LSP in Claude Code (unus per
   genus plagulae — substitutio, non additio), configuratio clangd
   hodierna, mensura "diagnostica push = ~95% valoris".

Re-entry: hic addendum + memoria (MEMORY.md furcam nominat) +
officina/phase-log.md interludii relationes.

## FURCA RESOLUTA (2026-07-13): silva-lsp electum

Fran silva-lsp elegit (M5 aarch64 post). Ratio nominata: instrumentum
quo agens COTIDIE utetur — usus cotidianus = machina poliendi
(asperitates inveniuntur celeritate operis, non celeritate memoriae).
Exploratores IV lanceati eadem sessione, subiecta ut in addendo ORDO
PROXIMUS (superficies LSP / daemon calidus per praeparatorem /
positio→extentum / integratio clientis Claude Code). Arcus probatus
sequitur: fundamenta → simulatio → interrogatio → spec. Libri
silva-latere (praecedens M4a — instrumentum silvae est), relationes
in silva/phase-log.md cum indice hic.

## SILVA-LSP GRADUS II (2026-07-13): interrogatio — NOMEN SIGILLATUM: LEGATUS

(Correctio librorum: Q7 domum OFFICINA-latere decrevit — libri
posthac HIC; introitus GRADUS I in silva/phase-log.md stat ut
historia, numquam editus.)

Fundamenta (project-specs/silva-lsp-fundamenta.md, 34 facta +
quattuor reframationes) → interrogatio 16 quaestionum, OMNES
commendationes acceptae + duo gubernacula Franis:
① principium scopi = "quod agens re vera adhibet" (superficies
instrumenti LSP inspecta vivo: hover IN manu agentis est);
② sutura reusabilis JSON-RPC pro servo MCP futuro.

DECISA (plena in project-specs/silva-lsp-interrogatio.md):
**LEGATUS** natus officina-latere (v0 = diagnostica + hover +
documentSymbol; def/refs = v0.1 post exploratione quinta [index
trans-plagularis, nexus symbolorum = substratum probabile]);
**lib/tabellarius** natus purus (framing ∥ envelope, consumptor
secundus = servus MCP); clangd-lsp INACTIVUM NUNC (settings repo,
differentialis vivus DONE post vectem M4a); R1 parcatum nominatim
(pull = migratio fontes-oneratorum / latentia sentita); positiones
errorum syntaxis = conatus timeboxed cum effugio; ruina =
accipe-et-resuscita; invalidatio = reaedificatio in .h servato;
uncus examen-custos coexsistit → dimittitur ad barram (scriptum
manet pro contextibus sine capite); .h iudicantur directe (coverage
novum); exclusiones eaedem, vacuum publicatur; utf-8 oblatum +
utf-16 fallback; sigillum = transcripta aurea + agitatio cotidiana.

SEQUENS: silva-lsp-simulatio (ansa transportus / index
positio→nodus / redditio hover / registratio clientis) → spec.
Fran committit ante simulationem.

## SILVA-LSP GRADUS III (2026-07-13): simulatio + spec — ON-RAMP COMPLETUS

**Simulatio (sim-8; project-specs/silva-lsp-simulatio.md): C1–C15,
NULLA reversio decisorum.** Duo mutationes formae scopi: ① promotio
extensionis (C4) fit V0-NECESSARIA — hover descensum arboris per
extenta postulat (positio→token facilis, token→NODUS mappam publicam
non habet); tribus consumptoribus se solvit (hover/docSymbol/nodi
erroris). "Index spatialis non necessarius" fundamentorum MORTUUS —
correctio honesta. ② conatus positionum syntaxis (C13) VIDETUR
CADERE IN MANUS: GENUS_ERROR publicum (53), nodi erroris in
elementis radicis, extenta eadem machina — effugium manet.
Inventa optima: C3 diagnostica trans-plagularia (via=caput sub URI
documenti = squigglae mendaces; v0 filtrat via==documentum, via
retro nominata: multi-publish per-via); C11 decipula
obiecti-staleis PRAE-VITATA (ordo rigidus: documenta → Praeparatio
→ re-analysis); C6 dissoluta per designum (legatus = MACHINA cum
principali tenui, probatio in-processu — exemplar sessionis).
Hover loquitur formam echo colloquii (`titulus : typus`) — una vox
domus.

**Q17 (Fran):** redditor typorum promovetur SILVA-LATERE ("might as
well... if we will have to do that eventually anyway") →
consolidatio: longitudo + extensio + redditor = CHUNK 0, UNA
ceremonia amalgamatis; sessio migrat eodem passu (privata delet,
paritas per suitam — exemplar praeparatoris). NB: redditor =
re-expressio contra interna silvae (aedificator officinae non
transfert) — unicum opus verum chunki 0.

**SPEC SCRIPTUM: project-specs/silva-lsp-spec.md.** Chunki:
0 silva-enablers (portae quinque uno cursu) → A lib/tabellarius
(framing ∥ envelope, purus) → B machina legatus + lamina
diagnosticorum (URI↔via, thesaurus documentorum
piscina-per-versionem, filtrum C3, exclusiones) → C positiones/
hover/documentSymbol (tabula linearum + index extentorum; utf-16
fallback) → D syntaxis + lamina .h + involucrum plugin + SIGILLUM
(transcripta aurea plena + agitatio cotidiana + differentialis
shakedown cum unco, tum uncus dimittitur).

Arcus on-ramp COMPLETUS (exploratores → fundamenta → interrogatio →
simulatio → spec, duobus diebus non — UNO die). SEQUENS: Fran
committit → chunk 0.

## LEGATUS CHUNK 0 — INTENTIO (2026-07-13): silva-enablers

Tria dona publica silvae, UNUS tactus fontium, UNA ceremonia
amalgamatis (spec §IV): ① longitudo in SemanticaDiagnosticum
(assignata ex radix->longitudo ad sedem materializationis —
computatum-tum-abiectum finitur); ② promotio ambulatorum extensionis
(sessio.c:1694-1773, motus purus) → silva_valor_extensionem +
silva_nodus_extensionem + variantia _lineis (nova, pro LSP); domus
silva_nodus.{h,c}; ③ redditor typorum → publica. INVENTUM
INTENTIONIS: redditor buffer-scriptor purus est (sessio._typum_
scribere cursor in character[], NON aedificator) → forma publica
SINE allocatore: silva_c89_typum_scribere(t, buffer, capacitas) →
octeti scripti (0 = irreddibilis) — nulla copulatio piscinarum
trans limitem amalgamatis; "re-expressio" spec §X evanescit in
motum quasi-purum. Sessio migrat eodem passu: _typum_scribere
deletum (_typum_reddere fit involucrum tenue), ambulatores deleti,
vocator unicus (1860) ad publicam. TSV examinis IMMUTATUM. Portae
quinque uno cursu: suita silvae · amalgamare VERIFICATUM · suita
officinae 11/11 (paritas = probatio migrationis) · examen_vectis
-corpus TENET · censor.

## LEGATUS CHUNK 0 — RELATIO (2026-07-13): silva-enablers VIRIDES

**Tria dona publica silvae VIVUNT, primo transitu.** ① longitudo in
SemanticaDiagnosticum (fontes struct + assignatio ad sedem + speculum
silva.h) — extensio diagnostici gratis omni consumptori posthac.
② silva_valor_extensionem + silva_nodus_extensionem +
silva_nodus_extensionem_lineis (domus silva_nodus.{h,c}; motus purus
ex sessione + variantia linearum nova pro LSP: initium
lexicographicum, finis = columna+longitudo approximatio
uni-linearis). ③ silva_c89_typum_scribere (domus semantica.c;
buffer-scriptor purus sine allocatore — nulla copulatio piscinarum
trans limitem). SESSIO MIGRATA: renderer nucleus + ambulatores
deleti, _typum_reddere involucrum tenue, vocator ad publicam
(~140 lineae netae deletae).

PORTAE OMNES UNO CURSU, primo transitu: amalgamare VERIFICATUM
(compilatio standalone severitate plena + hospes 31/31 [introitus
novus "extensio"] + nm-intersectio 0 + censura) · officina 11/11
(paritas sessionis = probatio migrationis) · silva 30/30 ·
examen_vectis -corpus VECTIS TENET (exclusiones 39, TSV immutatum) ·
censor tacitus per omnes editiones. Fumus vivus: colloquium
`x : integer` per redditorem publicum.

DEBRIEF INSTRUMENTORUM: adhibita = grep/Read directa (chunk
motus-codicis; subsellium lectionis non necessarium); unci
censor/examen TACITE PURI in omni editione .c — canales push munus
suum invisibiliter fecerunt (hoc est silentium disciplinae operans).
Asperitates: nullae. Desiderata: nulla. Fructus: ordo
fontes→amalgamare→sessio migrationem mechanicam fecit.

SEQUENS: chunk A (lib/tabellarius — framing ∥ envelope). Fran
committit.

## LEGATUS CHUNK A — RELATIO (2026-07-13): lib/tabellarius NATUS

**Cursor JSON-RPC vivit: include/tabellarius.h + lib/tabellarius.c,
bibliotheca monorepo vera** (consumptor secundus nominatus: servus
MCP). Duo strata separata numquam coniungenda: EPISTULA (framing
Content-Length super FILE*; capita sine casu; capita aliena
ignorata; tectum corporis 64MB contra mensuras hostiles; corpus
NUL-appenso) ∥ NUNTIUS (envelope super lib/json: classificatio
PETITIO/NUNTIATIO/RESPONSUM/PRAVUM; **id VERBATIM ut JsonValor** —
integer AUT chorda, C1; fasces PRAVA) + FABRI (responsum/errorem/
nuntiationem; codices −32700/−32600/−32601/−32602/−32603/−32002
nominati).

BARRA: probatio_tabellarius **53/53 asserta** — scriptura
octetim-exacta; lectiones sequentes ex uno fluxu; tolerantia
(content-length minusculum + Content-Type ignoratum); prava tria
(sine mensura / vacuum / corpus breve); classificatio quattuor
generum; id-chorda verbatim; fabri per FORMAM CANONICAM
(scribere(legere(X)) — asserta independentia formae exactae
json_scribere); circulus plenus legere→respondere→scribere→legere
cum id relato. **PROBATIO DENTIUM**: assertum fractum → Fracti 1 →
restitutum → viride (ritus tenet). Fractura nascendi una:
credo_aperire deerat — apparatus ipse clare dixit ("FATALE: credo
nunquam aperitum"), sanatum uno versu.

compile_tests.sh: ordo tabellarius post json. DEBRIEF: adhibita =
probatio_json.c ut exemplar (credo + json uno loco); asperitates =
NULLAE — json.c omnia praestitit quae fundamenta promiserant
(genera integra/chordae distincta portaverunt id-verbatim gratis);
desiderata = nulla. Nota mensurae: 53 asserta in ~0.25s.

SEQUENS: chunk B (machina legatus + lamina diagnosticorum). Fran
committit.

## LEGATUS CHUNK B — RELATIO (2026-07-13): MACHINA LOQUITUR

**officina/instrumenta/legatus.{c,h} (~850 lineae) + principale
tenue + ./officina/legatus.sh** (aedificatio IUDICIS SOLIUS —
amalgama + praeparator + legatus, NULLA fontes officinae; machinula/
regio absunt consulto). Ansa synchrona: nuntius plene tractatus ante
proximum; lineae erroris −32700 (id nullum) / −32600 / −32601
(etiam $/) / −32002 (OMNIS petitio ante initialize, etiam
shutdown); nuntiationes ignotae + $/ tacitae; exit post shutdown =
0, EOF sine exit = 1. initialize: radix ex rootUri/workspaceFolders
(cfg praevalet — commoditas probationum); negotiatio
positionEncodings (utf-8 si oblatum, utf-16 ordinarius);
initializationOptions.posix; Praeparatio calida; exclusiones
pinnatae oneratae. Thesaurus documentorum: piscina-per-versionem
(textus) + effimera silvae (arbores) — arbores ANTE textum
demolitae; URI VERBATIM relata (nulla quaestio codificationis
reversae). Lamina diagnosticorum: filtrum trans-plagulare C3
(numeratio omissa ad stderr), INFRA omissa (paritas unci), gradus
violatio→1/suspectum→2/domesticum→3, **extensiones ex longitudine
chunki 0**, suffixum provisionale, syntaxis fracta = extensio
degenerata 0:0 (chunk D promovet), versio relata, publicatio vacua
undulas purgat.

BARRA: probatio_officina_legatus **44/44** (suita officinae 12/12) —
ordo plenus (initialize cum utf-8 negotiato / didOpen violatio →
severitas 1 + linea 0 + finis>initium + source silva / didChange
purum → VACUA versio 2 / exclusum textu fracto → VACUA / $/setTrace
tacitum ordine probato / −32601 / shutdown null / exitus 0);
ante-initium (etiam shutdown → −32002); fluxus vacuus → 1;
quisquiliae → −32700 id nullo. DENTES: 3 FRACTA flexo, viride
restituto. FUMUS VIVUS: binarium per stdio — initialize/shutdown/
exit, exitus 0, utf-16 ordinarius recte.

**INVENTUM FIXTURAE (differentialis una linea!):** phantasma
`integer x = "salve";` SINE inclusione = INFRA "typus nominatus
ignotus" (clementia ignoti-typi M4a) → ACCIPE, nihil publicatum —
machina RECTA erat, fixtura prava; examen.sh -machina diagnosim
uno mandato dedit. LEX: fixturae phantasmatum = C89 PURUM aut
inclusiones ferant — dialectus latina sine inclusionibus iudicio
INVISIBILIS est consulto. (Idem valet pro exspectationibus hover
chunki C!)

DEBRIEF: adhibita = examen.sh -machina ut oraculum differentiale
(diagnosis fixturae uno mandato — subsellium operans), grep/Read
pro signaturis API. Asperitates: CREDO_VERUM fractum "Speratus:
(null)" imprimit — parum utile (nota credo). Desiderata: nulla.

SEQUENS: chunk C (positiones/hover/documentSymbol — tabula
linearum + index extentorum + descensus per extenta + redditor
publicus chunki 0). Fran committit.

## LEGATUS CHUNK C — RELATIO (2026-07-13): HOVER + DOCUMENTSYMBOL VIVUNT

**Positiones**: tabula linearum per versionem (structa in
textum_ponere, moritur cum piscina versionis); remappa utf-16 per
lineam AMBOBUS directionibus (unitates numeratae, paria surrogata
recta quamvis corpus BMP-solum); iniens positio→octetum, exiens
columna→LSP applicata publicationibus. **Hover**: descensus per
extenta (silva_nodus_extensionem chunki 0 — INDEX SPATIALIS NON
OPUS FUIT, resolutio C4 simulationis tenuit); symbolum/typus
profundissimum vincit; VOX COLLOQUII (`a : integer`); typus
irreddibilis (functio) → nomen solum; regio ex extentis nodi
electi. **documentSymbol**: C14 RESOLUTUM inspectione —
SemanticaSymbolum declarans ET lexema fert → ambulatio tabulae
symbolorum; filtra ex_systemate / profunditas≠0 / est_implicitum /
plagula-aliena (extentum<0 = symbolum capitis); species 12/5/14/13.
Facultates hoverProvider + documentSymbolProvider nuntiatae.

BARRA: **81/81 PRIMO TRANSITU** (44→81; suita 12/12) — hover usus
parametri/litteralis/localis + nusquam-nullum + documentSymbol ordo
exactus (probatio_functio/12/linea 0); utf-16: negotiatio
ordinaria, columnae exientes 16/19 EXACTAE post signum bi-octetum,
hover iniens ad unitatem 30 (discriminans verus — sine remappa
nullum redderet). Positiones utf-16 manu computatae congruerunt
primo transitu. DENTES: 3 FRACTA flexo, viride restituto.

LIMITES NOMINATI (parcae cum viis retro): ① nexus symbolorum =
SEDES USUS solum → hover super NOMINE DECLARATO nullum (via retro:
exportatio ligaminis nominis declaratoris silva-latere — pull
nominatum); ② tags structurarum/enumerorum absunt a documentSymbol
(tabula symbolorum sine ordinibus tag; ambulatio tag = additio
posterior); ③ symbola duplicata (decl+def) non deduplicata v0.

DEBRIEF: fructus praecipuus = LIBRI IPSI ut instrumentum —
inventum sessionis M4b ("nexus = sedes usus solum") fixturam
pravam PRAEVENIT antequam scripta est (hover super declaratis in
probatione numquam temptatum, sedes usus electae ab initio).
Asperitates: nullae novae. Desiderata: hover-super-declarato (iam
parca ①).

SEQUENS: chunk D (positiones errorum syntaxis ex nodis GENUS_ERROR
+ lamina .h [didSave → reaedificatio ordine C11] + involucrum
plugin + SIGILLUM: transcripta aurea plena + agitatio cotidiana +
differentialis unci + dimissio unci). Fran committit.

## LEGATUS CHUNK D — RELATIO (2026-07-13): BARRA FORMALIS PLENA

**Syntaxis POSITA (C13 conatus CECIDIT IN MANUS, ut simulatio
praedixit):** nodi GENUS_ERROR in elementis radicis → extenta per
radicem originis → positiones verae; effugium degeneratum INTACTUM
(radices omnes syntheticae). Probatio discriminans: declaratio
valida + fractura in linea 1 → ordo "syntaxis fracta" AD LINEAM 1
(degenerata daret 0). **Lamina .h**: didSave capitis → ordo rigidus
C11 (① arbores OMNIUM documentorum moriuntur [in textus capitum
monstrant] ② praeparatio + piscina capitum PROPRIA reaedificantur
[~0.05s; reaedificationes ligatae — capita non iam in perennem]
③ documenta aperta re-analysata re-publicata); didSave .c tacitum;
probatio: superstes reaedificationis cum iudicio identico + versione
servata = decipula obiecti-stalis vitata sub onere. **Involucrum
plugin**: officina/legatus-plugin/ (.claude-plugin/plugin.json +
.lsp.json [startupTimeout 30s, restartOnCrash, initializationOptions
posix] + legatus-exec.sh + README cum gradibus registrationis).

**BARRA FORMALIS: 99/99 asserta, septem scaenae** (ordo plenus /
hover+documentSymbol / utf-16 ambabus directionibus / syntaxis
posita / caput servatum / ante-initium / fluxus vacuus+quisquiliae).
Suita officinae 12/12 · silva 30/30 · tabellarius viridis · censor
tacitus · DENTES 3 FRACTA flexo/viride restituto. Machina tota =
5 chunki (0 A B C D) UNO DIE, on-ramp incluso.

**SIGILLUM MILLIARII: DIMIDIUM.** Barra formalis PLENA; barra
agitationis cotidianae IN VOLATU — registratio parata
(`claude --plugin-dir "$PWD/officina/legatus-plugin"`; praestructio
documentata in README). Uncus examen-custos COEXSISTIT per
shakedown (differentialis consultus) → dimittitur ad barram
(scriptum manet). Milliarium sigillatur cum agitatio probata erit.

DEBRIEF: adhibita = examen.sh (differentialis fixturarum),
grep/emitte-modo-manuali per silva.h (typi camporum), libri
(sessio/M4b inventa ×3 vias rectas dederunt). Asperitates: nullae
novae. Desiderata: nulla — machina tota ex partibus exsistentibus
constructa est (tabellarius+json+praeparator+dona chunki 0).

Parcae registro (viae retro nominatae): hover-super-declarato
(exportatio silva-latere); tags in documentSymbol; deduplicatio
symbolorum; multi-publicatio trans-plagularis; R1 lexemata calida;
didClose .h; involucrum marketplace.

## LEGATUS v0.1a (2026-07-13): DEFINITIO + HOVER-SUPER-DECLARATO

Agitatio pull #1 et #2 UNA SOLUTIONE: **parca "exportatio nominis
declaratoris" DISSOLUTA inspectione** — symbola lexema nominis ab
M0 ferebant (_symbolum_registrare tok tradit); nulla mutatio
silvae, nulla ceremonia amalgamatis. `_symbolum_declaratum_ad_byte`
(ambulatio symbolorum) + `_invenire_ad_byte` (descensus communis ex
hover refactus) + `_sedes_ex_symbolo` (Location: fons princeps =
conversio plena; caput praebitum = **saltus trans-plagularis per
praeparatio.viae_capitum novam** [basename→via absoluta ex
ambulatione capitum — extensio praeparatoris parva]). Functiones
signaturas etiam in hover declaratorum. definitionProvider
nuntiatum. Gradus corporis-.c = exploratio quinta (index).
INTEREA: legatus refactorem meum incompletum in FONTE SUO PROPRIO
flagravit (push diagnosticorum ante compilationem) — canis-cibus
vitium in se ipso capiens. BARRA: **121/121** (hover declarati
`b : integer`; definitio {0,25}/{0,4} exacta; saltus in
include/piscina.h); suita 12/12; dentes 3/viride. Fran committit +
/reload-plugins → probae vivae.

## LEGATUS v0.1b PARS I (2026-07-13): nexus_ordines NATUS — GEMINUS SEPULTUS

Exploratio quinta (explorator-index; inventum praecipuum: **ordines
tsv iam sedes/usus distinguunt** — gradus-corporis definitio
directe servibilis; onus 0.14-0.5s/60MB = trivialis; 21,787 symbola
sedem .c habent; incomingCalls partialis [vocans includens non
registratus]; strepitus amalgama/fixa/knotapel nominatus). Quattuor
DECISA Franis: hybridum A+C (tsv + superpositio viva) · genita
omissa/realia servata · **UNITAS COMMUNIS extracta** (non copia) ·
incomingCalls EXACTUS (analysis ad postulatum + cache).

**PARS I FACTA: silva/instrumenta/nexus_ordines.{h,c}** (logica
ordinum sedes/usus ex sweep levata; receptor callback; AMBULATIO
LATA SERVATA consulto — ordo emissionis = ordo tabulae, decipula
paritatis in recursionem "purgare"). **nexus_percursus MIGRATUS in
mundum amalgamatis** (prophetia oneratorum fontes-lateris cadit uno:
piscinae divisae SilvaPiscina/Piscina exemplari praeparatoris;
nexus.sh sine obiectis fontium — velocior). **BARRA: PARITAS
OCTETIM TENET** — binarium vetus (praestructum ante sectionem) et
novum in ARBORE EADEM: 662,790 ordines identici (44MB, cmp post
lineam temporis). CLI + -similis fumus post migrationem ✓.

SEQUENS (pars II): latus legati — index nominum ad initialize,
superpositio per nexus_ordines in quaque analysi, tractatores
references/workspaceSymbol/definitio-corporis/incomingCalls,
politica viarum, probationes. Fran committit.

## LEGATUS v0.1b PARS II — RELATIO (2026-07-13): SEPTEM EX NOVEM

**Index trans-plagularis VIVIT**: tsv oneratum ad initialize
(LegatusOrdo catenae per titulum + omnes_ordines + nomina distincta;
sectiones in textum tsv — nulla copia onerationis); SUPERPOSITIO in
quaque analysi (ordines plagulae necati + re-derivati per
nexus_ordines — unitas EADEM ac sweep, divergentia impossibilis);
politica viarum (amalgama/fixa omissa; knotapel/tools secundaria).
TRACTATORES QUATTUOR: **references** (locales/statici = plagula
sola; globales = prof-0 trans corpus; includeDeclaration; tectum
200); **workspaceSymbol** (similitudo_optima super nomina — vox
nexus -similis); **definitio gradus CORPORIS** (sedes .c primariae
→ secundariae → declaratio, tabulatum Locationum; sine tsv = gradus
declarationis solus); **incomingCalls EXACTUS** (extenta functionum
per silva_nodus_extensionem_lineis [consumptor primus variantis
chunki 0!]: documenta aperta viva, clausa analysata ad postulatum +
cache in indice, tectum 20 plagularum). prepareCallHierarchy.
Facultates tres novae nuntiatae.

BARRA: **136/136** (references localis=1/globalis=2 EX
SUPERPOSITIONE [phantasma in tsv numquam fuit — superpositio bis
probata: etiam definitio phantasmatis via indicem]; workspaceSymbol
exactum primum; incomingCalls → probatio_vocans @ linea 7;
definitio-capitis nunc CORPUS lib/piscina.c primum [custodia
sine-tsv → caput]); suita 12/12; DENTES 4 FRACTA/viride.
**LEGATUS BIS IN FONTE SUO PROPRIO vitium cepit hac parte**
(declaratio-ante-usum trium auxiliorum — push diagnosticorum ante
compilationem, iterum). Septem ex novem operationibus instrumenti
LSP servatae (+diagnostica); restant goToImplementation (non-
propositum C89) et outgoingCalls (parca nominata, intra-plagularis
facilis). Fran committit + /reload-plugins → probae vivae.

## LEGATUS — UNCUS POST-COMMISSIONEM + SCRIPTURA ATOMICA (2026-07-13)

Vetustas trans-sessionalis indicis (lacuna maxima post v0.1b) in
infrastructuram conversa: **tools/unci-git/post-commit** (committitur;
installatio localis semel: `git config core.hooksPath
tools/unci-git`) — post quamque commissionem percursus nexus in
FUNDO (nice, fd-s solutae ne git pendeat; sera contra cumulationem,
sera vetus >15min derelicta purgatur; debounce 10 min). **Scriptura
tabulae ATOMICA in sweep ipso** (nexus.tsv.nova + rename — lectores
[CLI, legatus ad initialize, uncus in fundo] numquam truncata
vident; necessaria ANTE automationem). Basis nunc commissiones
sequitur: sessio proxima indicem recentem oneratat sine memoria
humana.

**LEGATUSD = futurum nominatum** (Fran: "the right way long term").
Visio: daemon UNUS per repositorium (transport socket — .lsp.json
"transport":"socket" iam sustinetur; tabellarius framing iam
FILE*-agnosticum): ① sessiones multae mundum calidum UNUM communicant
(superpositio trans-sessionalis: editiones sessionis A quaestionibus
B statim serviunt); ② vetustas RECTE soluta — daemon corpus vigilat
(mtime/kqueue) et ordines plagularum mutatarum per nexus_ordines
re-derivat (~0.2s/plagulam pro percursu 2.5-min; tenet etiam casum
git-pull quem uncus non videt); ③ tsv fit forma persistentiae quam
daemon scribit (nexus.sh -renovare daemonem rogat si vivus); uncus
= "daemonem pulsa" (instantaneum). ④ CONVERGENTIA: servus MCP
futurus daemonem EUNDEM communicaret — protocolla duo (LSP + MCP,
involucrum tabellarii commune, framing diversa), mundus silvae unus.
Quaestiones designi: concurrentia clientium (serialisatio in ansa
uni-fili — latentiae nostrae ferunt), vita (quis incipit —
launchd / cliens primus / involucrum incipe-aut-necte), thesauri
documentorum per clientem. Arcus proprius quando trahitur.

### ADDENDUM ANTE COMPACTIONEM (2026-07-13, sero)

STATUS: LEGATUS 7/9 operationes vivas servat (+diagnostica);
barrae formales OMNES tentae (99/121/136 + paritas tsv octetim);
agitatio cotidiana IN VOLATU. Non commissa hoc momento: mutatio
atomica sweep (nexus_percursus.c), uncus (tools/unci-git/),
introitus phase-log (uncus+legatusd+addendum hoc), worklog
probarum vivarum, memoria (extra repositorium).

IN VOLATU / PROXIMA (sessio recens legit):
① AGITATIO pergit — uncus examen-custos COEXSISTIT consulto
(differentialis); dimittitur cum agitatio satisfecerit (id = barra
sigilli milliarii; scriptum manet pro contextibus sine capite).
② Parcae tractae: outgoingCalls (intra-plagularis, facilis);
tags in documentSymbol; deduplicatio symbolorum; multi-publicatio
trans-plagularis; R1 lexemata calida.
③ FUTURA nominata: LEGATUSD (introitus supra — arcus proprius
quando trahitur); servus MCP (tabellarius paratus); M5 aarch64
POST sigillum legati.
④ MOS NOVUS: commissiones basim indicis auto-renovant (uncus
post-commissionem); registratio sessionis =
`claude --plugin-dir "$PWD/officina/legatus-plugin" [--resume ...]`.
Re-entry: introitus LEGATUS huius diei (FURCA RESOLUTA → GRADUS
I/II/III → chunki 0/A/B/C/D → v0.1a → v0.1b I/II → uncus) +
legatus.worklog.md + silva-lsp-spec.md + memoria.

## LEGATUS — PRIMUM CONTACTUM AGITATIONIS (2026-07-13, sessione resumpta)

Fran sessione `claude --plugin-dir .../legatus-plugin --resume
silva` resumpta: **LEGATUS VIVUS in tabula processuum** (74213 =
officina/build/legatus/legatus, filius processus claude; clangd-i
visibiles = Xcodis, ut explorator cliens praedixit). Primae tres
petitiones per instrumentum LSP nativum agentis, OMNES rectae:
documentSymbol lib/piscina.c → 23 symbola (interiores inclusi,
Alveus ut Class = mappa nostra typedef→5); hover sedis usus →
**`piscina : structura Piscina*`** et **`mensura : insignatus
longus`** — VOX COLLOQUII per catenam integram (instrumentum LSP →
tabellarius → machina → praeparatio calida → descensus extentorum →
symbolum_nodi → redditor chunki 0 hodie promotus). Agitatio
cotidiana INCEPIT; uncus coexsistit (differentialis vivus);
sigillum cum agitatio satisfecerit.

## LEGATUS v0.2 MACRO INDEX — INTENTIO (2026-07-13, sero)

Demand: instrument debrief of find-#1 session — macro-index park
fired ×2 in one session (latina numerals, credo assert family), the
named park's usage bar met. Exploration (explorator-macro) confirmed
BOTH halves work through the amalgam TODAY: silva_macro_vista
enumeration (name/kind/fons/linea; NO body/column — line-granular)
+ position→use via silva_token_radix + origo chain walk (REAL
provenance, not word-matching — origo's voice entering the LSP
channel, engine reuse #3). Provenance clean because cum_latina=0
(legatus.c:2666 — pin with comment; flip = guard-silenced-include
trap). Via-law covers macros unchanged: praebere basenames dropped,
canonical rows from the direct include/latina.h walk.

DECISUS (Fran): ① usus rows EXCEPT latina.h-defined macros
(references work for real macros; keyword noise excluded — examen
lexicon-exclusion precedent; sedes-only was offered, rejected);
② genus = "macro" (untranslated term of art, offset precedent);
③ documentSymbol includes the file's own #defines (API surface).

SHAPE: chunk 1 = emission in nexus_ordines_fundere (shared unit —
sweep/overlay divergence impossible) + baseline re-pin; chunk 2 =
legatus resolution tiers (origo walk + raw-word fallback) + hover
body read-line-on-demand + definition/references/workspaceSymbol/
documentSymbol arms + SymbolKind macro→14.

v0 limits accepted: dead-#if-arm defines not enumerable (default-
track consistency); empty-body invocations invisible to position
match (word fallback covers); redefinitions = one sedes row each
(journal semantics, correct); usus dedup key (nomen, fons, linea) —
function-like arg-token roots may multiply rows, collapsed per line
(refine if bar shows wrong columns).

## LEGATUS v0.2 CHUNK 1 (emissio macrorum) — RELATIO (2026-07-13)

SHIPPED: nexus_ordines_fundere stadium tertium — sedes macrorum ex
vista actorum (redefinitiones = ordines plures; columna I,
linea-granularis) + usus ex fluxu expanso per silva_token_radix +
ascensum catenae originis (_titulus_macronis_extimi: EXPANSIO/PASTA/
CHORDA/API arma; provenientia vera, non verba). Exclusio latinae:
tituli in *latina.h definiti notantur ANTE legem viae (forma
basename praebita tegitur), usus eorum omissi; SEDES manent (saltus
definitionis). Dedup usus (titulus|via|linea) — radices argumentorum
in eadem linea collabuntur. genus "macro"; Piscina effimera fert
tabulas (latina_tituli, usus_visi).

BASELINE RE-PINNED: 717.601 ordines (664.137 + 4.122 sedes + 48.907
usus; +8%; aestimatio 10-30k humilis sed ordo idem). Probata: sedes
si @ include/latina.h:23 canonica; CXXVIII @ 177 (IPSA quaestio quae
parcum accendit — nexus CLI nunc respondet GRATIS); CREDO_* usus
fluunt; si-usus 3.521 OMNES in amalgamatis (silva/officina/tessera)
— NON fuga: amalgama latinam TEXTU incorporant, ergo "si" IBI
definitur; ordines symbolorum amalgamatum eadem lege iam vivunt
(onerator legati amalgama/ demittit; CLI sedes amalgamatum iam
monstrabat). Constantia, non vitium.

DUO INVENTA PROCESSUS: ① lex latinae accensio ~#12 — "nomen" ut
variabile locale, IPSUM verbum canonicum. Impulsus diagnosticorum
LEGATI in momento editionis cepit (ante compilationem ullam); clang
confirmavit. ② censor PURUS dixit dum 'nomen' in fracturis
enumerabat — hiatus gradus mollis (censor.worklog.md, parcum cum
via: verba periculosa in [suspectum in errore] → verdictum
escalare). ③ obiter: uncus post-commissionem primum cursum organicum
perfecit (17:05, post commissionem baptismatis).

BARRAE: clang plena-severitate PURUS; examen ACCIPE; suita legatus
viridis; percursus 147s. Instrumenta: censor/examen -machina/emitte/
nexus/impulsus-legati adhibita; clang oraculum decisivum.

CHUNK 2 SEQUITUR: arma legati — resolutio positionis (ascensus
originis + verbum-crudum), hover corpus-lineae, definition/
references/workspaceSymbol/documentSymbol, SymbolKind macro→14,
pin cum_latina=0 (legatus.c:2666).

### v0.2 addendum (Fran, ante chunk 2): FUTURUM NOMINATUM —
configuratio per-project pro filtratione chirurgica strepitus
(macra ex plagulis certis, macra certa nominatim). Domus recta pro
classe strepitus amalgamatum quoque. Post implementationem v0.2.

## LEGATUS v0.2 CHUNK 2 (resolutio macrorum) — RELATIO (2026-07-13)

SHIPPED: legatus macra resolvit per QUINQUE arma. Resolutio =
_macro_ad_byte duobus gradibus: ① ORIGO (lexema expansum cuius
radix positionem tegit -> nexus_ordines_titulus_macronis, UNITAS
EADEM quam emissio - divergentia impossibilis); ② VERBUM CRUDUM
(directivae: lexemata consumpta, nihil expansum ibi; cum_verbo
gestum). INVENTUM CONSILII: gradus originis ANTE redditionem
symboli/typi in hover - invocatio scripta vincit typum expansionis
(GRADUS -> "integer" fuisset; hover in `si` litteram `if`
monstravisset). Hover corpus = linea #define ad postulatum lecta
(documentum apertum ante discum; continuatio '\' -> " ...").
Definition = Location[] omnium sedium; references = sedes/usus per
includeDeclaration (tectum 200); workspaceSymbol species 14;
documentSymbol macra plagulae addit (vista, fons princeps solum).
Custodes generis in omnibus ambulationibus ordinum symbolorum
(macra et symbola catenas titulorum communicant). PIN cum_latina=0
commentario (provenientia collabitur si vertitur).

BARRAE: probatio_macra 29 asserta NOVA (hover vincit expansionem;
directiva verbo crudo; definitio {0,0}; references II;
workspaceSymbol GRADUS/XIV; documentSymbol III cum macris) — suita
165/165 PRIMO CURSU; officina 12/12; clang PURUS. Canalis impulsus
4 vitia in ipso fonte cepit ante compilationem (3 discrepantiae
argumentorum, 1 signatura principale SCISSA insertione — "multiset
primitivorum invalidum" locum exactum dedit).

RESTAT: probationes vivae post /reload-plugins (hover si ->
"#define si if"; definitio CXXVIII -> latina.h:177; references
macronis CREDO; workspaceSymbol). Deinde: debrief instrumentorum +
memoria.

## LEGATUS v0.2 POLITIO (hover multilineare) — RELATIO (2026-07-13, sero)

Agitatio: hover CREDO_VERUM = "#define CREDO_VERUM(x) ..." — corpus
in continuationibus invisibile (dolor primus politionis). VIA FRAN:
extenta ex arbore, non scansio — CONFIRMATA: SilvaMacroDef.corpus =
lexemata cruda cum positionibus exactis; SilvaRamusVista exemplar
iam habebat. SilvaMacroVista + corpus_initium/corpus_finis (fontes
+ speculum + probationes expansionis, offsets manu computati trans
continuationes). Legatus: _corpus_finis_macronis (vista sedi
congruens per titulum+lineam+_viae_congruunt) → lector corpus totum
VERBATIM legit; linea sola = recessus (macro extra TU); truncatio
" ..." signata. probatio SUMMA multilinearis verbatim pinnata.

INVENTUM MAGNUM (7 asserta fracta primo cursu): CORRUPTIO ABI
OBIECTI STALI — regulae dependentiarum unitatum silva.h NON
sequebantur; amalgama recens 6 campos in structuram acervi 4
camporum scripsit → ordines macrorum OMNES evanuerunt (nulla ruina
- silentium). newest_header() exsistebat, solum ansa lib utebatur.
SANATUM: quattuor introitus compile_probationes.sh + legatus.sh
SILVA_H (cuius build dir EADEM obiecta stala habebat - impositio
viva corruptionem tulisset!). Lectio in debugging-lessons scripta.

BARRAE: expansio-unitates extentorum; 167/167; officina 12/12;
silva 30/30 PLENA; hospes 31/31. Restat: /reload-plugins + hover
CREDO_VERUM vivum.

### v0.2 POLITIO VIVA CONFIRMATA (2026-07-13, sero): hover
CREDO_VERUM post reload = corpus decemlineare VERBATIM (tabs,
continuationes, ad parenthesim ultimam - octetus ultimus lexematis
ultimi, non scansio). Circulus politionis clausus intra vesperam.

## FUTURUM NOMINATUM: EXCUBITOR (custos staleness, 2026-07-13)

Demand: inventum ABI hodiernum (obiecta stala + amalgama recens =
corruptio silens) + interrogatio Fran "graphus dependentiarum +
diagnostica staleness?". CONSILIUM (probatum contra casum ipsum):
① GRAPHUS: percursus iam vistas inclusionum tenet
(silva_inclusio_vista) - emittere build/inclusiones.tsv in eodem
percursu (SILVA IPSA scanner est, -MMD non opus); PLUS ordines
"generat" manu declarati (amalgamare fontes→silva.c, generare
tabulae, percursus tsv) - classis "amalgama stalum" eodem reti.
② EXCUBITOR.SH (~100 lineis): propagatio mtime super graphum -
obiecta vetustiora clausura inclusionum, binaria vetustiora
obiectis, generata vetustiora generantibus. VERDICTUM + rei
nominati. Verificat et explicat SOLUM - scripta manent executores.
③ CANALES: verdictum post-constructionem (casum hodiernum FRIGIDE
cepisset - nexus_ordines.o < silva.h nominatum ante nexum); uncus
capitum communium (monitum leve, non-praeventivum); LEGATUS SE
IPSUM inspicit ad initialize/didSave (binarium residens = classis
quam nullum scriptum videt - "legatus ipse stalus, /reload").
CAVEATA: mappa obiectum→fons manifesto parvo opus (graphus dat
fons→capita tantum); mtime non semantica (mutatio commentarii =
eadem vox). Ordo symptomatum novus: "res silenter vacua post
mutationem capitis" → excubitor. MAGNITUDO: arcus unus commodus.

## FUTURUM NOMINATUM: AEDILIS (stratum constructionis, 2026-07-13)

Demand (Fran): "scriptum constructionis rectum invenire confusum
est in C" - XV scripta eundem morem fragilem manu volvunt (flagra,
listae RADIX_FONTES, condiciones -nt; drift + foramen ABI ter
copiatum). CONTEXTUS CULTURALIS: constructio C = artefactum sine
systemate modulorum; sepulcretum generalitatis (autotools/cmake)
NOBIS defusum - una machina, unus compilator, una lingua, nullae
dependentiae. Amalgamata iam responsio handmade (unity build) pro
NAVE; stratum pro MUNDO FONTIUM dev est. FORMA GRADATA:
① (= excubitor stage 0) graphus fundamentum.
② AEDILIS.SH bibliotheca communis fontata: flagra/listae/viae UNO
loco; functio compilare cum staleness EX GRAPHO (non -nt manu);
scripta = manifesta + orchestratio; migratio in tactu (exemplar
praeparatoris). Fructus statim: drift mortuum, foramen ABI clausum
ubique, instrumentum novum = X lineae.
③ (tractum serius) manifesta declarativa per scopum (STML) +
machina C89 parva: fontes/mundus/nexus/PRAEVALENTIAE CHIRURGICAE
per scopum; verba inventionis "aedilis quid <plagula>" (quid hoc
aedificat? quid frangitur si hoc muto? - quaestio agentis
post-compactionem!); excubitor fit verbum eiusdem graphi
(aedilis -vigila). CONVERGENTIA notata: philosophia una tribus
consumptoribus - exclusiones lexici examinis, configuratio filtri
macrorum (futurum v0.2), praevalentiae aedilis. Formam
praevalentiarum SEMEL bene designare (Eskil). PROCESSUS: on-ramp
plenus (interrogatio + sim) quando trahitur - tangit OMNIA.

### ADDENDUM ANTE COMPACTIONEM (2026-07-13, nocte)

STATUS: omnia commissa (arbor pura). Dies: baptisma typedef →
v0.2 index macrorum (chunki 2, 165/165) → politio hover
multilinearis (extenta vistae, 167/167 + 30/30 PLENA) → inventum
ABI (scripta ambo sanata) → VIVA omnia confirmata (si/CXXVIII/
CREDO_VERUM verbatim). TABULA TRACTIONUM (ordo suasus): ①
EXCUBITOR (aperiens crastinum - arcus unus); ② FIELD REFERENCES
(hiatus maximus debrief - consilium identitatis (tag,membrum) ante
formam tsv); ③ AEDILIS (post excubitorem - graphum communicant);
④ configuratio filtri (fortasse in aedilis praevalentias
convergit). AGITATIO pergit: examen-custos coexsistit → dimissio
= sigillum milliarii. Re-entry: introitus v0.2 huius diei (INTENTIO
→ chunk 1 → chunk 2 → politio → futura excubitor/aedilis) +
legatus.worklog.md + silva_c89_semantica.worklog.md (baptisma) +
censor.worklog.md (hiatus PURUS) + memoria (MEMORY.md +
officina-project.md + debugging-lessons ABI).

## EXCUBITOR — INTENTIO (2026-07-13)

Pulled per the recorded board (①). Design = the FUTURUM NOMINATUM
entry above, verified counterfactually against the ABI case. Fran's
frame at pull time: excubitor v1 rides mtimes + the inclusion graph;
AEDILIS later backports precise target knowledge (excubitor becomes
aedilis -vigila). So the manifest we author now is the SEED of what
aedilis stage-2 generates — design it disposable on purpose.

RECON CONFIRMED: everything needed is amalgam-surface TODAY —
parsura->expansio, silva_fons_via (index→via), silva_inclusiones_
numerus/silva_inclusio_vista (via/fons_ex/fons_ad/est_praetermissa).
Chunk 1 touches ONE file (nexus_percursus.c), no silva fontes edits.
WRINKLE + SOLUTION: headers are praebere'd BY BASENAME (_caput_
praebere keys d_name), so included vias return "latina.h" not
"include/latina.h" — but _capita_praeparare HOLDS via_plena at
praebere time; recording basename→path there (first-wins, mirroring
praebere's own dedup) resolves edges to the file whose bytes the
parser ACTUALLY read. The graph tells the truth about the parse.
OBJECT SIDE: ~310 .o across 10 build dirs; nearly all <base>.o ←
<base>.c resolvable by basename convention; manifest carries only
generates-edges (amalgams←fontes, tabulae←grammatica, nexus.tsv/
inclusiones.tsv←percursus) + irregular names (amalgama_silva.o...).

DECISUS (Fran): ① manifest = plain TSV marked DISPOSABLE — the real
declarative format (STML, per-scope overrides) is designed ONCE at
the aedilis on-ramp, fed by excubitor v1 lessons; ② ./excubitor.sh
at REPO ROOT (repo-wide watchman; compile_tests.sh precedent),
manifest fabrica.tsv committed alongside; ③ ALL THREE channels this
arc (post-build verdict + shared-header hook hint + legatus
self-staleness push — the resident-binary class no script sees).

DECISA MINORA (recorded, mine): praetermissa edges KEPT as flagged
rows (code-is-a-database pin; dedup key ex|ad|status so both
sightings survive honestly); unresolved basenames (stdio.h...) stay
as-is — external, excubitor skips non-repo paths; emission fires
whenever expansio exists (include graph valid even when semantics
fail).

CHUNKS: ① emission — capita map + inclusiones.tsv in the SAME sweep
(atomic .nova+rename, dedup table, header comment; nexus.sh
-renovare + post-commit hook refresh it FREE), spot-check known
edges; ② excubitor.sh — closure mtime propagation, objects by
convention + fabrica.tsv, binaries, generated targets; verdict +
named offenders, CHECK-ONLY; BAR: replay the ABI case (touch
silva.h, no rebuild → excubitor must name nexus_ordines.o); ③
channels (post-build verdict, hook hint, legatus self-check at
initialize/didSave).

OBITER at recon: silva/nexus.sh has the SAME ABI hole fixed in the
two officina scripts during v0.2 politio (nexus_ordines.o +
nexus_amalgama_silva.o don't track silva.h) — the third hand-rolled
copy of the pattern, missed because it lives silva-side. THE drift
class this arc exists for, found while building the fix. Repaired in
chunk 1; stays the canonical demo for chunk 2's bar.

## EXCUBITOR CHUNK 1 (emissio graphi) — RELATIO (2026-07-13)

SHIPPED: nexus_percursus fundit build/inclusiones.tsv in EODEM
percursu (atomica .nova+rename, dedup, commentarium capitis; -renovare
et uncus post-commissionem GRATIS renovant). Ordines: ex TAB ad TAB
status(sumpta|praetermissa); ambae visiones eiusdem marginis
supersunt (tabula = database). capita_viae in _caput_praebere
(basename→via plena, primus-vincit = semantica praebere) — margines
viam nominant CUIUS OCTETI VERE PARSATI SUNT; externa (stdio.h)
basename manent. + silva/nexus.sh foramen ABI sanatum (SILVA_H).

NUMERI: 4.468 margines unici ex 799 plagulis (14.576 duplicata);
percursus ~144s immutatus; compilatio severitate plena PURA primo.
FALSUM SIGNUM DOCENS: nexus_ordines.c → silva.h margo "deest" —
quia inclusio per nexus_ordines.h TRANSIT (duo saltus). Graphus
verus erat, ego non; ARGUMENTUM ipsum pro clausura transitiva
chunk 2. Census consumptorum silva.h = unum grep in tabula nova.

## EXCUBITOR CHUNK 2 (custos ipse) — RELATIO (2026-07-13)

SHIPPED: ./excubitor.sh (radix; bash+awk unum, ~0.6s totum corpus)
+ fabrica.tsv (manifestum DISPOSITUM: 3 praefixa [fons_/mech_/
amalgama_], 1 obiectum exactum, 9 generata, 1 binarium legati).
Clausura inclusionum BFS trans graphum, catena explicans ("POST
silva.h (silva.h <- nexus_ordines.h <- nexus_ordines.c)");
obiecta conventione <basis>.o ← <basis>.c/.m (principalia numquam;
ambiguitas: praelatio prooemii, aliter OMNES candidati); generata/
binaria per fabricam; aetas graphi CAUTIO; filtrum substr; -omnia;
exitus 0/1/2. VERIFICAT ET EXPLICAT SOLUM.

BARRA IMPLETA (replay ABI): tactum silva.h → STALA 3, TRES
nexus_ordines.o nominati cum catena duorum saltuum exacta;
mtime restitutum → PURUS. Frigide capta la classis quae 2026-07-13
mane sessionem debugging constitit.

CURSUS PRIMUS = MESSIS: 172/309 obiecta stala. ① colloquium.sh
ARMATUM (nulla custodia capitum; sessio.o stalum + amalgama
recompilaturum = mixtura corrumpens in proximo cursu) — sanatum
(newest_header), piscina recompilata, PURUS. ② compile_tests.sh
vexillum capitum DECORATIVUM (needs_compile globale accendebatur,
condiciones per-plagulam capita ignorabant — vexillum sine effectu!)
— sanatum, piscina radicis tota recompilata, suita piscina viridis.
③ saltuarius.sh sine custodia — sanatum. ④ EXONERATI: cursor/fusor/
interpretare (newest_header amalgama iam tegit — audit meum grep
crudum falso accusavit; GRAPHUS iudex melior: amalgama/silva.c SOLUM
capita systematis includit ergo regulae src-solae obiectorum
amalgamatis RECTAE sunt). Status stabilis: STALA 19 = piscinae
dormientes scriptis sanis (vindex/celer/mech tesserae — se sanant
usu proximo) + orphana 5 nominata (verificatio ×3, strictum_export;
fontes deleti — candidati purgationi).

DEBRIEF INSTRUMENTORUM: adhibita — grep in inclusiones.tsv (census
consumptorum, self-containment amalgamatis), nexus, excubitor ipse
media constructione (colloquium PURUS, barra). fructus — graphus
DUAS quaestiones decidit quas grep meum male responderat (tria
scripta exonerata; amalgama self-contained). asperitates — echo
'===' in zsh frangitur (meta, non instrumenti). desiderata —
AEDILIS: hoc chunk newest_header QUARTUM et QUINTUM exemplar manu
copiavit; bibliotheca communis stage-1 exacte hoc necat.

RESTAT CHUNK 3: canales (verdictum post-constructionem in scriptis,
monitum unci capitum communium, legatus se ipsum inspicit ad
initialize/didSave — classis binarii residentis).

## EXCUBITOR CHUNK 3 (canales) — RELATIO (2026-07-13, nocte)

SHIPPED, tres canales:
① POST-CONSTRUCTIONEM: excubitor -tacitus (PURUS = silentium
totale, disciplina uncorum) + filtrum tribus gradibus (finalis '/'
= DIRECTE in directorio — piscinae subiectae alienis scriptis
exclusae, lectio anti-strepitus; '/' medius = prooemium; sine =
substring). Insertum in SEPTEM scripta: quattuor suitae
(officina/silva/saltuarius/tessera compile_probationes) +
compile_tests radicis + colloquium.sh/vindex.sh ante exec. Canalis
VIVUS primo cursu organico: suita tesserae mech_* stala nominavit.
② UNCUS CAPITUM (excubitor-custos.sh, PostToolUse .h): caput a ≥II
plagulis inclusum mutatum → monitum leve cum numero includentium +
quaestione. Silentium: caput privatum / graphus deest. INVENTUM
PORTABILITATIS: grep BSD systematis -P nescit (profilum meum GNU
habet — uncus PATH systematis currit); -F cum tab litterali.
③ VIGILIA SUI LEGATI: cfg.binarium_via (argv[0]) + ordines binarium
fabricae (suffixu congruente) → radices .c → BFS trans
inclusiones.tsv → percursio mtemporum ad initialize
(praeparator_tempus_plagulae NOVA — sys/stat.h in plagula seminis
POSIX una cum dirent); per publicationem: documentum in clausura
propria + discus recentior binario capto → diagnosticum Warning in
OMNI publicatione ("LEGATUS IPSE STALUS ... /reload-plugins
renovat"). Semantica captae-ad-initium RECTA sponte: reaedificatio
disci residentem non sanat — residens SE comparat, non plagulam.
probatio_vigilia: fabrica ficta + binarium fictum utime-antiquum →
diagnosticum exactum; recens → purum. 182/182 primo cursu; officina
12/12.

MESSIS CANALIUM (arcus se solvit aedificando): ① vindex.sh per
COMMENTARIUM "silva.h" falso exoneratum in audit priore — tres
ansae sine custodia capitum, piscina cum amalgama_officina.o stalo
+ amalgama_silva.o recompilaturo = mixtura ARMATA in debugger;
sanatum (newest_header + silva.h pro amalgamate officinae),
recompilatum, PURUS. ② PORTA TESSERAE FRACTA IACENS: amalgamare
tesserae clamavit — utf8_codere in lib post "saltuarius phase D"
additum, amalgama numquam post regeneratum (porta zero-
inusitatorum ut destinata); excludenda +1, VERIFICATUM, mech_*
regulae sanatae, 5/5. ③ compile_tests.sh vexillum DECORATIVUM +
saltuarius.sh sine custodia (chunk 2 tail). ④ amalgama_verificatio
ORPHANUM SOLUTUM: obiectum ROLE-nominatum (verificatio stricta
amalgamatis cuiusque) — regulae obiectorum via-plena in fabrica
(tres ordines), excubitor via-plena ante basename. ⑤ ambiguitas
falsa 21: res fabricae bis statae → fontes_basis duplicata; dedup
fons_visa (21→2). ⑥ orphanum verum restans: strictum_export.o
(fons deletus — candidatus purgationi Fran).

LEXICON: <utime.h> extra systema modelatum (impulsus incompletam
clamavit, clang purus — classis nota M4b).

### VIGILIA VIVA CONFIRMATA (2026-07-13, nocte). Editio fontis
proprii → impulsus residentis IPSE tulit: "⚠ LEGATUS IPSE STALUS:
officina/instrumenta/legatus.c recentior binario residente -
responsa fortasse vetera; /reload-plugins renovat" — adfixum
EDITIONI IPSI quae eum senem fecit. Sonda stdio manualis contra
binarium depositum idem dedit. INVENTUM VIAE: prima sonda QUIETA
RECTE — cliens servum PIGRE generat per legatus.sh, quod
recompilat; editio + generatio in EODEM secundo = binarium
aequaevum fonti = recens (>-strictum). Vigilia casum
residentis-diu-viventis tegit, exacte ut destinata; generatio
pigra casum editionis-ante-generationem GRATIS sanat. CIRCULUS
PLENUS: /reload alterum → generatio pigra in hover proximo →
sonda diagnostics:[] — quietum→stalum→monitum→reload→quietum,
totum vivum.

### DEBRIEF INSTRUMENTORUM ARCUS (LSP praecipue, Fran petiit):
ADHIBITA — impulsus diagnosticorum (utimbuf ×3 in momento
editionis; monitum vigiliae ipsius), hover (liveness + typus;
unus mis-positus), nexus CLI (~5, unum "miss"), emitte, grep/sed
multa. FRUCTUS — ① impulsus utimbuf ANTE compilationem ullam:
hiatum lexici (<utime.h> extra systema) recte diagnosticavi quia
clang postea purus — impulsus + oraculum = discriminatio
classium; ② hover ut sonda vitae in investigatione vigiliae:
"servus mortuus?" a "monitum non accensum?" discrevit — ad
evidentiam mtemporum duxit (inventum generationis pigrae);
③ INDEX EXONERATUS TER: nexus "miss" in tessera_utf8_codere =
VERITAS (symbolum in NULLO amalgamate commisso umquam fuit —
vetus ante, excludendum post; sola regeneratio intermedia porta
propria fracta id tenuit). ASPERITATES (in legatus.worklog in
momento) — ① NULLUS canalis TRAHENDI diagnostica (cliens impulsus
solum, impulsus solum in editionibus emergunt): sonda stdio manu
volvenda erat; ② hover mis-positus nudum "no hover" — nullum
indicium symboli proximi (similitudo exsistit); ③ fons
diagnostici vigiliae "silva" — "excubitor" legi debet
(cosmeticum); ④ consuetudo grep pro tabula-plagulae-magnae ubi
documentSymbol IAM respondet (nota tabulae symptomatum, non
hiatus instrumenti). DESIDERATA — sonda una-ictus (scriptum
scratchpad = semen; LEGATUSD naturaliter absorbet); ceterum
NIHIL: in arcu toto instrumentum numquam mentitum est, ego de
instrumento bis mentitus sum (grep-audit ×2) et index me bis
correxit.

## PARCA NOMINATA post debrief (2026-07-13, nocte)

① HOVER-VICINITAS: hover mis-positus pro "no hover" nudo det
indicium — verbum ignotum → similitudo contra nomina indicis
(simillimum + sedes); nihil sub cursore → sedes proximae eiusdem
viae per distantiam linearum. Caveat acceptum: cliens noster
agens est (editor humanus strepitum sentiret). Cum sanatione
fontis "excubitor" (diagnosticum vigiliae "silva" dicit) = fascis
politionis parvus. ② MCP LEGATI (futurum nominatum): servus MCP
stdio nomine-basatus (describe symbolum / diagnostica viae / quis
vocat / verdictum excubitoris) — COMPLEMENTUM positionis LSP, non
duplicatum; tabellarius modum framing lineis-delimitatum eget (MCP
stdio = JSON-RPC lineis, NON Content-Length); json/praeparator/
nexus_ordines reusantur; v0 mundo calido proprio, LEGATUSD postea
utrumque unificat. Radix CLAUDE.md hoc prophetavit (instrumentum
tertium contextus inter sessiones).

## HOVER-VICINITAS — INTENTIO (2026-07-13, nocte)

Pulled (Fran). Fascis: ① give-up hoveris → vicinitas (verbum →
similitudo; vacuum → sedes proximae viae ex ordinibus indicis —
superpositio ordines vivos tenet, ambulatio omnes_ordines in via
missi accepta [via missi rara]); gradus priores INTACTI (lex
ordinis v0.2). ② _diagnosticum_json param fons ("silva" ubique,
"excubitor" vigiliae). Barrae: probationes hover-vacui +
hover-verbi-ignoti + fons excubitoris; suita plena; VIVUM: hover
in linea vacua legatus.c (miss exactus hodiernus) → indicium cum
directione.

## HOVER-VICINITAS — RELATIO (2026-07-13, nocte)

SHIPPED: _hover_vicinitas in give-up hoveris (post gradum verbi
crudi, ante NIHIL): verbum sub cursore → similitudo_optima contra
nomina_indicis (acies plana in piscinam nuntii — Xar segmentatum,
similitudo contiguam petit), tria simillima cum sede prima
catenae; FONTES PRAE AMALGAMATE (sedes non-amalgamatis praelata —
lector eo salit ubi editur; sonda viva: officina/fontes/...h:98
pro officina/amalgama/...:10085). Nihil sub cursore → sedes
proximae eiusdem viae per distantiam linearum (tres optimi,
insertio ordinata; vitium peior-pessimo in manu inventum ante
compilationem — plenum tribus, quartus peior sedem II
superscribebat). DONUM INOPINATUM: nomen symboli in COMMENTARIO
memoratum nunc directionem dat (verba commentariorum lexemata non
sunt → semper missi erant → nunc simillima). ② fons diagnostici:
param in _diagnosticum_json (quinque sedes "silva", vigilia
"excubitor") — impulsus ipse listam sedium quinque dedit editione
prima (differentialis vivus operans pro me).

MUTATIO EXPECTATIONIS: probatio "hover nusquam → nullum" (v0.1a)
nunc vicinitatem accipit — probatio inversa in assertionem
indicii (olim vacuum adfirmabat, nunc directionem). Barrae:
186/186 (vicinitas '{' + fons excubitoris novae); officina 12/12;
sonda stdio viva: verbum falsum in commentario →
"nihil hic ('machinula_curere'); simillima: machinula_currere
(officina/fontes/officina_machinula.h:98)". Post /reload: miss
hodiernus (linea vacua) directionem dabit in sessione.

### ADDENDUM ANTE COMPACTIONEM (2026-07-14, primis horis)

STATUS (correctum post scriptionem): fascis magnus IAM COMMISSUS —
Fran quattuor sigillis sigillavit dum memoriam scribebam (4fe71ca
chunk 1 · 1d54c52 chunk 3 · 74f21bc probatio et conclusio · 1cab8ef
politio vicinitatis). Solum hoc addendum ipsum restabat.
Dies plenus: v0.2 politio → EXCUBITOR arcus totus (graphus →
custos → canales tres) → vigilia vivo-cyclata → debrief LSP →
hover-vicinitas viva. TABULA TRACTIONUM: ① field references ②
AEDILIS (on-ramp plenus) ③ configuratio filtri ④ MCP LEGATI
(tractus Fran ordinem vincit). Re-entry: introitus excubitoris
huius diei (INTENTIO → chunk 1 → chunk 2 → chunk 3 → vigilia
confirmata → debrief → parca → vicinitas RELATIO) +
legatus.worklog.md (vigilia + asperitates) + memoria (MEMORY.md +
officina-project.md). Post commissionem: uncus graphum renovat,
CAUTIO abit.

## OUTGOINGCALLS — INTENTIO (2026-07-14)

Pulled (Fran): e novem operationibus quas cliens LSP rogare potest,
septem habemus; hiatus = outgoingCalls + goToImplementation. Hoc
fasce: **callHierarchy/outgoingCalls** (inversum incomingCalls —
"quas functiones haec functio vocat", directio lectionis quam
agens maxime adhibet). goToImplementation = parca (alias
definitionis; fascis posterior aut idem si vilis).

FORMA: machinae IAM exstant omnes — extenta_functionum +
_functio_continens (incomingCalls), ambulatio omnes_ordines cum
filtro viae (vicinitas), _sedes_ex_ordine, politica gradus
corporis (.c primaria → .c secundaria → quaevis sedes, ex
_definitio_tractare). Novum: ① item.uri → via → extenta viae →
extentum vocantis (range.start si adest ET titulus congruit,
alioquin quaestio tituli); ② ambulatio ordinum: usus + genus
"functio" + via eadem + linea intra extentum = sedes vocationis;
③ GREX per vocatum (LSP forma vera: unum CallHierarchyOutgoingCall
per vocatum distinctum, fromRanges plurales — incoming per-usum
manet, non tangitur); "to" ex _ordo_corporis_tituli (auxilium
novum, politica definitionis reusa). Vocata sine sede ulla
omittuntur; usus sine vocatione (functio-punctator) includitur —
approximatio indicis, notanda. printf et similia ad
silva/fontes/systema_c89.h resolvuntur (lexicon modelatum — sedes
vera saltabilis). capability iam vera (callHierarchyProvider tegit
ambas directiones — nulla mutatio).

BARRAE: probatio aurea (outgoingCalls in probatio_vocans phantasmatis
→ unum vocatum probatio_functio, fromRanges linea VII, to.name +
to.uri .c); suita officina plena; sonda stdio viva in functione
reali (post /reload etiam in sessione).

## OUTGOINGCALLS — RELATIO (2026-07-14)

SHIPPED primo cursu: _outgoingcalls_tractare + _ordo_corporis_tituli
(politica corporis reusa) + _ordo_functio_est + _chordae_pares +
bracchium dispatch; capability nulla mutatio (callHierarchyProvider
ambas directiones tegit). GREX per vocatum (forma LSP vera —
incoming per-usum manet). BARRAE OMNES: ① aurea 192/192 (186+6:
to.name/to.uri/to.range.linea 0/fromRanges linea VII); ② suita
officina 12/12; ③ sonda stdio viva: machinula_currere → memset +
machinula_aperire + machinula_pergere + _relationem_imprimere —
CONGRUENTIA EXACTA cum emitte (magnitudo/enumerata recte exclusa,
genus non-functio); _lex_numerus → _lex_currens UNO introitu cum
XIII fromRanges (etiam par duarum-vocationum-una-linea). memset ad
silva/fontes/systema_c89.h resolvit — lexicon modelatum sedes vera
saltabilis, nullo casu speciali.

INVENTUM (hora sondae): plagula cum editionibus NON-commissis
lineas movantibus → responsum VACUUM per viam plagulae-clausae
(extentum ex parsura recenti, ordines tsv ex lineis commissionis —
intersectio linearum cadit CLAUSA, non falsa). In sessione vera
cliens didOpen prius mittit → superpositio re-iudicat → cohaerent.
Casus degener: sondae stdio sine didOpen in arbore sordida.
Worklog habet. Impulsus me bis servavit in fasce: _chorda_desinit
auxilium fictum in probatione (vocatio implicita clamata ante
compilationem — scripsi), et vigilia IPSA in omni editione (fascis
prior sui-custodiam aedificavit quae hunc fascem vigilavit).

PARCA MANET: goToImplementation (alias definitionis, ~XII lineae)
= ultima operatio novem clientis. Debrief: adhibita nexus/emitte/
awk-in-tsv (recon), impulsus (×2 supra), sonda stdio; asperitas
nulla nova; desideratum idem — sonda una-ictus (scripta scratchpad
iam duo semina).

### VIVUM IN SESSIONE (2026-07-14, post /reload): outgoingCalls in
_outgoingcalls_tractare IPSO (legatus.c sordidum) → graphus
vocationum plenus, XXI vocata per plagulas, auxilia horae huius ad
lineas sordidas currentes — praedictio superpositionis EXACTE
tenuit. ASPERITAS CLIENTIS NOVA (worklog): cliens solum plagulas
EDITAS in sessione didOpen-at (lectio partialis non aperit) →
prepare (documentum apertum egens) in plagulis tantum-lectis vacuum
→ hierarchia vocationum PER CLIENTEM solum in copia laboris
sessionis; SERVUS plagulas clausas bene respondet (sonda stdio sine
didOpen). Signum postulationis acerrimum pro MCP LEGATI: "quis
vocatur ab X" nomine-basatum nullo documento eget.

## INSTRUMENTA-SIMULATIO-3 — MCP LEGATI (2026-07-14)

Fran iussit. Aedificatio simulata ~2¾ horarum, quattuor partes;
plagula: project-specs/instrumenta-simulatio-3.md (C1-C12 + tabula
partium + semina colloquii). CAPUT: forma pinnata SUPERVIXIT (nulla
reversio); inventum coronae = modus sine documentis decipulam
reaedificationis praeparationis EXARMAT (C5); lex aetatum trium
graduum (C6: praeparatio ⊃ index ⊃ per-viam); primitivum _recensere
(iudicium semel, tres consumptores + chartae symbolorum C9); lex
duorum transituum (C4). Sondae reales: framing = II functiones;
tsv 48MB/719k ordines; _evadere_json \n tegit (compactum SOLUM);
radix sine rootUri → launcher -radix (C2). Onus verum: ~M lineae in
legatus.c (→ ~5600) — quaestio scissionis unitatum VERA (C11, ad
colloquium). Partes: ① framing+handshake ② _recensere+lattice
(barra: suita LSP VIRIDIS manet — refactor viam communem tangit)
③ instrumenta quattuor + shakedown vivus (C12).

## MCP LEGATI — COLLOQUIUM + SPEC v1 (2026-07-14)

Colloquium XII quaestionum post simulationem — OMNES commendationes
acceptae: ① v0 in-plagula (scissio ad LEGATUSD) ② Latine pure
③ paritas examinis pro diagnostica ④ tecta fixa + verbosum parcum
⑤ instructions = doctrina electionis ⑥ reload indicis LSP EODEM arcu
(pars 2) ⑦ nomen "legati" ⑧ protocolVersion resonatum ⑨ stalus-ipse
= responde + CAUTIO ⑩ posix late-servi OFF + dual-praeparatio parcum
⑪ charta macra ⑫ goToImplementation vector in parte 1 (9/9).
Plagulae: instrumenta-simulatio-3-interview.md (crudum) +
mcp-legati-spec.md (v1, §X = facta aperta pro v2). Exploratores
tres emissi (diagnostica-ambulatio/effusor examinis; redditor
signaturae + machinae macrorum sine documento; inventarium capitum
praeparationis + emissio superpositionis + ordo initialize) → v2.

### SPEC v2 VERIFICATA (2026-07-14): exploratores tres reversi;
mcp-legati-spec-v2.md scripta (auto-continens — impletio HANC legit).
Correctiones tres contra sim: ① codificatio positionum NON opus
(effectus = textus, numeri 1-basati); ② inventarium capitum tier-1 =
ARBOR .h TOTA (non ~40) → lista nota statur (p->viae_capitum,
centena, ~2ms) + inventio novorum per iudicium-fallens — hodie NIHIL
capita re-stat (LSP didSave solum, asymmetria confirmata);
③ refactor minor quam timui: chartae ex ITERATIONE symbolorum
(silva_c89_typum_scribere typo solo pendet, silva.h:1395), solum
redditor hoveris inline extrahendus; machinae macrorum iam sine
documento (disco-fallback completus). Emissio superpositionis =
nexus_ordines_fundere (necare→fundere→extenta, legatus.c:1175-1189);
forma examinis verbatim capta (verdictum + ordines omnium graduum
incl. infra + provisionale suffixum).

## MCP LEGATI PARS 1 — INTENTIO (2026-07-14)

Ex spec-v2 §IX: ① tabellarius_lineam_legere/scribere (framing
lineis-delimitatum, sine statu — aedificator sine termino, \r
detractum, lineae vacuae praetermissae, adfirmatio nullius '\n'
crudi in scriptura) ② -mcp/-radix in principali + configuratione;
legatus.sh -radix appendit ③ ansa MCP in legatus_currere (lectio
lineam; EOF = exitus MUNDUS 0 in modo MCP — cliens fistulam claudit,
non "exit") ④ _mcp_tractare: initialize (opus LSP minus
codificatione; instructions doctrina; protocolVersion resonatum) /
initialized (tacitum) / ping / tools/list (schemata IV) / tools/call
(sceletum: "nondum implementum" isError — pars 3 implet) / -32601
⑤ vector goToImplementation (alias definitionis + capability).
BARRAE: aureae framing lineis + effugium '\t' + goToImplementation
(9/9); suita plena viridis; sonda stdio manuali contra binarium.

## MCP LEGATI PARS 1 — RELATIO (2026-07-14)

SHIPPED primo cursu (post unum -Wcomment: "tools/*" in commentario
— clang ipse censor). ① tabellarius_lineam_legere/scribere (lib +
probatio_linea in suita radicis: lineae plures/\r/vacuae/EOF
truncatus/recusatio '\n' crudi/circulus '\t'+'\n' effugitorum —
lex serializationis PROBATA) ② -mcp/-radix per principale;
legatus.sh -radix appendit (LSP quoque cfg-radicem nunc accipit,
rootUri idem) ③ ansa currere furcata: lectio lineam + EOF = exitus
mundus 0 (VIVUM: probatum) ④ sectio LEGATI in legatus.c:
_mcp_initialize (opus LSP minus codificatione; protocolVersion
resonatum; doctrina LEGATI_DOCTRINA in instructions; vigilia
constructa), ping, tools/list (schemata IV programmatice per
_mcp_instrumentum), tools/call sceleta honesta (isError "nondum
implementum"), _mcp_textum_respondere cum CAUTIONE vigiliae parata
⑤ vector goToImplementation (alias _definitio_tractare + capability
— cliens 9/9 CLAUSUS). BARRAE OMNES: aureae 217/217 (MCP handshake
plenus + implementation {0,IV}); officina 12/12; tabellarius radix
viridis; sonda stdio viva: handshake + doctrina + schemata IV +
sceletum, exitus 0 post EOF. Sequens: pars 2 (_recensere + lex
aetatum + reload utrimque; barra: suita LSP viridis manet).

## MCP LEGATI PARS 2 — INTENTIO (2026-07-14)

Ex spec-v2: ① extractio redditoris signaturae (_signaturam_scribere
ex hover inline, symbolo solo) ② chartae symbolorum: extentum
crescit {genus, signatura} + symbola omnium generum profunditatis 0
(_functio_continens genus-custoditum ne variabilis vocantem fingat)
③ _recensere(via): lege+analysa+neca+funde+extenta/chartae+tempus —
iudicium semel, consumptores tres; _extenta_viae clausae super eum
refactum ④ tempora_viarum (identitas: mtime+mensura commemorata,
non limen — C8 refinatum: aequalitas cum SE IPSO, non cum horologio)
⑤ gradus II: _indicem_renovare (tsv mtime mutatum → piscina_indicis
tota nova + superpositio documentorum apertorum RE-EMISSA ex
arboribus vivis — foramen LSP clausum) UTRIMQUE ⑥ gradus I (modo
MCP): praeparator_caput_stalum (tempora per caput commemorata,
percursus intra praeparatorem) → reaedificatio + gradus II cascade.
DEVIATIO NOMINATA: inventio novorum capitum per iudicium-fallens =
parcum (in tsv post commissionem apparent; via retro nominata).
BARRAE: aurea staleness (plagula nova SINE tsv/didOpen →
outgoingCalls per superpositionem _recensere VIVIT [inventum heri
obsoletum facit!]; editio+utime → vocatum secundum apparet); aurea
tsv-swap (utime tsv → reload → workspaceSymbol vivit + superpositio
aperta supervivit); SUITA LSP VIRIDIS.

## MCP LEGATI PARS 2 — RELATIO (2026-07-14)

SHIPPED: ① praeparator: tempora_capitum (Xar per-caput mtime ad
onus) + praeparator_caput_stalum (percursus identitatis intra
praeparatorem — systema + arbor .h tota) ② _signaturam_scribere
extracta (hover refactus super eam) ③ chartae symbolorum: extentum
{+genus, +signatura} omnium generum profunditatis 0; custos generis
in _functio_continens ④ _recensere (lege+analysa+neca+funde+
extenta/chartae+tempus; titulus analysis "./via" — forma ordinum;
plagula fracta = ordines veteres INTACTI) ⑤ _via_recens (identitas
mtime, polaritas contraria vigiliae commentata utrimque)
⑥ _extenta_viae refacta (apertum→pn [stillicidium piscinae indicis
per petitionem sanatum]; clausum→cache+recentia→_recensere)
⑦ _indicem_renovare (piscina indicis tota nova + superpositio
apertorum re-emissa ex arboribus vivis) ⑧ _aetates_custodire in
utroque dispensatore (gradus I modo-MCP → cascade; gradus II
utrimque — reload LSP quoque, Q6).

INVENTUM (aurea cepit, praeexsistens ex v0.1b): UMBRA PROTOTYPI —
declarans = declaratio PRIMA; prototypus praevius extentum ad
lineam unam contrahit, vocationes corporis cadunt. TRACTUS SILVAE
NOMINATUS: definitio-vincit-declarans. Worklog habet.

BARRAE: aureae 229/229 (recensio: plagula numquam-in-tsv sine
didOpen → outgoingCalls per superpositionem _recensere VIVIT
[inventum fail-clausum heri obsoletum]; editio+utime → vocata II;
petitio iterata → cache recens idem); SUITA PLENA 12/12 (LSP
VIRIDIS trans refactorem — barra portans); VIVUM ×3 per fistulas
fifo (aurea tsv-swap in fluxu praescripto INGOLDABILIS — deviatio
honesta, semen tertium sondae una-ictus): gradus II "index
renovatur (tsv mutatus)" + responsa recta; superpositio aperta
SUPERVIVIT renovationi (symbolum phantasmatis post reload); gradus
I in modo MCP: caput tactum → "praeparatio stala - reaedificatur" →
"tsv coactus" → petitiones respondent. Sequens: pars 3 (instrumenta
quattuor + doctrina + .mcp.json + shakedown vivus).

## MCP LEGATI PARS 3 — INTENTIO (2026-07-14)

Instrumenta quattuor viva: ① diagnostica = _recensere cum effusore
(param novus ChordaAedificator*; forma examinis VERBATIM: linea
syntaxis + ordines omnium graduum [etiam infra - LSP supprimit,
examen non] + verdictum cum numeris; REICE = violatio
non-provisionalis aut error parsurae; iudicium SEMPER novum -
diagnostica non cachantur, paritas = iudica nunc) ② symbolum =
charta macra: sedes (corpus primum, politica v0.1b) + genus +
signatura (ex chartis) + usus per plagulas (nexus-forma, tecta) +
ramus macro (linea #define ex disco) + simillima in fallendo
(exemplar vicinitatis) ③ vocantes/vocata nomine (lex duorum
transituum: _extenta_viae per viam [ipsa revalidat] DEINDE ordines
re-ambulati) ④ tecta ubique + caudae "et alia N" (lex
nullorum-tectorum-tacitorum) ⑤ _mcp_textum_respondere chorda (non
literis) ⑥ .mcp.json radicis. BARRAE: aureae instrumentorum IV in
probatio_mcp (REICE fixtura fracta / ACCIPE lib/piscina.c /
symbolum+signatura / simillima in typo / vocata machinula_currere
continet machinula_aperire / vocantes continet sessio); suita
plena; shakedown VIVUS in sessione post /mcp additum (paritas
examinis oculo ibi - diff in aurea INGOLDABILIS sine compilatione
examinis, deviatio nominata).

## MCP LEGATI PARS 3 — RELATIO (2026-07-14)

INSTRUMENTA QUATTUOR VIVA. ① diagnostica: _recensere param effusor
novus (ChordaAedificator*) + _diagnostica_effundere (forma examinis
verbatim; iudicium semper novum). PARITAS OCULO: verdictum lib/json.c
per instrumentum ET per examen.sh BYTE-IDEM. ② symbolum: charta
(genus/signatura ex chartis/sedes corpus-primum/usus per plagulas
tecta) + ramus macro (#define ex disco, NIHIL documento -
degradatio " ..." recta) + simillima deletionis. ③ vocantes: lex
duorum transituum (viae → extenta [revalidant] → ordines
re-ambulati); greges (vocans, via) cum numeris. ④ vocata:
nomine-primum, interna outgoingCalls, sedes vocatorum resolutae.
⑤ _mcp_textum_respondere chorda + CAUTIO aedificator. ⑥ .mcp.json
radicis scripta (post commissionem: Fran approbat / sessio nova).

VIVUM: symbolum machinula_currere (signatura plena + sedes II +
usus 17/6 plagulis); vocata IV (memset → lexicon modelatum);
vocantes VII grouped ("main" ×V plagulae distinctae — principale
EST main, lexemata expansa); macro CREDO_VERUM linea. INVENTUM
MINUS: similitudo subsequentiam REQUIRIT — typo substitutionis
nihil invenit, deletionis invenit (aurea correcta, commentata).

BARRAE: aureae 238/238 (diagnostica ACCIPE + symbolum + simillima +
vocata + vocantes + ignotum -32602); suita plena 12/12; sonda viva
supra. Debrief: adhibita impulsus (×3 fasce hoc: sceletum-chorda
discrepans, _mcp_textus implicitus, _recensere arg-numerus — lista
sedium gratis), emitte/nexus (recon), fifo-sondae; asperitates:
similitudo-substitutio (nota supra, non vitium — natura
instrumenti); desideratum: NIHIL novum. SHAKEDOWN in sessione
sequente (C12: /mcp + instrumenta per clientem verum).

## LEGATI SHAKEDOWN VIVUS (2026-07-14, in sessione)

Registratum + approbatum; instrumenta IV per clientem VERUM omnia
exercita. C12 clausa: instructions IN CONTEXTUM AGENTIS verbatim
cadunt (doctrina visibilis); schemata IV per ToolSearch onerantur;
effectus ut textus purus redditi. INVENTUM MAGNUM (worklog plene):
VENENATIO DEBOUNCE — uncus post-commissionis mtime debounce +
sondae tier-2 "touch" tabulae = commissio chunk-2 tabulam NON
renovavit (symbola nova "ignota" nomine, sed vocata per
superpositionem _recensere sanabat — quaestiones via-scopatae se
sanant, nomine-scopatae non [terminus C4]). SANATIO: uncus per
stampam GENERATUM internam (identitas super mtime — eadem lectio
quam _via_recens); regula sondarum: utime vetus, non touch. DEMO
CORONAE: post renovationem tabulae, tools/call proximus in
RESIDENTE gradum II accendit — 720k ordines media sessione, sine
reconnect — symbolum _recensere charta plena signatura hodierna.
Lattice aetatum in productione sanavit exacte quod destinatum erat,
XX minutis post navem. Non-commissa: pars 3 + .mcp.json + sanatio
unci.

## UMBRA PROTOTYPI SOLUTA + VIGILIA MCP AD PETITIONEM (2026-07-14)

Tractus silvae CLAUSUS INOPUS — diagnosis reversa per recon:
registratio non fundit, symbola OMNIA supervivunt (definitio suam
registrationem cum nodo definitionis IAM fert); extenta ambos
introitus semper habebant; quaestio nominis primo-congruente
prototypum capiebat. Sanatio legatus-latere: charta est_definitio
(accessor corporis, contractus "generis alieni -> NIHIL" silva.h)
+ _extentum_tituli (definitio praelata) tribus sedibus + gradus
range-in-prototypo. Aurea regressionis: fixtura AD prototypos
reversa — casus matutinus fallens nunc probatio. VIVUM: vocata
_scribere_valor (json.c prototypus verus) 0 → VI vocata.
INVENTUM SHAKEDOWN #2 eodem fasce: CAUTIO MCP numquam accendebatur
(se_stalus ad initium solum) → clausura_viae retenta +
_vigiliam_percurrere ad petitionem (modo MCP; LSP per
publicationem iam habebat). VIVUM fifo: tactus medius-sessione →
responsum plenum + CAUTIO subter. Barrae: 238/238; officina 12/12;
silva 30/30 (intacta — mutatio nulla silvae).

### ADDENDUM ANTE COMPACTIONEM (2026-07-14, sero)

DIES TOTUS UNO SPIRITU: outgoingCalls (8/9→9/9 clientis) → MCP
LEGATI arcus INTEGER (simulatio-3 → colloquium XII quaestionum →
spec v1 → exploratores III → spec-v2 → partes 3 → shakedown vivus,
inventa II [venenatio debounce; CAUTIO mortua ad initium]) → umbra
prototypi SOLUTA legatus-latere (tractus silvae clausus inopus;
commentarium contractus "symbola = registrationes" in silva.h) →
scala celeritatis tsv (rungs 1+3 navis 143s→49s; rung 2 temptatum
et reversum [vacare memset!]; rung 5 INTENTIO contextu calido in
silva/phase-log — captura subtilitatum sex, NOLI ex compendio
implementare).

STATUS SIGILLORUM: omnia commissa praeter silva/phase-log.md
(INTENTIO rung 5) + project-specs/tabularium-visio.md (PLAGULA
FRAN, non mea - noli tangere). Residentes ambo (LSP + legati)
staluntur editionibus commissis - sessio nova utrumque recens
spawnat, nulla actione.

TABULA TRACTIONUM: ① field references ② AEDILIS (on-ramp plenus)
③ configuratio filtri ④ LEGATUSD (+ scissio legatus.c ~6300)
⑤ rung 5 percursus incrementalis (INTENTIO parata — fascis parvus,
sessio una) ⑥ rung 4 furcae (~nuclei× in 49s). Tractus Fran ordinem
vincit; tabularium-visio.md fortasse tractum novum portat.

RE-ENTRY: hoc phase-log (LEGATI arcus totus + shakedown) +
silva/phase-log.md cauda (rung 5 INTENTIO + scala honesta) +
legatus.worklog.md + mcp-legati-spec-v2.md + memoria (MEMORY.md
lineae officina/tsv + officina-project.md narratio LEGATI).

## LEGATI INSTRUMENTUM V — INCLUSIONES (2026-07-14)

Demanda ex debrief rung 5 eodem die (quaestio "quis includit
legatus.h?" awk responsa; excubitor-custos versionem clausurae in
omni editione capitis iam respondet; residens graphum pro vigilia
IAM onerat = regula duorum transita). NAVIS: tools/call
"inclusiones" {via} -> tres partes: includit (directi, ordo
inclusionum plagulae, praetermissa notata), includitur ab (directi,
ordo canonicus), clausura reversa (includentes transitivi = RADIUS
EDITIONIS; calculus idem quo excubitor/vigilia; lista XL-capta,
numerus exactus semper).

CONSILIUM: lectio disci per petitionem (exemplar diagnosticae -
nulla cache, nulla staleness; tabula ~500KB, ms). Interfacies
stabilis si umquam calida fiet et cache meret. Via ignota grapho ->
nuntius + indicium "in disco est - tabula vetustior?" si stat
invenit. CAUTIO vigiliae gratis per _mcp_textum_respondere.

BARRAE: aureae 249/249 (tools/list V; piscina.c directi;
legatus.h clausura (3) exacta; via ignota); suita 12/12; sondae
vivae per legatus.sh -mcp: nexus_ordines.h (includentes 3 =
legatus + ordines + percursus) et silva.h (clausura 48, lista
capta "et aliae 8"). Binarium praestructum - reconexio /mcp
instrumentum novum statim fert.

DEBRIEF: adhibita emitte/grep (recon sectionis MCP), impulsus
(lexicon utime praeexsistens re-flagratum - non meum), aureae
tmpfile exemplar re-usum sine attritu. FRUCTUS: exemplar
_vigiliam_construere (ambulatio linearum tsv) verbatim re-usum.
ASPERITAS: nulla nova. DESIDERATUM: batch-symbolum manet (tituli
plures uno ictu); charta cum commentario ducente (praecedens:
hover macronis corpus legit) - ambo parca.

## LEGATI INSTRUMENTUM VI (CORPUS) + VIGILIA SEMEL-PER-EPOCHAM (2026-07-14)

Demanda ex debrief commentarii eodem die: exemplar "grep-pro-
corpore" frequentissimum sessionis = instrumentum deerat. NAVIS
corpus {titulus}: fons definitionis VERBATIM nomine - commentarium
ducens + declaratio TOTA (extenta octetorum nodi radicis in charta
ad tempus iudicii - silva_nodus_extensionem in radicem
pater-ascensam; eadem lectio verbatim qua commentaria). Definitio
.c prae prototypo; sine corpore, declaratio capitis (contractus);
macris corpus #define (linea prima - PARCUM NOMINATUM: corpus
macronis plenum modo MCP postulat parsuram ex _recensere, contractus
alter); simillima in fallendo. Tectum CC lineis. Refactura:
_titulus_vivus/_ignotum_respondere/_macro_respondere ex symbolo
extracta (communia); _commentarium_capere -> _extentum_viae_capere
(generale), _verbatim_appendere cum tecto parametrico.

VIGILIA: monitum LSP "LEGATUS IPSE STALUS" in OMNI publicatione
lectorem obtundebat (debrief: ~12 repetitiones identicae una
sessione). Nunc: plagulae clausurae propriae SEMPER (editio rem
peiorem facit), aliae SEMEL PER EPOCHAM staleness
(stalus_nuntiatum; epocha nova = quivis transitus FALSUM->VERUM,
ambabus sedibus flip). CAUTIO MCP immutata (pars responsi, sparsa).

BARRAE: aureae 269/269 (corpus definitio integra + typo-simillima;
tools/list VI; vigilia: phantasma alterum extra clausuram QUIETUM
+ legatus.c in clausura MONITUM, ambae directiones); suita 12/12;
sondae vivae: corpus chorda_aequalis (definitio 300-316 verbatim),
corpus CREDO_VERUM (arcus macronis). Binarium praestructum.

DEBRIEF: adhibita impulsus (×1 hoc fasce: sedes vocationum
_commentarium_capere post renominationem - lista omnium IV sedium
gratis), aureae, sondae -mcp. FRUCTUS: refactura symboli sine
regressione (aureae 252 tenebant). ASPERITAS: nulla nova.
DESIDERATA: corpus macronis plenum (parcum supra); cetera vacua.

## FALLAX IUDICIS SANATA + VIA DISAMBIGUATOR (2026-07-14, sero)

Duo tractus ex debrief phase-A (tria incendia fallacis, sedes
lectionis grep-atae):

① INVENTIO CAPITUM NOVORUM: radix altior quam parcum nominabat -
praeparator_caput_stalum tempora capitum NOTORUM sola comparabat;
caput RECENS NATUM invisibile AMBOBUS modis (MCP quoque, non solum
LSP). Sanatio elegans: DIRECTORIA in tempora_capitum eadem
(plagula nova/deleta/renominata mtime parentis pulsat - POSIX;
stat in directoriis fungitur; ansa examinis IMMUTATA - introitus
directorii ut introitus capitis). Commemoratio ANTE percursum
(creatio durante ambulatione proximo examine detegitur). LSP:
_contextum_reaedificare ex _didsave extractum (ordo rigidus C11
(1)(2)(3) communis); didOpen nunc caput_stalum examinat ->
reaedificatio ante iudicium. MCP gratis per _aetates_custodire.
Probatio: praeparator-gradu (caput fictum + utime directorii
[granularitas secundi!] -> stalum detectum -> reaedificatio ->
basename resolvitur). Fenestra secundi-eiusdem manet (mtime
granularitas) - parcum nanosecundarum vetus tegit.

② VIA DISAMBIGUATOR: symbolum/corpus argumentum 'via' OPTIONALE
(suffixum, limite '/' - exemplar vigiliae congruentiae); tituli
multi-definiti (_ch SEPTEMDECIES definitum; statica per plagulas)
nunc certe eligibiles; in fallendo "sedes notae" enumerantur
(auto-docens, VIII tectae). _mcp_instrumentum argumentum alterum
optionale accepit (schema sine necessaria). INVENTUM AUREAE:
principale non idoneum specimen - MACRO est, ordines functionis
'main' titulantur (aurea commentata).

BARRAE: 282/282 (capita-nova probatio; corpus+via _ch e XVII;
via ignota -> sedes notae); suita 12/12; sonda viva _ch per
probatio_silva_semantica.c = corpus rectum e XVII. Reconexio
/reload-plugins + /mcp instrumenta nova fert (vigilia
semel-per-epocham iam VIVA visa post reload priorem: monitum unum
mundum in editione clausurae, non undecies).

DEBRIEF: adhibita impulsus (×3: prototypum deesse, sedes sex
argumentorum enumeratae, praeparator.h include deesse - OMNIA ad
editionem capta), awk super tsv (diagnosis principale-est-macro
uno ictu), sondae vivae. FRUCTUS: impulsus post reload QUIETUS
factus - semel-per-epocham vivum. ASPERITAS: probatio LSP-fluxus
pro capitibus novis impossibilis (tmpfile praescriptum discum
mutare nequit - semen quartum parci sonda-una-ictus); probatio
praeparator-gradu substituta honesta. DESIDERATUM: nihil novum.

### ADDENDUM ANTE COMPACTIONEM II (2026-07-14, nocte)

Post-meridiem + vespera uno spiritu: legati instrumenta V+VI
(inclusiones, corpus) + commentarium-in-chartis (accessor silvae
commentarium_ducens = consumptor primus pinnae commentorum) +
vigilia semel-per-epocham + fallax iudicis SANATA (directoria in
tempora_capitum) + via-disambiguator + PHASE A TABULARII
(vendor/sqlite3 + sigillum + scrinium - vide
project-specs/tabularium-gradus.md, quod etiam scalam integram +
decisionem nuclei smaragda-C + reductores machinulae portat).
OMNIA VIVA-VERIFICATA per clientem verum.

SIGILLA: omnia commissa praeter silva/phase-log.md (INTENTIO
macro-domesticum-in-alieno, tractus proximus). Residentes recentes
(reload post fallax-sanata).

RE-ENTRY: hoc phase-log (fasces hodierni V) + silva/phase-log cauda
(INTENTIO examen nova) + tabularium-gradus.md + legatus.worklog +
scrinium/sigillum worklogs + memoria (tabula tractionum ⑥ nova).

## LEGATUS: custos capitum ad didChange (2026-07-17, venatio una sessione)

Classis campi K4 (impulsus falso-positivus "numerus argumentorum
discrepat" in vocationibus rectis probatio_gesta.c) VENATA, REPRODUCTA
DETERMINISTICE, SANATA, PINNATA una sessione. Radix: _didchange_tractare
capita stala numquam inspiciebat - didOpen custodem habebat (2026-07-14),
MCP geminus per _aetates_custodire numquam mentitus; via iudicii
frequentissima sola nuda erat. Caput in disco mutatum sine eventu LSP
(instrumentum Edit caput numquam apertum; fenestra eiusdem-secundi) =
praeparatio mendax in aeternum.

Sanatio: custos caput_stalum in _didchange_tractare POST textum novum
(republicatio reaedificationis textum recentem iudicat - transiens
mendax nullus; collocatio prima ANTE textum transientem verum-sed-
molestum pariebat). Pinna: probatio_capita_nova gradus alter -
stratum PLAGULAE (caput notum rescriptum, utime deterministicum);
295/295, suitae 12/12.

Lectio probationis: fluxus publicationum LSP = ultima-vincit; scriptum
reproductionis primum publicationem PRIMAM legit et sanationem mortuam
declaravit. Exhauri ad silentium.

Residua nominata: fenestra eiusdem-secundi (parcum mtimes
nanosecundorum - detector identitate secundi-granularis); custos
stratι petitionum (hover inter mutationem disci et didChange proximum
- exemplar MCP ad introitus LSP); harnessum transcriptorum
interpositorum (parcum, naturale ad LEGATUSD).

INSTRUMENTA: corpus (praeparator_caput_stalum/_contextum_reaedificare/
_praeparationem_struere - navigatio tota per legati, greps nulli fere);
vigilia ipsa bis in venatione flagravit (editio quae residentem
senescebat) - strata staleness DUO orthogonalia demonstrata: binarium
(vigilia) et photographia capitum (hoc insectum).

## LEGATI CORPUS TYPEDEF-OPACUM: INTENTIO (2026-07-17)

Pull: desideratum 01KXS3EXS6 (remaining half). corpus
{SilvaSemantica} returned the one-line typedef (`nomen structura X
X;`) instead of the struct body sitting on the next 60 lines — the
house typedef-opaque idiom resolves to the TYPEDEF symbol card, and
struct TAG definitions never become cards at all (tags are not
symbols).

ROOT CAUSE (two layers):
1. silva: `_tag_tractare` in-situ completion never repoints
   `tag.declarans` — the forward-reference sighting (the typedef
   line) owns the identity seat forever. Audit: declarans has TWO
   consumer roles, both diagnostic POSITIONING (_declarans_typi,
   CAMPI_PARCATI seat); nominal identity is the interned pointer,
   never a cross-sighting declarans compare. Repointing at
   completion is safe and strictly better (form diagnostics land on
   the body that has the members). Definition-wins — the same
   philosophy as the symbolum prototype-shadow fix.
2. legatus: `_extenta_ex_semantica` builds the typedef card from
   the SYMBOL's root node only. Fix: for SYMBOLUM_TYPEDEF cards,
   follow s->typus (strip QUALIFICATUS) to a completed
   STRUCTURA/UNIO/ENUMERATUS, pater-climb its (now
   definition-pointing) declarans to root; if that root differs
   from the typedef's root and yields a valid extent in this fons,
   repoint the card's corpus/lineae/commentarium to the DEFINITION
   root. Type-directed, not name-matched — `nomen structura Alia
   Mea;` works too. Single-declaration idiom (body inside the
   typedef root) = same root = untouched, byte-identical behavior.

Enum note: enum definitions always allocate fresh (declarans
already correct) and C89 forbids incomplete enums — struct/unio is
the live path; the legatus walk covers ENUMERATUS anyway.

Bars: silva suite + examen_vectis (positioned EXSPECTA pins reveal
any diagnostic-seat moves; moves TO the definition = re-pin as
improvement); amalgamare VERIFICATUM; legatus probatio + new
split-idiom scenario (corpus extent = struct body lines); MCP
one-shot pipe smoke on corpus {SilvaSemantica} before the resident
reload.

## LEGATI CORPUS TYPEDEF-OPACUM: RELATIO (2026-07-17)

Shipped in one chunk, two layers exactly as the INTENTIO drew them:

1. silva `_tag_tractare`: in-situ tag completion now repoints
   `tag.declarans` to the DEFINING node (definitione praelata). The
   forward-reference sighting had owned the identity seat forever;
   consumer audit held — declarans's only roles are diagnostic
   positioning (_declarans_typi, CAMPI_PARCATI), nominal identity is
   the interned pointer. Form diagnostics now land on the body that
   has the members. VECTIS TENET untouched (no pinned position
   moved); amalgamare VERIFICATUM; silva 31/31.

2. legatus `_extenta_ex_semantica`: TYPEDEF cards follow s->typus
   (QUALIFICATUS stripped) to a completed STRUCTURA/UNIO/ENUMERATUS
   and repoint corpus/lineae/commentarium to the definition root —
   guarded by root-differs + valid-extent-in-fons (cross-file
   definitions abstain honestly). Type-directed, so `nomen structura
   Alia Mea;` resolves too; the single-declaration idiom sees the
   same root and stays byte-identical. The typedef's leading comment
   survives unless the definition carries its own.

Live smoke (one-shot -mcp pipe, pre-reload): corpus {SilvaSemantica}
= silva_c89_semantica.h:425-494, the struct's own doc comment + all
members verbatim — the desideratum's exact wish. Bars: legatus
probatio 300/300 (two new scenarios: typedef-opacum returns a body
member, uni-declaratio intact); officina 12/12; suite drives the
engine E2E through legatus_currere.

INSTRUMENTA: adhibita — corpus/emitte for reading legatus's own
resolution path, nexus row checks for probe world-truth, the
one-shot -mcp pipe (first use as a smoke instrument — cheap and
resident-independent, worth remembering); asperitates — none new;
desiderata — none. Resident needs relink+reload to serve the fix
(vigilia is already saying so, correctly).

## SONDA UNA-ICTUS: INTENTIO (2026-07-17)

Pull: desideratum 01KXJ2K1Z9 (four demand seeds — the most mature
instrument gap). The hand-rolled stdio LSP probe, committed once:
a fresh in-process engine run (legatus_currere over tmpfiles — the
probatio pattern, NOT a subprocess), scripted sequence initialize →
didOpen(disk content, JSON-escaped via the aedificator) →
[-servare didSave] → shutdown/exit, then read ALL output and print
the LAST publishDiagnostics for the file. Last-wins is dissolved
STRUCTURALLY (run-to-EOF = every publish present, take the last) —
the lesson that burned the first capita repro script becomes the
instrument's shape. Surface: ./officina/sonda.sh <via> [-servare]
[-crudum]. Output examen-style rows via:linea:columna [gravitas/
fons] nuntius; -crudum prints every publish raw. Build: shares
legatus.sh's build dir + objects verbatim, compiles only sonda.c
(instrumenta/principalia/). Probatio helpers duplicated (~60 lines,
consolidate-later precedent = praeparator birth). Bar: known-answer
live runs — clean lib file = 0 rows; a domesticum-carrying file =
its exact census rows; -servare on a header exercises the rebuild
path. v1 = one file, didOpen/didSave only; scripted didChange
transcripts stay named at LEGATUSD.

## SONDA UNA-ICTUS: RELATIO (2026-07-17)

Shipped in one sitting: sonda.c (~330 lines, principalia) +
sonda.sh (build-dir shared verbatim with legatus.sh — only the
main is new). Bars all green, known-answer:
- lib/piscina.c → diagnostica 0, publicationes 1, exit 0.
- lib/arbor_praeparator.c → SIX rows line-identical to the census
  through a DIFFERENT pipeline (3× codex 58 at 2896/2927/2954 +
  the 2 standing codex-61 sentinels + 1 implicit call) — a free
  LSP-vs-examen differential, first run. Severity mapping visible
  (domesticum→nota, suspectum→cautio).
- include/vigilia.h -servare → publicationes 2 (didOpen + the
  didSave C11 header-rebuild republish), last wins, exit 0.
- nusquam → "plagula illegibilis", exit 2. (Negative test captured
  through a pipe FIRST — $? was tail's; the exit-code law bit its
  own author twice today in probes. Gate on direct capture.)

Design held from INTENTIO unchanged: in-process engine over
tmpfiles (no subprocess, no async), run-to-EOF makes last-wins
structural, -crudum for protocol-level 0-based JSON. Duplicated
probatio helpers as planned (consolidate at praeparator-style
birth if a third twin appears).

Follow-up (small, named): fabrica.tsv binarium row for
build/legatus/sonda — fabrica currently carries Fran's uncommitted
edits, so the row waits rather than riding a mixed commit.

INSTRUMENTA: adhibita — the probatio file was the entire parts
bin (framing helpers, message shapes, engine-driving pattern);
asperitates — none; the aedificator's appendere_evasus_json did
the one genuinely fiddly job (arbitrary file bytes into a JSON
string) in one call. Demand ledger: 4 seeds closed.

## DESIGN B PARS II (praeparator/legatus derivatio): INTENTIO (2026-07-27)

Sequela arcus lexici silvae (silva/phase-log 2026-07-25..27; pars I
= examen refit + percursus, commissa 472160c/9bff7ce). Res mater
01KYBAG1MJ: legati diagnostica eandem plagulam REICIT quam examen
ACCIPIT (processus_posix XXI violationes falsae = probatio
acceptionis huius partis).

PRETIATUM AD SUTURAM (non ex memoria):
- Pin latinae v0.2 SOLVITUR sine opere: saltus definitionis
  macronis per INDICEM plagularum verarum resolvit (_sedes_macronis
  :2294 in l->ordines quaerit, non in provenientia lexici);
  collapsus concatenationis pro POSIX iam hodie sub -posix idem -
  nulla regressio. Lectio sessio.worklog TENET: lexicon UNUM
  concatenatum, numquam alterum (suppressio custodum); cfg
  memset in IV consumptoribus omnibus (crescentia structurae tuta).
- legatus.sh iam -I silva/instrumenta fert ET nexus_ordines.c
  nectit - exemplar exactum pro silva_lexicon.c.

DECISUS:
- praeparator: cfg += fons_plagulae/mensura_plagulae/via_plagulae
  (vanilla C89); textura systematis per silva_lexicon_componere
  (ISO + totum-aut-derivatum + externa), latina POST ut ante;
  externa fracta = praeparatio fracta (0), numquam iudicium mundum.
  Consumptores veteres (sessio, vindex_onerator) intacti - campi
  novi zephyrati = mos vetus exactus.
- legatus: l->praeparatio MANET praeparatio BASIS (init, viae_
  capitum, staleness ut hodie). IUXTA: Xar praeparationum
  derivatarum, pigre, clavis = textus derivatus+externa (scan
  linearis, mensura tum memcmp; paucae praeparationes in sessione
  viva). _praeparatio_pro ad ambas superficies iudicii
  (_analysare_et_publicare; recensio CUM effusore); constructio
  indicis basi manet (symbola, non verdicta - profilum memoriae
  servi finitum a plagulis APERTIS, non a corpore toto).
  Staleness basis sufficit (basis semper vetustissima); reaedificatio
  arbores omnium documentorum demolitur (C11), TUM praeparationes
  derivatas destruit, TUM basim restruit. -posix vexillum = escape:
  basis totum fert, cache circumitur.
- Porta in ortu: probatio praeparator-gradus (plagula POSIX cum
  cfg.fons_plagulae -> violationes 0; sine -> adsunt); acceptio =
  mcp legati diagnostica in processus_posix.c ACCIPE == examen.

## DESIGN B PARS II: RELATIO (2026-07-27)

Navatum: praeparator cfg += fons_plagulae/mensura/via - systema per
silva_lexicon_componere (ISO + totum-aut-derivatum + externa; latina
post, ut ante); systema_posix SEMPER lectus et vigilatus, in
Praeparatio expositus (fons_posix - clavis derivationis
consumptorum). legatus: basis (l->praeparatio) intacta pro signatura
vacua; LegatusPraepDerivata Xar pigre, clavis = textus
derivatus+externa (scan linearis); superficies iudicii ambae
(_analysare_et_publicare + _recensere cum effusore) per
_praeparatio_pro; constructio indicis basi manet (symbola, non
verdicta - memoria servi finita a plagulis apertis). Externa fracta
= diagnosticum syntheticum publicatum (numquam lista vacua munda).
Reaedificatio: derivatae post arbores documentorum, ante basim
(C11). Nexus: silva_lexicon.c in V scriptis (legatus/sonda/vindex/
colloquium/compile_probationes) + III listae generatae cum radice
nova regeneratae.

ACCEPTIO (sonda, via legati vera): processus_posix.c diagnostica
XXI -> 0 (querella originalis 01KYBAG1MJ mortua); tabulariumd_
principale.c diagnostica 4 == examen EXACTE (lineae/columnae/causae
eaedem - superficies tres nunc consentiunt). piscina.c praeparatio
derivata (stdlib.h sectio POSIX est - stipes 182 plagularum, non
mirum). Probationes 311/311 primo cursu (probatio_praeparatio_
derivata nova: sine derivatione diagnostica adsunt, cum ea 0,
externa fracta recusatur); amalgamare officinae VERIFICATUM.

OBSERVATA (non tacta, nominata):
- reactor/tcp_posix "diagnostica 0" per sonda = EXCLUSIO legati
  (_exclusum ANTE iudicium saltat - exemplar prae-iudicii quod
  uncus examinis exuit 2026-07-25). Re-pinnatio listam siccabit et
  plagulae iudicium verum accipient sponte; migratio ad exclusionem
  post-iudicium in legato = opus proprium si umquam dolet.
- vitium unum in aedificatione captum: FONTES_OMNES clang -MM solum
  alit, non nexum - blocus compilationis explicitus deerat (linker
  clamavit, sanatum).

Instrumenta (debrief): adhibita = grep suturarum (macro-index
consumptores), sonda ut probatio acceptionis (via legati VERA sine
daemone), fontes_generare regeneratio, uncus examen-custos (vitium
implicitae declarationis in momento editionis captum - fwd decl
post sedem usus); fructus = pretiatio ad suturam pin latinae
DISSOLVIT (saltus per indicem, non provenientiam - aestimatio
memoriae iterum vicit); asperitates = nulla nova; desiderata =
nulla (exclusio post-iudicium legati supra nominata, non petita).

RELIQUUM ARCUS: re-pinnatio exclusionum (XXXVIII contra XLIII,
sessione recenti, lineae LEGENDAE) - post eam legatus reactor/
tcp_posix sponte iudicabit. Residens legati novus post /mcp
reconnect.

### Addendum (2026-07-27, sessio re-pinnationis): RELIQUUM ARCUS CLAUSUM

Re-pinnatio exclusionum PERACTA - relatio plena in silva/
phase-log.md (RE-PINNATIO EXCLUSIONUM). Officinae propria: UNDA 3
systema_posix.h + auspex_posix ampliatus (TABULA_DIRENT/TERMIOS,
asserta Undae 3; TU verum fcntl.h carens clamavit - porta functa);
praeparator/cursor/fusor/interpretare/vindex + probationes ambae
nunc iudicium verum ACCIPE ferunt (dirent/mman/utime/fcntl sanata);
legatus _exclusiones_onerare formam via<TAB>causa legit ('#'
saltatae, clavis columna prima); probatio exclusionis ad imago.c
re-directa (uuid.c sanata). Suite 311/311. Pinnae XLIII -> VI.
Exclusio prae-iudicium legati nunc minima (VI); migratio ad
post-iudicium adhuc opus proprium si umquam dolet.

## RENOVATIO LEGATI: INTENTIO (2026-07-28)

Board 01KY4185QN (residens legati se ipsum renovet). The pain is
measured: on amalgam-churn days the MCP resident goes stale within
the hour and stays stale until Fran reconnects — the tool is least
trustworthy exactly when most needed. Vigilia already DETECTS both
staleness strata; this arc adds the ACT half. Scope decision (this
session, Fran approved): MANUAL tool only — a `renovare` MCP tool
Claude calls after verifying a CAUTIO; automatic renewal stays
unbuilt (it would inherit the vigilia-false-positive dependency,
01KYD189N6; the manual tool does not, because the caller verifies).

DESIGN (five load-bearing decisions):

1. **Exec the LAUNCHER, not the binary.** vigilia.h doctrine:
   "signum — launcher computat, binarium se ipsum non inspicit";
   aedificator and vigil cannot disagree because only the builder
   computes. Renewal must preserve that invariant, so the resident
   execs `<radix>/officina/legatus.sh -mcp -renatus` (override:
   `-renovator <via>`, for probationes). Free consequence: renewal
   cures FONTES_SUPERANT too (launcher rebuilds), not just
   BINARIUM_NOVIUS.
2. **Pre-flight before exec — exec has no undo.** legatus.sh gains
   `-aedificare-solum` (build, print signum to stdout, exit 0, no
   exec). The handler runs it as a child via processus_exsequi
   (blocking is legal between requests; deadline 120s). Build fails
   → LOUD refusal with stderr tail, resident stays alive stale.
   Only on exit 0 does the exec arm. A fresh-but-broken build can
   never turn "stale but working" into a dead pipe.
3. **Respond, then become.** Handler sets l->renovandum; the main
   loop execs AFTER the response is flushed and the message piscina
   destroyed. The client reads the answer from the old process; its
   next request lands on the new one, same pipe, same PID.
4. **-renatus resume protocol.** The client never re-sends MCP
   initialize (it does not know the server changed). The renewed
   process starts with the initialize-equivalent setup done eagerly
   (factor _mcp_surgere out of the initialize handler) and
   initiatum = VERUM. Setup failure at rebirth → initiatum stays
   FALSUM, honest NONDUM_INITIATUM errors, reconnect cures.
5. **stdin _IONBF in MCP mode.** tabellarius reads over stdio;
   buffered read-ahead could hold a pipelined next request in
   USERSPACE where exec loses it (kernel pipe bytes survive exec;
   FILE-buffer bytes do not). Unbuffered stdin closes the hole
   totally; MCP requests are small, per-byte reads are noise. LSP
   mode untouched (no exec there — reload/lazy-respawn already
   covers it).

Mechanics: exec itself = new lib seam processus_transformare
(execvp-self; returns only on failure — non-fatal: log, clear flag,
keep serving). Test shape: refusal paths (iam recens / probe fails)
engine-tested in batch harness — they never exec; the success path
is integration-tested by fork + pipes with the probatio re-execing
ITSELF as the renewed legatus (-fingere-legatum argv mode), so the
gate proves: exec happened, same pipe answers tools/list WITHOUT
initialize, second renovare reports the new signum. No test seam in
the engine.

Bars: (a) engine scenarios green; (b) integration: renewed process
answers on the same pipe with the new signum, no initialize; (c)
existing legatus suite untouched green; (d) live: Fran reconnects,
Claude calls renovare against a real stale resident on the next
churn day.

## RENOVATIO LEGATI: RELATIO (2026-07-28)

SHIPPED, one session, design held with zero reversals. The MCP
resident can now renew itself: `renovare` verified-stale → launcher
pre-flighted as a child (`-aedificare-solum`: build, print signum,
exit 0) → response flushed → exec `legatus.sh -mcp -renatus` → same
PID, same pipe, fresh binary, fresh signum, initialize-equivalent
setup done eagerly (initiatum carried — the client never re-sends
initialize). Both staleness strata cured (FONTES_SUPERANT rebuilds,
BINARIUM_NOVIUS re-execs). Refusal is loud and non-lethal: a broken
build leaves the resident alive and stale with the stderr tail in
the response; a failed exec logs and keeps serving.

Pieces: processus_transformare (lib seam, execvp-self, FALSUM only
on failure — tabulariumd is the named second consumer);
`-aedificare-solum` in legatus.sh; `-renatus`/`-renovator` flags;
_mcp_surgere factored from the initialize handler; stdin _IONBF in
MCP mode (stdio read-ahead would strand pipelined bytes in the
userspace buffer where exec loses them; kernel-pipe bytes survive);
_mcp_instrumentum accepts NIHIL arg (first zero-argument tool);
doctrine sentence (renovare after a VERIFIED cautio).

BARS: probatio_officina_renovatio 43/43 — refusal paths in the
batch harness (iam-recens; probe-failure with the resident proven
alive after), success path INTEGRA: fork + pipes, the renovator
stub execs the probatio itself as the renewed legatus
(-fingere-legatum), asserting on ONE pipe: old signum in
serverInfo.version → "renovatio parata" + new signum → tools/list
answered WITHOUT initialize → "iam recens" + NEW signum → orderly
EOF exit 0. Suites: officina 13/13, silva 34/34, root 108/108
PLENUS, auspex certified (SIGPIPE == 13 joined the gate),
probatio_processus XIX (transformare failure semantics).

FINDS: (1) fork+stdio law — nothing may run between fork() and the
child branch: a CREDO there ran in BOTH processes and its buffered
progress dot flushed into the protocol pipe after dup2 as
`.{"jsonrpc"...` (42/43 first run; mixed-stream stderr interleaving
initially pointed the wrong way). (2) The vigilia doctrine
("launcher computes the signum") DECIDED the design: exec the
launcher, not the binary — self-hash-at-startup would have broken
the builder/watchman agreement invariant. (3) Lexicon class again:
SIGPIPE/chmod/alarm unknown to the modeled systema — healed in
systema_posix.h + auspex, not pinned.

Instrumenta (debrief): adhibita = mcp legati diagnostica (warm,
edit-time judgment throughout — flagged the three lexicon gaps at
write time), auspex_posix (gate ran twice), compile suites ×4,
grep+Read for seams, processus lib as consumer; fructus = the
diagnostics push on the probatio caught the lexicon class before
any test ran; the -machina root suite verdict read from a FILE
(partial-observation law held); vigilia itself nagged throughout
the arc — correct behavior, editing its own closure, and the nag is
the pain this arc retires; asperitates = nulla nova; desiderata =
tabulariumd self-renewal sibling (TCP daemon shape differs — proxies
+ start-if-absent; processus_transformare is ready for it), and the
CAUTIO-per-commit dedup cognate already named in 01KY4185QN.

Live half of the seal: next /mcp reconnect spawns the
renovare-capable resident; on the next churn day the CAUTIO →
verify → renovare loop closes without Fran touching anything.

## MINUTIAE LEGATI (excussio 2026-07-29): INTENTIO (2026-07-30)

Res 01KYR4AS0N. Four polish nits from the live five-tool shakedown
(2026-07-29) plus one from this morning's warmup, all in
officina/instrumenta/legatus.c except the promotion:

1. **corpus span metadata lies for one-declaration typedef structs**
   (`nomen structura {...} X;` reported 1493-1493 for a 12-line
   body). Root cause READ, not guessed: _extenta_ex_semantica takes
   BYTE extents from the pater-climbed declaration root but LINE
   extents from s->declarans — for a typedef that's the DECLARATOR
   (one line). The typedef-opacum repoint (01KXS3EXS6) already heals
   the two-declaration case; the same-root idiom keeps the
   declarator's line. Fix: recompute linea_a/linea_b from radix_decl
   right after the climb — the lines follow the same root the bytes
   already follow. One builder serves live docs + closed files, so
   one fix heals all consumers. Containment safety:
   _functio_continens is genus-guarded (SYMBOLUM_FUNCTIO only), so
   wider struct/prototype spans are containment-inert; function
   definitions already climb to themselves (declarans = whole node).
   Prototype spans widen 1 → whole-declaration = MORE truthful
   (prototype-shadow queries stay definition-preferred).

2. **symbolum counts usages per file but omits line numbers** — its
   shell twin nexus.sh prints them (`via (2): 898 3861`). Fix: record
   up to VIII lineae per file group during the existing walk, print
   in the twin's exact format, "..." marks overflow. Encounter order,
   not sorted — parity with the twin (which is also unsorted).

3. **vocantes in index order** — sort groups by vocationes
   descending before printing (insertion sort over the three parallel
   arrays; hand-traced BEFORE compiling per the 2026-07-14
   worse-than-worst lesson; strict < keeps equals stable).

4. **simillima misses reasonable guesses** ('legatus_tractare' →
   nothing: similitudo requires SUBSEQUENCE, a substituted tail kills
   the whole query). The shrink-from-right loop already exists
   hand-copied in emitte.c:678 and nexus.c:282; legatus would be copy
   3 → **the rule of two (named at similitudo's birth) fires:
   promote `similitudo_optima_decurtata` into lib/similitudo**
   (shrink query from right until candidates appear, floor III
   codicilli, pure — no piscina, no state) and migrate all three
   consumers. _hover_vicinitas / _workspacesymbol keep plain optima
   (different semantics: vicinity list, not did-you-mean).

BARS: probatio_similitudo rows for decurtata (exact-match short
circuit, substituted-tail rescue, floor); probatio_officina_legatus
pins per nit (typedef-struct span multi-line; usus lines present in
twin format; vocantes descending; ignotum offers simillima for a
substituted-tail guess); suites officina + silva (emitte/nexus
migration) + root (similitudo) all green; amalgam gates untouched by
name (legatus is fontes-side consumer via amalgam — no fontes edits
this arc). Named cost: touching lib/similitudo.c relinks the sweep
tool → first nexus.sh query after = forced -plenus (~60s), amortized.

## MINUTIAE LEGATI: RELATIO (2026-07-30)

Shipped as INTENTIO'd, one sitting. Spans truthful (LegatusOrdo
59-69 live; the pin parses the header's A-B and asserts B > A —
robust to line drift); symbolum usus lines in the twin's exact
format (live: similitudo_optima 11 uses / 5 files with lines — and
the index showed the DAY'S OWN work: emitte.c gone from users,
decurtata's internal call at similitudo.c:188 present); vocantes
descending (live: _tolera_absorbere 3,2,2,2,1...); decurtata
promoted on the rule of two, three consumers migrated, emitte +
nexus live-rescued 'piscina_generare_dynamicvm'.

BARS: legatus 320/320 FIRST RUN; similitudo suite green; root
108/108 PLENUS (144.9s — the 157s creep eased); silva suite exit 0;
amalgama VERIFICATUM (hospes 78/78; also honestly cleared the
pre-existing stale mech_chorda.o — lib/chorda.c mtime bump
yesterday, content git-clean).

FIND (live, named): the greedy shrink stops at the FIRST productive
level — 'legatus_tractare' suggests LEGATUS_* macros (they match at
'legatus_t', 9 chars) and never reaches legatus_currere (matches
only at 'legatus_', 8). Faithful to the hand-written twins'
behavior — the promotion changed nothing — but the improvement is
now nameable: cross-level merge with case/length penalties =
similitudo v2 pull, board-noted, deliberately NOT this arc.

BONUS MEASUREMENT: the feared RADIX_FONTES forced -plenus never
fired — similitudo links into the nexus CLI, not the sweep binary;
the suite-tail heal ran incremental in 0s. The named cost was
over-named.

Instrumenta (debrief): adhibita = mcp legati corpus ×10 (THE recon
instrument — every handler, the extent struct, the card builder read
through it; the §6 warmup call that whiffed on a guessed name became
nit-4's own evidence), vocata (dispatch map in one call), nexus.sh
(the twin whose use-lines format nit 2 copied), Read for what corpus
could not serve, suites -machina from files, renovare ×3 (fori
morning heal + legati mid-arc self-renewal). fructus = root cause of
the span lie found in TWO corpus calls (struct + builder); the crown
demo: the resident renewed itself with the fix and answered the
ORIGINAL shakedown queries correctly, its index already reflecting
the arc's edits. asperitates = corpus 200-line cap cut
_legati_symbolum (241 lines) mid-function — Read covered; the
greedy-level find above. desiderata = nulla nova (meter + contextus
already queued on 01KYR4AS0N).

## SIMILITUDO FUSIO TRANS GRADUS: INTENTIO (2026-07-30)

Follow-on to the MINUTIAE find: decurtata's greedy stop-at-first-
productive-level makes 'legatus_tractare' suggest LEGATUS_* macros
(match at 'legatus_t', 9 chars) and never reach legatus_currere
(matches only at 'legatus_', 8). The level is a hard tier — one
extra matched char of the guess's WRONG TAIL trumps every quality
signal the scorer knows.

HAND-MEASURED against the actual weights (LIMITIS 16 / CONTINUI 8 /
CASUS 1 / HIATUS 3+1): legatus_currere@8 = 80; the macro@9 = 67;
the macro@8 = 73. Two conclusions: (1) RAW MERGE SUFFICES — no
discard-penalty term; case premiums + gap penalties already rank
the clean short match above the sloppy long one. (2) A net-negative
tail match demotes ITSELF (67 < 73) — max-over-prefixes absorbs the
penalty concept for free.

THE COLLAPSE: cumulative score at consumption k in ONE greedy walk
== punctare(prefix_k) EXACTLY (deterministic walk; trailing
candidate chars never score). So the design is not "merge N levels"
but "one walk per candidate, running max past the floor (III)".
Decurtata drops from levels×optima to EXACTLY optima's cost. Purity
intact, signature unchanged, three consumers upgrade for free.

Shape: extract the walk into _ambulare (one body — punctare and the
prefix-max scorer must never drift); extract optima's insertion into
_inserere (shared); decurtata = optima-shaped loop over the
prefix-max score, own NULL/maxima/floor guards.

BARS: existing decurtata pins hold (full-match, piscina rescue,
floor, no-match); NEW natal pin with macro COMPETITORS in the pool —
'legatus_tractare' must rank legatus_currere FIRST; hand-computed
scores asserted where cheap. MCP pins id 7/20 unchanged. Suites root
+ officina + silva; live re-check of legatus_tractare through the
renewed resident (expect legatus_currere first).

## SIMILITUDO FUSIO TRANS GRADUS: RELATIO (2026-07-30)

Shipped exactly as INTENTIO'd — the hand-measurement made the code a
transcription. _ambulare = the one walk body (punctare now a wrapper;
the scorers cannot drift); _inserere = the shared insertion;
decurtata = optima-shaped loop over max-over-prefixes. No penalty
term (measured unnecessary); no allocation; signature unchanged;
cost dropped from levels×optima to exactly optima.

BARS: probatio_similitudo green FIRST RUN including the
hand-computed pins (80/73 exact — with the macro competitors IN the
pool, without which the natal pin would have passed pre-fix too);
officina legatus OMNIA (MCP typo pins id 7/20 hold under merge
semantics); root 108/108 PLENUS; silva suite green.

LIVE, all three consumers: emitte 'dynamicvm' now gives THREE ranked
suggestions where the level-stop gave one; nexus 'legatus_tractare'
→ legatus_currere FIRST, macros demoted; the resident renewed itself
and answered the morning's EXACT warmup whiff with legatus_currere
first — the full circle in one day: warmup whiff → nit → promotion
→ greedy-level find → merge → the same query answers right.

Instrumenta (debrief): adhibita = Read (whole scorer — the arc hung
on reading 20 lines of weights), suites -machina from files, both
shell twins live, renovare (legati mid-arc). fructus = HAND-COMPUTING
the natal case against the real constants BEFORE writing code
collapsed the design (no penalty term, no level loop — one walk) and
turned implementation into transcription; the 80/73 pins then
verified the arithmetic. asperitates = zsh '===' equals-expansion
bit AGAIN (known law) — res 01KYRCJ340 born so the ictus has a home.
desiderata = nulla nova.

## OFFICINA BIBLIOTHECAE: RELATIO (2026-11-02)

Spec project-specs/officina-bibliothecae-spec.md, plan -plan.md (IV
opera), secunda. `#include` is now the interpreter's library
declaration: the closure comes from aedilis (the house build truth),
never a hand list.

- T1 (7174cda5): colloquium.sh linked again (nexus_ordines missing
  since 8bbf97f7 - no gate ran the launcher) + probatio_officina_
  lanceatores, the first gate that RUNS a launcher.
- T2 (280e4f78): officina/instrumenta/bibliothecae.{h,c}. Text with
  #include lines -> radix-relative .c paths via a throwaway scope
  file (a header scope does not contain its own implementation);
  derived twice (posix = what loads; default preference = mac-only
  detection, ORIGO DERIVATUM rule after fenestra.h's corpus
  annotation fooled the first cut). Loud refusals: .m-only header,
  unknown header, vendor, absent object, > 4 MB (silva amalgam).
  bibliothecae_sedem_quaerere streams the 193 MB nexus.tsv.
- T3 (c5388bf2): sessio directive turns resolve + demit each path
  once (oneratae; -plagulae now only an addition). Mid-session load
  links fine (AUDIENDA 1). D2 + the launcher gate dropped their
  five-file lists.
- T4: interpretare without -plagulae finds the function's home in
  the index and loads exactly its closure: fasti_est_bissextilis
  2024 -> 1 in 0.4 s (4 modules) where the whole-lib path took ~30 s;
  piscina_generare_dynamicum -> 1 module. Ambiguous / mac-only ->
  exit 2 naming why. The shell -derivare experiment is gone.

FOUND: the whole-lib fallback (function not in the index) has been
broken for a while - "modulus non additus" with no name; now it says
lib/fenestra_tempus_posix.c (fenestra_dormire): both tempus variants
load and collide. Parked in the ledger; per-header variant choice is
exactly what the resolver does, so the fallback could reuse it.

BARS: officina 17/17 after each task; plants 6 (T2) + 3 (T3) + 1
(T4), all red, all IDEM; examen ACCIPE, formator CONFORMIS / at
baseline, vocabula NOVA 0 throughout.

Instrumenta (debrief): adhibita = silva.planta (10 plants + reruns
to read which sections broke), examen/formator/vocabula per file,
fontes_generare.sh (x2, generated link lists), aedilis via its C API
(the resolver itself), build/nexus.tsv, processus_exsequi_cum for
launcher gates; Read/grep for orientation (should have reached for
legati more). fructus = plants found two mute gates in T2 (per-
resolver scope counter reused names; the origo rule) and proved the
-plagulae seeding in T3 (the "oneratae ignored" plant broke B7 too);
the planta acta file names the broken sections - worth reading every
time, not just the verdict. asperitates = silva.Editio cannot edit
.sh (shell lexing; fell back to Read+Edit); planta overwrites one
acta file, so per-plant section lists need a rerun; examen REICEs a
scratch copy of a tracked file (path-scoped tolerations) - compare
baselines in place, not in scratch. desiderata = a test-visible
count of sessio's library modules ("caput solum" can only assert
acceptance, not that nothing loaded).

## M5 — dorsum nativum aarch64 (secunda, 2026-11-03 →)

INTENTIO: compile medulla to arm64 in memory, per function behind
NATIVUM descriptors, inside machinula's own world (same region,
pointers, layout); the interpreter stays the oracle. Grounding:
project-specs/officina-m5-fundamenta.md; decisions:
officina-m5-interrogatio.md; spec + plan: officina-m5-spec.md,
officina-m5-plan.md (tasks 0-10). Ledger: parcum 01KXJ2NV, opera
"M5 0" .. "M5 10".

- T0: one whole-world resolver, bibliothecae_mundum_totum (posix
  closure of every include/*.h; refused headers are collected as
  omissa, never fatal; sorted, deduplicated; ~8 s, ~350 MiB of
  aedilis parses, held in a throwaway pool). The cursor's world and
  interpretare's IGNOTA fallback both use it (new flag -index <via>
  forces that path in tests); interpretare -plagulae keeps its lib/
  substring scan (explicit choice, fast). The cursor's two 256-entry
  suite loops became one Xar enumerator, _suitas_colligere.
  Result: 453 suites enumerated (was 256, silently), world 309
  modules / 7485 functions / 541086 instructions, 0 nexus fracti
  (was: every suite NEXUS FRACTUS on testa_principale). Omitted
  headers: 127 (92 vendor sqlite in closure, 32 macOS-only .m, 3 too
  large).

FOUND: credo is not interpretable. With linking fixed, 452/453 suites
halt DECIPULA: 442 on getpid in credo's own setup
(_credo_aream_ponere), the rest fork/setenv/signal/opendir and two
macOS-only libraries. credo v2 imports getpid, gettimeofday,
setjmp/longjmp, fork, waitpid, kill, signal, opendir, setenv,
nanosleep... - most cannot be bridged sensibly. The cursor's
differential lane (79/93, 2026-07-24) has been dead since credo v2,
independently of the link bug. Not fixed in T0 (M5's bar does not
use the cursor; A2 put the cursor native lane in M5b): parcum
"credo non interpretabilis" (01M6H28D), with the vendor-softening
idea for mundum_totum noted there. captare re-bless skipped (every
suite stops at getpid). Test "cursor sola" therefore asserts link +
execution ("0 nexus fracti / 1 suites"), not PRAETERIIT.

BARS (T0): bibliothecae 11/11, lanceatores 6/6; plants 3 (variant
posix -> NIHIL, dedup disabled, enumerator re-capped at 256), all
red, all IDEM; examen ACCIPE, formator CONFORMIS / under baseline
(cursor.c 8 -> 7), vocabula NOVA 0. Correction to the header text:
lib/testa.c is NOT in the world - it is the macOS window shell
(includes fenestra.h, .m-only), so testa.h is rightly omitted; the
section "mundus totus" carries signum gravis (350 MiB > 256 MiB).

### T1 — typed call sites (B4) — 2026-11-03

Header approved by Fran as presented (MEDULLA_TYPUS_AGGREGATUM =
MEDULLA_TYPUS_NUMERUS kept). Medulla now carries, per call, every
argument's limen type (MedullaFunctio.operanda_typi, parallel to the
operand stack) and the fixed count of a prototyped variadic call
(argumenta_fixa; -1 otherwise); parameters carry a limen (aggregate
params stay i64 registers); EXTERNUM symbols carry a MedullaSignatura
from semantica (prototyped declarations only). Text grammar (sealed
vocabulary §IV-VI amended): `T operand` arguments, `aN` / `hKxT` /
`rN` / `rhKxT` limen types, ` ...` split, `externum` lines after
`modulus`. HFA detection recursive (struct sum / union max / arrays),
size-checked. machinula reads the call-site type first (old param
fallback kept for the untyped builder); conexio refuses discordant
signatures (extern/extern or extern/definition), naming the symbol,
via a private side table (public Conexio mirror untouched).
interpretare's wrapper and hospes emit typed text; hospes calls both
new rows (81/81).

Deviations from the plan text: (1) the parser has no causa string, so
the malformed-line test asserts NIHIL + line number (a causa needs a
new out-param on medulla_textum_legere - public API, not in the
header); (2) "argumenta_fixa 2 on $externa" contradicted the approved
header (-1 = non-variadic) - the test follows the header; (3) no f32
builtin exists (C89 has no sqrtf), so "f32 immediatum" calls an
interpreted f32 function - meaningful because machinula now prefers
the call-site type; (4) a fourth plant was added (conexio check
disabled).

World unchanged: 309 modules / 7485 functions / 541086 instructions,
0 fractae; no signature conflicts across the corpus.

BARS (T1): officina 18/18 suites, amalgamare VERIFICATUM (hospes
81/81); goldens re-pinned (aggregata, statica changed; scalaria,
fluxus identical) - diffs only vocare/functio/externum lines, read;
plants 4 (dumper drops types -> textus; variadic split +1 ->
demissio, caught first by the aggregata golden; f32 call-site type
as raw bits -> machinula, caught first by the vocationes fixture;
signature check off -> conexio), all red, all IDEM; examen ACCIPE on
13 files; formator at or under baseline.

### T2 — arca static slot (E14), float branches (E15), census (E17) — 2026-11-03

Header approved by Fran. ARCA no longer moves the stack cursor:
machinula lays out every arca of a function at freeze time
(_arcas_disponere: an offset per ARCA instruction, region size and
largest alignment on the plana), _tabulatum_impellere reserves the
region right after the registers in the same bump, and ARCA returns
base + offset. An arca in a loop yields the same slot (the peak had
grown 16 bytes per iteration: 112 -> 16096 over 1000); each recursion
frame has its own. A non-immediate size halts "arca sine magnitudine
immediata". demissio: every branch condition goes through
_conditionem, which adds `inaequalis.fT x, 0.0` for f32/f64
conditions (si, dum, fac-dum, per, ternarius, && and || operands);
-0.0 is now false. Both contracts written into vocabularium §III.

E17 census (decision for Task 7, details in officina_demissio.worklog
2026-11-03): over fusor -textus lib/ (430 modules / 11992 functions),
the only s32-written registers reaching a 64-bit use are 129 shift
counts (blake2b, argon2id, sigillum) - correct C, harmless on aarch64
(LSLV/LSRV/ASRV take the count mod 64). Zero other sites. Task 7
therefore refuses "registrum s32 in usu 64" by name, with the shift
count operand exempt; no sxtw.

Deviation from the plan text: the census outcome is the zero-sites
branch PLUS a named exemption (shift counts) that the plan's two
branches did not foresee. "arca recursio" passed before the change as
well (the old bump gave distinct addresses too); it guards the new
layout against a per-function (not per-frame) slot.

BARS (T2): officina 17/17 suites (same count as T0), amalgamare
VERIFICATUM (hospes 81/81); no golden changed; cursor TABULA identical
to T0 (452 decipulae, 1 sistera, 0 nexus fracti / 453; STDOUT 0
DIFFERUNT); plants 2 (ARCA bumps the cursor again -> "arca in ansa"
FRACTA, apex 144 -> 16128; inaequalis emission skipped -> "ramus
-0.0" FRACTA), both IDEM; examen ACCIPE on 4 files; formator at or
under baseline; vocabula NOVA 0.

### T3 — codificator_a64, the A64 encoder library (G22-23) — 2026-11-03

Header approved by Fran, with four additions to the plan's text:
FP-register loads/stores (LDR_FP_IMM, STR_FP_IMM, LDP_FP, STP_FP -
Task 9 keeps d8-d15 callee-saved and spills float intervals), the
CodificatorA64Conditio and CodificatorA64Modus enums the plan named
but never defined, and the register-31 rule (SP in ADD/SUB_IMM,
logical-immediate Rd and memory bases; XZR elsewhere). 64 formae.
Field use per forma is a comment block above the struct (UBFM/SBFM:
immediatum = immr, translatio = imms; FMOV_GEN: translatio =
direction; SCVTF..FCVTZU: translatio = FP width; FMOV_IMM: immediatum
= imm8; pairs: rm = Rt2).

lib/codificator_a64.c: one validating encoder per instruction class,
range-checked before the word is built (no silent truncation, no
silent SUB-for-negative-ADD). bitmask: smallest repeating period,
popcount, then the left rotation that brings the run to bit 0 (at
most 64 tries) - simpler than the LLVM shifted-mask arithmetic and
obviously exhaustive. constans: MOVN when more 0xFFFF chunks than
0x0000, else MOVZ, then MOVK (<= 4 words; no ORR-bitmask shortcut,
YAGNI). Emitter: contiguous word buffer (doubling in the piscina,
because codificator_a64_verba hands out one pointer), labels in a
Xar, branches re-encoded at finire with the byte distance; an unset
label or an out-of-range distance -> FALSUM + causa naming word,
label and distance.

Golden: probationes/fixa/codificator_a64/semen.tsv (273 hand rows, 66
of them "!causa" refusals) + 5334 bitmask + 256 FMOV generated rows
-> tools/codificator_a64_oraculum.sh -> aurum.tsv (5863 rows, 5797
words from `clang -cc1as -filetype asm -show-encoding`). Re-pin is
byte-for-byte stable (cmp IDEM, twice). Gates never call clang.

Suite probatio_codificator_a64 (credo v2, root): "aurum" (every row;
every forma has a row), "bitmask omnes" (all 8192 N:immr:imms triples
decoded by the suite's own DecodeBitMasks: 5334 valid 64-bit and 1302
32-bit patterns round-trip; 0, ~0 and junk refused), "fmov omnes"
(256 imm8 through the suite's own VFPExpandImm; 0.0, -0.0, 0.1, 32.0,
0.0625, 1.03125 refused), "constans" (10 values, exact word counts,
hand-simulated MOVZ/MOVN/MOVK, every word present in aurum), "notae"
(b.ne forward, b backward, cbz at +1048572 and -1048576, one word past
the edge -> FALSUM + causa, unset label -> FALSUM).

Deviation from the plan text: none in substance. The plan's "~30
formae" comment was wrong (64). The 4-field-overloads above are
documentation of the approved struct, not new fields.

BARS (T3): suite red first (stub, 0/5), green 5/5; root suite 463/463 (393 s);
plants 3 (bitmask rotation +1 -> "bitmask omnes" 9/10 and
"aurum" FRACTA; LDR scale dropped -> "aurum" FRACTA; fixup sign
flipped -> "notae" FRACTA), all IDEM; examen ACCIPE on 3 files;
formator CONFORMIS (formatted in-tree); vocabula NOVA 0 (47 A64
mnemonics and field names added to the glossary as permitted terms).

### T4 — memoria_exsecutabilis, the executable-memory layer (F18-19) — 2026-11-04

Header approved by Fran with three changes to the plan's text:
sigillare returns b32 (FALSUM for a range outside the region; write is
closed either way), a requested address of ZEPHYRUM means "any", and
the size must be a whole number of 16 KiB pages (refused, not
rounded). lib/memoria_exsecutabilis_macos.c is the only house file
with MAP_JIT, pthread_jit_write_protect_np and sys_icache_invalidate:
one hinted mmap (no MAP_FIXED), refusal + unmap if the kernel places
it elsewhere; aperire/sigillare flip the per-thread JIT write switch,
sigillare also invalidates the icache for the range.

Suite probatio_memoria_exsecutabilis (credo v2, root): "scribere
sigillare vocare" (movz w0,#42; ret -> 42; out-of-range seals FALSUM),
"rescribere" (same address rewritten to return 7, 200,000 calls, plus
20,000 alternating 7/9 rewrites), "locus optatus" (base == hint
0x280000000000; second reservation there NIHIL + causa; free and
reserve again; bad sizes refused), "furca" (child runs the code, exit
status 42).

Deviation from the plan text: examen REICE'd the library - its system
lexicon (silva/fontes/systema_posix.h) lacked PROT_EXEC, MAP_JIT and
the two functions. Added them (sys/mman.h section + sections pthread.h
and libkern/OSCacheControl.h), certified in officina/auspex_posix.sh
(plant MAP_JIT 0x0801 -> DISSENTIT, restored). The five Apple API
words went into oratio's tolerated set by deliberate regeneration
(Android precedent); the diff also drops three already-vanished words.

BARS (T4): suite red first (stub, 0/4), green 4/4; officina 17/17;
root 464/464 (311 s); plants 2 (invalidation removed -> "rescribere"
FRACTA in the plan's 200,000-call loop: staleness is real on this
hardware; hint check removed -> "locus optatus" FRACTA) + 1 certifier
plant, all IDEM; auspex_posix CERTIFICATAE; examen ACCIPE on 3 files;
formator CONFORMIS (systema_posix.h at its HEAD baseline 17);
vocabula NOVA 0.

### T5 — officina_medulla_fluxus, medulla analyses (G24) — 2026-11-04

Header approved by Fran (the plan's text; one forced rename: the
parameter `registrum` is the latina.h macro for `register`, now
index_registri). officina/fontes/officina_medulla_fluxus.{h,c}:
successors from the terminator's block operands, predecessors
(ascending, deduplicated), iterative DFS (reachability, postorder,
back edges), natural loops (depth; same header merged), backend order
= RPO with each loop body pulled contiguous behind its header,
liveness by iteration in postorder, intervals as [min, max] covers of
block-boundary liveness plus every use and def, call positions for
live-across-call. Call arguments are read from the operand stack.
Never writes the function.

Suite probatio_officina_fluxus (officina, credo v2), all expectations
hand-computed in tables: "praedecessores" ($dum_probat, 11 blocks),
"ordo" (order 0 1 2 5 7 4 6 3 8 9 10, loop depths, flat-index map
incl. out-of-range, unreachable @insequens_1 absent and its temp never
live), "iunctura" (%t1 written in two blocks -> [3, 10]), "usus sine
definitione" (%u defined on one path -> from 0), "vocationem transit"
(%c crosses; argument-only %b and call result %d do not), "pactum"
(fluxus/omnia/summa/aggregata text identical after computare).

Deviation from the plan text: the plant "ramus successors swapped ->
praedecessores FRACTA" cannot fire (pred sets are order-free); it
breaks "ordo". Added "second successor dropped" for praedecessores.
No aedificatio.stml change yet (no launcher uses the module until
Task 6); the amalgam picked it up through its generated source list
(fontes_generata.h regenerated; officina.h unchanged).

BARS (T5): suite red first (stub, 0/6), green 6/6; officina 18/18 (17
+ the new suite); amalgamare VERIFICATUM (hospes 81/81, nm 0); root
suite 463/464 - probatio_http_vocatio flaked under load (connection
counts in its redirect sections; alone 3/3 green; filed 01M6KJ58);
plants 3 (b/c swapped -> "ordo"; second successor
dropped -> "praedecessores" + downstream; later defs ignored ->
"iunctura" only), all IDEM; examen ACCIPE on 3 files; formator
CONFORMIS (in-tree); vocabula NOVA 0 (postordo/rpo renamed).

### T6 — NATIVUM + effugium: PAUSED after prep — 2026-11-04

State: header approved by Fran (below); lexicon prep committed
(888bfbc5a: real struct sigaction union form, siginfo_t, stack_t +
sigaltstack, ucontext/mcontext pc+fp, SA_/SS_/SIGSTKSZ, sigsetjmp/
siglongjmp - all certified by officina/auspex_posix.sh). Nothing else
of T6 is in the tree. Ledger: opus M5 6 stays susceptum.

Why paused: twice, a response writing the effugium implementation
(the trampoline / entry / escape code in officina_effugium.c) was cut
off by a safety classifier - not a tool error. The assistant will not
regenerate that content. Open decision for Fran: (1) Fran writes the
effugium layer and the assistant does the machinula wiring, define,
build list, tests, plants and gates; (2) leave M5 paused; (3) revisit
the plan's native path first. Tasks 7-10 all build on T6.

Approved header (plan text + two additions):
- officina_effugium.h as in the plan (OFFICINA_NATIVUM_LOCUS
  0x2FFFF0000000UL, _MENSURA 0x10000000UL; EffugiumGenus REDDITUM/
  SALTUS/VITIUM; EffugiumFructus; EffugiumArgumenta; parare, area,
  vocare, salire), PLUS:
  - `s32 officina_effugium_installationes (vacuum);` - how many times
    sigaction installed the handler (1 after parare, however often
    called) - the plan's RF4 test needs it;
  - officina_effugium_area returns NIHIL before parare.
- officina_machinula.h: machinula_nativum_ponere as in the plan; NOT
  added to the amalgam's public officina.h yet (no hospes row needed).
- officina_conexio.h: CONEXIO_SIGNUM_NATIVUM 4 (index = entry address).
- Handler chains to the previous action (incl. credo's); SIG_DFL or
  SIG_IGN -> reset and re-raise.

Scope decided for T6:
- NATIVUM arm marshals register-class scalars only (ints -> x, f32/f64
  -> d as bit patterns; f32 in the low half), typed from the call
  site's MedullaTypusLiminis. Untyped argument -> halt (the plant).
  Aggregates, > 8 of a class (stack), variadic calls, %reditus -> halt
  naming Task 8 (the plan gives them to Task 8, incl. the entry thunk
  side).
- Return: x0 canonicalised by the call's typus; f64 = d0 bits; f32 =
  low 32 bits of d0.
- SALTUS -> MACHINULA_VITIUM with codex = trap code; VITIUM ->
  MACHINULA_VITIUM, nuntius naming signal and pc. Machinula reusable.
- Native top function in aperire/currere: called directly (params
  zero), result typed by the function's typus_reditus (found via the
  symbol's modulus_index/index_localis); aperire returns FALSUM with
  genus BENE (already finished; not steppable).
- Indirect-call signum check must accept NATIVUM. Only aperire and the
  VOCARE arm read a FUNCTIO descriptor's index (checked).
- Process-global state: own permanent piscina inside parare (credo
  section piscinas die after each section); altstack static.
- Trampoline occupies [0, 0x1000) of the area; hand-written test code
  goes after it. An extra test section exercises the trampoline's
  stack-word copy (stack args are otherwise first used in Task 8).
- officina/compile_probationes.sh RADIX_FONTES needs "codificator_a64"
  and "memoria_exsecutabilis_macos".

Step split agreed with Fran (one T6 commit at the end):
1. area + trampoline + vocare + salire (no signals) - tests: native
   return through the trampoline, stack words, salire -> SALTUS.
2. fault handler (once, on sigaltstack, chaining) - tests: null load
   -> VITIUM and process survives; installationes == 1; plant:
   handler not chaining.
3. machinula seam - the plan's "nativum vocatum" (use an f64 argument
   so untyped marshalling fails the plant), "nativum principale",
   "saltus" (reuse after halt), "transitus iteratus" (10^6 calls,
   constant stack apex); plant: untyped args.

### T6 — resumed 2026-11-12 (Fable 5.2): steps 1 and 2 written, UNCOMMITTED

Question was whether the effugium layer could be written at all after
the two cut-offs on 2026-11-04. Answer: yes - officina_effugium.c went
through in full, both the trampoline/entry/escape (step 1) and the
fault handler (step 2). No cut-off, nothing reworded to get there.

In the tree, not committed (T6 is one commit at the end, on Fran's word):
- officina/fontes/officina_effugium.{h,c}: header as approved (+
  OFFICINA_EFFUGIUM_TRAMPOLINUM 0x1000). Trampoline emitted with
  codificator_a64 at offset 0 (frame 32 bytes, x19/x20 saved, stack
  words copied below sp rounded to 16, d0-d7, x8, x0-x7, blr, x0:x1 +
  d0-d3 stored). vocare = sigsetjmp(.., 1) then trampoline; previous
  ambitus saved/restored (nesting). salire = pending result +
  siglongjmp; abort() when no call is pending. Handler for SIGSEGV /
  SIGBUS / SIGILL on a static sigaltstack, installed once in parare;
  pc inside the area and a call pending -> VITIUM (signal, pc, fp);
  anything else chains to the previous action (SA_SIGINFO handler
  called; plain handler called; SIG_DFL/SIG_IGN restored and the
  handler returns so the instruction re-faults under it).
- officina/probationes/probatio_officina_nativum.c: 10 sections
  (parare, reditus, registra integra incl. x8 -> x1, registra
  fluitantia d0-d7 -> d0-d3, verba stivae with an odd count, saltus +
  reuse, vitium null load with pc = entry+4 + reuse, instructio
  illicita SIGILL, installationes == 1, catena to the suite's own
  earlier SIGSEGV handler). 10/10, also under CREDO_ORDO mixtus:1/7/42.
- Plants, 11, all red: unrounded stack size; x8 not loaded; salire
  codex lost; one d result only; pending result altered; chain removed
  (HANGS - the fault re-executes forever; killed); area bounds not
  checked (HANGS); signal number lost; SIGILL not installed;
  installation repeated. Two reds are hangs, not failures.
- officina/compile_probationes.sh RADIX_FONTES += codificator_a64,
  memoria_exsecutabilis_macos.

OPEN, and why the worktree's officina suite is 18/19 right now:
officina/fontes/*.c are the amalgam's roots, so the new file pulls
itself, codificator_a64 and memoria_exsecutabilis_macos into
officina.c. Three static-name collisions fixed on the way (mine
renamed; `_causam_ponere` in lib/memoria_exsecutabilis_macos.c ->
`_memoriae_causam_ponere` by renominare -via, lib touched). Then the
exclusion generator stops: "nomen inclassificabile:
codificator_a64_constans" - the two new libs have no exclusion-list
entry in fontes_politica.sh (excludenda_pro / BASES), so their unused
functions cannot be pruned. fontes_generata.h is regenerated (18 + 18),
officina.c is NOT, so every launcher that needs a fresh amalgam fails
(probatio_officina_lanceatores FRACTA; the other 18 suites green).
Decision needed: add policy entries for the two libs (the plan's Task
7 puts them in the launchers anyway), or keep effugium out of the
amalgam until step 3 wires machinula to it.

Not done: step 3 (machinula seam: NATIVUM arm, machinula_nativum_ponere,
CONEXIO_SIGNUM_NATIVUM, "nativum vocatum" / "nativum principale" /
"transitus iteratus"), and the plan's Task 9 test of a native fault
inside a credo suite.

Lesson for plants that can hang: run the suite in its own session and
kill the group on timeout; a leftover spinning test holds
officina/build/cursor.sera and every later run waits 600 s on it.

### T6 — step 3 + amalgam, same day (2026-11-12): COMPLETE, UNCOMMITTED

Amalgam (Fran: add the policy entries): fontes_politica.sh
excludenda_pro + bases_excludendae gained codificator_a64 and
memoria_exsecutabilis_macos; fontes and excludenda regenerated (117
names, 6 rounds); officina.c VERIFICATUM, hospes 81/81. The four
launcher root lists in officina/aedificatio.stml (colloquium, cursor,
fusor, interpretare) gained officina/fontes/officina_effugium.c right
after machinula - their scripts compile every officina/fontes object
but link libs only from the generated list, so without it they failed
with `_codificator_a64_creare` undefined.

Step 3, the machinula seam:
- officina_conexio.h: CONEXIO_SIGNUM_NATIVUM 4 (index = entry address).
- machinula_nativum_ponere(m, titulus, introitus): flips the
  descriptor in place, like the AEDIFICATUM binding. FALSUM for an
  unknown name or a non-function.
- _nativum_vocare: arguments by the call site's limina - ints to x,
  f32/f64 to d as raw bits (f32 in the low half), classes counted
  apart. Halts (VITIUM, message names it): untyped argument, aggregate
  or %reditus, variadic call, more than 8 of a class. Result by the
  call's typus: x0 canonicalised; f64 = d0 bits; f32 = low 32 bits.
  SALTUS -> VITIUM with codex = trap code, nuntius "nativum: saltus ex
  codice nativo"; VITIUM -> "nativum: signum N ad pc 0x..."; unprepared
  effugium -> "nativum: effugium non paratum".
- VOCARE arm: NATIVUM branch; the indirect-call signum check accepts it.
- machinula_aperire on a NATIVUM top function: called directly, result
  typed by the function's typus_reditus (found through the symbol's
  modulus_index / index_localis, since the descriptor's index is now
  the entry); halitus BENE, returns FALSUM (finished, not steppable).
- machinula_nativum_ponere is NOT in the public officina.h yet.

Tests: probatio_officina_nativum now 16 sections - the ten above plus
"nativum vocatum" ($f(f64, s32) native: fcvtzs + add -> 42; before the
flip the interpreted body returns 0), "nativum principale" (currere 42;
aperire FALSUM with codex 42), "nativum saltus" (VITIUM codex 7, then
$alter -> 42 on the same machinula), "nativum vitium" (null load,
message names the signal, machinula reusable), "nativum argumenta
nimia" (9 ints -> halt), "transitus iteratus" (10^6 calls from an
interpreted loop = 1000000, stack apex equal to the 10-call run,
installationes == 1). 16/16, also CREDO_ORDO mixtus:3/11. A Regio has a
fixed base, one per process at a time: the suite keeps it in a static
and a per-section purgare destroys it (a section that aborts on
CREDO_NECESSE would otherwise starve every later one - seen).
Plants, 6, all red: arguments marshalled without types; the 8-int
limit lifted; SALTUS treated as a return; trap code lost; native main
result dropped; nativum_ponere accepting an unknown name.

State: officina 19/19, probatio_memoria_exsecutabilis and
probatio_codificator_a64 green. Not yet run: commissio and the gates it
owes (lib/ touched -> radix and more), fusio. Not done by design: the
plan's Task 9 "vitium et credo" (a native fault inside a credo suite).
Next in the plan: Task 7 (backend I, `interpretare -nativum`).

### T7 — backend I (dorsum) + `interpretare -nativum` — 2026-11-12/13: COMPLETE, uncommitted until Fran's word

Header approved by Fran 2026-11-12 (plan text + OfficinaDorsumSaltus:
the trap code a stub carries, (genus << 32) | index). Built in five
steps, each reported.

officina/fontes/officina_dorsum.{h,c}:
- Refusal pass first; whatever is not emitted is refused BY NAME and the
  function stays interpreted. Exact strings: "functio variadica",
  "operatio <op> nondum nativa", "vocat $<f> interpretatum" (callee not
  compilable, a builtin, or mutual recursion), "registrum s32 in usu
  64"; others are prefixed "dorsum:" and name the plan task.
- Allocation: linear scan over medulla_fluxus intervals. x9-x15 for
  intervals that do not cross a call, x19-x28 for the rest and overflow;
  x16/x17 scratch; x0-x2 free inside an instruction (used by division
  and trap stubs). Spill = lowest loop-depth weight, then furthest end,
  into 8-byte frame slots. NOT covered by a failing test (changes which
  register is spilled, not the result).
- Frame: stp x29,x30,[sp,#-16]!; mov x29,sp; sub sp; used callee-saved
  and spill slots at [sp + 8n]. Registers read before any definition
  are zeroed in the prologue (F13).
- Width model: 32-bit-and-narrower types use W forms (upper half zero);
  the interpreter's canonical sign-extended word is NOT kept. Therefore
  E17: a register written by a signed <= 32-bit op and read at 64 bits
  is refused; exempt = shift count, ramus. Comparison results,
  extendere results and immediate movere are full canonical words.
- Selection: movere, add/sub (imm12 form when it fits), mul, neg, and/
  or/xor/not, shifts, six comparisons signed and unsigned, cmp + ramus
  folded to cmp; b.cond when the result's interval is exactly [def,
  ramus use], salire/ramus with fall-through to the next block in
  dorsal order, extendere/amputare/narrow movere, direct calls (<= 8
  integer args), division and remainder with checks, sistere.
- Calls: callees are compiled first (closure), entry address loaded
  into x16; self-recursion uses the function's own future entry (the
  area cursor). machinula_nativum_compilare then flips every compiled
  function of the machinula.
- pc map per function {byte offset, flat index}, binary search.

machinula:
- machinula_nativum_compilare (owns one OfficinaDorsum per machinula).
- A native halt is decoded from the trap code; frames are rebuilt by
  walking the native x29 chain (return address - 4 -> the caller's
  vocare; caller positioned at index + 1 like an interpreted caller),
  up to 256 frames. Kind, message, frame count and every frame's
  position equal the interpreted run. The VOCARE NATIVUM arm now
  advances the caller's instructio before the call for the same reason.

Deviations and finds:
- Plan test said INT_MIN / -1 halts. The interpreter only did so for
  s64. Fran 2026-11-13: fix the interpreter (officina_machinula.worklog
  has the entry); backend emits the check at the type's width.
- T5 bug: medulla_fluxus_transit_vocationem returned FALSUM for a
  parameter live across a call that is the function's FIRST instruction
  (initium == the call's use position). Fixed (<=) with a new case in
  probatio_officina_fluxus; nothing consumed the function before T7.
- machinula_nativum_compilare was written in step 3, not 5 (halt parity
  needs a machinula that owns its dorsum).
- One live dorsum per code area: a second starts at
  OFFICINA_DORSUM_INITIUM and overwrites the first. Stated in both
  headers; a test tripped on it.
- Amalgam: static names share one namespace - _e/_movere/_recusare
  renamed in dorsum.c; R_ZR -> R_NULLUM, _comparatio_plicabilis ->
  _comparatio_plicanda for the word lint.

Tests: probatio_officina_nativum 34 sections (16 from T6 + 18 for the
backend: recta, bitorum, ante definitionem, effusio, parametra,
constantes, recusatio operationis, fixturae fluxus, summa, ramus,
comparationes, ansae, arithmetica, divisio, sistere, latitudo,
vocationes, recusationes). Every backend section runs the same code
interpreted and native and compares. probatio_officina_lanceatores
gained "interpretare -nativum" (fasti_est_bissextilis 2024 -> "1",
exit 0, "nativum: ... compilata"; piscina_generare_dynamicum ->
"nativum recusatum: vocat $malloc interpretatum", exit unchanged).
Plants: 43 across the five steps (8 + 8 + 11 + 3 for the overflow
ruling + 12 + 1; backend, machinula, fluxus, interpretare). 42 red, 3
of those by hanging rather than failing; 1 was equivalent, not a fault
(overflow check on 32-bit, before the ruling). Two
plants first survived and exposed weak tests, both fixed: a dropped
call-result move (callee left the value in the same temp) and
middle-frame positions (parity compared only top and bottom).

Known limits: narrow (8/16-bit) return extension is emitted but no
test fails without it; mutual recursion refused; frames beyond 256
truncated; 8/16-bit arithmetic refused (C promotes, so it should not
occur - not measured); floats, memory, data, builtins, aggregates,
indirect and variadic calls are Tasks 8-9.

What real code does today: `interpretare -nativum fasti_est_bissextilis`
compiles; fasti_dies_in_mense is refused ("operatio locus nondum
nativa"), piscina_generare_dynamicum ("vocat $malloc interpretatum").
credo is still far from native: it needs Task 8's memory and host calls.

Lesson: a hand plant in a source that a LAUNCHER builds by mtime must
not be restored with the old mtime if the launcher ran during the
plant - the binary built from the planted source looks newer and is
kept (lanceatores stayed red until the source was touched).

### T8 — backend II: memory, built-ins, calls, aggregates — 2026-11-13: COMPLETE, uncommitted until Fran's word

INTENTIO: make the native backend useful on real code that touches
memory and the host: arca/legere/scribere/copia/locus, built-in calls,
more than eight arguments, indirect calls, and structs by value under
Apple's AAPCS64 (B5). Done in four steps, each reported to Fran before
the next; one commit.

Header departures Fran approved before the work: (1) the bridge takes
an argument ARRAY, not a generic AAPCS64 signature; (2) float
parameters and returns wait for Task 9; (3) symbol and host addresses
are loaded as constants (the region never moves), not adrp or a
per-area slot table.

RELATIO:

Step 1, memory. `arca` is a static frame slot per instruction (frames
up to 1 MiB, sp adjusted with two imm12); `legere`/`scribere` at every
integer width, signed loads sign-extended to the full word; `copia` is
an inline byte loop, overlap-safe in both directions; `locus` loads
the symbol's address. A hardware fault inside native code gets its
frames rebuilt like a trap. Halt parity is compared only when the kind
is not BENE. NOT done: folding `addere` with an immediate into the
address (moved to Task 10 with the timing work).

Step 2, built-ins. The built-in table gained `purum` (32 pure: 23
integer, 9 float; 29 stateful). Public: machinula_aedificatum_quaerere
/ _purum / _inscriptio, machinula_pons_nativus(aedificatum, argumenta,
numerus, pc, fp) - two parameters more than the approved header (pc
and fp, for halt positions) - and machinula_nativum_machinulam_ponere.
A pure integer built-in with <= 8 integer arguments is called
directly at its libc address; everything else goes through the bridge
as canonical 64-bit words in a frame area (so variadic printf works:
the capture equals the interpreted one). A halt inside a bridged
built-in comes back as DORSUM_SALTUS_PONS.

Step 3, calls. Integer arguments beyond the eighth go on the stack at
natural size and alignment (Apple, not 8-byte slots), in both
directions (interpreted -> native through the trampoline's stack
words, native -> native). Outgoing arguments sit at the bottom of the
frame, spill slots above. Indirect calls load the descriptor: NATIVUM
-> blr; anything else -> DORSUM_SALTUS_INDIRECTA -> VITIUM "vocatio
indirecta non nativa" with the caller's frames (C9's boundary at run
time). Limits: 32 arguments native, 16 through the bridge.

Step 4, aggregates. One classifier (_limen_collocare) walks a limen
list and is used by the prologue, the call site and the outgoing-area
sizing; machinula's _nativum_vocare repeats the same rule in C:
- %reditus <= 16 B: nothing is passed; the callee keeps a 16-byte frame
  slot, %reditus is its address, `redde` loads x0:x1 from it; the
  caller stores exactly N bytes into its destination (8/4/2/1 pieces
  with lsr between). The destination address is parked in the first
  word of the bridge area across the call - its register need not
  survive the call.
- %reditus > 16 B: the address in x8.
- aN <= 16 B: one or two CONSECUTIVE x registers, loaded with exactly N
  bytes; if they do not fit, the whole aggregate goes on the stack
  (8-aligned) and the remaining x registers stay unused. The callee
  stores register words into a frame slot; for a stack aggregate the
  parameter is simply the address in the caller's outgoing area.
- aN > 16 B: the address of the caller's copy, as an i64.
- HFA: refused, "dorsum: aggregatum fluitans (Opus IX)".

Tests: probatio_officina_nativum 42 sections (34 + fixturae memoriae,
memoria, aedificata, argumenta multa, indirecta, chorda reddita,
aggregata, aggregata hospitis). "aggregata hospitis" was not in the
plan: the other sections compare the backend with the interpreter, and
both could be wrong the same way, so there clang is the judge - real C
functions taking and returning structs are installed as NATIVUM
descriptors and called from interpreted and from native code, and
backend-compiled functions are called from C through typed function
pointers. Two T6/T7 tests changed meaning: nine integer arguments no
longer halt (the ninth is read from the stack), and a call through a
pointer compiles. lanceatores: piscina_generare_dynamicum and
fasti_dies_in_mense now compile; the refused example is
color_srgb_ad_linearem ("dorsum: reditus non integer (Opus IX)").

Plants: 53 (11 + 11 + 11 + 20). 51 red; 2 in step 2 unobservable
(sign extension of an s32 bridge argument; variadic pure). Some red
ones hang or crash the test process rather than fail (6 hang and 1
bus error in step 4). Weak tests found by surviving plants, all
fixed: a signed 8-bit stack parameter hidden by a later
re-extension; spill slots overlapping outgoing arguments (needed a
caller that spills); a dropped indirect-call result (needed a saved
destination register); a missing x1 load on return (the test
function's second word equalled its incoming x1 - it now swaps).

Finds:
- `registrum` is a latina macro: a struct FIELD named so does not
  compile. Field is index_x.
- A native callee returning a small struct writes its own slot; the
  interpreter writes the caller's slot directly. After a halt midway
  the caller's memory differs between the two (status comparison does
  not look at memory).
- A built-in that returns a struct through the bridge is refused; none
  seen in use.
- An indirect call to a built-in through a pointer takes the same
  named halt as an interpreted target; untested.

Known limits carried on: floats and HFA (Task 9); credo still not
native (traps on getpid in _credo_aream_ponere); address folding and
adrp (Task 10); mutual recursion refused; 8/16-bit arithmetic refused.

### T9 — backend III: floating point and faults — 2026-11-13: COMPLETE, uncommitted until Fran's word

Four steps, each reported and approved separately (tests first, then
implementation, then plants).

Departures from the plan, approved by Fran before step 1:
- Float constants: FMOV-immediate when it encodes, otherwise the bit
  pattern in x17 and `fmov`. No literal pool.
- Out-of-range float -> integer: the interpreter does not check either
  (both saturate in practice). Recorded, not a named difference.
- Deep recursion is a named difference: interpreter "stiva vocationum
  exhausta (recursio?)" / "stiva exhausta", native "stiva nativa
  exhausta".

Step 1, floats inside a function:
- A second register class in the same linear allocator: d16-d29
  temporaries, d8-d15 for values that cross a call, d30/d31 scratch.
  f32 uses the S forms.
- A medulla register has no type. Its class (x or d) is collected
  from its definitions and every use is checked; a register used both
  ways is refused by name ("registrum classis mixtae", "registrum
  fluitans in usu integro", "registrum integrum in usu fluitante").
- Comparisons are ordered (MI, LS, GT, GE, EQ, NE): NaN gives false
  for everything but `!=`, as values and folded into branches.
- fluitare / integrare / dilatare / artare, loads and stores, float
  registers read before definition zeroed.
- Interpreter fix, done on my own judgment following the division
  ruling and reported: integer -> f32 went through f64 and rounded
  twice. For a 64-bit integer with more than 53 significant bits that
  differs from C's `(float)x` (2^60 + 2^36 + 1 gave 2^60, C gives
  2^60 + 2^37). The interpreter now converts directly. Machinula
  worklog.

Step 2, float arguments and returns:
- d0-d7, counted separately from x0-x7; past the eighth on the stack
  at natural size (f32 4 bytes), interleaved with integer stack
  arguments. Returns in d0 / s0.
- Pure float built-ins (sqrt, pow, fabs, floor, ldexp, atof ...) are
  called at their libc address. Built-ins with state take float
  registers through the bridge as bit patterns and return floats the
  same way (strtod; printf with floats held in registers).
- The interpreter's own call into native code (_nativum_vocare) used
  to halt at more than eight float arguments; it now follows the same
  stack rule.
- `interpretare -fons <via>`: the world from ONE given source file at
  any path, no index. Added because the launcher test needs a refused
  example and no scalar library function is refused any more (about
  100 sampled). Fixture fixa/nativum/recusanda.c: mutual recursion.
  color_srgb_ad_linearem is now the "compiles natively" example.

Step 3, float structs (HFA, 1-4 members of one float type):
- Members in consecutive d registers. If they do not fit, the whole
  struct goes on the stack and the remaining d registers stay unused.
- On the stack the struct is aligned to its MEMBER size and takes its
  EXACT size (three floats: 12 bytes, alignment 4). Read off clang's
  assembly before writing the rule; integer structs (T8) use 8-byte
  words.
- Returned in d0-d3, including four doubles (32 bytes, not via x8).
- _nativum_vocare follows the same rule in both directions.

Step 4, faults:
- Frames rebuilt from the x29 chain are flagged; the halt report
  prints them as `nullus @initium+1 [nativum]`.
- The signal handler records the fault address, sp and x30. A fault
  address within [sp - 64 KiB, sp + 1 MiB + 64 KiB) means the host
  stack is exhausted (memory around sp is always mapped otherwise) ->
  VITIUM "stiva nativa exhausta". The process lives (alternate stack)
  and native code runs again.
- officina_dorsum_positio maps prologue pcs to the function's first
  instruction (it returned FALSUM, so a fault in the opening `stp`
  lost every native frame). officina_dorsum_ante_tabulatum says
  whether the frame record is not yet written; then the direct caller
  is taken from x30.
- Test helper for Task 10: _classem_conferre -> COLLATIO_AEQUALE |
  COLLATIO_DIFFERT | COLLATIO_MACHINULA_STRICTIOR with a named reason
  ("memoria": the interpreter checks every access; "recursio": the
  interpreter counts frames).

Tests: probatio_officina_nativum 51 sections (42 + fluitantia, nan,
fixturae conversionum, limina fluitantia, fluitantia hospitis,
fixturae vocationum, aggregata fluitantia, nullus, stiva exhausta).
clang is the judge again for float calls and float structs: C
functions (13 floats; 9 integers + 9 floats + a char + an f32; float
structs in registers, on the stack, returned) are called from
interpreted and native code, and backend functions are called from C
through typed pointers. Older tests that changed: two refusal tests
use 16-bit arithmetic as the still-refused operation; the T8 "float
struct is refused" assertion now expects it to compile; the
vocationes fixture compiles $geminare first (it is called through a
descriptor - the T8 limit). "stiva exhausta" is marked gravis: the
INTERPRETED unbounded recursion peaks near 432 MiB (the native run
uses the 8 MiB host stack).

Plants: 19 + 15 + 14 + 8 = 56, all red in the end (some hang or kill
the test process). Weak tests found by surviving plants and fixed:
narrow integer sources of fluitare (only out-of-range immediates show
the extension); a float -> i8 result hidden by a later re-extension;
float zero-init (needed a native caller that dirties temporaries); a
float struct consuming a single d register (needed a float struct in
registers followed by another float). Three plants in step 2 are
caught ONLY by the clang sections (seven d registers in the backend,
the same in the interpreter, f32 as 8 bytes on the stack): native
calls native consistently under them.

Outside officina:
- silva/fontes/systema_posix.h: siginfo_t was opaque; the handler
  reads si_addr and examen refused. It now has its real Darwin shape,
  certified in auspex_posix.sh (size and four offsets; the fourth was
  added because two plants hid behind alignment).
- Glossary: strictior.

Finds:
- `fluitans` is a latina macro; a local array named so does not
  compile (my slip in the launcher test).
- "vitium et credo" (RF5) is checked against the suite's own prior
  handler, not inside CREDO_NON_RUIT: this suite installs
  _tractator_prior before the escape layer, so a forked child that
  faults in host code jumps to a stale sigjmp_buf and hangs.
- Not observable, so not planted: S or D width of a float register
  move; 8 bytes read or written for an f32 stack slot in the present
  argument orders; a pure float built-in forced through the bridge.

Known limits carried on: a stack overflow inside libc or the bridge
(pc outside backend code) goes to the prior handler and kills the
process; a wild pointer that faults within about 1 MiB of sp reads as
stack exhaustion; restored frames capped at the innermost 256; float
structs to built-ins through the bridge go by address, untested;
ramus on a float register and residuum on floats refused; credo still
not native; mutual recursion refused; 8/16-bit arithmetic refused;
address folding and adrp (Task 10). lib/processus_posix.c shows five
examen suspects (killpg, setpgid absent from the lexicon) - not from
this work, left alone.

### T10 — the C set, the timing pair — 2026-11-14: COMPLETE, uncommitted until Fran's word

Four steps, each reported and approved separately (surface, tests,
implementation, plants).

The C set found nothing to fix. Every function in fixa/scalaria.c
(7) and fixa/fluxus.c (4) already compiles natively; 67 rows (edges
0, +-1, INT_MIN, INT_MAX, NaN for the float parameters) all class
AEQUALE, none MACHINULA_STRICTIOR, none DIFFERT. Plan steps 2 and 3
("fix what the C set exposes") were empty.

Tests:
- nativum "scalaria C", "fluxus C" (53 sections now): the golden
  fixa/*.medulla (pinned byte-for-byte to the C by the demissio
  suite) plus a generated driver module, one `$c_K` per row; each row
  runs interpreted, then again after every function is compiled,
  through _classem_conferre. Named exclusions: summa(INT_MAX) never
  ends; salit(n <= 0) never ends or takes 2^31 steps.
- lanceatores "fasti nativa": fasti_est_bissextilis for 1900, 2000,
  2023, 2024, 2100, 2400, with and without -nativum. Placed here, not
  in the native suite as planned: lib/fasti.c needs the include world
  only the launcher builds.
- lanceatores "onera mensurae": the three workloads both ways against
  values computed with clang outside the tree.

Launcher (interpretare):
- `-tempus`: `[tempus  cursus N us  compilatio M us]` on stderr;
  machinula_currere only, and the native compile (CLOCK_MONOTONIC).
- `-fons` with `-plagulae`: the given file AND the named lib files
  (fasti_ansa.c calls fasti_est_bissextilis).

New: officina/mensura_nativa.sh [-cursus N] and three workloads in
probationes/fixa/nativum/ (fasti_ansa.c, nucleus_integer.c,
nucleus_memoria.c).

Plants: 13, all red in the end. The C set alone caught signed `>`
emitted as unsigned (no older section did). An unordered float `<`
survives the C set (fluita returns NaN on either branch) and is
caught by "dorsum nan" - a property of the fixture, left alone. Two
weak assertions fixed: the timing line was checked for presence
only; run time (interpreted) and compile time (native) must now be
non-zero.

Finds:
- A static (hic_manens) array of non-const pointers passed to a
  helper is a credo violation in examen ("status inter sectiones
  manet"); the tables of function names are automatic now.
- `NAN_...` as a macro name is a new word for the lint ("nan");
  renamed NON_NUMERUM_PARARE.
- bash 3.2 under `set -u`: expanding an empty array is an error;
  the script appends options only when present.

Not done, not planned in T10 though the T8/T9 entries said "Task
10": address folding and adrp. They are optimizations with no
measurement asking for them yet; filed with the other backend
leftovers (ledger 01M7DG3Z).

## M5 — dorsum nativum aarch64: RELATIO (2026-11-14)

M5 is complete (tasks 0-10; T0-T5 from secunda, T6-T10 from quinta).
Medulla compiles to arm64 in memory, one function at a time, behind
NATIVUM descriptors inside machinula's own world; the interpreter
stays the oracle and everything not compiled keeps running
interpreted.

THE MEASURED PAIR (spec VI.9; Apple M2, launcher built -O0, median of
5, time = machinula_currere only, `./officina/mensura_nativa.sh`):

| workload | interpreted ms | native ms | ratio | interpreted instructions | compile ms |
|---|---|---|---|---|---|
| fasti_ansa (fasti_est_bissextilis, years 1..10^6) | 186.5 | 7.34 | 25.4x | 19 932 510 | 0.06 |
| nucleus_integer (bitwise CRC32, 10^6 bytes) | 1022.3 | 29.81 | 34.3x | 126 999 736 | 0.05 |
| nucleus_memoria (insertion sort, 4096 structs) | 1070.8 | 19.58 | 54.7x | 116 066 731 | 0.07 |

So native is 25x to 55x faster than the -O0 interpreter on these
three, and the interpreter runs 107-124 M medulla instructions per
second here. This replaces every earlier estimate, none of which had
a source (fundamenta fact 25):
- "~30-60x slower than native" (officina_machinula.worklog.md, the
  headroom note) - the nearest; it was a guess for a polished
  interpreter;
- "native ~2-4s x 100-200" (this log, line 901) - too high for this
  backend;
- "~150x" (conversation 11-02) and 300-600x (implied by lapifex
  numbers) - not supported.
The comparison is against THIS backend (linear scan, constants
loaded, no address folding), not against clang -O2; the gap to
optimized native code is still unmeasured.

What exists after M5:
- T0 one whole-world resolver; T1 typed call sites; T2 arca as a
  static slot, float branches, the E17 census;
- T3 codificator_a64 (encoder, clang as gold); T4
  memoria_exsecutabilis (MAP_JIT in one house library); T5
  officina_medulla_fluxus (analyses beside the canonical walk);
- T6 NATIVUM descriptors, the entry thunk and the escape (faults in
  native code become VITIUM halts, the process lives);
- T7-T9 the backend: integers, branches, memory, data, calls among
  native functions, 61 built-ins (direct or through the bridge),
  more than eight arguments, variadic calls, indirect calls,
  aggregates and float aggregates under Apple AAPCS64, floats, and
  halt reports that mark native frames;
- T10 the C set, the timing pair, this table.
Bars at the end: native suite 53 sections, officina 19/19.

Named limits (refused by name or left as differences): callbacks
and any native -> interpreted call; mutual recursion; 8/16-bit
arithmetic; residuum on floats and ramus on a float register;
out-of-range float -> integer unchecked on both sides; deep
recursion a named difference ("stiva nativa exhausta"); a stack
overflow inside libc or the bridge kills the process; credo v2
suites are not interpretable, so not native either (parcum
01M6H28D).

M5b, filed as desiderata: callbacks (01M7DG3J), re-entrant machinula
(01M7DG3N), the cursor native lane (01M7DG3S), sessio caching
(01M7DG3W; compile cost is ~0.06 ms per function, so measure start-up
first), backend leftovers incl. address folding and adrp (01M7DG3Z).

## 2026-11-14 — M5b I.1: setjmp / longjmp in the interpreter

INTENTIO: credo v2 leaves a failed section with longjmp; without the
pair no root suite can run interpreted (plan `officina-m5b-plan-1.md`,
task 1).

RELATIO: `setjmp` and `longjmp` are built-ins of the machinula. The
record lives in the caller's `jmp_buf` (six 64-bit words). Stale and
garbage buffers halt by name ("longjmp: ambitus obsoletus" /
"insanus"). The backend refuses a function that calls either
("dorsum: aedificatum interpretis solius"); new public predicate
`machinula_aedificatum_interpretis`. Details and the reasons for the
frame serial and the `saltus_factus` flag: machinula worklog.

Departure from the trial code: the call site skips its own
bookkeeping after a jump (flag) instead of longjmp compensating the
instruction index.

Tests: fixture `saltus.medulla` (-> 42), section "saltus obsoletus"
(interpreter, 22 assertions), section "saltus recusatus" (native, 15).
Plants: 18, all red (5 of them by hanging: a wrong resume loops
forever). One survivor on the first pass (count < 1 had no test of
its own) fixed with a new case.

Cursor sweep after the task: `0 praeteritae | 0 exitus mali | 1
sisterae | 475 decipulae | 0 vitia | 0 ruinae / 476` - unchanged, as
expected: every suite still stops at `getpid` (task 2).

## 2026-11-14 — M5b I.2: directory, environment and identity built-ins

INTENTIO: after I.1 every root suite stopped at `getpid`; credo and
the temporary-volume code also need `lstat`, `opendir`/`readdir`/
`closedir`, `rmdir`, `setenv`, `unsetenv` (plan task 2).

RELATIO: the eight built-ins are in. The program's `DIR*` is a block
in the region holding the copied entry; the host handle is kept
host-side (machinula worklog). Bad handles halt by name; the three
writing calls are refused in a session by name.

Departures from the plan, told to Fran: no auspex change (dirent was
already certified); `getpid` not yet refused in sessions (waits for
the process flag of I.3); leftover directories close in
`machinula_ansas_claudere`; the launcher test `cursor.sh -custodia
-sola probatio_piscina` is deferred to the task where that suite
first passes (custodia is covered in-process instead).

Tests: sections "aedificata directorii" and "aedificata directorii
custodita" (77 assertions each). Plants: 15, all red; four survived
the first pass (two stale-errno cases, a handle accepted while
another directory is open, one that did not compile) and were closed
with new cases.

Cursor sweep after the task: `92 praeteritae | 2 exitus mali | 45
sisterae | 325 decipulae | 2 vitia | 1 ruinae | 9 tempora | 0 nexus
fracti / 476`. Stdout lane: 0 equal, 32 differ, 58 without golden, 2
excluded (goldens are stale; task 8). Next stops: volumen_temporarium
83, memchr 72, sizeof SISTERE 45, pipe 17, vld1q_u32 16, fork 15.
Not yet looked at: 9 timeouts (>30 s), 1 crash (probatio_silex,
signal 11), 2 null-pointer halts, 2 bad exits.

## 2026-11-16 — M5b I.3: process built-ins and the child mark

INTENTIO: credo's CREDO_NON_RUIT / CREDO_NON_PENDET fork a child,
wait for it and read its status; after I.2 fifteen suites stopped at
`fork` (plan task 3). Task 4 needs to know, in the host, whether it
is running in such a child.

RELATIO: nine rows (`fork`, `waitpid`, `kill`, `nanosleep`, `_exit`,
the four status readers), `machinula_est_proles`, and a fourth
session flag `MACHINULA_RECUSARE_PROCESSUS` (machinula worklog has
the reasons). `probatio_piscina` is the first credo suite to PASS
whole under the cursor (168 assertions, 210271 instructions).

Departures from the plan, approved by Fran: the process rows and
`getpid` are refused under a flag of their own, not SCRIPTURAS;
`_exit` outside a child is a BENE halt (it would end the host);
`kill` passes any pid through; `fork` does not flush.

Not done here: the launcher test `cursor.sh -custodia -sola
probatio_piscina -> PRAETERIIT` promised in I.2 for "the task where
that suite first passes". It passes now without custodia (the
launcher section "cursor sola" asserts PRAETERIIT and exit 0), but
under custodia it halts at lib/credo.c:1780 on the host pointer
`getenv` returns (desideratum 01M7EKXS9M9VPZBE0Z7EGT0AQ8). The
custodia test waits for that.

Tests: machinula sections "aedificata processuum" (23), "proles"
(5), "processus recusati" (23); nativum section "processus nativus"
(fork, waitpid and `_exit` from compiled code). Plants: 27, all red,
source restored byte-identical.

Cursor sweep after the task: `97 praeteritae | 4 exitus mali | 46
sisterae | 314 decipulae | 2 vitia | 1 ruinae | 12 tempora | 0 nexus
fracti / 476`. Stdout lane: 0 equal, 34 differ, 61 without golden, 2
excluded. `fork` is gone from the stops (was 15). Next stops:
volumen_temporarium 89, memchr 87, sizeof SISTERE 47, pipe 17,
vld1q_u32 16, exp 8, hospitium_creare 8, strcat 7, socket 7. Not yet
looked at: 12 timeouts (were 9), 4 bad exits (were 2), 1 crash, the
null-pointer halts.

## 2026-11-16 — M5b I.4: the cursor - one suite by path, honest children

INTENTIO: a halt inside a forked child must never read as a pass
(spec IV "a false pass", B2; fundamenta fact 8). And the cursor
needs to run one suite file by path so fixtures outside
`probationes/` can be driven (plan task 4).

RELATIO: `cursor.sh -plagula <via>` and the child rule
`_prolem_finire` are in (cursor worklog has the reasons). Three
fixtures in `officina/probationes/fixa/cursor/`; two have native
stdout goldens beside them, pinned by the new `captare.sh -fixa`.
`probatio_credo_processus` passes under the cursor (SEGV and SIGKILL
both seen).

Departures from the plan, approved by Fran: a BENE halt in a child
leaves with the program's own code and prints no table row (the plan
covered only non-BENE halts); the undeclared-function case is a
third fixture without a golden (`probatio_fixa_decipula.c`,
`getppid`) because native passes there; goldens have a regenerating
command instead of being made by hand.

Tests: launcher sections "cursor plagula", "cursor proles", "cursor
decipula", "cursor plagula absens", "cursor credo processus" (26
assertions; suite 172). The red run was stopped after ten minutes:
the old cursor ignored `-plagula` and ran the whole sweep per test.
Plants: 9 (8 in cursor.c, 1 in the machine's `fflush(NIHIL)`), all
red, sources restored byte-identical.

Cursor sweep after the task: `96 praeteritae | 3 exitus mali | 46
sisterae | 313 decipulae | 2 vitia | 1 ruinae | 15 tempora | 0 nexus
fracti / 476`. Stdout lane: 0 equal, 33 differ, 61 without golden, 2
excluded. Against I.3 (97):
- `probatio_credo_processus` VITIUM -> PRAETERIIT (the fix).
- `probatio_credo_volumina` PRAETERIIT -> EXITUS 1: the I.3 pass was
  FALSE - six children halted on `volumen_temporarium` and left with
  code 42, which credo read as normal exits. Now red, honestly.
- `probatio_xar` PRAETERIIT -> TEMPUS: same instruction count
  (2529790391), 28.8 s in I.3, 40.8 s alone today with the machine's
  load average near 7. `probatio_cyclotomia` (22.5 s) and
  `probatio_contractio` (26.1 s) crossed the 30 s line the same way.
  Noise of the ceiling, not a change in the interpreter; the 30 s
  default is too close to these three for a ratchet (matter for I.8).
The I.3 histogram of stops counted stray rows printed by forked
children (memchr 87, volumen_temporarium 89); the honest numbers are
volumen_temporarium 83, memchr 74, sizeof SISTERE 46, pipe 17,
vld1q_u32 16.

## 2026-11-16 — M5b I.5: pure built-ins II and the assert hook

INTENTIO: after I.4, 74 suites stopped at `memchr`; `strcat`,
`strrchr`, `exp`, `ceil`, `fputs`, `fgetc` and the house assert hook
were the other shared stops of the two censuses (plan task 5).

RELATIO: eight rows are in - five pure (libc address for compiled
code), `fputs` / `fgetc` through stream handles, and
`_systema_assertio_fracta` (machinula worklog has the reasons).

Departure from the plan, approved by Fran: a failed assert halts
SISTERE, not VITIUM, so that in a forked child it dies by SIGABRT as
the native program does (I.4's rule). Spec C5 (pure rows without a
hand function) checked: it does not hold with the table as it is;
the existing pattern was followed.

Tests: one shared fixture
`officina/probationes/fixa/machinula/pura_altera.medulla`; machinula
section "aedificata pura II" (51 assertions, suite 371), nativum
section "aedificata pura II" (70, suite 1305: interpreted, compiled,
again - equal). Plants: 18, all caught; one (`fputs` falsely marked
pure) first HUNG the native suite, so the table checks were moved
ahead of native execution and made fatal - it now fails cleanly.

Cursor sweep after the task: `138 praeteritae | 5 exitus mali | 80
sisterae | 230 decipulae | 2 vitia | 1 ruinae | 20 tempora | 0 nexus
fracti / 476`. Stdout lane: 0 equal, 41 differ, 95 without golden, 2
excluded. 96 -> 138 passing; no suite that passed after I.4 was
lost. `memchr`, `strcat`, `exp`, `fputs` are gone from the stops.
Next stops: volumen_temporarium 84, sizeof SISTERE 79 (was 46 -
suites that used to stop at memchr now reach it), vld1q_u32 19,
pipe 18, hospitium_creare 8, socket 7.
New and not investigated:
- two suites now run to the end and fail REAL assertions:
  `probatio_sonitus` (an `offsetof` comparison, then f32 values) and
  `probatio_cantus` (rendered samples are zero). Differences between
  interpreted and native - filed as a question in the park.
- five more timeouts (concentus, gabc, psalmodia, sonus,
  tintinnabulum - the audio suites), 20 in all; the machine's load
  average was about 6.5 during the sweep.

## 2026-11-16 — M5b I.6: the `sizeof` SISTERE

INTENTIO: 79 root suites stopped at SISTERE "magnitudo
inaestimabilis"; the plan expected classes of operand form, fixed in
the lowering (plan task 6).

RELATIO: classified first, as the plan asks - and the picture was
different. 140 stops in the corpus (64 lib/, 76 probationes/), almost
all `magnitudo(local array)`; the same operand lowered in a `return`
and stopped in a condition or an initializer. A spike (a throwaway
backtrace where silva records a type) showed the cause in SILVA: its
constant evaluator, called by flow analysis after the scopes close,
re-typed the operand and overwrote the good type with the error type
(silva_c89_semantica worklog). Fixed there, with Fran's word; the
lowering is unchanged (officina_demissio worklog).

Departures from the plan: the fix is in
`silva/fontes/silva_c89_semantica.c`, not `officina_demissio.c`; the
classes are by CONTEXT, not operand form; `fusor.sh -causa` now names
the function (the line was `latina.h:42` for every hit).

Tests: silva "typum operandi sizeof servatum"; fixture
`fixa/magnitudines.c` (eleven functions) with golden
`magnitudines.medulla`, lowering section (0 stops) and machinula
section "magnitudines" (the eleven values clang gives, pinned).
Plants: 5, all red (two needed a form that compiles). Lesson, in
memory: with a plant in silva's source, the FULL silva runner
rewrote the committed amalgam with the plant in it; restored by
`amalgamare.sh` from the clean source, byte-identical.

Census of this cause after the fix: probationes/ 0 (was 76); lib/ 8
(was 64), all in `lib/tcp_posix.c`; xml/ 3. Named remainder:
- **block-scope typedef**: `magnitudo(T)` where `T` is a typedef
  declared inside the function (xml_coctum.c, xml_documentum.c,
  xml_oraculum.c). Seven suites still stop there. Same family,
  another branch (type name, not expression). Question 01M7K3F3 in
  the park.
- **tcp_posix.c**: `sizeof` of socket structs the lexicon does not
  complete; comes with the network built-ins.

Cursor sweep after the task: `178 praeteritae | 9 exitus mali | 8
sisterae | 258 decipulae | 2 vitia | 1 ruinae | 20 tempora | 0 nexus
fracti / 476`. Stdout lane: 0 equal, 49 differ, 127 without golden,
2 excluded. 138 -> 178 passing; none lost. Next stops:
volumen_temporarium 86, vld1q_u32 24, pipe 21, hospitium_creare 9,
the sizeof remainder 7, socket 7, qsort 7. Three more suites run to
the end and fail real assertions (calendarium, json, specula; noted
on question 01M7JVEN), nine bad exits in all. 20 timeouts.

## 2026-11-16 — M5b I.6b: `sizeof(T)` of a type declared inside a function

INTENTIO: the named remainder of I.6 - three sites in xml/fontes
(`magnitudo(GradusSpatii)` and two like it) where seven root suites
still stopped at "magnitudo inaestimabilis" (question 01M7K3F3).

RELATIO: wider than a typedef and independent of position: any
`sizeof(T)` with `T` declared in the function (typedef of a struct,
a scalar or an array; a struct tag). Silva resolved the type only
after analysis, by scope lookup, when the block's scope was already
closed. Fixed in silva, symmetric with I.6: the type is resolved and
recorded during analysis, and the constant evaluator reads the
record (silva_c89_semantica worklog).

Found on the way: the officina lowering suite analysed its fixtures
on a simpler path than the tools (no oraculum, no clausura), on
which a local type name stays undecided. Its helper now uses the
real pipeline; the four older goldens are byte-identical under it
(officina_demissio worklog).

Tests: silva "sizeof typi localis" (five `sizeof(type)` nodes, the
evaluator's value after a CLOSED analysis); `fixa/magnitudines.c`
+6 functions, golden regenerated, clang's values pinned (machinula
"magnitudines", 17 functions). Plants: 5 - four red; ONE SURVIVED:
removing the "record once" guard is invisible to every test,
because nothing reachable from the public interface re-types a
`sizeof(type)` node after analysis. The guard stays as a defence,
untested.

Timing: `fusor lib` analysis time before/after, interleaved, two
rounds: 6.3 / 7.5 s before, 6.7 / 5.7 s after - the machine's load
(about 5) swamps any difference. No cost shown, none excluded.

Census of the cause after: xml/ 0 (was 3), probationes/ 0, lib/ 8
(tcp_posix.c, the network remainder).

Cursor sweep: `178 praeteritae | 8 exitus mali | 1 sisterae | 263
decipulae | 2 vitia | 1 ruinae | 23 tempora | 0 nexus fracti / 476`.
Stdout lane: 0 equal, 48 differ, 128 without golden, 2 excluded.
"magnitudo inaestimabilis" is gone from the sweep. Of the seven
suites: codex and musicxml_carmen PASS; musicxml, musicxml_suite,
musicxml_totalitas and plist stop at `qsort`, fasciculum at `chmod`.
The count stays 178 because xar and temperley timed out in this
sweep (load; both passed in the previous one). Next stops:
volumen_temporarium 86, vld1q_u32 24, pipe 21, qsort 11,
hospitium_creare 9, socket 7.


## 2026-11-17 — M5b I.7: the world - house code above vendor code, the vector branch

RELATIO. Two changes, one commit.

**The world.** `bibliothecae_mundum_totum` no longer drops a header
because something in its closure cannot load. An unloadable source
(vendor, .m, over 4 MB, absent) is skipped and named once; the cursor
prints `mundus praeterit <via>: <cause>` beside the existing `mundus
omittit` lines. A header whose OWN body is skipped is omitted, and
its sources stay out of the world everywhere (see the bibliothecae
worklog for why the first, per-source version was wrong: unnamed
faults and one interpreter crash from unresolved extern data).
Explicit `#include` loads keep the loud refusal (Fran: world only).

Omitted (6): include/biblia.h, clipboard_platform.h, fenestra.h,
tabula_nodorum.h, vitrea.h, and silva/amalgama/silva.h. Skipped (8):
lib/biblia_dr.c, lib/clipboard_platform_macos.m,
lib/fenestra_macos.m, lib/tabula_nodorum_data.c, lib/vitrea_macos.m,
silva/amalgama/silva.c, vendor/bearssl_amalgama.c, vendor/sqlite3.c.
Both lists are pinned by content in probatio_officina_bibliothecae.
World: 326 -> 459 modules, 7968 -> 13068 functions, 0 broken, 0 link
failures over 476 suites (a duplicate definition is a link failure:
officina_conexio "definitio duplex symboli").

**The vector branch** (Fran: the `#undef`, not built-ins).
`officina_lexicon_componere` in officina_demissio is now the one
place cursor, fusor and interpretare assemble their lexicon; it
appends `#undef __ARM_FEATURE_SHA2`, so lowering takes the portable
SHA-256. silva, examen and the praeparator (legatus, vindex,
sessions) are untouched. The plan named two launchers; there were
three, plus the praeparator, which is deliberately left alone.

Tests: bibliothecae "mundus totus" (pinned lists, lib/volumen.c in,
no vendor/ or silva/ path, no source of a broken header);
demissio "lexicon officinae"; lanceatores "cursor sigillum"
(PRAETERIIT, run with `-mora 300`: the suite is 1.1e9 instructions,
21-22 s on a quiet machine, over the default 30 s under load) and
"cursor vendor" (probatio_admissio stops on `sqlite3_...`, skipped
source named). Plants: 6, all red, sources and amalgam IDEM.

Cursor sweep: `210 praeteritae | 9 exitus mali | 1 sisterae | 222
decipulae | 3 vitia | 0 ruinae | 31 tempora | 0 nexus fracti / 476`
(was 178 / 8 / 1 / 263 / 2 / 1 / 23). Stdout lane: 0 equal, 55
differ, 152 without golden, 3 excluded. Machine load 7-10 during the
sweep; eight suites newly time out (argon2id, calendarium,
cyclotomia, nervus, neumae_ductae, sonus, stilus_terminalis,
thesaurus) - the 30 s ceiling is task 8's matter. New assertion
failures: antiphonale_latus, tls13_nuntii (both ran further than
before). New VITIUM: speculum (unresolved extern data, desideratum
01M7NECYPX7W1QME1CVY1J95E5). The silex RUINA is gone.

Next stops: sqlite 101, pipe 23, socket 17, qsort 14, open 10,
sscanf 9, clock_gettime 7, chmod 6.

Suites behind vendor code (105; the vendor project's bar, ledger
01M7DZE7). sqlite3 (101): admissio agenda chronica_fontes
chronica_latus cives communio communio_servus conservatio conspectus
conspectus_dies credentialia historia historia_observator ianua
indagatio indagatio_genera indagatio_visus invitationes lector
lector_bibliotheca ludus_imago membrum__charta mensa mensura
mensura_cursus montatio navigator_bibliotheca navigator_latus
navigator_petitio negotia negotia_visus nomenclator
organum_montatio organum_profundum pensa personae pictor_actiones
pictor_aspergillum pictor_bibliotheca pictor_communia
pictor_communio pictor_documentum pictor_documentum_aurum
pictor_exemplar pictor_figurae pictor_glutinatio pictor_imago
pictor_inscriptio pictor_linea pictor_magnitudo pictor_montatio
pictor_palette pictor_pinacotheca pictor_ramus pictor_relatio
pictor_revocare pictor_semitae pictor_spongia pictor_strata
pictor_strata_ui pulsus relatio scriba_actiones scriba_conservatio
scriba_documentum scriba_figurae scriba_liber scriba_ramus scrinium
vicus vicus_acervus vicus_admonitiones vicus_antiphonale
vicus_chronica vicus_chronica_colores vicus_claves vicus_comites
vicus_comites_terminale vicus_commutatio vicus_compositio
vicus_conservatio vicus_horologium vicus_indagatio vicus_iussa
vicus_kalendarium vicus_latera vicus_lector vicus_navigator
vicus_nexus vicus_nomenclator vicus_paginae vicus_pictura
vicus_pulsus vicus_quaestio vicus_quies vicus_saltus vicus_semitae
vicus_stratum vicus_systemata volumen volumen_rivi. BearSSL (4):
nundinae_apple and tessera_es256 (`br_hmac_drbg_init`),
tls13_machina (`br_ec_get_default`), tls13_recordum
(`br_hmac_key_init`).

## 2026-11-30 — M5b I.8: the cursor gate and the list

Sweep line (four sweeps, 11-24 and 11-30; last):
`215 praeteritae | 12 exitus mali | 1 sisterae | 223 decipulae |
3 vitia | 0 ruinae | 22 tempora | 0 nexus fracti / 476`
(I.7: 210 | 9 | 1 | 222 | 3 | 0 | 31). Stdout lane:
`210 eaedem | 2 DIFFERUNT | 0 sine nativa | 3 exclusae`
(I.7: 0 | 55 | 152 | 3 - the old goldens were stale).

Changed from the plan, by Fran's decision (2026-11-18):
- native stdout is captured from the present tree at gate time, not
  committed (`fixa/stdout_nativa/`, 67 files, deleted);
- `-porta` runs only the listed suites (2 min 40 s, 60 s ceiling),
  not the whole sweep; NOVA is reported by the plain sweep;
- the gate also covers `lib/`, `include/` and `probationes/`.

Built: `cursor.sh -porta [-transitus <via>] [-nativa <dir>]`,
`captare.sh -transitus <via>`, `officina/cursor_porta.sh` (gate
`cursor`, merge tier, registered in pythonica PORTAE),
`fixa/cursor_transitus.txt` (199 suites). The cursor refuses unknown
options (found when the red tests ran the whole sweep).

The list: passed three sweeps, under 10 s each, stdout equal each
time. 16 pass but are not listed: ten slow, xar (slow and passed
once in the first three), energia and psalmodia_tabula (stdout
depends on the host), commandi, entitas, multipart (excluded
before). NOVA marks all 16; it does not look at the stdout column.

Tests: launcher suite sections "cursor porta", "cursor porta sana",
"cursor porta effusio", "cursor optio ignota" (21/21). The plan's
"real list exits 0" test is the gate itself, not a suite section.
Plants, four, all red then green, source IDEM: comparison forced
equal; regressions not counted; `#` lines not skipped; unknown
option accepted. The plan's plant "NOVA counted as failure" has no
object: the gate never runs an unlisted suite. Officina 19/19.

Left for slice 2 (input to the RELATIO table):
- timeouts, 22, stable across sweeps: aemulator_hospes auscultatio
  cantor cellae cellae_lenta concentus dependentia extensio gabc
  icones interpolatio laqueus matrix psalmodia radices reticulum
  runae_graphemata situs surdus temperley thesaurus tintinnabulum;
- bad exits, 12 (real assertion failures under the interpreter, not
  investigated; ledger question 01M7JVEN): antiphonale_latus argon2id
  calendarium cantus contractio credo_volumina glyphae_ductae http2
  json sonitus specula tls13_nuntii;
- 13 suites with no native capture, cause not told apart (see
  captare.worklog.md).

## M5b sectio I — credo in machinula: RELATIO (2026-11-30)

Slice 1 is complete (tasks 1-8 of `officina-m5b-plan-1.md`, all from
quinta). The root credo suites run in the interpreter again,
unmodified: 215 of 476 pass, and 199 of those are held by a gate.
Before the slice the cursor could run none (every suite stopped at
`getpid`; parcum 01M6H28D).

THE SWEEP AFTER EACH TASK (`./officina/cursor.sh`, 476 suites, 30 s
ceiling; loads differed between runs, so timeouts are not comparable
row to row):

| task | passing | bad exit | sistere | traps | faults | crashes | timeouts |
|---|---|---|---|---|---|---|---|
| before | 0 | 0 | 1 | 475 | 0 | 0 | - |
| 1 setjmp / longjmp | 0 | 0 | 1 | 475 | 0 | 0 | - |
| 2 directory, environment, identity | 92 | 2 | 45 | 325 | 2 | 1 | 9 |
| 3 process built-ins | 97 | 4 | 46 | 314 | 2 | 1 | 12 |
| 4 one suite by path, honest children | 96 | 3 | 46 | 313 | 2 | 1 | 15 |
| 5 pure built-ins II, assert hook | 138 | 5 | 80 | 230 | 2 | 1 | 20 |
| 6 `sizeof` SISTERE | 178 | 9 | 8 | 258 | 2 | 1 | 20 |
| 6b `sizeof` of a local type | 178 | 8 | 1 | 263 | 2 | 1 | 23 |
| 7 the world, the vector branch | 210 | 9 | 1 | 222 | 3 | 0 | 31 |
| 8 the gate and the list | 215 | 12 | 1 | 223 | 3 | 0 | 22 |

Task 8
changed no interpreter code; its row differs from task 7's by
machine load only.

What exists after the slice:
- machinula built-ins: setjmp/longjmp (I.1); getpid, lstat,
  opendir/readdir/closedir, rmdir, setenv/unsetenv (I.2); fork,
  waitpid, kill, nanosleep, _exit and the child mark (I.3); the pure
  set II and the assert hook (I.5). Each states its session
  behaviour ("<nomen> in sessione recusatum" or allowed).
- the cursor: `-plagula <via>`, honest forked children (a halt in a
  child kills it as native would die, I.4), `-porta`, the list, NOVA,
  unknown options refused (I.8).
- silva: `sizeof(T)` resolved during analysis, also for a type
  declared inside a function (I.6, I.6b); the oracle pin moved to
  23e9b5b1 for it.
- the world: an unloadable source is skipped and named, house code
  above it stays; officina's lexicon takes the portable SHA branch
  (I.7).
- gate `cursor` (merge tier): 199 suites, interpreted stdout equal to
  a native run of the present tree.

WHAT IS STILL RED AND WHY (final sweep, 261 of 476; input for the
slice 2 plan). Stable across four sweeps except where noted.

| class | suites | first stop |
|---|---|---|
| vendor code | 105 | sqlite3 101, BearSSL 4 (ledger 01M7DZE7; not this line's work) |
| missing built-in: processes and descriptors | 46 | pipe 23, open 10, chmod 6, poll 3, system 2, fcntl 1, signal 1 |
| missing built-in: network | 20 | socket 17, getaddrinfo 2, getifaddrs 1 |
| missing built-in: libc | 34 | qsort 14 (a callback into interpreted code), sscanf 9, clock_gettime 7, strncat 2, ungetc 2 |
| missing built-in: one suite each | 8 | log, log10, atan2, mmap, tmpfile, vfprintf, __atomic_store_n, fixa_norma_usus |
| house code outside the world | 10 | fenestra_* 4 (macOS sources), tabula_nodorum_* 3 (6 MB data file), exemplar_creare, clonatio_facere, memoria_exsecutabilis_reservare (cause not looked at) |
| timeout at 30 s | 22 | not yet told apart: slow or hung |
| bad exit | 12 | a real assertion fails under the interpreter (question 01M7JVEN) |
| fault | 3 | speculum, speculum_fontium, vitrea_servus: unresolved extern DATA, halt has no name (wish 01M7NECY) |
| sistere | 1 | unitates: "initiator staticus inaestimabilis" |
| passing, not listed | 16 | ten slow, xar, five with host-dependent stdout |

(The first six rows are the 223 traps; `fixa_norma_usus` is a
test-local helper, not libc. mcp_servus_canalis is counted under
socket: its line in the sweep is interleaved with a child's halt
report.)

Timeouts (22): aemulator_hospes auscultatio cantor cellae
cellae_lenta concentus dependentia extensio gabc icones interpolatio
laqueus matrix psalmodia radices reticulum runae_graphemata situs
surdus temperley thesaurus tintinnabulum.
Bad exits (12), first failing assertion read on 2026-11-30, causes
NOT investigated (`cursor.sh -plagula` each):
- slow only (2): argon2id (a wall-time bound, `ms < M`), contractio
  (a CREDO_NON_PENDET child killed at its own time limit);
- a child or a host call that is not there yet (4): credo_volumina
  and tls13_nuntii (a CREDO_NON_RUIT child dies with ABRT - a trap
  inside the child), http2 (`memoria_processus_legere` fails),
  specula (the watcher handle is NIHIL);
- THE INTERPRETER COMPUTES SOMETHING ELSE (5, suspected - these are
  the ones spec IV forbids leaving silent): sonitus (`offsetof` in a
  static table), cantus (rendered samples are 0.0f), json (a number
  the native parser refuses as "extra f64" is accepted),
  calendarium (rank 5 for 4, another title), glyphae_ductae (three
  glyph pictures differ);
- not classed (1): antiphonale_latus (`antiphonale_mora` gives 250,
  -1 expected).

Changed from the spec and the plan on the way:
- 6b was not in the plan (a second `sizeof` cause, fixed in silva);
- the oracle pin moved, and five named divergences retired with it;
- task 7's rule: a header whose own body is skipped keeps ALL its
  sources out of the world (the per-source rule read missing data);
- task 8: native stdout is captured at gate time, not committed; the
  gate runs the list only; it covers lib/, include/, probationes/;
- `officina-spec-v2.md` I.1 said "ZERO setjmp/longjmp"; credo v2
  uses both. Corrected in place with a dated note.

Named limits left open: praeparator.c still defines
`__ARM_FEATURE_SHA2`, so a session that loads sigillum.c stops at
`vld1q_u32`; eight `sizeof` stops remain in lib/tcp_posix.c;
`getenv` under -custodia (wish 01M7EKXS); the cold-tree time of the
`cursor` gate is unmeasured (warm: 2 min 40 s); 13 suites have no
native capture, cause not told apart (captare.worklog.md);
`tools/icones_fumus.sh` is owed by hand.

Bars at the end: officina 19/19, launcher suite 21 sections, gate
`cursor` 199/199.

Ledger: the slice's park 01M6H28D closes with this report; what is
still red is park 01M8QDNV (slice 2), which now holds the open
question on failing assertions (01M7JVEN) and the two wishes
(01M7EKXS, 01M7NECY). The slice 2 plan is to be written from the
table above; the five suspected computation differences come first.

## 2026-11-30 — M5b II.1: address constants in static initialisers

INTENTIO: five root suites failed assertions interpreted and passed
native (slice 1 RELATIO). Three of them, and a fourth that halted by
name, come from static initialisers demissio could not evaluate
(plan `officina-m5b-plan-2.md`, task 1).

RELATIO: demissio evaluates three forms it left at zero: the
lexicon's `offsetof` (`&` of a member path on a null base), an
address plus or minus an integer constant, and the address of a
function-local static. And the rule Fran set: a global whose
initialiser is still unevaluable is never read silently - every
later use in the module halts with `datum initiatore inaestimabili:
<titulus>`. Details, limits and the reason a non-null base is not
taken: demissio worklog.

Grown from the plan: the plan named `offsetof` only. The other two
forms and the rule came out of step 1 (which branch writes the
zero: none - the failure was only noted). The fix is in officina;
silva and the oracle pin are untouched.

Still open, by decision: a use from another module, and a use before
the initialised definition. The first is taken with ledger wish
01M7NECY as the next small task.

Tests: fixture `inscriptiones.c` (nine functions, clang's values),
demissio sections for its golden and "imago statica incompleta",
machinula section "inscriptiones". Plants: six, all red then green
(member offset dropped; subscript ignored; minus sign lost; local
static refused; incomplete mark not consulted; non-null base
accepted); the fifth was re-cut once because its first form did not
compile. Source IDEM. Officina 19/19; examen-corpus holds.

Fusor over the whole tree: notes "initiator staticus inaestimabilis"
12 -> 8, halts with that text 2 -> 0. lib/ has none left (were:
sonitus, calendarium_liturgicum, fiducia_diffisa_tabula,
tabula_nodorum_data); the eight are BearSSL (7) and a tessera tool.

Cursor sweep: `219 praeteritae | 9 exitus mali | 0 sisterae | 223
decipulae | 3 vitia | 0 ruinae | 22 tempora | 0 nexus fracti / 476`
(I.9: 215 | 12 | 1 | 223 | 3 | 0 | 22). Released by this task:
sonitus, calendarium, cantus (bad exit -> pass), unitates (sistere
-> pass). Load noise: temperley passed, xar timed out. Gate
`cursor`: 199 sanae.

## 2026-11-30 — M5b II.1b: absent external data halts by name

INTENTIO: II.1 left a use of an incomplete object from another
module uncaught, and the linker gave every unresolved external a
trap descriptor among the globals that a data read took for the
data (ledger wish 01M7NECY; plan task 1b, added today).

RELATIO: an unresolved external with no function signature and no
direct call is ABSENT DATA. It gets a slot in a range the regio
reserves unreadable (512 slots of 1 GiB at 0x301000000000), and the
interpreter's memory check halts VITIUM `datum externum non solutum:
<titulus>` on any access. demissio no longer defines a non-static
global whose image is incomplete, so other modules get that halt.
The medulla text format gained nothing. Full account, the reason for
the "no direct call" clause and the limits: conexio worklog.

The red tests showed the fault was worse than an unnamed halt: four
probes, one 5,000,000 bytes into an absent symbol, returned
normally.

Changed from the header text: no `regio_absentiam_reservare` (the
range is mapped with the regio, at a fixed address); the branch for
calling an absent symbol was removed as unreachable. Lexicon:
`PROT_NONE`, certified (auspex plant red, restored).

Speed, interpreted ms before -> after (mensura_nativa, median of 5):
180.0 -> 179.1, 985.4 -> 969.5, 1012.9 -> 1026.4.

Tests: conexio "data externa absentia", machinula "datum externum
absens", demissio "imago manca exportata", lanceatores "cursor datum
absens". One older conexio expectation changed (a function external
now carries a signature). Plants: five, all red then green, sources
IDEM (range check off; slots coincide; call mark ignored; signature
ignored; incomplete exported global still defined). Officina 19/19;
examen-corpus holds.

Cursor sweep: `218 praeteritae | 8 exitus mali | 0 sisterae | 223
decipulae | 3 vitia | 0 ruinae | 24 tempora | 0 nexus fracti / 476`
(II.1: 219 | 9 | 0 | 223 | 3 | 0 | 22). The three faults are now
named: speculum and speculum_fontium (`capsula_speculi_hospes`),
vitrea_servus (`capsula_templates`) - generated capsules outside the
world. No suite newly passes, as expected. Load noise: temperley and
contractio timed out. Gate `cursor`: 199 sanae.

Named limits: a host built-in handed a pointer into the range kills
the process (a RUINA line, never wrong data); native code faults
unnamed; a signature-less symbol only ever called through a pointer
halts with the data text.

## 2026-12-01 — M5b II.2: `HUGE_VAL` is infinity

RELATIO. The lexicon's `HUGE_VAL` (silva/fontes/systema_c89.h) was
`1e308`, finite; the interpreter takes the lexicon as its libc
headers, so `strtod("1e400", 0) == HUGE_VAL` was false interpreted
and true native-by-clang. Now `(1e300 * 1e300)`. Reasons for the
spelling (against the literal `1e999`) and the cost: lexicon worklog
(silva/fontes/systema_posix.worklog.md).

Changed from the plan: the test is in lanceatores ("valor ingens",
fixture fixa/nativum/valor_ingens.c, interpreted and `-nativum`), not
machinula - machinula fixtures never include system headers, so they
cannot see the lexicon. The plan's `DBL_MAX` / `FLT_MAX` guard has no
object: the lexicon has no float.h section. A check that the largest
finite literal stays finite stands in, and the second plant became
"`HUGE_VAL` = largest finite double".

Tests: six checks as a bitmask, 63 both ways (red: 32 both ways).
Plants: `1e308`; `1.7976931348623157e308` - both red, restored, IDEM.

Cursor sweep: `219 praeteritae | 7 exitus mali | 0 sisterae | 223
decipulae | 3 vitia | 0 ruinae | 24 tempora | 0 nexus fracti / 476`
(II.1b: 218 | 8). Per-suite verdicts differ from II.1b in exactly one
line: `json` EXITUS -> PRAETERIIT (38 ms, stdout idem). temperley
and contractio still time out. `json` is not yet in the gated list
(rule: three consecutive full sweeps).

Open: float.h section in the lexicon; demissio does not fold a
floating constant product in a function body.

## 2026-12-01 — M5b II.3: fused multiply-add - clang follows us

RELATIO. The plan's question went to Fran with a measurement. Fran
chose option (b): `-ffp-contract=off` in tools/vexilla.sh. The
discrepancy was never a missing feature here - the interpreter and
the native backend compute `a * b + c` in two steps, as the source
says; clang fused it. Now clang does not. Numbers, the gate and the
principle (result-changing optimisation belongs in the source; `fma`
by hand if ever wanted, wish 01M8SRTR): tools/vexilla.worklog.md.

The plan assumed one suite depended on fusion. The measurement found
three (glyphae_ductae, dithering_exemplaria_velox, tibia); the other
two trap interpreted today for other reasons and would have surfaced
later. Seven pinned values re-pinned.

Tests: vexilla_fumus VIII (red before the flag, plant red, restored);
lanceatores "productum et summa" (interpreted and -nativum agree on
the two-step answer; green from birth, not planted).

Cursor sweep: `220 praeteritae | 6 exitus mali | 0 sisterae | 223
decipulae | 3 vitia | 0 ruinae | 24 tempora | 0 nexus fracti / 476`
(II.2: 219 | 7). Per-suite verdicts differ in one line:
glyphae_ductae EXITUS -> PRAETERIIT (stdout idem). Not yet gated
(first of three sweeps).

The first commit attempt was refused by gate `radix`: aedilis.stml
holds a second copy of the flag table and still fused. Flag added
there; vexilla_fumus IX now holds the two tables equal (born red).
fabrica probare probationes_radicis: 501/501.

Open: ╲ keeps one tie pixel (glyphae_ductae worklog); a flaky
http_vocatio failure under full-suite load during the cold rebuild
(passes alone; not caused by the flag).

## 2026-12-01 — M5b II.4: the census (`officina/census_nativus.sh`)

RELATIO. A standing tool now answers "how much of the world does the
native backend compile, and why not the rest". Surface, the root
cause rule and the first table: officina/instrumenta/principalia/
census_nativus.worklog.md.

First run: **10,094 compiled | 2,974 refused / 13,068 (77.2%)**, 12
seconds. The 11-14 hand count was 6,754 / 7,926 (85%); the world has
grown by 5,142 functions since, so the two shares are not comparable
and this one is the baseline for Task 10's ratchet.

Roots, largest first: narrow compare 1,134 (Task 7); host functions
without a built-in 816 over 55 names; vendor sqlite 542; mutual
recursion 299 (Task 8); vendor bearssl 121; house code outside the
world 35.

Order for Tasks 5 and 6 by the plan's rule (a host function enters
if it stops at least 5 functions): close 474, clock_gettime 67,
sscanf 43, poll 20, open 16, pipe 15, strpbrk 9, write 6, atan2 5,
fcntl 5. Out of the slice by earlier decision: qsort 49 (callback),
killpg 14, getaddrinfo 13 and socket 10 (network / process groups).
Below 5 but named in the plan: read 4, system 4, log10 3, chmod 2,
dup2 0, strncat 0, ungetc 1, log 0, tmpfile 0 - these enter by the
other half of the rule (a suite they stop), to be checked per
function in Tasks 5 and 6.

Changed from the plan: the tsv has a fifth column, `radix`; `-fons`
added for exact tests; the label is `vocatum absens` (a host
function and a house function outside the world cannot be told
apart here).

Tests: three lanceatores sections; three plants red, restored, IDEM.
The interpreter and the lexicon are untouched, so no cursor sweep
was owed.

## 2026-12-01 — M5b II.5: host functions I (descriptors, chmod, system)

RELATIO. Ten built-ins through the bridge: open, close, read, write,
pipe, dup2, fcntl, poll, chmod, system. A fifth session refusal flag,
MACHINULA_RECUSARE_DESCRIPTORES. Behaviour, limits and tests:
officina_machinula.worklog.md.

Numbers, before -> after:
- Cursor sweep: `221 praeteritae | 6 exitus mali | 0 sisterae | 220
  decipulae | 3 vitia | 0 ruinae | 26 tempora | 0 nexus fracti /
  476` (II.3: 220 | 6 | 0 | 223 | 3 | 0 | 24). Three verdicts
  changed: reactor_mutatio DECIPULA -> PRAETERIIT; custodia and
  cyclotomia DECIPULA -> TEMPUS (they now run past their old stop
  into the 30 s limit).
- Census: 10,118 / 13,068 (77.4%), from 10,094 (77.2%).

The gain is small and both tables say why (the census worklog's
caveat: a function is counted under the FIRST refused callee):
- the 23 suites that stopped at `pipe` now stop at `clock_gettime`
  (7 -> 29 suites). The header text predicted `sigaction` as their
  next stop; wrong - clock_gettime comes first.
- the 474 functions under `close` moved to `calloc` (456), which has
  no built-in and was invisible in the sweep.

Next stops, suites: sqlite3_vfs_find 101, clock_gettime 29, socket
19, qsort 15, sscanf 9, fsync 7. Census: calloc 456, clock_gettime
80, sscanf 43. For Task 6 beyond the plan's list: calloc and fsync.

Changed from the plan: chmod's mode is checked by the host's stat
from the test, not inside interpreted code; the session check uses a
POSIX session; `signal` was not touched (no suite reached it).

Tests: machinula "descriptores", "descriptores recusati"; sessio
B3; nativum "dorsum descriptores"; demissio fixture. Plants: 15 red,
IDEM.

## 2026-12-01 — M5b II.6: host functions II (libc)

INTENTIO: the plan's list (sscanf, clock_gettime, strncat, ungetc,
log, log10, atan2, tmpfile) plus three the tables asked for (calloc
456 census functions, fsync 7 suites, strpbrk 9 functions). Fran
approved the additions and the sscanf rule (`%s` needs a width).
qsort (the largest remaining libc stop) becomes its own task, 6b,
because the built-in must call back into interpreted code.

RELATIO: done; details and the sscanf decisions in
officina_machinula.worklog.md. No lexicon change (everything was
declared; `struct timespec` already certified).

The plan's open check - "the listed conversions cover the suites
that stop at sscanf" - holds: all 16 distinct formats in the tree
use only d, ld, u, x, lf, c, s with widths, and every `%s` has a
width.

Numbers, before -> after:
- Cursor sweep: `234 praeteritae | 13 exitus mali | 0 sisterae | 192
  decipulae | 4 vitia | 0 ruinae | 33 tempora | 0 nexus fracti / 476`
  (II.5: 221 | 6 | 0 | 220 | 3 | 0 | 26). Fifteen suites released:
  admonitiones_visus, admonitiones_volantes, carmen, dispositio,
  fenestra_tempus, gabc_carmen, gabc_pictura, importatio_visus,
  ludus_fenestra, membrum__elenchi, praeconium_cantus, sancti_visus,
  syllabae_latinae, testa, vicus_sonus_porta.
- Census: 10,432 / 13,068 (79.8%), from 10,118 (77.4%).

What got worse on paper, and why:
- 8 suites went from DECIPULA to EXITUS 1 (fiducia_der,
  fiducia_diffisa, git, lectiones, secretum_mittere, tls_alpn,
  tls_bearssl, tls13_servus) and multiplexor to VITIUM. All of them
  now get past clock_gettime / calloc into `processus_exsequi`: fork
  works, the child cannot exec (the process chain is not built), so
  the parent sees a failed child or a missing file. Checked by hand
  for five; the verdict even varies between runs (tls_alpn: EXITUS
  once, DECIPULA select once) with the timing of the child. This is
  the process-chain decision already open for Fran, now visible as
  unnamed failures instead of a named trap.
- 7 more TEMPUS. Five are suites that used to stop early and now run
  into the 30 s limit (argon2id, dithering_exemplaria_velox,
  horreum_cliens, horreum_probatio, tibia). Two passed before
  (calendarium 19 s, sonus 25 s) and timed out under the heavier
  sweep load; see the gate run below.
- STDOUT differs for 3 (energia, psalmodia_tabula as before; testa
  new).

Next stops, suites: sqlite3_vfs_find 102, socket 21, qsort 20,
select 6. Census: narrow compare 1185, sqlite 517+, mutual recursion
348, qsort 52.

Named, not built: vfprintf (a va_list crossing the bridge),
__atomic_load_n / __atomic_store_n (compiler intrinsics), mmap (the
plan said one suite; five stop there), fscanf (3 suites, new).

Tests: machinula "sscanf", "libc II"; sessio B3; nativum "dorsum
libc altera"; demissio fixture. Plants: 28 red, IDEM.

## 2026-12-02 — M5b II.6b: qsort (added outside the plan)

INTENTIO. After II.6, 20 suites stopped at the qsort trap. qsort is
different from every built-in so far: it calls back into the
program. Fran approved adding it as its own task before II.7.

RELATIO. Built: `qsort` as a built-in over the HOST qsort, with a
callback helper `_functionem_revocare` that can call an interpreted,
native or built-in function, or halt by name on a trap. Callbacks
nest (qsort inside a comparator). Halts inside the comparator, a
longjmp out of it, an unmapped array and an overflowing size all stop
with a named message, and the interpreter runs on afterwards. Details
in `fontes/officina_machinula.worklog.md`.

Limit, named: native code cannot call qsort (the escape mechanism
holds one pending call). The backend refuses such callers by name and
they stay interpreted; comparators may be native.

Sweep (476): 252 pass | 15 bad exit | 0 | 176 traps | 4 faults | 0
crashes | 29 timeouts | 0 broken links. II.6 was 234 | 13 | 0 | 192 |
4 | 0 | 33. STDOUT: 245 same, 3 differ (the same three), 1 without
native, 3 excluded.

- Newly passing (18): calendarium censura colloquia explicatio
  fasciculum fasti_fontes functio herbarium mensura_quaestio
  musicxml_suite musicxml norma_inferre plist sonus temperley tibia
  vates xar.
- New bad exits: argon2id, natura_quaesitor, tls_servus (the process
  chain again), contractio (its own CREDO_NON_PENDET time guard, no
  qsort involved).
- New timeouts: musicxml_totalitas, natura_canones, plexus,
  recensio_carminis - suites that used to stop at qsort and now run
  into the 30 s limit.
- New stops behind qsort: tanh (dithering_exemplaria), fstat
  (horreum), tabula_nodorum_numerus (cyclotomia).

Next stops, suites: sqlite3_vfs_find 103, socket 22, select 6,
fscanf 3.

Census: unchanged at 10,432 / 13,068 (79.8%), as predicted - the 56
functions that call qsort moved from "trap" to "dorsum: aedificatum
interpretis solius". Native support for them needs a nested escape;
filed as a wish.

Speed, interpreted, median of 5: 185.0 / 1014.5 / 1063.4 ms before,
180.7 / 1015.8 / 1051.0 ms after.

Tests: fixture `fixa/ordinatio.c` (golden pinned by demissio),
machinula "qsort", nativum "dorsum ordinatio". Plants: 13 red, IDEM,
after three weak tests were strengthened and one wrong expectation of
mine was corrected (worklog). One plant hung the interpreter for
hours: a built-in that fails without recording a halt loops forever.
No real path does that today; filed as a wish.

## 2026-12-03 — M5b II.7: narrow operations in the backend (C1)

INTENTIO: the backend refused every arithmetic or compare typed 8 or
16 bits; the census put 1,185 functions at a narrow compare. Compile
them, with the interpreter's rule exactly.

RELATIO: done. `_angustam_emittere` in officina_dorsum.c: compute in
32 bits and fit the result (add, sub, mul, negate, and, or, xor,
not); fit both operands first (compares, divide, remainder); shifts
fit the left operand and mask the count to the narrow width. The
rule table and the points that are not C behaviour are in
officina_dorsum.worklog.md. The interpreter did not change.

Census: 10,772 / 13,068 native (82.4%), from 10,432 (79.8%). The
narrow refusal is at zero. Most of those functions now stop at the
next cause: "recursio mutua" 1,080 (was 348) - Task 8's subject;
sqlite3_prepare_v2 626; "aedificatum interpretis solius" 57.

Sweep (476), second run on a quiet machine: 251 pass | 13 bad exit |
0 | 177 traps | 4 faults | 1 crash | 30 timeouts | 0 broken links.
II.6b was 252 | 15 | 0 | 176 | 4 | 0 | 29. STDOUT: 244 same, 3
differ (the same three), 1 without native, 3 excluded. The sweep
does not call the backend, so nothing here comes from this task.
Seven verdicts moved:

- compilator: trap -> CRASH (signal 11). Reproduces solo in 9 of 12
  runs, and in 8 of 12 with the pre-task backend built in, so it
  predates II.7; it sits on the child-process path. It breaks the
  "never a crash" rule of the sweep. Open question in the ledger
  (01M8X331449AXCGVT5YZ1K6RSA), not chased inside this task.
- temperley: pass -> timeout (it runs close to the 30 s limit; timed
  out in both runs today).
- contractio, git, multiplexor, natura_canones, colloquia_visus:
  moved between bad exit / trap / fault / timeout, the process-chain
  suites that change from run to run.

Tests: nativum "dorsum angusta" (18 operations x 4 operand forms x
144 value pairs, interpreted against native, plus 25 pinned
results); fixture `fixa/nativum/angusta.c` through the lanceatores
row "angusta"; two older tests that leaned on the narrow refusal now
use a float `et`. Plants: 19 red, IDEM. One of them hung the suite
for 22 h 45 min instead of failing (worklog; wish 01M8V3W2..., second
hit).

## 2026-12-08 — M5b II.7b: built-ins check their pointers (added outside the plan)

INTENTIO: the sweep after II.7 showed one crash (probatio_compilator,
signal 11), which breaks the rule that the sweep never crashes. Find
the root and fix the class, on Fran's word ("yes, lets fix the whole
class").

RELATIO: done. Root: the built-in strstr gave its pointers straight
to libc; the suite reached strstr(NULL, ...) after an interpreted
compile failed. Deterministic once reached - the apparent flakiness
was a timing race deciding whether the suite got that far. 45
built-ins had the same hole.

Now every pointer handed to a built-in is checked as an interpreted
load or store of the same bytes would be: a bad one is a named fault
and the interpreter runs on. getenv and localtime copy their results
into the region (they returned host pointers no interpreted code
could read) and left the pure list. Details and the rule per kind of
argument: officina_machinula.worklog.md.

Sweep (476): 249 pass | 12 bad exit | 0 | 178 traps | 5 faults | 0
CRASHES | 32 timeouts | 0 broken links. II.7 was 251 | 13 | 0 | 177 |
4 | 1 | 30. STDOUT: 242 same, 3 differ (the same three), 1 without
native, 3 excluded.

- compilator: crash -> fault ("memoria: monstrator nullus/humilis"),
  as intended.
- tibia, xar: pass -> timeout. They take 27 to 30 s against the 30 s
  limit (26,950 and 29,712 ms in the II.7 run); the sweep ran while
  the machine was loaded. temperley, which timed out in II.7, passed
  here (25,770 ms). Three suites sit on the limit.
- fiducia_der, fiducia_diffisa, natura_glossae, natura_quaesitor,
  secretum_mittere: moved between bad exit and trap, the
  process-chain suites that change from run to run.

Census: unchanged, 10,772 / 13,068 (82.4%).

Speed, interpreted: 176.1 / 988.8 / 1012.5 ms before, 180.3 / 985.6 /
1016.9 ms after. Within noise.

Tests: new suite probatio_officina_monstratores (a table of all 110
built-ins; each pointer argument tried null and outside the region;
legal nulls; ranges; getenv and localtime results). Officina 20/20.
Plants: 57 red, IDEM; one hung the suite for 4 days (worklog).

Open, named: three suites on the 30 s limit make the pass count move
by up to three between runs; the process-chain suites move it too.

## 2026-12-08 — M5b II.7c: two hang guards (added outside the plan)

INTENTIO. Two plants in II.7 and II.7b turned a test run into an
infinite loop (22 h 45 min, then 4 days 9 h) with the mutated source
on disk the whole time. Fran: "lets go ahead with the hang guard
next". Two guards, one per layer.

RELATIO.

Guard A, interpreter (`_aedificatum_vocare`, the one channel all 110
built-ins go through). A built-in that returns FALSUM must have
recorded a halt (`m->currens` FALSUM; `exit` records a BENE halt).
One that returned FALSUM with no halt left the interpreter loop on
the same instruction for ever. The channel now turns that into a
named fault: "aedificatum sine halitu defecit: <titulus>". One branch
per built-in call; no honest built-in takes it (sweep: 0 mentions).

Guard B, plants (`silva.planta`, new argument `mora`, default
`PLANTA_MORA` = 1800 s per gate run). A watchdog thread (`_Vigil`)
snapshots the descendants of the Python process before the gate
runs; on expiry it kills every NEW descendant and keeps killing until
the gate returns. The plant then raises `planta PENDET (...)` after
the source is restored: a third outcome, neither red nor green.
Descendants rather than one command runner, because gates spawn
through several paths (`_curre`, bin/fabrica, raw subprocess).

Proof. Pythonica: a fake gate whose child waits on a sleeping
grandchild, limit 2 s: PENDET named, source restored, back in 2.1 s,
no survivor; an ordinary plant under a wide limit unchanged. Red
first: both `mora` checks failed before the change. Guard A has no
direct test (no honest built-in fails without a halt); its proof is
the II.7b mutant that hung 4 days (`si (forma == NIHIL)` in
`_formare`): before, still spinning at 120 s; after, red in 6 s with
the fault naming printf, fprintf, snprintf. Source IDEM.

Officina 20/20; pythonica sana; amalgam VERIFICATUM; NOVA 0.
Sweep: 249 pass (same); 15 | 0 | 176 | 5 | 0 | 31 - seven
process-chain suites changed category among the non-passing, as they
do run to run. STDOUT 242 same, 3 differ, as before.

Lesson: do not run another build step (amalgamare) while the
pythonica suite runs; it cost one false failure here (umbra test,
missing build directory), green when run alone.

## 2026-12-09 — M5b II.8: recursion groups

INTENTIO. Plan task 8 (C2): functions that call each other in a
cycle compile as a group. Census top cause, "recursio mutua", 1,080
functions. Step 1 decision (Fran: "i think that looks like a good
approach to me"): the group is found by a call-graph pass in the
backend, not during the compile walk (the walk makes the refusal text
depend on which member was asked first) and not in fluxus (one
function at a time; cycles cross files).

RELATIO. Mechanism in the dorsum worklog: group = strongly connected
component over direct calls; members emitted to buffers, calls
between members are fixed-width address holes, everything installed
only when every member compiled. Refusal text
"circulus: $<membrum> recusatum: <causa>", identical from every
member. `officina_dorsum.h` unchanged.

Census reads the new text: the root cause of a failed group is the
root of the INNER cause, looked up from the named member
(`_circulum_ex_causa`). Census fixture grew from 6 to 11 functions
(good cycle, two failed cycles, a plain chain).

Launcher: `recusanda.c` (the stable refusal example) was a mutual
recursion; it now calls setjmp ("dorsum: aedificatum interpretis
solius"). New fixture `circulus.c`.

Census, whole world: 10,772 -> 11,614 of 13,068 native (82.4% ->
88.8%); "recursio mutua" 1,080 -> 0. Top causes now: vocatum absens
sqlite3_prepare_v2 762 (was 626), aedificatum interpretis solius 128
(was 57), br_ssl_client_zero 73, setpgid 44. The rises are former
cycle members now counted under what really blocks their group.

Tests: nativum section "dorsum circulus" (par/impar through an
outside caller, 0/1/10/1001; three-cycle asked through its middle
member; failed three-cycle, same text three times; member calling a
refused outsider; self-recursion alone; member that calls itself and
another), launcher section "circulus", census fixture. Red first
(22/38 and 44/55). Officina 20/20; amalgam VERIFICATUM; NOVA 0;
examen corpus holds.

Plants: 11. Ten red, sources IDEM. Two were green on the first run
and exposed weak tests, now strengthened (worklog: self-call as first
member; "installed" only visible after a later successful compile).
One (hole with the upper address half dropped) spun and was cut off
by the plant limit at 900 s: PENDET, proves nothing, not replaced -
"hole bound to the wrong entry" covers the fill.

Cursor sweep (interpreted; this task does not touch the interpreter):
245 | 15 | 0 | 175 | 5 | 0 | 36 / 476 against 249 passing in II.7c.
The machine was under load from the middle of the run (suites at
half speed); sigillum, sonus, stilus_terminalis, stml_pulchrum timed
out and pass alone with IDENTICAL instruction counts (sonus
1,597,904,982; sigillum 1,146,861,546). Cursor gate 199/199.
Speed not re-measured: straight-line native code is unchanged; a call
inside a group costs a 4-instruction address load instead of 1-4.

## 2026-12-10 — M5b II.9: the refusal text split

INTENTIO. Plan task 9 (C3, spec VI.5): "vocat $x interpretatum" was
used both for a refused house function and for a callee that is not
in the world at all. Fran kept the plan's text for the second case
("keeping the plan sounds good"), knowing it is slightly off for
unloaded vendor code (sqlite3_prepare_v2, 762 functions).

RELATIO. Backend: callee not in the linked world ->
"vocat $x: aedificatum deest"; refused house function -> old text.
A failed group wraps whichever applies. Census: the new form goes
straight to "vocatum absens: x" (no second lookup); the old lookup
branch stays as a defence.

Census, whole world: output byte-identical to II.8 (11,614 / 13,068,
88.8%, same root lines). In the table's cause column 144 functions
now carry the new text and 1,277 the old one.

Tests: nativum section "recusatio nominata" (missing callee -> new
text; refused house callee -> old; a caller one level above the
missing callee -> old, naming the house function; failed group wraps
the new text; refused functions still run interpreted); the old
"$ignota" assertion and the census fixture's cause column updated.
Red first (6/8, 37/38, 14/17). Officina 20/20; amalgam VERIFICATUM;
NOVA 0; cursor gate 199/199. No full sweep: neither the interpreter
nor the lexicon is touched.

Plants: 4 (texts swapped both ways; census not reading the new form;
census root without the title). All red, sources IDEM. The machine
slept during the two census plants (wall times of hours); both
completed red then green.

## 2026-12-12 — M5b II.10: the ratchets

INTENTIO. Both counts of the slice end as gates: the cursor list
grows from fresh sweeps, and the native share gets a floor.

RELATIO.

Sweeps (`./officina/cursor.sh`, 476 suites, native capture renewed
first: 455 pinned, 11 non-deterministic, 5 link failures):

| sweep | passing | bad exit | sistere | traps | faults | crashes | timeouts |
|---|---|---|---|---|---|---|---|
| 1 (30 s) | 252 | 16 | 0 | 174 | 5 | 0 | 29 |
| 2 (30 s) | 251 | 15 | 0 | 175 | 5 | 0 | 30 |
| 3 (30 s) | 251 | 15 | 0 | 175 | 5 | 0 | 30 |
| long (`-mora 300`) | 267 | 20 | 0 | 178 | 6 | 0 | 5 |

Stdout lane, sweeps 2-3: 244 eaedem | 3 DIFFERUNT | 1 sine nativa |
3 exclusae (long: 259 | 3 | 2 | 3).

The 30 timeouts at 30 s, told apart by the long sweep:
- pass, slow (16): temperley 26 s (passed once at 30 s), matrix 28 s,
  situs 34 s, thesaurus 51 s, icones 69 s, gabc 72 s,
  tintinnabulum 77 s, radices 80 s, interpolatio 85 s,
  auscultatio 91 s, concentus 98 s, dependentia 121 s,
  runae_graphemata 142 s, cantor 148 s, horreum_probatio 274 s (no
  native capture), recensio_carminis 287 s;
- end in a real failure (9): plexus 36 s (VITIUM, datum externum
  non solutum: TABULA_NODORUM_NUMERUS), aemulator_hospes 38 s
  (trap openpty), reticulum 73 s (EXITUS 1), cellae 98 s (trap tan),
  natura_canones 117 s (EXITUS 1), extensio 131 s (EXITUS 1),
  dithering_exemplaria_velox 152 s (trap tanh), musicxml_totalitas
  184 s (EXITUS 1), custodia 199 s (trap fstat);
- non finita CCC s (5): cellae_lenta, horreum_cliens, laqueus,
  psalmodia, surdus.

Unstable class, found here: compilator, multiplexor and
secretum_mittere end differently from sweep to sweep (trap `select`
in some, VITIUM "monstrator nullus/humilis" or EXITUS 1 in others).
None passes; the list is not affected. For compilator this
contradicts the II.7b entry ("deterministic") - filed in the ledger,
not investigated in this task.

The list (`fixa/cursor_transitus.txt`): 199 -> 229. 30 new by the
slice 1 rule (three sweeps, under 10 s, stdout idem); every listed
suite still meets the rule, none removed. The header names what
passes and stays out: 16 slow (10 s or more), energia /
psalmodia_tabula / testa (stdout depends on the host; testa prints
timings, new here), commandi / entitas / multipart (excluded in
cursor.c), gabc_pictura (native output non-deterministic, so no
capture), and the 15 that pass only under the 300 s ceiling.

Gate `cursor` with the new list: 229 sanae | 0 regressae / 229.
Warm 208 s; COLD (`officina/build/captare_bin` removed) 298 s - the
number slice 1 left unmeasured.

Gate `census-nativus` (new): `officina/census_porta.sh`, merge tier,
covers officina/fontes, silva/fontes, lib/*.c, include, the census
tool and the minimum file; registered in pythonica PORTAE. Reads
`fixa/census_minimum.txt` (one number; `#` and empty lines ignored),
runs `census_nativus.sh -minimum N`, prints
`PORTA CENSUS: P% nativae, minimum M% - sana|INFRA`. Exit 0 / 1 / 2.
Minimum pinned at 88 (measured 11,614 / 13,068 = 88.8%, rounded
down). The gate takes 12 s warm.

Two decisions beyond the plan (Fran approved the surface):
- the launcher test runs the gate on the census fixture (45.4%) with
  a temporary minimum file (`-minimum-via`, `-fons`), not on the
  world; "the real file exits 0" is the gate itself;
- a bad minimum file (absent, no number, not an integer, two
  numbers) is exit 2 "plagula minimi vitiosa", never a minimum of 0.
Also: no census summary line = exit 2, because a failed build of the
census tool exits 1 and would otherwise read as "below minimum".

Tests: launcher section "census porta" (46 -> exit 1 INFRA; 45 with
a comment line -> exit 0 sana; four bad files -> exit 2). Red first
(6/16). Officina 20/20; pythonica sana; NOVA 0.

Plants: 6 (census comparison inverted; INFRA exits 0; sana / INFRA
swapped; two numbers accepted; comments not skipped; bad file read
as minimum 0). All red, sources IDEM.

## M5b sectio II — oraculum sanatum, dorsum dilatatum: RELATIO (2026-12-12)

Slice 2 is complete (tasks 1-10 of `officina-m5b-plan-2.md` and four
added on the way: 1b, 6b, 7b, 7c; all from quinta). The interpreter
and the native binary agree on the five suites that disagreed after
slice 1; the backend accepts narrow operations and recursion groups;
both counts are held by gates.

BOTH COUNTS AFTER EACH TASK (sweep: `./officina/cursor.sh`, 476
suites, 30 s ceiling, loads differed so timeouts are not comparable
row to row; census: `./officina/census_nativus.sh`, 13,068
functions):

| task | passing | bad exit | sistere | traps | faults | crashes | timeouts | native |
|---|---|---|---|---|---|---|---|---|
| before (I.9) | 215 | 12 | 1 | 223 | 3 | 0 | 22 | - |
| 1 static initialisers | 219 | 9 | 0 | 223 | 3 | 0 | 22 | - |
| 1b absent data named | 218 | 8 | 0 | 223 | 3 | 0 | 24 | - |
| 2 `HUGE_VAL` | 219 | 7 | 0 | 223 | 3 | 0 | 24 | - |
| 3 fused multiply-add | 220 | 6 | 0 | 223 | 3 | 0 | 24 | - |
| 4 the census | no sweep | | | | | | | 10,094 (77.2%) |
| 5 host functions I | 221 | 6 | 0 | 220 | 3 | 0 | 26 | 10,118 (77.4%) |
| 6 host functions II | 234 | 13 | 0 | 192 | 4 | 0 | 33 | 10,432 (79.8%) |
| 6b qsort | 252 | 15 | 0 | 176 | 4 | 0 | 29 | 10,432 |
| 7 narrow operations | 251 | 13 | 0 | 177 | 4 | 1 | 30 | 10,772 (82.4%) |
| 7b pointer checks | 249 | 12 | 0 | 178 | 5 | 0 | 32 | 10,772 |
| 7c hang guards | 249 | 15 | 0 | 176 | 5 | 0 | 31 | 10,772 |
| 8 recursion groups | 245 | 15 | 0 | 175 | 5 | 0 | 36 | 11,614 (88.8%) |
| 9 refusal text split | no sweep | | | | | | | 11,614 |
| 10 the ratchets | 251 | 15 | 0 | 175 | 5 | 0 | 30 | 11,614 |

(Row 10 is sweeps 2 and 3 of three; the first gave 252. With a 300 s
ceiling: 267 | 20 | 0 | 178 | 6 | 0 | 5. The 11-14 hand count of 85%
was 6,754 / 7,926 in a smaller world and is not comparable.)

Gated: `cursor` 199 -> 229 suites; `census-nativus` (new) at a floor
of 88%.

What exists after the slice:
- demissio: `offsetof`, address plus constant and the address of a
  function-local static in static initialisers; an unevaluable
  initialiser halts by name at use (II.1); absent external data
  halts by name (II.1b).
- lexicon: `HUGE_VAL` is infinity (II.2). House flags:
  `-ffp-contract=off`, so clang computes `a * b + c` as written
  (II.3).
- machinula built-ins: descriptors, chmod, system (II.5); the libc
  set with sscanf (II.6); qsort calling back into the program
  (II.6b). Every built-in checks its pointers like an interpreted
  read or write (II.7b). A built-in that fails without a halt is a
  VITIUM (II.7c).
- dorsum: narrow compare and arithmetic (II.7); recursion groups
  compiled together (II.8); "vocat $x: aedificatum deest" for a
  callee outside the linked world, "vocat $x interpretatum" only for
  a refused house function (II.9).
- tools: `census_nativus.sh` (II.4), `census_porta.sh` (II.10);
  `silva.planta` has a time limit and kills what it started (II.7c).

WHAT IS STILL RED AND WHY (long sweep, 209 of 476 not passing):

| class | suites | first stop |
|---|---|---|
| vendor code | 112 | sqlite3 103, BearSSL 9 (ledger 01M7DZE7) |
| missing built-in: network | 28 | socket 21, select 4, getaddrinfo 2, getifaddrs 1 |
| missing built-in: processes and descriptors | 17 | openpty 3, fstat 3, flock 2, usleep 2, symlink, signal, sigemptyset, realpath, mmap, fdopen, execvp |
| missing built-in: libc | 10 | fscanf 3, tanh 2, tan, vfprintf, rewind, difftime, __atomic_store_n |
| house code outside the world | 10 | fenestra_* 4, tabula_nodorum_* 3, memoria_exsecutabilis_reservare, exemplar_creare, clonatio_facere |
| test-local helper | 1 | fixa_norma_usus |
| bad exit | 20 | a real assertion fails interpreted; not investigated |
| fault | 6 | named data absent 4 (plexus, speculum, speculum_fontium, vitrea_servus); null pointer 2 (colloquia_visus, compilator) |
| not finished in 300 s | 5 | cellae_lenta horreum_cliens laqueus psalmodia surdus |
| passing, not listed | 38 | 16 slow, 15 only under 300 s, 6 host-dependent stdout, 1 without native capture |

(The first six rows are the 178 traps.)

Bad exits (20): antiphonale_latus argon2id contractio credo_volumina
extensio fiducia_diffisa http2 lectiones musicxml_totalitas
natura_canones natura_glossae natura_quaesitor reticulum
secretum_mittere specula tls13_nuntii tls13_servus tls_alpn
tls_bearssl tls_servus. Seven are left from slice 1's twelve; the
other thirteen used to stop earlier at a trap or a timeout. The five
that slice 1 suspected of computing something else (sonitus, cantus,
calendarium, json, glyphae_ductae) all pass.

Native refusals (1,454 functions, 107 root causes): sqlite3 839
over 23 names (sqlite3_prepare_v2 alone 762), BearSSL 227 over 21
names, a built-in the backend does not have 128, and 260 over 62
other causes (setpgid 44, fstat 21, getaddrinfo 18, socket 16, too
many arguments 12, variadic 5).

Spec acceptance: VI.5 met (pinned at 88; target set from the
measurement; the old text now has one meaning). VI.6 met (narrow rows
at the edges; `circulus.c` compiled; `recusanda.c` refuses through
setjmp). VI.7 held at every commit.

Changed from the plan on the way:
- 1b, 6b, 7b, 7c were not planned: each came from a sweep finding
  (a nameless fault; qsort stopping 15 suites; a crash; a four-day
  hang in a plant);
- 3 was a decision, not a feature: clang follows the interpreter;
- 8: `recusanda.c` could not stay the refusal example once groups
  compile, so it refuses through setjmp;
- 10: the census gate is tested on the fixture, and a bad minimum
  file is exit 2.

Named limits left open: three suites end differently from sweep to
sweep (question 01M9PBQH); explicit `fma` in source (wish 01M8SRTR);
one group plant hung instead of failing (II.8, cut at 900 s, not
understood); speed was not re-measured after II.7b's checks beyond
the three benchmark rows.

Bars at the end: officina 20/20, launcher suite 30 sections, gate
`cursor` 229/229, gate `census-nativus` 88.8% over 88.

Ledger: the slice's park 01M8QDNV closes with this report. What
remains is in a new park for slice 3 (native code calling interpreted
code, `qsort` first; spec V outline), which takes the open question
on unstable suites, a new question on the twenty bad exits, and the
`fma` wish. Next named milestone after M5b: M6, x86-64 (wish
01M9PD5N).

## 2026-12-14 — M6 gradus 1: INTENTIO + I.1 (the region on Linux)

**INTENTIO.** Stage 1 of M6: the interpreter on Linux x86-64 (WSL2
Ubuntu 24.04 on the Windows machine). Plan:
project-specs/officina-m6-plan-1.md (commit 585bdfe0d), eight
tasks; decisions D0-D4 approved by Fran, D5 (one amalgam for both
hosts) to be put with task 2. Writing and commits happen in quinta
on the Mac; runs happen in a second checkout inside WSL
(`~/code/rhubarb-quinta`), fed by git bundle because that machine
cannot reach GitHub unattended. Ledger: park
01M9VDNMRXQ7Y84N2TQHZ00GBB.

**I.1 done.** The region is now given on Linux: both mappings carry
`MAP_NORESERVE` where the host defines it. New
`regio_causa_ultima()` names why a region was refused; three tools
print it instead of running on with a NULL region; the host check
no longer crashes after a refused machine. Mac unchanged (officina
20/20, cursor gate 229/229); host check 81/81 on Mac, under Rosetta
and on Ubuntu; region test 84/84 on all three (Ubuntu under clang
and gcc). Details: officina/fontes/officina_regio.worklog.md.

**Found.** `officina/compile_probationes.sh` does not build on
Linux (macOS-only sources in its list) - task 5, as planned. Until
then single tests are hand-built on Ubuntu against the root
library. The Ubuntu amalgam run still needs the manifest
regenerated there, which dirties that checkout - task 2.

## 2026-12-15 — M6 I.2: one amalgam for both hosts (D5)

Fran chose D5 option 1: "i think one amalgam with both variants
makes sense". The officina amalgam now carries both variants of
its one host-dependent file (executable memory), each under a
preprocessor guard; the manifest lists both; the three
`hospes="macos"` marks in officina/aedificatio.stml are gone and
both variant files are declared inputs of the amalgam actions.

Test (officina/build/m6/wsl_t2_probatio.sh), on a clean Ubuntu
checkout: before - full amalgamare failed, regenerated manifest
differed, tree dirty; after - amalgam `recens`, `VERIFICATUM` with
host check 81/81, manifest and exclusions regenerate identical,
0 files modified. Mac: officina amalgam VERIFICATUM 81/81, silva
and tessera amalgams byte-identical (`recens`), three manifests
`recens`, officina 20/20, silva 57/57, tessera 15/15, NOVA 0.

The "81 against 77" question of the plan is void: the Mac reports
81 too (77 was an older count). Mechanism notes:
silva/instrumenta/silva_amalgama.worklog.md.

Left for others: tessera's amalgam has the same one-host problem
on Ubuntu (the port session's open item); the same policy line
would solve it, not done here.

### 2026-12-15 - M6 I.3: the host-aware lexicon loader

Fran approved the header ("yes, that looks good to me") and the
implementation ("yes, that sounds great").

New module silva/fontes/silva_lexicon_hospitis.{c,h}: three
functions (native host name, path of the host's supplement, compose
common text + supplement). New file silva/fontes/systema_linux.h:
one answer per section of systema_posix.h, all 53 `nondum` for now,
so the composed text on Linux equals the common text byte for byte;
Task 4 replaces them and is done at zero. Two changes from the
plan's wording, both shown to Fran first: sections match by title
and occurrence number (titles repeat), and the "same / differs"
lists are marks in the supplement instead of lists in C.

The six sites go through it: praeparator.c (also watches the
supplement's mtime), cursor.c, fusor.c, interpretare.c,
census_nativus.c, probatio_officina_vindex.c. On the Mac there is
no supplement, so none of them reads a second file.

Changed after the header was approved: the compose function returns
`constans character*`; a bare mark followed by text is an error.

Measured. Mac: new suite 58 assertions green (red first: 14 of 26
failing against a stub), silva 58/58, officina 20/20, cursor gate
229/229, census 88.1 % (floor 88), auspex CERTIFICATAE, both
amalgams VERIFICATUM (silva 40/40, officina 81/81), NOVA 0, examen
ACCIPE on nine files, generata sana. Ubuntu 24.04 (diff applied on
6f25e8dc4): new suite and probatio_silva_lexicon green with host
`linux` and the real pair, both amalgams VERIFICATUM (officina
81/81).

Not covered: no officina tool was RUN on Ubuntu with the loader.
`./officina/interpretare.sh` compiles all objects there and then
fails at link for want of `-lm` (sin, cos, sqrt...), which is the
launcher's own gap and belongs to Task 5/6. So the refusal path
("lexicon hospitis: ...") in the tools is compiled but not exercised
on Linux. Notes: silva/fontes/silva_lexicon_hospitis.worklog.md.

## 2026-12-15 - M6 I.4, group 1: base types, time, stat on Linux

First of the Linux groups. Three decisions from Fran before the
tests: the Linux lexicon defines `__linux__` itself (the interpreter
predefines no host macros, and house code chooses `st_mtim` /
`st_mtimespec` by that macro); a small tool prints the composed
lexicon; one commit per group.

New: `./officina/lexicon.sh` (officina/instrumenta/principalia/
lexicon.c) prints the POSIX lexicon the interpreter uses on this
host, `-hospes linux` for the other host. `officina/auspex_posix.sh`
now carries one table and one header list per host; on Linux it
certifies the composed text under clang and gcc.

Linux answers written: base types (`dev_t` 8 unsigned, `mode_t` 4,
`nlink_t` 8, `blksize_t` 8, `suseconds_t` 8), `time.h`
(`CLOCK_MONOTONIC` 1, no `CLOCK_UPTIME_RAW`), `sys/stat.h` (144
bytes, glibc field order, `st_atim`/`st_mtim`/`st_ctim`),
`sys/time.h` + first `unistd.h` + second always-on section marked
same, and `postulata_atomica.h` (gcc refused the common text's
built-in redeclarations). 46 of 53 sections remain `nondum`.

Red first: Ubuntu certifier agreed with the real headers and
disagreed with the lexicon under both compilers; the silva real-pair
test failed 8 of 14 on the Mac.

Measured. Ubuntu 24.04: `auspex_posix: FORMAE CERTIFICATAE` under
clang 18 and gcc 13; plants red (table `st_rdev` +4; lexicon: extra
`int` before `st_uid`, `blksize_t` as `int`, `CLOCK_MONOTONIC` 6);
silva lexicon tests 2/2. Mac: certifier's two generated files
byte-identical to the old script's, `./officina/lexicon.sh` output
byte-identical to systema_posix.h; silva test plants red (no
`__linux__` line; `st_mtimespec` member).

Not covered: nothing interpreted has run on Ubuntu against these
shapes yet (Task 5/6); `__linux__ == 1` in the certifier cannot fail
under a real Linux compiler. Notes:
silva/fontes/silva_lexicon_hospitis.worklog.md.

## 2026-12-15 - M6 I.4, group 2: fcntl, *at, errno, access, wait

Group 1 committed as 76f52f052 (first attempt refused by the
pre-commit diagnostics: a `tolera` excuse in auspex_posix.sh that no
longer absorbed anything once the compiler became a variable, and a
bare `uname`; fixed with tools/hospes.sh, nothing had been committed).

Group 2 answers: `fcntl.h,sys/file.h` (every open flag except the
access modes differs: `O_CREAT` 0x40, `O_TRUNC` 0x200, `O_APPEND`
0x400, `O_NONBLOCK` 0x800, `O_NOFOLLOW` 0x20000, `O_CLOEXEC`
0x80000; `AT_FDCWD` -100, `AT_SYMLINK_NOFOLLOW` 0x100; `F_*` and
`LOCK_*` equal; no `O_EVTONLY`), both `errno.h` sections (`EAGAIN`
11, `ENAMETOOLONG` 36, `ENOTSUP` 95, `ECONNABORTED` 103, `EISCONN`
106, `EINPROGRESS` 115), and four sections marked same (second and
third `unistd.h`, `stdlib.h`, `sys/wait.h`). 39 of 53 remain.

Red first: Ubuntu certifier disagreed with the lexicon on the open
flags and `O_EVTONLY` under both compilers; real-pair test 14/22.
Green: Ubuntu `FORMAE CERTIFICATAE` (clang 18, gcc 13), lexicon tests
2/2; plants red (`O_CREAT`, `EAGAIN`, `AT_FDCWD`, `ENOTSUP` set to
their Darwin values). Mac: certifier output unchanged, real-pair
test green.

Not covered: the wait macros stay declared as functions, as in the
common text; whether the interpreter's built-ins evaluate them
rightly on glibc is Task 6. `errno` itself lives in systema_c89.h and
is not looked at here.

## 2026-12-16 - M6 I.4, group 3: dirent, poll, select

INTENTIO: answer the three directory/readiness sections for Linux
x86-64 (group 2 committed as 8d654d1ac, 18 owed gates green).

Measured on Ubuntu 24.04 (clang 18 and gcc 13 agree):
- `struct dirent` is 280 bytes, not 1048: `d_ino` 0/8, `d_off` 8/8
  (signed), `d_reclen` 16/2, `d_type` 18/1, `d_name[256]` at 19.
  No `d_namlen`, no `d_seekoff`. `DT_*` values are the Darwin ones.
- `struct pollfd` and `POLL*` are identical; `nfds_t` is 8 bytes
  unsigned (Darwin 4).
- `fd_set` is 128 bytes on both, but alignment 8 (array of long)
  against Darwin's 4. The opaque stand-in is therefore
  `long __opacum[16]` on Linux.

House code reads neither `d_namlen` nor `d_seekoff`; the only member
the interpreter's host bridge reads is `d_reclen`
(officina_machinula.c), present on both hosts.

RELATIO:
- Red first: Ubuntu certifier disagreed with the lexicon under both
  compilers (dirent size, no `d_off`); Mac real-pair test 21/30.
- Green: Ubuntu `FORMAE CERTIFICATAE` (clang + gcc), lexicon tests
  2/2, 36 of 53 sections still open. Mac: certifier line unchanged,
  both generated TUs byte-identical to the pre-M6 script's, real-pair
  test green, NOVA 0, diagnostics 0, examen ACCIPE.
- Plants (Ubuntu, each red under both compilers, then restored):
  `d_name[1024]`; `d_reclen` as unsigned int; `nfds_t` as unsigned
  int; `fd_set` from `int[32]` (caught only by the alignment
  assertion - the size is the same).
- A comment in the Linux answer that named the two missing Darwin
  members broke the "member absent" test; reworded the comment
  rather than weakening the test.

Not covered: nothing interpreted has walked a directory or polled on
Ubuntu yet (tasks 5/6); `FD_*` stay declared as functions, as on the
Mac, so how the interpreter evaluates them against glibc's macros is
task 6's question; member absence (`d_namlen`) is held by the silva
text test, not by the certifier.

## 2026-12-16 - M6 I.4, group 4: signals, sigaction, termios, ioctl

INTENTIO: answer both `signal.h` sections, `termios.h` and
`sys/ioctl.h` for Linux x86-64 (group 3 committed as 6dac00370, 18
owed gates green).

Measured on Ubuntu 24.04 (clang 18 and gcc 13 agree):
- Signal numbers: the first section's seven (SIGHUP .. SIGTERM) are
  the Darwin values, so it is answered "same". The second section's
  differ: SIGBUS 7 (10), SIGUSR1 10 (30), SIGUSR2 12 (31), SIGCHLD 17
  (20), SIGCONT 18 (19), SIGTSTP 20 (18). SIGTTIN/SIGTTOU/SIGWINCH
  are the same.
- `SA_RESTART` 0x10000000, `SA_ONSTACK` 0x08000000, `SA_SIGINFO` 4,
  `SS_DISABLE` 2 - all different.
- `sigset_t` 128 bytes (Darwin 4); `struct sigaction` 152 (16) with
  `sa_restorer`; `siginfo_t` 128 with a union at 16, so `si_addr` is
  at 16 (Darwin 24) and the POSIX names are macros into the union, as
  glibc does it; `stack_t` has flags BEFORE size; `ucontext_t` 968
  with the registers embedded (`uc_mcontext.gregs[23]`), not behind a
  pointer.
- `struct termios` 60 bytes (72): 4-byte flags, `c_line`, `c_cc[32]`;
  `ISIG` 1, `VINTR` 0, `VQUIT` 1, `VMIN` 6, `VTIME` 5,
  `_POSIX_VDISABLE` 0. `struct winsize` identical; `TIOCGWINSZ`
  0x5413, `TIOCSWINSZ` 0x5414, `TIOCSCTTY` 0x540E.

Finding - feature-test macro: the certifier's Linux side compiled
the real headers under `_GNU_SOURCE`, where glibc turns `SIGSTKSZ`
and `MINSIGSTKSZ` into a `sysconf` call (not a constant, cannot be
certified). The house builds under `_DEFAULT_SOURCE`
(include/postulata_posix.h), where they are 8192 and 2048. The
certifier now uses `_DEFAULT_SOURCE` too; groups 1-3 still agree.
The `REG_*` register indices exist only under `_GNU_SOURCE`, so the
lexicon does not define them (rbp 10, rsp 15, rip 16 are in a
comment for stage 2).

Finding - alternate stack: officina_effugium.c sizes its alternate
signal stack by `SIGSTKSZ`: 131072 bytes on the Mac, 8192 on Linux.
Not a lexicon matter, but a risk for tasks 5/6 (filed in the
ledger).

RELATIO:
- Red first: Ubuntu certifier disagreed with the lexicon under both
  compilers (signal numbers, SA_* flags); Mac real-pair test 30/42.
- Green: Ubuntu `FORMAE CERTIFICATAE` (clang + gcc), lexicon tests
  2/2, 32 of 53 sections still open. Mac: certifier line unchanged,
  generated TUs byte-identical, real-pair test green, NOVA 0 (one
  glossary entry: `band`, from `si_band`), diagnostics 0, examen
  ACCIPE.
- Plants (Ubuntu, each red, then restored): SIGUSR1 30; SA_SIGINFO
  0x40; `stack_t` in Darwin order; `sigset_t` one long; 8 extra
  bytes before the siginfo union; `gregs[22]`; `c_cc[20]`; VMIN 16;
  TIOCGWINSZ Darwin.
- Two plants were empty on the first try and are recorded as such:
  removing siginfo's `__pad0` changes nothing (the union's pointer
  aligns it anyway - same lesson as stat's `__pad0`), and my first
  `stack_t` pattern did not match the formatter's spacing. A third
  hit stat's `__pad0` instead of siginfo's and was redone.

Not covered: no signal handler has run interpreted on Ubuntu (tasks
5/6); the opaque tail of `ucontext_t` is certified by total size
only; `REG_*` deliberately absent.

## 2026-12-16 - M6 I.4, group 5: sockets and name lookup

INTENTIO: answer the six network sections for Linux x86-64 (group 4
committed as c86ddeaa9, 18 owed gates green).

Measured on Ubuntu 24.04 under `_DEFAULT_SOURCE` (clang 18 and gcc
13 agree):
- Socket options all differ: `SOL_SOCKET` 1 (0xffff), `SO_REUSEADDR`
  2 (4), `SO_KEEPALIVE` 9 (8), `SO_ERROR` 4 (0x1007), `SO_RCVTIMEO`
  20, `SO_SNDTIMEO` 21, `MSG_NOSIGNAL` 0x4000 (0x80000), `AF_INET6`
  10 (30). `SO_NOSIGPIPE` does not exist. `AF_UNSPEC/UNIX/INET`,
  `SOCK_STREAM`, `IPPROTO_TCP`, `TCP_NODELAY`, `SHUT_*`, `INADDR_*`
  are the same.
- Addresses carry no length byte: `sa_family`/`sin_family`/
  `sun_family` are 2 bytes at offset 0. `sockaddr` and `sockaddr_in`
  stay 16 bytes; `sockaddr_un` is 110 with `sun_path[108]` (106/104).
- `struct addrinfo` is 48 bytes on both, but `ai_addr` (24) comes
  BEFORE `ai_canonname` (32) - the reverse of Darwin.
  `AI_NUMERICSERV` 0x400 (0x1000), `EAI_NONAME` -2 (8).
- `arpa/inet.h`, `net/if.h` (`IFF_UP` 1, `IFF_LOOPBACK` 8) and
  `ifaddrs.h` (56 bytes, same offsets; glibc's `ifa_dstaddr` is a
  macro into a union at the same place) are answered "same".

RELATIO:
- Red first: Ubuntu certifier disagreed with the lexicon under both
  compilers (socket options, `SO_NOSIGPIPE` defined, `MSG_NOSIGNAL`);
  Mac real-pair test 43/55.
- Green: Ubuntu `FORMAE CERTIFICATAE` (clang + gcc), lexicon tests
  2/2, 26 of 53 sections still open. Mac: certifier line unchanged,
  generated TUs byte-identical, real-pair test green, NOVA 0,
  diagnostics 0, examen ACCIPE.
- Plants (Ubuntu, nine, each red under both compilers on the first
  try, then restored): `SOL_SOCKET`, `AF_INET6`, `MSG_NOSIGNAL`,
  `EAI_NONAME`, `AI_NUMERICSERV` at Darwin values; `SO_NOSIGPIPE`
  defined again; `sockaddr` with a length byte; `sun_path[104]`;
  `addrinfo` in Darwin order.

Not covered: no socket has been opened interpreted on Ubuntu (tasks
5/6); `htons`/`htonl`/`ntohs` are declared as functions (glibc has
them as macros over builtins) - evaluation is task 6's question;
`struct sockaddr_storage`, which lib/tcp_posix.c uses, is declared
by the lexicon on NEITHER host (an existing gap, not introduced
here); no `sockaddr_in6`.

## 2026-12-17 - M6 I.4, group 6: mmap flags

INTENTIO: answer the `sys/mman.h` section for Linux (Fran: "great!
yes lets commit and we can continue with group 6"; group 5 committed
as 0719555cf, 18 owed gates green).

Measured on Ubuntu 24.04 under `_DEFAULT_SOURCE` (clang 18 and gcc
13 agree): `PROT_NONE/READ/WRITE/EXEC` 0/1/2/4, `MAP_SHARED` 1,
`MAP_PRIVATE` 2 and `MAP_FAILED` -1 are the same as Darwin;
`MAP_ANON` is 0x20 (Darwin 0x1000); `MAP_JIT` does not exist. The
Linux answer leaves `MAP_JIT` out: its only user is
lib/memoria_exsecutabilis_macos.c, and the Linux road
(memoria_exsecutabilis_posix.c) uses `mprotect`.

RELATIO:
- Red first: Ubuntu certifier disagreed under both compilers
  (`MAP_ANON == 0x20`, `MAP_JIT` defined); Mac real-pair test 55/59.
- Green: Ubuntu `FORMAE CERTIFICATAE` (clang + gcc, groups I-VI),
  lexicon tests 2/2, 25 of 53 sections still open. Mac: certifier
  line unchanged, generated TUs byte-identical, real-pair test green,
  NOVA 0, diagnostics 0, examen ACCIPE, formator CONFORMIS on the
  test.
- Plants (Ubuntu, four, each red under both compilers on the first
  try, then restored): `MAP_ANON` at the Darwin value, `MAP_JIT`
  defined again, `PROT_EXEC` 8, `MAP_PRIVATE` 4.
- The real-pair test's "an unanswered section still shows Darwin
  text" check moved from `MAP_ANON` to `pthread_jit_write_protect_np`
  (pthread.h, group 7); group 7 must retire it.

Not covered: nothing interpreted has mapped memory on Ubuntu yet
(tasks 5/6). `MAP_NORESERVE` (not measured here), which
officina_regio.c uses behind `#ifdef`, is declared by the lexicon on
neither host - same as before; interpreted code takes the `#else`
arm. `MAP_FAILED` is not asserted (a pointer comparison is not a
constant expression); it is -1 on both hosts by measurement.

## 2026-12-17 - M6 I.4, group 7: the remaining 25 sections (task 4 closes)

INTENTIO: answer every section still open, so the Linux lexicon has
no Darwin text left (Fran: "excellent! okay, yes lets commit group 6
and continue with 7"; group 6 committed as 760e99a63, 18 owed gates
green).

Measured on Ubuntu 24.04 under `_DEFAULT_SOURCE` (clang 18 and gcc
13 agree; officina/build/m6/t4_g7_mensura.log):
- Answered with text (7): `pthread.h` (only `pthread_atfork`; the
  Darwin JIT write-protect call does not exist), `setjmp.h`
  (`sigjmp_buf` 200 bytes, alignment 8; Darwin 196), `sys/utsname.h`
  (390 bytes, six 65-byte fields; Darwin 1280, five of 256; no
  `_SYS_NAMELEN`), `unistd.h` identity (no `getpeereid`),
  `unistd.h` sysconf (`_SC_NPROCESSORS_ONLN` 84; Darwin 58),
  `dlfcn.h` (`RTLD_LOCAL` 0, `RTLD_GLOBAL` 0x100; Darwin 4, 8),
  `sys/resource.h` (rusage 144 and rlimit 16 with the same offsets,
  `RLIMIT_CORE` 4; `rusage_info_v4` left out).
- Same as Darwin (3): `utime.h` (utimbuf 16), `stdio.h`, `unistd.h`
  (dup, isatty, readlink).
- Absent (15): `libkern/OSCacheControl.h`, `util.h`, `sys/event.h`,
  `libproc.h` (headers do not exist on Ubuntu), `postulata_neon.h`
  (ARM only; `__ARM_FEATURE_SHA2` undefined on x86-64), the nine
  `android/*` sections and `sys/system_properties.h`.

RELATIO:
- Red first: Ubuntu certifier disagreed under both compilers
  (`sigjmp_buf`, `utsname`); Mac real-pair test 61/79.
- Green: Ubuntu `FORMAE CERTIFICATAE` (clang + gcc, groups I-VII),
  "0 sectiones nondum", lexicon tests 2/2. Mac: certifier line
  unchanged, generated TUs byte-identical, real-pair test green,
  NOVA 0, diagnostics 0, examen ACCIPE, formator CONFORMIS on the
  test.
- Plants (Ubuntu, ten, each red under both compilers on the first
  try, then restored): `sigjmp_buf` at the Darwin shape, utsname
  `release[256]`, `_SC_NPROCESSORS_ONLN` 58, `RTLD_GLOBAL` 8,
  `RTLD_LOCAL` 4, a rusage member removed, `RLIMIT_CORE` 5,
  `RUSAGE_INFO_V4` defined again, `__ARM_FEATURE_SHA2` defined, and
  a wrong `struct utimbuf` in place of the "same" answer.
- The real-pair test's "unanswered section still shows Darwin text"
  check is retired; it now asserts that no Darwin-only text is left
  and that the open count is zero.

Not covered, and gaps found (ledger note under the M6 park):
- Function declarations are not certified, only constants and
  shapes; that the kept functions exist was checked once by
  taking their addresses against the real headers (the measurement
  script), not by the certifier.
- `pty.h`: lib/pseudoterminale_posix.c includes it on Linux for
  `openpty`; the lexicon has no such section (only `util.h`, absent
  on Linux). The supplement can only answer sections the common
  file has.
- `struct ucred` / `SO_PEERCRED`, used by lib/canalis_posix.c on
  Linux, are declared nowhere.
- `jmp_buf` in systema_c89.h is 192 bytes (Darwin); glibc x86-64 is
  200. The interpreter handles setjmp itself, so this matters only
  if such a buffer reaches the real setjmp on Linux - not checked.
- glibc's `sigsetjmp` is a macro over `__sigsetjmp`; the lexicon
  declares a function (task 6's question, like `htons`).
- Nothing interpreted has run on Ubuntu against any of these shapes
  yet (tasks 5/6).

## 2026-12-17 - M6 I.5, group 1: the suite runner by host

INTENTIO: task 5 (the officina suite on Ubuntu). Fran approved a
split into four groups after the baseline, and "omit per section"
for native sections inside mixed suites ("okay, great. yes, that
seems like a good approach").

Baseline on Ubuntu 24.04 (officina/build/m6/t5_basis.log,
t5_causae.log): the untouched runner does not build (it names
`memoria_processus_macos` and `memoria_exsecutabilis_macos`). With
only the `_macos` -> `_posix` substitution, 15 of 20 suites pass.
The plan's premise ("five native suites") does not hold: only
`probatio_officina_nativum` is wholly native. The five red suites:
- lanceatores 0/30: every officina launcher fails to link on Linux
  (`sin`, `cos`, ... undefined - no `-lm`). Group 2.
- machinula 20/25: fixtures in the intermediate language hardcode
  Darwin offsets and values (`d_type` at 20, `st_mode` at 4,
  ENOTEMPTY 66, `/tmp` as a symlink). Group 3. `fcntl` command 99
  and the `clock_gettime` refusal are not traced yet.
- nativum: segmentation fault. Cause confirmed: section "parare"
  passes alone; section "reditus per trampolinum" writes arm64
  machine code into executable memory itself and jumps into it, so
  the backend's "hospes non arm64" refusal is never reached.
- bibliothecae 9/11, sessio 22/23: sections about the Mac window
  library. Group 4, not traced yet.

This group:
- tools/hospes.sh: `HOSPES_MACHINA` (arm64 | x86_64 | alia).
- lib/credo.c: section tag `nativum` joins the closed vocabulary
  ("this section needs a native backend on this host"); the two
  "unknown tag" messages now list all six words.
- officina/compile_probationes.sh: source list by host, the
  host-aware inode helper, and off arm64: `CREDO_SIGNA_OMITTE`
  gains `nativum`, the `nativum` suite is omitted with one
  `OMISSA: <suite> (hospes non arm64)` line, and two extra summary
  lines count omitted suites and omitted sections apart. On arm64
  none of this runs and the summary line is unchanged.

RELATIO:
- Red first: tools/credo_fumus.sh with the new case (unknown tag
  `nativum`) FRACTUM (1); Ubuntu runner rc 1 at the object build.
- Green: credo_fumus "sanum"; Mac officina 20/20, summary line
  unchanged; Ubuntu `OFFICINA SUMMA: 15 praeteritae, 4 fractae, 1
  omissae` (the four are groups 2-4). NOVA 0, examen ACCIPE on
  lib/credo.c.
- A false alarm on the way: the first Mac run was 19/20 because two
  lanceatores sections refuse when build/probationes/libradix.a is
  older than lib/credo.c ("captare: ... vetustius"); after
  `./compile_tests.sh credo` it was 20/20.

Not covered: no section carries the `nativum` tag yet (group 4), so
"0 sectiones" omitted is all the section counter has shown; the
counter greps credo's `--- OMISSA <title> (signum nativum) ---`
line and has not been exercised by a real omission through the
runner (credo_fumus exercises the omission itself, with `rete`).

## 2026-12-17 - M6 I.5, group 2: launchers link libm off macOS

INTENTIO: on Ubuntu every section of the lanceatores suite failed
(0/30) because no launcher binary linked: `undefined reference` to
sin, cos, sqrt, floor, pow, fmod, exp, ceil, log, log10, atan2 from
officina_machinula.o. On macOS these live in libSystem; on Linux
they are in libm and need `-lm`. `tools/hospes.sh` already carries
the answer (`HOSPES_MATHEMATICA`: `-lm` off macOS, empty on macOS).
- The nine launchers (colloquium, legatus, sonda, vindex,
  census_nativus, cursor, fusor, interpretare, lexicon) source
  tools/hospes.sh after tools/vexilla.sh and put
  `$HOSPES_MATHEMATICA` at the end of their link line (five through
  `instrumentum_nectere`, four through clang directly). On macOS
  the word is empty, so the link line is the same as before.

RELATIO:
- Red first (measured before the change): Ubuntu lanceatores 0/30,
  eleven undefined math symbols at the link of colloquium.sh and
  interpretare.sh run by hand.
- After: Ubuntu, no `undefined reference` in the whole run;
  lanceatores 12/30 sections pass (was 0/30). Suite summary still
  `15 praeteritae, 4 fractae, 1 omissae` because the suite counts
  whole suites. Mac officina 20/20.
- What the 18 remaining red sections are (none is a link failure):
  1. Seven wait for group 4 (`nativum` tag): interpretare -nativum,
     fasti nativa, valor ingens, productum et summa, angusta,
     circulus, onera mensurae - each now prints "nativum recusatum:
     hospes non arm64".
  2. Nine "cursor ..." sections (sola, plagula, proles, decipula,
     credo processus, sigillum, vendor, porta effusio, datum
     absens). Measured on one (`cursor.sh -sola probatio_piscina`
     by hand; the other eight are presumed the same, not run one
     by one): the interpreter traps on `ferror`
     ("DECIPULA (decipula vocata: ferror)"). Path: credo's memory
     probe -> memoria_processus_legere
     (lib/memoria_processus_posix.c:108, reads /proc) ->
     filum_octeti_legere (lib/filum.c:523) -> ferror. The
     machinula's libc table (officina_machinula.c, near line 4090)
     has fopen/fclose/fread/fwrite/fseek/ftell/fgets/fputc but no
     ferror. On the Mac the probe goes through Mach calls instead,
     so the gap never showed; an interpreted program that calls
     ferror would trap on the Mac too.
  3. Two "cursor porta" sections refuse with "captare:
     build/probationes/libradix.a vetustius quam
     lib/vicus_applicatio.c - curre ./compile_tests.sh": the root
     test library has never been built on the Ubuntu checkout
     (root runner on Linux is task 6).

Not covered: the launchers were exercised only through the suite
and two by hand; `-celer` (LTO) links on Linux were not run.

## 2026-12-18 - M6 I.5, group 3: interpreter fixtures by host + ferror

INTENTIO: the machinula suite was 20/25 on Ubuntu because its
fixtures carried Darwin numbers, and nine "cursor" sections of the
launcher suite trapped on `ferror` (group 2's finding; Fran: "that
sounds good to add to group 3"). The interpreter hands host libc
structures and flags straight through, so a fixture must speak the
host's numbers.
- Text fixtures (probatio_officina_machinula.c): offsets are tokens
  in the text (`{st_size}`, `{st_mode}`, `{st_mode_lat}`,
  `{d_type}`, `{d_name}`) filled at run time from the REAL host
  headers (`offsetof`), not from hand-written numbers. On the Mac
  they come out as before (96; 4, i16; 20; 21); on Linux 48; 24,
  i32; 18; 19.
- The symlink the directory test looks at is now its own
  (`build/proba_nexus_<pid>_<n>` -> the test directory) instead of
  `/tmp`, which is a symlink only on macOS.
- ENOTEMPTY expected by host (`ERROR_NON_VACUUM`: 66 / 39), a
  hand constant: the house lexicon has no ENOTEMPTY and the examen
  rejects the name.
- Compiled fixtures (fixa/descriptores.c, fixa/libc_altera.c):
  O_CREAT, O_TRUNC, O_NONBLOCK, EAGAIN, CLOCK_MONOTONIC under
  `#ifdef HOSPES_LINUX`. The lowering suite pins a second golden for
  each (`*.linux.medulla`) by putting `#define HOSPES_LINUX 1`
  before the source; BOTH goldens are pinned on every host, each
  host runs its own (`FIXURA_HOSPITIS`). The Mac goldens are
  byte-identical to before; the Linux ones differ only in those
  constants (diff read: 512/1024 -> 64/512, 4 -> 2048, 35 -> 11,
  clock 6 -> 1).
- New builtin `ferror` in the machinula (handle resolved through
  the handle table, like ftell); listed in the monstratores table
  test under "no host pointers".

RELATIO:
- Red first: Mac machinula suite with the new ferror call in
  "ansae plagularum": "decipula vocata: ferror", section 4/7.
  Ubuntu baseline: machinula 20/25.
- Green: Mac officina 20/20; Ubuntu machinula passes, summary
  `16 praeteritae, 3 fractae, 1 omissae` (was 15/4/1); launcher
  suite red sections 18 -> 12.
- Caught on the way: the monstratores suite counts the builtin
  table (110 expected, 111 found) - a new builtin must be listed
  there; examen refused raw `unlink`/`symlink` in the test
  (now filum_delere, and one `<tolera>` on symlink: the read
  channel has no symlink call).
- Still red in the launcher suite on Ubuntu (12): seven native
  (group 4), two "cursor porta" (libradix.a never built there,
  task 6), and THREE new ones that are not ferror:
  1. "cursor decipula": a trapped call in a child is reported, but
     not as "Receptus: ABRT" - the child does not die by SIGABRT.
  2. "cursor credo processus": the planted null write is reported
     "KILL (mora excessa)" where SEGV is expected - the child hangs
     until the timeout instead of dying; the machinula itself says
     "memoria: monstrator nullus/humilis".
  3. "cursor proles": output differs from the golden (not read
     further).
  All three are about how a faulting interpreted CHILD ends on
  Linux. Not traced yet.

Not covered: the Linux goldens are pinned by the lowering suite
but only RUN on Linux; the `{...}` tokens assume numbers shorter
than the tokens (true for every value here).

## 2026-12-18 - M6 I.5, group 4: macOS-only headers refused on every host; `nativum` tags

INTENTIO: three sections were red on Ubuntu around the window
library (bibliothecae "macOS recusatur" and "mundus totus", sessio
"#include fenestra"), and seven launcher sections need a native
backend on the host.
- Cause of the three: the library resolver found "this header's
  only implementation is an Objective-C file" by running a SECOND
  derivation under the current host and looking for `.m` objects.
  On Linux that derivation sees no `.m`, so `#include "fenestra.h"`
  was ACCEPTED with no implementation behind it (3 headers omitted
  from the whole world instead of 6). Not a skip case: the answer
  is a fact about the tree, not about the machine.
- officina/instrumenta/bibliothecae.c: the second derivation is
  gone. For every header of the (posix) load derivation that has no
  conventional implementation, `_viam_macos_solam` looks for
  `lib/<x>_macos.m` in the tree; if it is there, the same refusal
  as before ("<caput> solum implementationem macOS habet (<via>)").
  Same code on every host, and one derivation less per resolve.
- A first attempt was wrong and is not in the commit: asking for
  the second derivation under "macos" explicitly. On Linux the
  macOS derivation cannot read the `.m` files at all ("plagula
  imparsabilis: lib/fenestra_macos.m"; 87 headers omitted).
- probatio_officina_lanceatores.c: seven sections carry the
  `nativum` tag (interpretare -nativum, fasti nativa, valor ingens,
  productum et summa, angusta, circulus, onera mensurae). Each was
  confirmed on Ubuntu to fail on "nativum recusatum: hospes non
  arm64". The four census sections carry no tag: they emit arm64
  code without running it, and pass on Ubuntu.

RELATIO:
- Red first: the three sections on Ubuntu (measured in groups 1-3).
- Green: Mac officina 20/20 - the fixed lists in "mundus totus"
  (6 omitted headers, 8 skipped sources) are unchanged, which pins
  the new check to the old behaviour on the Mac. Ubuntu:
  bibliothecae and sessio pass; `OFFICINA SUMMA: 18 praeteritae, 1
  fractae, 1 omissae`, `1 suitae (probatio_officina_nativum), 7
  sectiones signo 'nativum'` - the section counter's first real
  omissions through the runner. Mac with
  `CREDO_SIGNA_OMITTE=nativum` on the launcher suite: the same
  seven omitted, suite passes.
- The one red suite on Ubuntu is lanceatores, five sections: three
  about how a faulting interpreted child ends (ledger note
  01MA5D6XMWD10C6Y7FN7GBGXQ6, not traced), two "cursor porta"
  (root test library never built there, task 6).

Not covered: `_viam_macos_solam` knows one naming rule
(`include/x.h` -> `lib/x_macos.m`, elsewhere same directory); a
macOS-only implementation named otherwise would not be found. The
old derivation-based detection had no such limit on the Mac; the
fixed lists show the two agree on today's tree.

## 2026-12-18 - M6 I.5, group 5: a faulting interpreted child dies promptly on Linux

INTENTIO: three "cursor" sections stayed red on Ubuntu after group
3 (decipula, credo processus, proles; ledger note
01MA5D6XMWD10C6Y7FN7GBGXQ6). All three run a credo process
assertion under the interpreter: the child faults, the cursor
turns the fault into a real signal (`_prolem_finire`: SIGSEGV for
a memory fault, SIGABRT otherwise), the parent's credo polls
`waitpid` for 5 s and reports what killed the child.
- Cause (measured, Ubuntu on WSL2): the child DID raise its signal
  at once, but took longer than 5 s to die, so credo killed it and
  reported "KILL (mora excessa)". `/proc/sys/kernel/core_pattern`
  there is a pipe (`|/wsl-capture-crash ...`), and for a piped
  pattern the kernel does not honour `ulimit -c 0`: it streams a
  core image of the whole interpreter (the loaded world) to the
  handler before the process is gone.
- officina/instrumenta/principalia/cursor.c: on Linux the child
  calls `prctl(PR_SET_DUMPABLE, 0)` just before raising the signal.
  No core image; the signal and the wait status are unchanged. Not
  compiled on other hosts.

RELATIO:
- How it was found: probes on the Ubuntu checkout only (reverted):
  the child printed "finit: signum 6" promptly while credo's loop
  ran its full 5000 one-millisecond sleeps with waitpid returning
  0. A separate probe showed nanosleep, waitpid(WNOHANG), fork and
  the signal numbers all correct under the interpreter. `ulimit -c
  0` changed nothing; the prctl line turned decipula into
  "Receptus: ABRT" and probatio_credo_processus into "OMNIA
  PRAETERIERUNT". A wrong lead on the way: the cursor's table
  prints CPU time (133 ms), which made the 5 s wait look instant.
- Green: Ubuntu full run - the three sections pass (proles too,
  same cause); `OFFICINA SUMMA: 18 praeteritae, 1 fractae, 1
  omissae`. Mac officina 20/20.
- Left red on Ubuntu: lanceatores "cursor porta" and "cursor porta
  sana" only - both refuse because build/probationes/libradix.a
  has never been built on that checkout (root test runner on
  Linux is task 6).

Not covered: no test on the Mac can see this (the code is Linux
only); the proof is the three Ubuntu sections. Native credo
suites on WSL2 pay the same core-pipe cost when a child crashes,
but their processes are small and they pass; not measured how
close to the 5 s limit they come.

## 2026-12-18 - M6 I.6: one program, end to end (Ubuntu)

INTENTIO (plan task 6): a file-touching house suite interpreted on
Ubuntu with stdout equal to the native build's; `long double`; the
built-in table against glibc.

What changed:
- officina/captare.sh (native capture, used by `cursor.sh -porta`):
  it linked with `-ObjC` and four macOS frameworks by hand. Now the
  link words come from tools/hospes.sh (`HOSPES_NEXUS_ARCHIVI`,
  `HOSPES_NEXUS`): the same words as before on the Mac, `-lm` alone
  elsewhere.
- New builtin `symlink` in the machinula (a write: refused in a
  session, the new path noted in the read ledger). Found because
  `probatio_filum` under the cursor traps on it - on the Mac too.
  The directory test now makes its symlink THROUGH the interpreted
  program, so the `<tolera>` on a raw `symlink()` in the test
  (group 3 of I.5) is gone.

RELATIO:
- Red first: Mac machinula suite with the new `nectit` function:
  "symlink in sessione recusatum" expected, trap found (76/83).
- End to end on Ubuntu: `./compile_tests.sh` built the root archive
  there; `./officina/cursor.sh -porta` on three suites of the gate
  list (probatio_aedilis - reads and writes files -,
  probatio_capsula, probatio_piscina): each PRAETERIIT, stdout
  "idem" with the native build made on the same host.
  `PORTA CURSORIS: 3 sanae | 0 regressae / 3`.
- Ubuntu officina: `OFFICINA SUMMA: 19 praeteritae, 0 fractae, 1
  omissae` (7 sections under `nativum`). The two "cursor porta"
  sections went green with the root archive built and captare
  ported (ledger note 01MA5RYJF03EYKMB4T35T08YJN). Mac 20/20.
- `probatio_filum` itself still does not run interpreted, on
  either host: after symlink the next trap is `flock`. It is not in
  the Mac gate list either.
- Built-in table against glibc: 112 names. All resolve - the
  interpreter links on Ubuntu, and probatio_officina_monstratores
  ("tabula plena": every table entry called once with hostile
  pointers) passes there. No table entry is Darwin-only. Absent
  built-ins known so far, with who needs them: `flock`
  (lib/filum.c, probatio_filum), `getppid` (deliberate: the trap
  fixture). The full list is the sweep's job (task 7): every
  DECIPULA line there names one.
- `long double`, measured with a probe that prints one
  (officina/build/m6/sonda_longus_duplex.c):
    native Ubuntu:      sizeof 16, value right, "%Lf" prints
    interpreted Ubuntu: sizeof 8,  value right, "%Lf" VITIUM
                        "forma: conversio ignota"
    Mac native and interpreted agree on 8 (there long double IS
    double); "%Lf" is the same VITIUM interpreted.
  Where the size is assumed: silva_c89_semantica.c
  `_formam_primitivi_ponere` (8 bytes, "arm64 LP64 Apple"),
  officina_demissio.c `_typus_medullae` and officina_indicium.c
  (both map it to F64). No house code and no lexicon section uses
  long double. NOT fixed and NOT refused by name. Fran's decision
  (2026-12-18, "yes, option 1 sounds good"): leave it as a named
  gap - ledger question 01MA5Y794SXAB33V6A4J0P5WD3 and the probe;
  no code change. The plan's "fix or refuse by name" is therefore
  not met for this item, by decision.
- Root suite on Ubuntu, measured for the first time from this
  checkout: 532 of 555 pass, 23 fail. 20 do not compile (window,
  pictor, vicus, terminale, testa, scrinium suites, plus
  probatio_iter_directoria: `st_mtimespec` is a Darwin field
  name), 3 fail at run (apns_vivum, http2_nexus,
  speculum_fontium; causes not read). Not touched here: the root suite on Linux is
  the port line's work.

Not covered: only three suites went through the Ubuntu gate; the
whole list is task 7. captare's `-fixa` mode was not run on Ubuntu.

## 2026-12-19 - M6 I.7: the sweep and the Linux gate list (D3)

INTENTIO (plan task 7): the full cursor sweep on Ubuntu, what is
red and why, a sample compared with the Mac's interpreted output,
and a Linux gate list that the gate reads on that host.

What changed:
- officina/probationes/fixa/cursor_transitus_linux.txt: 234 suites.
- officina/instrumenta/principalia/cursor.c
  (`VIA_TRANSITUS_HOSPITIS`) and officina/cursor.sh: the default
  list is the host's. The Mac list and the Mac default are
  untouched.

RELATIO - the numbers (same tree, 87a408106 + this change; tables in
officina/build/m6/t7_tabula_ubuntu.txt and t7_tabula_mac.txt):

                              Ubuntu   Mac
  suites                         547   547
  pass (PRAETERIIT)              292   293
    output equal to native       283   285
    output differs from native     2     2
    no native to compare           4     3
    excluded by name               3     3
  trap, function absent          209   218
  bad exit                        24    20
  fault (VITIUM)                   9     8
  refused (SISTERE)                2     0
  over 300 s                      11     8

- Native capture on Ubuntu: 504 captured, 9 nondeterministic, 2
  fail natively, 27 do not link (window, pictor, vicus, arca,
  horreum and similar), 5 excluded by name. Mac: 8 do not link.
- Only 21 suites have a different outcome on the two hosts. Worse
  on Ubuntu: probatio_atrium and probatio_ludus_fenestra pass
  interpreted but have no native build there (window library);
  probatio_recensio_carminis and probatio_horreum_probatio run past
  300 s. Better on Ubuntu: probatio_energia (output equal; differs
  on the Mac), probatio_http2 (passes; bad exit on the Mac). The
  rest are red on both, in a different way: nine suites that trap
  on `select` on the Mac get further on Ubuntu (the process library
  takes another path there) and end in a bad exit or a null-pointer
  fault.
- Classes of red on Ubuntu (255 suites):
  1. Function absent: 209 suites, 39 names. Vendor code that is
     never loaded: sqlite3_vfs_find 116, BearSSL (br_*) 13. libc:
     socket 21, tan 7, fstat 5, tanh 5, acos 4, openpty 3, fscanf 3,
     flock 2, sigemptyset 2, getaddrinfo 2, mmap 2, usleep 2, and
     one each of utimensat, inet_pton, strspn, uname, signal,
     fdopen, realpath, setrlimit, getifaddrs, vfprintf, rewind,
     difftime, __atomic_store_n. House code not loaded: fenestra_*
     4, tabula_nodorum_* 3, exemplar_creare 1, fixa_norma_usus 1.
  2. Lexicon: 2 suites refuse with "identificator sine symbolo"
     (probatio_antiphonale_latus, probatio_specula); on the Mac
     both end in a bad exit instead. Not traced.
  3. Not built natively on Linux: the 27 that do not link; 4 of
     them still pass interpreted.
  4. Other: 24 bad exits, 9 faults, 11 over 300 s. Not traced one
     by one; 16 of the bad exits, 8 of the faults and 8 of the
     timeouts are the same suites with the same outcome on the
     Mac.
- Review Focus 5 (both sides wrong the same way): instead of a
  sample of twenty, ALL 282 suites that pass with native-equal
  output on both hosts were compared, Ubuntu interpreted stdout
  against Mac interpreted stdout: 279 byte-identical. The three
  that differ (probatio_css_lexema, probatio_html_lexema,
  probatio_js_lexema) list a fixture directory in the order the
  file system returns it; the lines are the same set in another
  order, and the native build on each host agrees with its own
  interpreter.
- The Linux list: suites that passed with native-equal output in
  under 10 s in the sweep (234), then `cursor.sh -porta` twice on
  Ubuntu: `PORTA CURSORIS: 234 sanae | 0 regressae / 234` both
  times, none at 10 s or more. Three passes in a row, the Mac
  list's own rule. Against the Mac's 229: 220 in common; 9 only on
  the Mac (2 without a native build on Linux, 7 that pass but take
  10 s or more there); 14 only on Linux. 49 suites pass on Ubuntu
  with equal output but are too slow for the list.
- A run started with `setsid nohup` inside WSL died about a minute
  after the ssh session closed. The sweeps ran through an ssh
  session held open by a detached process on the Mac.

Not covered: the Linux gate is not a house gate - nothing runs it
at commit; it runs when someone runs `./officina/cursor_porta.sh`
on a Linux checkout. The red classes "other" and "lexicon" are
counted, not explained. One sweep per host, so a flaky suite could
sit in either table by luck; the list itself had three passes.

## 2026-12-19 - M6 gradus I — interpres in Linux: RELATIO

Stage 1 of M6 is done: the interpreter runs on Linux x86-64 (Ubuntu
24.04 under WSL2) and gives there the answers the native build
gives there. Plan: project-specs/officina-m6-plan-1.md, eight
tasks, each approved by Fran. No native code generation in this
stage. Nothing changed an answer on the Mac: officina 20/20, cursor
gate 229/229, census floor 88, certifier CERTIFICATAE at every
commit.

### Per task

| task | commits | what it left |
|---|---|---|
| I.1 region | 9fc0290d7 | Linux grants the 64 GB region (`MAP_NORESERVE`); `regio_causa_ultima()` names a refusal; host check 81/81 on Mac, Rosetta, Ubuntu |
| I.2 amalgam | d0c51ae96 | one officina amalgam carries both host variants of executable memory; a clean Ubuntu checkout stays clean after `amalgamare.sh` |
| I.3 loader | fd287b703 | silva_lexicon_hospitis: common lexicon + the host's supplement (silva/fontes/systema_linux.h); six load sites go through it; a section with no answer is an error |
| I.4 sections | 76f52f052 .. 7b952b57c (7) | all 53 sections answered: 24 with Linux text, 14 same as Darwin, 15 absent, 0 open; `auspex_posix.sh` CERTIFICATAE on Ubuntu under clang 18 and gcc 13; plants red under both |
| I.5 suite | 0e5d07458 .. 2e9fa430d (5) | `compile_probationes.sh` by host; launchers link libm; fixtures by host; macOS-only headers refused on every host; tag `nativum`; a faulting child dies at once. Ubuntu: 19 pass, 0 red, 1 omitted (plus 7 sections omitted and counted) |
| I.6 end to end | 87a408106 | `captare.sh` by host; builtin `symlink`; three suites through the gate on Ubuntu with stdout equal to native; built-in table (112 names) resolves against glibc |
| I.7 sweep | 119bfe066 | full sweep on both hosts; Linux gate list of 234 suites, three passes in a row |

I.1 and I.2 are in main since 2026-12-15; I.3 to I.8 are in quinta.

### The numbers (sweep of I.7, same tree on both hosts)

                              Ubuntu   Mac
  suites                         547   547
  pass                           292   293
    output equal to native       283   285
  trap, function absent          209   218
  bad exit                        24    20
  fault                            9     8
  refused (SISTERE)                2     0
  over 300 s                      11     8

- 21 suites end differently on the two hosts.
- All 282 suites that pass with native-equal output on both hosts
  were compared, Ubuntu interpreted stdout against Mac interpreted
  stdout: 279 byte-identical; the other 3 list a directory in file
  system order.
- Gate lists: Mac 229 (untouched), Linux 234, 220 in common.
- Tables: officina/build/m6/t7_tabula_ubuntu.txt, t7_tabula_mac.txt.

### The plan's Review Focus

1. Wrong layout by a few bytes: the certifier refuses; planted
   wrong values went red under both compilers in every group.
2. Region refused: NIHIL plus a named cause and errno. Strict
   overcommit (`vm.overcommit_memory` 2) was never tried.
3. Section silently Darwin: the loader refuses a section with no
   answer; the open count is asserted zero.
4. Silent skip: the runner prints and counts omitted suites and
   sections apart from passed and failed.
5. Both sides wrong the same way: the 282-suite comparison above.

### Not met, by decision

`long double`: 16 bytes native on x86-64 Linux, 8 interpreted;
values come out right, `%Lf` is a fault on both hosts. Neither
fixed nor refused by name (Fran, 2026-12-18: leave a named gap).
Ledger question 01MA5Y794SXAB33V6A4J0P5WD3; probe
officina/build/m6/sonda_longus_duplex.c.

### Open after stage 1

- Absent built-ins: 39 names hold 209 suites (sqlite3_vfs_find 116,
  socket 21, BearSSL 13, libm 16, ...). Ledger note
  01MA6MKREJZPWG6C0ZS6DMC7QN. The same class holds 218 on the Mac;
  this is mostly the corpus bar's own next work, not a Linux
  matter.
- Not traced: the two suites refused on Ubuntu with "identificator
  sine symbolo" (probatio_antiphonale_latus, probatio_specula), and
  the 15 suites that are red on both hosts in a different way
  (nine of them trap on `select` on the Mac and go further on
  Ubuntu). Ledger park
  01MA7QBE0JTMHPNCK4QQYPZG76.
- `probatio_filum` stops at `flock` on both hosts.
- Lexicon gaps: `pty.h` has no section, `struct ucred` /
  `SO_PEERCRED` are declared nowhere, `jmp_buf` is the Darwin size
  in systema_c89.h; function declarations are not certified, only
  shapes and constants. Ledger note 01MA2FKAF5MYTQT99PY0QFXQBZ.
- The Linux gate is not a house gate: nothing runs it at commit.
  The house has no Linux machine in its gate run. Ledger park
  01MA7QBGWTFX4NFDB8AJMCDXYK.
- 49 suites pass on Ubuntu with equal output but take 10 s or more,
  so they are outside the list.
- Not this line's work, seen on the way: the root suite on Ubuntu
  is 532 of 555 (note 01MA5Y7C7JMXCPDQ8FVW3CX0CC); tessera's
  amalgam has the one-host problem officina's had.

### For stage 2 (x86-64 backend, System V)

What exists: executable memory on posix
(lib/memoria_exsecutabilis_posix.c, in the amalgam under a guard);
the interpreter as oracle on the target host; a native-equal corpus
of 283 suites there; the suite runner's `nativum` tag, which names
exactly what a backend on this host must turn green (suite
probatio_officina_nativum and seven launcher sections).
What is arm64-only today: officina_dorsum.c and the a64 encoder;
`machinula_nativum_compilare` refuses off arm64 by name;
officina_effugium.c reads the fault context only on Darwin arm64;
the census tool and its floor have never run on Linux.
No plan exists for stage 2 or stage 3 (native Windows).

### How the work ran

Written and committed on the Mac under the house gates; run in a
second checkout inside WSL, fed by git bundle. A long run there
needs an ssh session held open from the Mac. A full sweep is about
three hours per host.

## 2026-12-19 - M6 II.1: the target record in silva

INTENTIO: silva answers size questions for a named host, default the
build host, existing answers unchanged (plan-2 Task 1; header text
agreed with Fran: record `SilvaFormaHospitis`, a setter read at
creation).

RELATIO: done as agreed. Detail in
silva/fontes/silva_c89_semantica.worklog.md. One correction to the
header text: real `cl` types `2147483648` as unsigned 4-byte, so the
Windows test pins `unsigned long`, not `long long`. New suite
probatio_silva_forma_hospitis (236 checks: Windows record, both LP64
names against the answers from before, refusal of an unknown name, an
object keeps its own copy, NIHIL returns to the build host). Verified on
the Mac: silva 59/59, officina 20/20, cursor gate 229/229. Not yet run:
the Ubuntu officina suite (after the commit, by bundle). No tool selects
the Windows record yet; the headers still carry Apple's `size_t` and
`LONG_MAX` (Task 2), officina's tables still map `long` to 64 bits
(Task 3).

## 2026-12-22 - M6 II.2: the C89 header per host

INTENTIO: every size-bearing line of systema_c89.h gets an answer for
Windows that `cl` confirms (plan-2 Task 2). Widened with Fran's word
after measuring: a Linux supplement too (stage 1 had left six groups
of values at Darwin's), the Mac's two own errors fixed in the common
text, Windows `jmp_buf` certified by size only.

RELATIO: done. systema_c89.h has 16 section marks; supplements
systema_c89_windows.h and systema_c89_linux.h; lookup
`silva_lexicon_hospitis_via_c89`; the seven officina loaders compose
the C89 header for the build host; `lexicon.sh -c89`. New certifier
officina/auspex_c89.sh: one table (82 rows per host) compiled against
the real headers and against our composed text. Certified: Mac
(clang), Ubuntu (clang and gcc), Windows (cl 19.52); on each a planted
wrong value went red. On Ubuntu and Windows the script and composed
text were copied over uncommitted for this (the Windows text composed
on the Mac, since officina does not build under cl yet). Mac: silva
59/59, officina 20/20, cursor gate 229/229, oraculum-silvae and
examen-corpus gates green. Not yet run: Ubuntu officina suite and
Linux cursor gate with the new Linux values (after the commit).
Details and traps: silva/fontes/silva_lexicon_hospitis.worklog.md.

## 2026-12-22 - M6 II.3: lowering and the debug table read the size

INTENTIO: no table in officina maps `long` to a width by name (plan-2
Task 3). Fran's word on the plan's one choice: `long double` stays a
named gap (Windows has none; the fix needs an 80-bit float in the
machine).

RELATIO: done; two small edits (`_typus_medullae`,
`_tag_de_typo`). Detail and limits in
officina/fontes/officina_demissio.worklog.md. New suite
probatio_officina_forma_hospitis: 360 checks, red first (7 under the
Windows record). Mac: officina 21/21, cursor gate 229/229, census
88.2%. Not yet run: Ubuntu (after the commit). Nothing runs on real
Windows yet.

## 2026-12-22 - M6 II.4: the region on Windows

INTENTIO: the region test passes on all four hosts (plan-2 Task 4,
decision D4: reserve, then commit in steps from the allocator). After
measuring on the Alienware, with Fran's word: nothing committed up
front (8 GB of commit room there), one step size of 1 MB, the marks
run on every host, a commit ceiling for tests, host variant files.
The plan's test line (write the last page of each part) cannot hold
on Windows and became "writable once handed out".

RELATIO: done. `officina_regio.c` keeps the allocator; reserve,
commit and release are in `officina_regio_hospes_posix.c` and
`_windows.c`. The machine's frame push asks the region for stack.
Region test: Mac 123 checks, Rosetta 123, Windows 132 (with a real
refusal by the system, error 1455); a plant on Windows went red. With
strict mode forced on the Mac (unhanded memory faults, as on
Windows): officina 21/21, host check 81/81, cursor gate 229/229. In
the default mode: officina 21/21, cursor gate 229/229, census 88.2%.
Not yet run: Ubuntu (after the commit). Officina as a whole still
does not build under `cl`; only the region and its test ran on
Windows. Detail, measurements and limits:
officina/fontes/officina_regio.worklog.md.

## 2026-12-22 - M6 II.5: officina builds and links under cl

INTENTIO: the interpreter links on Windows and its host check is
green there (plan-2 Task 5, decision D3). With Fran's word after
measuring: the built-in table loses the POSIX names the Microsoft
runtime has no answer for, nothing is emulated yet, guards inside
officina_machinula.c and officina_effugium.c rather than a split,
and the amalgam tool keeps a `_WIN32` condition when it lifts an
include. Checked origin/main first (31 new commits from the port
line): no overlap, nothing integrated.

RELATIO: done. On the Alienware both amalgams compile under `cl`
with no warning and the host check prints 81/81. The table has 91
rows there (112 on POSIX); a program that calls `fork` halts with
`decipula vocata: fork`. Through the port's runner the host-form
suite (634 checks), the region suite (132) and the new amalgam
suite (19) are green on Windows: the first interpreted programs on
native Windows. Mac numbers are in the commit message. The four
tools with POSIX calls and the rest of the suite are Task 7; a first
look there gave 11 green, 4 red, 7 not built of 22. Detail:
officina/fontes/officina_machinula.worklog.md and
silva/instrumenta/silva_amalgama.worklog.md.

## 2026-12-22 - M6 II.6: the header supplement for Windows

INTENTIO: every section of systema_posix.h has an answer for Windows
that `cl` confirms; none is silently another host's (plan-2 Task 6).
The plan left one decision for here. Fran's word after measuring:
scripts only on Windows in stage 2 (programs against the Microsoft C
runtime); the house libraries' Windows bodies later, as its own plan.

RELATIO: done in one commit (the plan allowed a commit per group; the
whole supplement is 6 texts, 47 absences and 4 host-own sections).
silva/fontes/systema_posix_windows.h; the composer gained host-own
sections and an absence mark; lowering refuses a header the host
lacks by name; auspex_posix.sh has a Windows branch. On the
Alienware: 49 rows and 13 declarations certified by `cl`, a plant
red, and the host-form suite 708 checks green including a real
`mkdir` / `open` / `write` / `stat` / `unlink` round trip through the
interpreter. Consequence for the plan: Task 9 (the sweep over house
suites) will find almost nothing to run on Windows; it becomes a
count of what the later plan would unlock. Detail:
silva/fontes/silva_lexicon_hospitis.worklog.md and
officina/fontes/officina_demissio.worklog.md.

## 2026-12-23 - M6 II.7a: a program as a child, the tools on Windows

INTENTIO: something on Windows that can be handed a C file and run
it, with a crash and a hang reported by name and without fork, alarm
or signals (plan-2 Task 7, decision D5). Fran's word after the
measurement: split the task (7a the mechanism and the runner, 7b the
suites that are red there); on Windows the cursor runs a program
alone, no sweep; three suites and the vindex tool are omitted by name.

RELATIO: `interpretare -cursus <via>...` starts itself once per
program through lib/processus; the parent holds the time limit and
reads a crash from the child's end. The parent side is
officina/instrumenta/proles_custodita, host neutral, so the Mac gates
run what Windows runs. New suite probatio_officina_proles (red first
on the Mac, 16 of 31 checks): pass, bad exit, a real crash of the
interpreter followed by a program that still runs, an endless loop
under a 2 s limit, a missing file. On the Alienware: `RUINA (exceptio
0xC0000005 accessus)` and `TEMPUS (>2s)`, the suite 31 of 31. New
there: officina/windows_struere.sh (builds the tool with `cl`),
officina/probationes_windows.sh (officina's suite: 12 pass, 7 red,
4 omitted by name, of 23) and cursor_windows.sh behind cursor.sh.
Changed from the header text: the child role went into interpretare
rather than a variant cursor file (the child needs exactly its
loading path), and probatio_officina_lanceatores is omitted on
Windows with the new suite as its Windows part - every section of it
starts a POSIX launcher or interprets a house library. The 7 red are
task 7b. Detail: officina/instrumenta/principalia/interpretare.worklog.md.

## 2026-12-23 - M6 II.7b part 1: four red suites on Windows

INTENTIO: work down the suites that 7a left red on Windows (plan-2
Task 7). Fran's word after the measurement: Windows golden files
checked on every host by pinning the host form; sections that cannot
exist on Windows leave the section table there and print an OMISSA
line with the cause; two commits - this one for the four suites with
known causes (bibliothecae, monstratores, demissio, machinula), the
next for sessio, legatus, renovatio and the absent-header gap.

RELATIO: tests only, no officina source changed.
- demissio: the golden files were painted with an 8-byte `long`. Six
  new sections "(forma Windows)" pin the form with
  `silva_c89_formam_hospitis_ponere("windows")` and compare against
  fixa/*.windows.medulla (scalaria, aggregata, statica, magnitudines,
  ordinatio, inscriptiones), on EVERY host. On Windows the setup pins
  the old sections to the LP64 form. The files painted on the Mac
  matched what native Windows lowers, byte for byte (nothing repainted
  there). fluxus has no Windows file (identical); descriptores and
  libc_altera have none (POSIX fixtures).
- monstratores: the 21 POSIX built-ins that the Windows table lacks
  are guarded out of the test tables; one OMISSA line names them.
- machinula: builds on Windows; nine sections omitted there by name
  (directory, process and the two POSIX golden fixtures), one check of
  the qsort section omitted (the fixture declares the count as
  `unsigned long`). "ansas plagularum" reads st_size at the host's
  width and skips gettimeofday there; the capture file opens "wb".
- bibliothecae: one include.
Windows: 16 pass, 3 red, 4 omitted of 23 (was 12 / 7 / 4).
Limit: sscanf and "libc II" are ISO C in part but ride on the POSIX
fixture libc_altera.c, so they do not run on Windows.

## 2026-12-23 - M6 II.7b part 2: the last red suites on Windows, and the absent-header gap

INTENTIO: sessio, legatus and renovatio on Windows, three causes
still unknown after the measurement, and the gap Task 6 left open: on
the praeparator path (sessio, vindex) a header that the host lacks
passed silently.

RELATIO: officina's suite on Windows is 18 pass, 0 red, 5 omitted by
name (was 16 / 3 / 4).
- The gap. `PraeparatorConfiguratio.hospes` names the host whose
  lexicon is composed (NULL = native) and `Praeparatio.hospes` keeps
  it; sessio and vindex_onerator call
  `demissio_capita_absentia_ex_lexico(fons_posix, hospes)` after the
  preparation. `SessioConfiguratio.hospes` passes it through. Tests
  on every host by naming "windows": probatio_officina_forma_hospitis
  "capita per praeparatorem" (red first: 4 checks) and
  probatio_officina_sessio "capita absentia (hospes windows)" (red
  with the call planted out: 4 checks). First shape was wrong: the
  call sat in praeparator.c and pulled officina_demissio.h into a
  unit the vindex launcher builds against the amalgam -
  probatio_officina_lanceatores caught it. The two functions are now
  declared in the hand-written officina/amalgama/officina.h.
- Consequence on Windows: a house library whose file includes
  <windows.h> (lib/filum.c through lib/lectiones.c) is refused by
  name in the session. Before, its libc-only functions happened to
  run. Two sessio sections that load filum.h are omitted there.
- The three unknown causes. (1) sessio memory ceiling: Windows counts
  committed memory (PeakPagefileUsage) and the session asks malloc
  for 256 MiB and 64 MiB arenas; the first section is marked heavy
  there. Inferred from the arena sizes, not measured separately.
  (2) sessio `filum_existit("/")`: fopen of a directory succeeds on
  POSIX and never on Windows; the test now names a real file.
  (3) legatus MCP mode, 23 checks: the symbol index and
  build/inclusiones.tsv come from ./silva/nexus.sh, which does not
  run on Windows; the section is omitted there by name.
- Also: dead `#include <dirent.h>` removed from sessio.c and
  vindex_onerator.c; legatus takes utime from sys/utime.h there; the
  derivation test expects diagnostics on Windows (sys/time.h is
  absent in its lexicon); renovatio is omitted as a suite (renewal by
  exec, fork and a bash stub).

## 2026-12-24 - M6 II.8: programs end to end

INTENTIO: named programs that call only the C library run interpreted
on Windows and print byte for byte what the natively built program
prints. The plan's "script that calls house libraries" is dropped
here (decision A: house libraries are not interpreted on Windows
yet); it is the first target of the house-library plan.

RELATIO: `officina/scripta_paria.sh` reads the named list
`officina/probationes/fixa/scripta_paria.txt`, builds each program
natively (clang -std=c89 on macOS and Linux, cl /TC on Windows), runs
it natively and under `interpretare -cursus`, and calls a pair equal
only when stdout is byte-equal AND the exit code is the same. Result
on all three hosts: 20 equal, 0 unequal, 82 excluded by name.
- The list: three scripts written for this task
  (officina/probationes/fixa/scripta/: a file round trip; host sizes
  and the literals 2147483648 and 1L << 40; text with qsort, strtod,
  sprintf) and 17 knotapel standalone programs.
- Chosen by measurement on the Mac over 102 candidates (the three
  scripts and every knotapel demo_*/main.c that includes ISO headers
  only): what finishes interpreted within 60 s and matches is in; 81
  are excluded as over 60 s interpreted (native: seconds), one
  (demo_19) because it prints its own run time. Slow programs are
  named, not fixed (Fran's decision).
- Windows output differs from the other two hosts (4-byte long in the
  sizes script, CR LF, `%e` exponent digits) - and matches native
  Windows. That is the point of comparing per host.
- Found and fixed, test first:
  (1) doubled carriage returns on Windows: the child wrote CR LF, the
  parent replayed the captured bytes through a text-mode stdout. The
  replay is binary now (probatio_officina_proles, red on Windows
  first).
  (2) seven built-ins the programs stopped at: setbuf (27 of the
  first 45 programs), feof, labs, acos (15 programs), srand, rand,
  rewind. Table 112 -> 119.
- Not a defect of ours: on arm64 the native compiler fuses a*b+c into
  one rounding; two programs then differ in the last digit. The
  runner builds native with -ffp-contract=off there.
- Checked: Mac officina 23/23; Ubuntu 22 pass / 0 red / 1 omitted,
  Linux cursor gate 234/234; Windows 18 pass / 0 red / 5 omitted.
- Not covered: the runner is not a house gate (D6) - it is run by
  hand. rand's sequence is the host's, so a program that prints
  random numbers matches only its own host's native build. The 81
  slow programs say the interpreter is 10x-100x slower than native on
  tight numeric loops; nothing here measures where.

## 2026-12-25 - M6 II.9: the sweep on Windows

INTENTIO: the plan's last measuring task - every house suite
interpreted on Windows, a table as in stage 1, and the question
whether a Windows gate list is kept.

RELATIO: the stage-1 table cannot be counted yet, and the attempt
found one real defect.
- Why not: stage 1 swept with `cursor`, which loads all of lib/ and
  isolates each suite with fork. On Windows that path is refused by
  name (decision A: house libraries are not interpreted there). The
  tool that exists there, `interpretare -cursus`, runs ONE program
  and loads no library bodies - on any host.
- Measured anyway, all 601 probationes/probatio_*.c through
  `interpretare -cursus`, 30 s limit:

                                      Windows  Windows  Mac
                                      before   after
    pass                                 0        0       0
    fails to parse                     520        0       0
    stops at the section table          74        0       0
    stops at first house-library call    0      546     596
    names a header absent on Windows     6       52       0
    fault (null / low pointer)           0        2       4
    exit 1                               0        1       1
    other stop                           1        0       0

  "before" = f2e6cdac0, "after" = with the fix below. Absent
  headers named: unistd.h 34, sys/wait.h 5, poll.h 5, windows.h 4,
  sys/time.h 2, sys/mman.h 1, arpa/inet.h 1.
- What the house-library plan would unlock, as far as this can say:
  the 546 that reach a library call. The 52 are refused by name and
  stay refused until their headers have a Windows answer.
- The defect. `#include "latina.h"` resolved on Windows to
  briar/probationes/fixa/amalgama/fabrica/include/latina.h, a
  cut-down fixture without `enumeratio`; every
  `nomen enumeratio { ... }` was a syntax error. The tool walks the
  tree for headers and the first file with a bare name wins; the
  walk order is the host's, and Windows gives briar/ before
  include/. Fix: interpretare walks include/ first, then the tree.
  Test: probatio_officina_proles "caput domus" (red on Windows
  first, 3 checks; green on the Mac before the fix, by the order
  its file system happens to give).
- Same pattern, not touched: cursor.c walks "." the same way. It
  gives the right header on the Mac and Ubuntu today; why the order
  comes out right there was not checked. Parked in the ledger.
- Gate list (Fran): none for suites. Windows has officina's own
  suite and the 20-program comparison list, both run by hand (D6).
- The plan's "compare the native-equal set with the Mac's and
  Ubuntu's": the set is empty for suites; Task 8's 20 programs
  cover it per host.

## 2026-12-25 - M6 gradus II — interpres in Windows nativo: RELATIO

Stage 2 of M6 is done: the interpreter builds under `cl` and runs on
native Windows 11 x64 (the Alienware), and named programs that call
only the C library print there, interpreted, byte for byte what
their native build prints. Plan:
project-specs/officina-m6-plan-2.md, ten tasks, each approved by
Fran. No native code generation in this stage. The bar was D1 (b):
officina's own suite green on Windows plus a named set of programs;
the broad sweep of D1 (a) was run last and is a count, not a pass
rate (below).

On the Mac and Ubuntu, at the last commit (909ef72fc): officina
23/23 on the Mac (20 when the stage began; three suites are new),
cursor gate 229/229, census 88.5% (floor 88); Ubuntu officina 22
pass / 0 red / 1 omitted, Linux list 234/234. The two header
certifiers were run at the tasks that touched headers (II.2, II.6),
not at every commit.

### Per task

| task | commits | what it left |
|---|---|---|
| II.1 target record | 4d46555a5 | silva answers size questions for a named host (`SilvaFormaHospitis`, default the build host); the Mac can judge code as Windows sees it |
| II.2 C89 header | 0f837e2ff | systema_c89.h with 16 section marks, supplements for Windows and Linux; certifier `auspex_c89.sh`, 82 rows per host, certified under clang, gcc and cl |
| II.3 sizes | 50c4a610c | lowering and the debug table read the width of `long` from the record; no table maps it by name |
| II.4 region | b8ba49805 | reserve 64 GB, commit in 1 MB steps as the allocator grows, on every host; a refused commit is a named refusal (seen for real on Windows, error 1455); strict mode for tests |
| II.5 build under cl | b0719e5df | both amalgams compile under `cl` with no warning; built-in table by host (21 POSIX names absent on Windows, halt by name) |
| II.6 headers | 391f3c2d1 | systema_posix_windows.h answers every section; a header the host lacks is refused by name; decision A: scripts only on Windows |
| II.7 tools and suite | 79b186c59, bc3781338, cd7e70a60 | `interpretare -cursus` runs each program as a child with the time limit in the parent (no fork, alarm or signals), same code on every host; Windows golden files checked on every host; the absent-header gap on the praeparator path closed. Windows: 18 pass, 0 red, 5 omitted by name |
| II.8 programs | f2e6cdac0 | `scripta_paria.sh` and its list: 20 programs equal to native on each of the three hosts, 82 excluded by name; seven built-ins (table 119); doubled CR on Windows fixed |
| II.9 sweep | 909ef72fc | the count below; `interpretare` walks include/ before the rest of the tree |

All of stage 2 is in quinta, twelve commits ahead of main, not yet
in main.

### The numbers

Officina's own suite (23 suites):

                Mac   Ubuntu   Windows
  pass           23       22        18
  red             0        0         0
  omitted         0        1         5

The five omitted on Windows, each printed with its cause: lanceatores
(POSIX launchers and interpreted house libraries), nativum (no
native backend there), renovatio (renewal by exec, fork and a bash
stub), vindex (needs lib/credo.c interpreted), vindex_visum (tessera
has no Windows body). Inside suites that do run, sections that
cannot exist on Windows are named in an OMISSA line.

Programs end to end (`scripta_paria.sh`), the same on all three
hosts: 20 equal to native, 0 unequal, 82 excluded by name (81 take
over 60 s interpreted on the Mac, one prints its own run time).

House suites on Windows (II.9, 601 files through `interpretare
-cursus`, which loads no house library on any host): 0 pass, 546
stop at the first house-library call, 52 name a header absent on
Windows, 2 fault, 1 exits 1. A stage-1-style table (pass, equal to
native) does not exist for Windows.

### Decisions taken on the way (Fran)

- A (II.6): on Windows only scripts are interpreted in this stage -
  programs against the Microsoft C runtime. The house libraries'
  Windows bodies are a plan of their own (B; ledger park
  01MAGDVRHMG86P2CH8EWDPQ5D6). Consequences: `cursor`'s sweep and
  gate are refused by name on Windows; the plan's "script that
  calls house libraries" was dropped from II.8 and is plan B's
  first target.
- `long double` stays a named gap (II.3); Windows has none wider
  than `double`. Ledger question 01MA5Y794SXAB33V6A4J0P5WD3.
- No Windows gate list for suites (II.9). Windows has officina's
  suite and the comparison list, both run by hand (D6).
- Slow programs are named in the list, not fixed (II.8).

### The plan's Review Focus

1. A size wrong by a few bytes: both certifiers compile our text
   against the real headers under `cl` (82 rows for C89; 49 rows and
   13 declarations for the POSIX supplement); a planted wrong value
   went red in each.
2. A literal that changes type: silva's host-form suite pins
   `2147483648` to `unsigned long` under the Windows record (what
   `cl` does, not what the plan guessed), and the sizes script in
   the comparison list prints that literal and `1L << 40` equal to
   native on each host.
3. Region commit refused part way: a named refusal; the region
   suite provokes a real one on Windows.
4. A program that hangs: the parent ends it; `TEMPUS (>2s)` on
   Windows in probatio_officina_proles.
5. Both sides wrong the same way: NOT covered on Windows beyond the
   20 programs, each compared only with its own host's native
   build. Windows output was not compared with the Mac's or
   Ubuntu's; it differs by design (4-byte `long`, CR LF, `%e`
   exponent digits), so that comparison needs a normaliser nobody
   wrote.

### The plan's "Not verified" list, now

- Run time on Windows: run (the tables above).
- Built-in classification: settled by the compile - 21 names absent.
- officina_machinula.c's missing names: settled by the same compile.
- Whether the amalgams regenerate cleanly in a Windows checkout:
  still not checked. They are generated on the Mac and only
  compiled there.
- Whether `hospes.sh` gives Windows the POSIX variant (issue 00654):
  not checked; the Windows scripts here (windows_struere.sh,
  probationes_windows.sh) do not go through it.
- How much of the root suite would block a broad sweep: overtaken
  by decision A.

### Open after stage 2

- House libraries on Windows (plan B). The 546 are its upper bound;
  the 52 stay refused until their headers have a Windows answer
  (unistd.h 34).
- Headers by bare name, first seen wins, host directory order:
  fixed for include/ in `interpretare` only. cursor.c walks the same
  way and gives the right header on the Mac and Ubuntu for a reason
  nobody checked. Also there: a parse failure does not say where
  its first error is. Ledger park 01MAQTJBCJB6N4KDPQHN0NQ9WQ.
- The interpreter is 10x to 100x slower than native on tight
  numeric loops (81 knotapel programs excluded for it); nothing
  measured where the time goes.
- A header the host lacks is refused when the program runs, not
  when it loads.
- On Windows the legatus MCP section is omitted (its index comes
  from ./silva/nexus.sh, which does not run there), and sscanf and
  "libc II" do not run (they ride on a POSIX fixture).
- The sessio memory-ceiling cause on Windows is inferred from arena
  sizes, not measured.
- Nothing on Windows is a house gate; a commit can break Windows
  and no gate says so until someone runs the two scripts there.
- `rand` gives the host's sequence, so a program that prints random
  numbers matches only its own host's native build.

### For stage 3 (x86-64 backend)

Three hosts now carry the interpreter as oracle. What a backend
finds per host: executable memory on POSIX (in the amalgam, under a
guard); on Windows only stubs that refuse by name -
lib/memoria_exsecutabilis_windows.c and the Windows half of
officina_effugium.c exist so that clients link - and
`probatio_officina_nativum` is omitted as a suite. The calling
convention differs (System V on Linux, Microsoft x64 on Windows).
The native-equal corpus is 283 suites on Ubuntu and 20 programs on
Windows. No plan exists for stage 3.

### How the work ran

Written and committed on the Mac under the house gates; run on the
Alienware in two checkouts that only receive: WSL (by git bundle)
and native Windows (`D:\code\rhubarb-quinta`, by push to a side
branch and fast-forward). Before a commit the changed files were
copied over uncommitted, run, and the checkout restored. The machine
sleeps in the middle of long runs; ssh needs a keep-alive and the
run a second try. The port session's checkouts there were not
touched.

## 2026-12-26 - M6 2b.1: a program's closure loads on Windows

INTENTIO: plan officina-m6-plan-2b.md Task 1 (decision B3): the
child of `interpretare -cursus` loads the house libraries its
program includes, on every host; the script dropped from II.8 runs
on Windows equal to native. Header text agreed with Fran: automatic
closure when `-plagulae` is absent, the variant by host, a closure
that cannot load refuses the program by name, tests first.

RELATIO: done.
- Measured first: the mechanism mostly existed. `-plagulae` already
  made the child load named lib/ files; with it whole credo suites
  pass through this tool on the Mac, and a script calling piscina
  and chorda passed on Windows. `bin/aedilis.exe --partes` resolves
  the closure there. Missing: the automatic step, and the loader
  always asked for the "posix" variant.
- Built: `_clausuram_programmatis_demittere` in interpretare.c;
  `bibliothecae_variantem_ponere` and a host default in
  bibliothecae; table line `ONUS RECUSATUM (<causa>)` with its own
  count. Details in the two worklogs.
- Tests, red first: probatio_officina_proles "bibliothecae domus"
  and "onus recusatum" (8 checks red on the Mac before the change);
  probatio_officina_bibliothecae "varians windows" (a plant: 5 of
  10 red). The suite's older sections pin "posix".
- The comparison list has a 21st program,
  fixa/scripta/bibliothecae_domus.c (piscina and chorda, no system
  call beyond printf). `scripta_paria.sh` builds a program that has
  quoted includes natively with its closure sources from
  `bin/aedilis --partes`.
- Found on Windows: two suites went red when the variant changed
  (bibliothecae, sessio); both asserted the posix variant. Fixed in
  the tests, not by keeping the old variant.
- No Win32 built-in was needed, as the plan expected.

## 2026-12-26 - M6 2b.2: `windows.h` declared for the core

INTENTIO: plan officina-m6-plan-2b.md Task 2 (decision B1): the
Windows bodies of the core house libraries parse and lower on
Windows, every declaration certified by `cl`; nothing is called yet.
Header text agreed with Fran: one `windows.h` section plus `psapi.h`
and `sys/locking.h`; network and random headers left undeclared; a
library file that fails to lower refuses the program; the session's
loader variant follows its host setting; tests first on every host.

RELATIO: done. On the Alienware `probatio_piscina` interpreted now
runs up to its first Win32 call (`decipula vocata:
GetCurrentProcessId`); before, it stopped at `caput <windows.h> in
hospite windows abest`.
- The lexicon: three sections in silva/fontes/systema_posix_windows.h
  (16 typedefs, 22 constants, 11 structures, 50 function
  declarations in all). Values measured by a `cl`-built program, not
  copied. Certifier: 205 rows and 63 declarations, certified; five
  plants red.
- A finding that changed the method: lowering does not refuse an
  undeclared name, it bakes in a halt. My first test ("each core
  header is accepted under host windows") was green BEFORE the
  section existed, and a plant that removed a constant stayed green.
  So: a census, `interpretare -sistentia`, and a layout test that
  runs under the Windows form. The census on Windows found the last
  three missing constants and the two nameless-struct uses.
- Two house files changed for it (lib/credo.c, lib/lectiones.c):
  `x.LowPart` became `x.u.LowPart`. The nameless struct member is a
  Microsoft extension, not C89; silva does not parse it and was not
  taught to.
- The certifier had let a wrong parameter type through as a warning;
  fixed (details in silva_lexicon_hospitis.worklog.md).
- sessio: the loader's variant follows `cfg.hospes`, so a session
  named "windows" loads `_windows.c` bodies on any machine.
- Tests: probatio_officina_sessio "bibliothecae domus (hospes
  windows)" (7 checks red against the old lexicon, on the Mac);
  probatio_officina_forma_hospitis "capita windows" turned from "is
  refused" into the layout check; probatio_officina_proles
  "sistentia".
- Census on Windows after the task, library files only: 0 halts in
  credo.c, memoria_processus_windows.c, filum.c, via.c,
  iter_directoria.c, lectiones.c. Still with halts there:
  lib/processus_windows.c (55, Task 6) and the test files that
  include `unistd.h`.
- Not done: no Win32 function can be CALLED yet (Tasks 3 and 4).

## 2026-12-26 - M6 2b.3: Win32 built-ins for files and paths

Plan 2b Task 3. Fran agreed the header text ("i think that all sounds
good").

- Measured first: the Windows regions of filum.c, via.c,
  iter_directoria.c and lectiones.c call 22 names with no built-in.
  Ten underscore runtime names (`_open _close _write _lseek _commit
  _locking _chmod _mkdir _rmdir _getcwd`), ten Win32 file calls
  (`FindFirstFileA FindNextFileA FindClose GetFileAttributesA
  GetFileAttributesExA GetFullPathNameA DeleteFileA MoveFileExA
  RemoveDirectoryA SetFileAttributesA`), `GetLastError`, `Sleep`. The
  plan's guess of `CreateFileA`, `ReadFile`, `CloseHandle` was wrong
  for these four libraries; left to Task 4.
- Rows on EVERY host, host call only on Windows. The name list
  `NOMINA_WINDOWS_SOLA` mirrors `NOMINA_POSIX_SOLA`: on a POSIX host
  the native table hides the 22, the table "windows" shows them.
  Pointer checks and session refusals are common code, so their
  tests run under the house gates; reached with good arguments off
  Windows a built-in is refused by name (`<nomen> in hoc hospite
  abest`). Nothing is emulated.
- Seven underscore names are a second row on the existing glue
  (`_mkdir` through a one-argument wrapper).
- Find handles: the machine keeps the list of handles it issued
  (`InventioAperta`); `FindNextFileA` / `FindClose` refuse any other
  value by name, and a machine that ends closes what was left open.
- `GetLastError` returns a SAVED value: each Win32 built-in captures
  the host value right after its call, before any read note. Plant
  on Windows (capture replaced by 0): the round trip goes red.
- Tests, red first: probatio_officina_forma_hospitis "tabula
  aedificatorum" (the 22 names per table) and a new section
  "aedificata windows" (20 bad-pointer programs, 9 session refusals,
  unknown handle, 12 "not on this host" refusals off Windows, and on
  Windows a real create / write / seek / lock / find / attributes /
  rename / delete round trip). probatio_officina_monstratores went
  red on Windows on its own - its "every built-in is classified"
  rule - so the generic null and outside-region probe now runs the
  Windows names too, under the table "windows", on every host. Plant
  on the Mac (one output-pointer check removed): both tests red.
- New comparison script fila_domus.c (filum write, read, size, move,
  delete, tree delete; a directory walk). Equal to native on Mac and
  Windows; on Windows that is filum.c and iter_directoria.c run from
  their own Windows bodies. First run there differed: my script had
  two side-effecting calls in one printf and `cl` evaluates
  arguments from the right. Script fixed, not the interpreter.
- State after the task on Windows: officina suite 18 / 0 / 5, list
  22 equal. A house TEST still stops at credo's first Win32 call
  (`GetCurrentProcessId`) - Task 4.
- Not covered: `_open` flag values and the `_S_I*` modes are passed
  through as the program gives them; a session that allows
  descriptors but refuses writes still lets `_write` through, as
  `write` does today.

## 2026-12-26 - M6 2b.4: credo interpreted without its guardian

Plan 2b Task 4. Fran agreed the header text ("yes, that sounds
good") and, after the stop below, the sixth built-in ("yes, that
sounds good").

- Measured first, natively on Windows, the whole root suite twice:
  guardian on 500 pass / 19 fail / 94 not built; with
  `CREDO_ISOLATIO=intra` 498 / 21 / 94. The two lost are
  probatio_credo_processus and probatio_memoria_custodita (assertions
  that expect a crash or a hang; credo names them failed, as
  designed). Of the 498, 15 print differently between the two runs
  and none of it is the guardian: timings, random ids, process ids
  in paths, memory figures, uninitialised values (argon2id, commandi,
  communio, conspectus, entitas, flatura_benchmark, gabc_pictura,
  herbarium, indagatio, multipart, pictor_bibliotheca,
  pictor_documentum, psalmodia_tabula, reactor, volumen). Those can
  never be byte-equal to a stored native run - Task 5 must say so.
- The mode: on Windows `interpretare -cursus` puts
  `CREDO_ISOLATIO=intra` into its own environment before the children
  start, unless the variable is already set. The guarded child is the
  isolation (B2). Mac and Ubuntu untouched.
- Six built-ins, Task 3 pattern: `GetSystemTimeAsFileTime`,
  `GetCurrentProcessId`, `GetCurrentProcess`, `CreateDirectoryA`,
  `GetProcessMemoryInfo`, `_putenv_s`. `GetProcessMemoryInfo` takes
  only the pseudo-handle of the present process and the certified
  size 72; anything else is refused by name. The memory meter
  therefore reports the interpreter's process.
- The stop: I had agreed five with Fran and listed `_putenv_s` as
  guardian-only. Wrong - credo's Windows shim maps `setenv` to it and
  credo points TMPDIR at the suite area. Every house test stopped
  there. I stopped, tried it locally to see whether anything
  followed (nothing did), and asked.
- Everything the guardian itself calls stays a trap (CreateProcessA,
  job objects, file mappings, WaitForSingleObject, _dup, SetErrorMode,
  ...), also OpenProcess and CloseHandle.
- Tests: probatio_officina_proles "suita domus" (a real house suite,
  probatio_piscina, passes under -cursus on every host - red on
  Windows until the sixth built-in existed) and "suita ruens" (a
  credo suite with a planted null write gets a named line, the next
  program runs); the six names in the table, bad-pointer, session,
  other-host and round-trip tests of probatio_officina_forma_hospitis
  and in probatio_officina_monstratores. Plants on the Mac (handle
  check and one session refusal removed): red.
- On Windows, interpreted, stdout against the native run:
  probatio_piscina, probatio_chorda, probatio_tabula_dispersa,
  probatio_via, probatio_internamentum, probatio_nuntium equal;
  probatio_xar passes in 64 s (2.5 billion instructions);
  probatio_filum stops by name (`unistd.h`; it does not build
  natively there either).
- Five idle suppression comments from Task 3 removed (the examiner
  does not flag Win32 calls, so they absorbed nothing).

## 2026-12-28 - M6 2b.5: the sweep on Windows

Built on f8f5f2088.

- `officina/cursor.sh` without arguments now sweeps on Windows
  (cursor_windows.sh): every root suite as a guarded child, 8 at a
  time, 60 s each. `-captare` stores the native stdout from the port
  runner's programs, two runs each, to name the suites that never
  print the same twice. officina/tabula_cursus.sh sorts the result
  into tabula.txt and causae.txt. Test:
  probatio_officina_tabula_cursus (written first, red, then green;
  four planted faults caught). Still a measurement, not a gate:
  `-porta` is refused by name.
- Two things beyond the header text: `-captare` has its own limit of
  120 s (two natives ran past 600 s without the guardian), and a
  suite with no native output has its own class (SINE_NATIVA in the
  comparison, "sine fructu nativo" in the summary) instead of
  counting as different.
- FULL SWEEP, 625 suites, Alienware quiet (23 to 43 % at the marks,
  at most one `cl` seen), capture 6 min, sweep 15 min:

      251  pass (248 equal to native, 2 different, 1 that differs
           from itself natively)
      238  refused before running (sqlite3 136, bearssl 62, fenestra
           24, data files over 4 MB 9, macOS-only 5, absent object 2)
       53  stop by name (unknown local shape 23, unistd.h 12,
           incomplete struct 8, other 10)
       49  over 60 s
       24  trap (tan 8, tanh 4, performance counter 4, other 8)
        5  exit code 1 (4 also fail natively, 1 has no native result)
        3  need the guardian
        2  fault

- WHAT A HIGHER LIMIT GAINS, only the 49 slow suites again:

      120 s   +8 pass, all equal to native       13 min for the 49
      300 s  +11 pass (10 equal, 1 different),   26 min for the 41
             +3 reach a trap (tan, tanh, pseudoterminal)
      27 still run past 300 s

  No new cause appeared except the pseudoterminal one. So 60 s is
  enough for the daily list; the slow ones can be rerun by `-index`
  (command in cursor_windows.sh).
- The three that differ are not interpreter faults:
  probatio_psalmodia_tabula prints a duration;
  probatio_norma_gignere (line 181) and probatio_matrix (lines
  3099-3107) call two functions with side effects inside one
  expression (printing; drawing random numbers). C leaves that order
  open and `cl` chooses the other one. For matrix the Mac's native
  run and the interpreter on both hosts agree (24208), `cl` alone
  prints 24252.
- AGAINST THE OTHER HOSTS: 191 of the 234 suites on the Ubuntu gate
  list are equal to native on Windows at 60 s, and 57 are equal here
  that are not on that list. The 43 missing: sqlite3 12, bearssl 10,
  fenestra 6, incomplete struct 5, data size 2, guardian 2, six
  single causes. None prints something wrong; one ends with exit
  code 1, natively too.
- To look at in Task 6: probatio_quadratum (`divisio per zephyrum`)
  and probatio_processus (null pointer) pass natively and FAULT
  interpreted. Causes not examined.
- LESSON: `Win32_Processor.LoadPercentage` read 81 to 90 while the
  performance counter showed 14 to 28 %. A wait built on it held the
  sweep back for over an hour. Use `Get-Counter
  '\Processor(_Total)\% Processor Time'`.
- Checked on the uncommitted tree: Mac officina suite 24 / 0;
  Ubuntu 23 / 0 / 1 omitted, comparison list 22 equal, gate list 234
  sane; Windows 18 / 0 / 6 omitted by name, comparison list 22
  equal.

## 2026-12-28 - M6 2b.6 (i): decimal constants converted wrongly

- The two faults of the Windows sweep, neither about Windows (both
  reproduce on the Mac):
  - probatio_quadratum: a real lowering bug. A decimal constant
    converted to an integer type kept its floating bytes
    (`(int)8.0f` = 0, `int a = 8.9` = -858993459), a `float` constant
    widened to `double` was not rounded, and static initialisers
    ignored types (`static double x = 1 / 2` = 0.5). Fixed;
    officina_demissio.worklog.md has the detail. The suite passes.
  - probatio_processus: the interpreter calls `main` without argc and
    argv, and the suite reads argv[0]. A gap, not a bug; open.
- Why nothing caught it: a wrong number seldom stops a program, and
  the comparison with native output covers only what passes.
- Test: fixa/constantes.c, 14 functions with clang's values, 11 wrong
  before. No older golden file changed.
- Checked: Mac 24 / 0; Ubuntu 23 / 0 / 1 omitted, list 22 equal, gate
  list 234 sane; Windows 18 / 0 / 6 omitted, list 22 equal,
  probatio_quadratum equal to native.

## 2026-12-28 - M6 2b.6 (ii): math and time built-ins

Built on 69731720c.

- New: `tan`, `tanh`, `asin`, `strspn` on every host;
  `QueryPerformanceCounter`, `QueryPerformanceFrequency` on Windows
  (refused in a session that refuses time). `fscanf` left out: one
  suite, and it needs a scanner over a file handle.
- lib/fenestra_tempus_windows.c writes `x.u.LowPart` (the nameless
  member is a Microsoft extension that silva does not parse).
- FULL SWEEP on Windows, 625 suites at 60 s, 17 min:

                           before   now
      pass                    251   256
        equal to native       248   252
      over 60 s                49    63
      trap                     24     6
      stop by name             53    52
      exit code 1               5     6
      fault                     2     1
      refused / guardian    238/3 238/3

  The fault that went is probatio_quadratum (part (i)). The four not
  equal: psalmodia_tabula and norma_gignere as before, gabc_pictura
  and multipart differ from themselves natively.
- Most suites that got past a trap now run out of time: 14 are new
  over 60 s. With 300 s, 10 of them pass, all equal to native, and 4
  do not finish (auris, auris_relatio, mundus_locus,
  plastica_specimen). cellae and mundus_pictura, which stopped at
  `tan` and `tanh`, do not finish in 300 s either.
- Six traps are left at 60 s: GetCurrentThreadId, fscanf, and four
  functions of house libraries with no body in the closure (clonatio_facere, fixa_norma_usus, persona_scribere,
  rete_addressus_locales).
- LESSON: a change under lib/ makes build/probationes/libradix.a
  stale; `captare` then refuses and probatio_officina_lanceatores and
  the cursor gate go red. Run `./compile_tests.sh <filter>` first, on
  each host.
- Checked: Mac 24 / 0 (lanceatores after the rebuild); Ubuntu 23 / 0
  / 1 omitted (same), list 22 equal, gate list 234 sane; Windows
  18 / 0 / 6 omitted, list 22 equal, lexicon certified by `cl` (205
  rows, 65 declarations).
- DECISION (Fran, 2026-12-28): no sockets for the interpreter on
  Windows for now. Next: the functions for starting other programs
  (lib/processus_windows.c), then the stop rule.

## 2026-12-28 - M6 2b.6 (iii): starting other programs on Windows

- 24 Windows-only built-ins (everything lib/processus_windows.c and
  lib/memoria_processus_windows.c call) plus `strerror` on every
  host. An interpreted program can start a child, talk to it over
  pipes, put it in a job and read its exit code. The rule on handles
  is in officina/CLAUDE.md "WINDOWS HANDLES"; the reasons are in
  officina_machinula.worklog.md.
- The sweep on Windows, 625 suites, 60 s per suite:

                            before after
      pass                    256   262
        equal to native       252   258
      over 60 s                63    62
      stop by name             52    44
      trap                      6     6
      exit code 1               6     9
      fault                     1     1
      refused / guardian    238/3 238/3

- Of the 9 suites this group was expected to unlock, 3 pass at 60 s
  (imago_caricare, imago_forma, imago_velocitas_benchmark) and git
  passes with 120 s. fiducia_der, natura_glossae and natura_quaesitor
  now run and fail, as they do natively (the last two miss tools in
  bin/); natura_canones, red natively too, runs over 120 s;
  villa_agens stops at the next unknown local form. The other
  changes (graphis_casa, sancti_corpus, statuae_quadrum, xar in;
  stml_pulchrum out) are suites near the 60 s limit.
- STOP RULE reached: sockets are out by Fran's decision, and each
  trap left stops one suite. The classes that remain: sqlite3 (136),
  BearSSL (62), windows (24) refused by the plan; 15 stop at an
  unknown local form (sockets), 17 at a POSIX header, 10 at a name
  without a symbol. probatio_processus faults because the interpreter
  calls `main` without argc and argv (open).
- Checked: Mac 24 / 0; Ubuntu 23 / 0 / 1 omitted, list 22 equal, gate
  list 234 sane; Windows 18 / 0 / 6 omitted, list 22 equal, lexicon
  certified by `cl` (232 rows, 80 declarations).
- LESSON: a word that has a glossary entry for English must not get a
  second one as part of a Win32 name (`still`): the later entry wins
  and the oracle on English text drops. Widen the first entry to
  contextus="ambo".

## 2026-12-29 - M6 2b.6 (iv): random bytes on Windows

- CORRECTION to (iii): the stop rule was declared too early. The 10
  suites counted there as "a name without a symbol" all stopped at one
  call, `BCryptGenRandom` in lib/fortuita.c. The list of first causes
  shows the KIND of stop, not the name: look at the call stack in
  build/cursus_windows/int/*.err before calling a class closed.
- `bcrypt.h` has a section now (that one function), certified by `cl`
  (237 rows, 81 declarations). The built-in takes the system generator
  only; any algorithm handle halts as `ansa insana`; refused in a
  session.
- Of the 10 suites 8 pass (7 equal to native, entitas differs from
  itself natively); custodia stops at an unknown local form, diurna at
  `_getpid`.
- The sweep: 265 of 625 pass (260 equal to native, 3 differ from
  themselves natively, 2 not equal), 68 over 60 s, 35 stop by name, 7
  traps, 8 exit code 1, 1 fault, 238 / 3 refused / guardian. Suites
  near the 60 s limit change sides from run to run (this time 6 went
  out: calendarium, gabc_carmen, graphis_casa, sancti_corpus,
  statuae_quadrum, xar; stml_pulchrum came in), so read totals to
  within about 6.
- STOP RULE reached now: sockets are out, each trap left holds one
  suite, the rest are POSIX headers.
- Checked: Mac 24 / 0; Ubuntu 23 / 0 / 1 omitted, list 22 equal, gate
  list 234 sane; Windows 18 / 0 / 6 omitted, list 22 equal.

## 2026-12-29 - M6 gradus II b - bibliothecae domus in Windows: RELATIO

Stage 2b of M6 is done: the house libraries' own Windows bodies run
interpreted on native Windows, and with them the house test suites.
Plan: project-specs/officina-m6-plan-2b.md, seven tasks. Stage 2
ended with 0 of 601 suites passing there; now 265 of 625 pass at 60 s
per suite.

### Per task

| task | commits | what it left |
|---|---|---|
| 2b.1 closure | 1924850cc | `interpretare -cursus` loads what a program includes, in the host's variant |
| 2b.2 windows.h | 21ea27242, a7115ffc4 | the part of windows.h, psapi.h, sys/locking.h the core uses, certified by `cl`; `-sistentia` lists planted halts |
| 2b.3 files | 0fef1a245 | 22 built-ins for files and paths; filum, via, iter_directoria, lectiones run |
| 2b.4 credo | f8f5f2088 | house tests run without credo's guardian (`CREDO_ISOLATIO=intra`) |
| 2b.5 sweep | 749c6bf20 | officina/cursor.sh sweeps on Windows; 251 pass, 248 equal |
| 2b.6 first stops | 69731720c, bc8daf37b, a09556985, 60bb7af83 | a wrong decimal conversion fixed on every host; math and time; starting other programs (24 built-ins) and strerror; random bytes; 265 pass, 260 equal |

All of it is in quinta, eleven commits ahead of main before this one,
not in main.

### The numbers (625 suites, 60 s, 2026-12-29)

      pass                        265
        equal to native           260
        native differs itself       3
        not equal                   2
      over 60 s                    68
      refused before running      238   sqlite3 136, BearSSL 62,
                                        windows 24, other 16
      stop by name                 35
      trap                          7
      exit code 1                   8
      needs the guardian            3
      fault                         1

Measured against the bar (B5): 496 of the 625 pass natively on
Windows. Of those 265 pass interpreted, 145 are refused, 64 run out
of time, 22 end otherwise. With 300 s about 29 more passed when that
was last measured (2026-12-28).

The two not equal: psalmodia_tabula prints a timing, norma_gignere
has two calls with side effects in one printf (C leaves the order
open).

What the 35 stops, 7 traps and the fault are, by the call that stops:
18 at a POSIX header the test itself includes; 10 in the network
libraries (fossa, tcp, nomina, villa_agens); 3 in
memoria_custodita_windows.c; one each in machina, secretum,
status_lector, stamen (twice), diurna (`_getpid`), fscanf,
clonatio_facere, fixa_norma_usus, persona_scribere,
rete_addressus_locales; and probatio_processus, whose `main` gets no
argc and argv. The largest group left outside the network is 3
suites, hence the stop rule.

Officina's own suite: Mac 24 / 0; Ubuntu 23 / 0 / 1 omitted; Windows
18 / 0 / 6 omitted by name. Comparison list 22 equal on each host.
Cursor gate 229 on the Mac, Linux list 234.

### Decisions taken on the way (Fran)

- 60 s per suite stays; a second run with `-index` and a longer
  `-mora` for the slow ones (2026-12-28).
- No sockets for the interpreter on Windows for now (2026-12-28). On
  the Mac only 1 of those 8 suites passes, so sockets would be one
  job for all hosts.

### The plan's Review Focus

1. A structure wrong by a few bytes: certified by `cl` against the
   real headers, 237 rows and 81 declarations.
2. A handle cut to 32 bits: handles stay 64 bits wide, and the VM
   takes only handles it gave out itself.
3. A made-up pointer: every pointer row has a test with a null, a
   low and an outside pointer (probatio_officina_monstratores).
4. A crash without the guardian: the sweep names it (`VITIUM`) and
   goes on; each suite is a child of its own.
5. Both sides wrong the same way: NOT covered. Equal output says the
   interpreter is right, not that the library is.

### Open

- `main` without argc and argv (every host).
- Speed: 64 suites that pass natively are over 60 s.
- Whether a list of suites that must keep passing on Windows is kept:
  asked, not answered.
- Totals move by about 6 from run to run at the 60 s limit.

## 2026-12-29 - M6 2b: a list of suites that must keep passing on Windows

- `bash officina/cursor.sh -transitus` on Windows runs the suites of
  probationes/fixa/cursor_transitus_windows.txt and exits 1 when one
  no longer passes with its native output. Run by hand, not a gate.
- 233 suites: of the 260 equal to native, those that passed three
  times in a row under 30 s with eight running at once. The check
  itself allows 60 s, so a loaded machine does not turn it red.
- The native outputs come from the last `-captare`; after a change to
  the tree steps 1 and 2 of the sweep come first, or a change in what
  a suite prints shows as DISPAR.
- This settles the open question of the RELATIO above (the
  coordinator's pick, 2026-12-29; Fran can change it).
- First real run (Alienware, queue run 141): 233 sane, 0 regressed,
  158 s.

## 2026-12-29 - joining origin/main 4d64e4a72

- One conflict (scripta_paria.sh: main's `/fp:precise` kept together
  with our include roots). Root suite green, officina 23/24 at first.
- Red: probatio_officina_legatus, "macra": the phantom file's macro
  was named GRADUS and exactly two references were expected; two test
  files from main define a GRADUS too. The macro is now LEMURA, a
  name that occurs nowhere else in any letter case (the symbol search
  ignores case). The reference count itself was right.
- Found on the way, not fixed: the symbol search (similitudo_optima)
  does not put an exact match first. Asked for PHASMA it answered
  PHASIS_N_MAXIMUS before PHASMA.

## 2026-12-29 - the joined tree 88ba80f64 on Ubuntu and Windows

- Ubuntu: officina 23/23, cursor gate 234 sane. Windows: officina
  18 / 0 / 6 omitted; `-transitus` first 229 of 233.
- Three of the four (mundus_oculus, sonus_loci, stereometria): the
  native outputs were from before the join, main had added checks.
  Native build of the four plus `-captare`: equal.
- The fourth, entitas_repositorium, was a fault in the test: section
  2 never closed its log, Windows does not delete an open file, and
  credo named the leftover folder with the process number in it. The
  test now closes the log and asserts the delete (red on Windows
  before the fix). The number is NOT masked in the comparison: an
  `area non deleta` line means a file was left open.
- After both: 233 sane, 0 regressed.

## 2026-12-29 - M6 III.1: program arguments (argc, argv)

- The gap named at the end of 2b: an interpreted `main` got 0 and a
  null argv on every host. The frame push could take arguments since
  M2; the entry path always passed none.
- New: `machinula_argumenta_programmatis_ponere` copies the texts
  into the region's globals (the program may write to them, cannot
  free them) and `main` gets them each time it is started.
  `machinula_currere_cum` runs any function with given values; a
  wrong count is a halt. Both also when the function is native.
- `interpretare -cursus via -- a b`: everything after `--` belongs to
  the program. The cursor and the debugger set argv[0] = the suite.
- main without parameters runs as before; `machinula_currere` still
  fills other functions' parameters with zeros.
- Mac: officina 24/24, cursor gate 229, hospes 83/83. In
  probatio_officina_legatus the expected callee of machinula_currere
  changed (it now goes through `_currere_cum`).

## 2026-12-29 - M6 III.2: a host function (gate) and a step limit

- For the first game script (lib/scriptum_ludi.worklog.md). The spec
  of the engine wanted one gate function between script and game.
- `machinula_portam_ponere`: turns the trap of an undefined external
  into a call of the host's function. One gate per machinula. Row 0
  of the built-in table, under a title no program can write.
- `machinula_modum_ponere`: a run halts after N instructions. Only
  `pergere` with a limit counts; without one the loop is as before.
- `machinula_locum_inspicere`: a calling frame already points at the
  instruction AFTER the call, so its line comes from the one before.
  (The printed halt report still shows the later one, without line.)
- The public type list in instrumenta/principalia/amalgamator.c must
  name a new public type, or the amalgam defines it twice.
