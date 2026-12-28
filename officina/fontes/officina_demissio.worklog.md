# officina_demissio worklog

## 2026-07-09 — Chunk A: demissio nata (M1b)

- **The M0b contract pays exactly as designed**: demissio contains
  ZERO promotion/UAC logic — `conversus != NIHIL` → one call into
  the conversion-op family (_conversionem maps type pairs to
  extendere/amputare/fluitare/integrare/dilatare/artare; same-size
  sign changes are NO-OPS because types live on ops, not registers).
  mixtum's `a * 2 + b` dumps with the exact extendere.s32.s64 the
  annotations dictate.
- **Declarator→symbol binding via the lexemata map**: semantica's
  public index carries `lexema` (the name token) per symbol; one
  pointer-keyed table (token → symbol) built per TU binds every
  declarator through the PUBLIC surface. Use-sites go through
  symbolum_nodi. No new silva export needed — the M1a package was
  sufficient.
- **Residency**: pre-pass = ONE generic recursion over the public
  `nodus->loci[]` (SilvaNodus is transparent — no accessor walk
  needed), collecting locals in order + address-taken base objects
  (`&s.a[i].x` chain descends subscriptio/accessus-"."/parenthesis
  to the base identifier). Aggregates/arrays/captured → arca ops in
  the ENTRY block (LLVM alloca discipline); captured params respill
  (arca + scribere of the incoming register).
- **FIND (blessing the first goldens): byte-identity is not genus
  identity.** %.17g prints 100.0 as "100"; the lector reparses that
  as an INTEGER immediate. dump(parse(t)) stayed byte-identical —
  the wart was invisible to the round-trip bar and surfaced only by
  READING the golden. Fix in the scriptor: floats with no '.'/'e'
  get ".0" appended. Lesson: golden inspection is a real gate, not
  ceremony.
- **Nested case labels are FLAT in silva's tree**: `case 1: case 2:
  stmt` = sibling CASUS nodes (the first with empty sententiae) —
  the two-pass switch lowering (dispatch chain, then bodies in
  source order with fallthrough salire) handles it with no special
  case. Confirmed in fluxus.medulla.
- **Const-laundering at the forma boundary**: typatio rows return
  `const TypusC89*` but formam_computare mutates lazily (forma
  pigra) — one union-based _sine_constante at exactly that boundary;
  everything else stays const. Also: demissio_currere takes
  NON-const sem (INTENTIO said const; forma + aestimator mutate
  tables on query — emendatio recorded).
- **Literals ride as immediate operands** (_ut_operandum): folium
  integers/characters aestimated to immediates (float-context
  literals become immediatum_f at compile time), matching the
  vocabulary exemplum's `addere.s32 %i, 1` aesthetics. Everything
  else materializes to registers — assignment rhs deliberately
  materialized (simpler value-of-assignment semantics), v1.1 polish
  candidate.
- **Amalgam grew its documented external dependency**: officina.c
  now `#include "silva.h"` (prooemium); amalgamare.sh compiles with
  -Isilva/amalgama (the ONE include exception, commented) and hospes
  links BOTH amalgams (saltuarius dual-host pattern). Manifest
  gained tabula_dispersa + friatio (silva's excludenda lists as
  seed; harvest: chorda_comparare pulled back by tabula, continet/
  delere excluded). officina.h refers to silva types TAG-ONLY.
- Chunk A suite: fixtures scalaria.c + fluxus.c lower with ZERO
  sistere (asserted), all functiones terminated, dumps round-trip
  byte-identical through the lector, goldens pinned + inspected.
  Deferred genera emit named causae ("nondum vocatio (M1b B)" etc.)
  — the classification IS the B/C worklist.

## 2026-07-09 — Chunk B: vocationes + aggregata (M1b)

- The three "nondum (M1b B)" causae RETIRED: vocatio (direct via
  $symbolum when the callee identifier's symbol type is FUNCTIO,
  indirect via register otherwise — (*f)(x) collapses to the same
  register call as f(x) for free, since deref of a function type
  passes the address through); accessus (membra[].offset after
  formam_computare; "->" reads the pointer value, "." takes the
  base's address; offset-0 members skip the add); subscriptio
  (base + scaled index; commutative i[a] handled by swapping on
  which side is monstratorius).
- **Stiva contiguity trap dodged by design**: nested calls in
  arguments (rotunda: duplicare(facere(...))) would interleave the
  operand stiva if args were appended during evaluation — all arg
  operands are evaluated into a LOCAL buffer first, then appended
  in ONE operanda_addere. The golden pins the proof.
- **Aggregate convention (C7) end-to-end**: returns = explicit
  first param %reditus (i64 address), callee copia's into it;
  by-value args = caller allocates temp arca + copia, passes the
  address; by-value params = the incoming register IS the storage
  address (sedes flips to arca, no respill — the caller's copy is
  the callee's local). $duplicare/$copiat/$rotunda show all three.
- Variadic call args carry NO per-arg type tag in the stiva
  (operands are 64-bit slots) — arg-width convention for builtin
  bridges (printf %ld vs %d) lands with machinula M2; noted, not a
  medulla change.
- Polish notes (v1.1, not now): zero-offset subscript adds
  (movere.i64 0 + addere) could fold; postcrement old-value copy is
  dead when unused; aggregate arg from a fresh call-result temp
  double-copies (uniformity over cleverness for v1).
- aggregata.c lowers with ZERO sistere; golden pinned + blessed;
  suite 3/3; amalgam VERIFICATUM (hospes 28/28) with demissio
  changes folded.

## 2026-07-09 — Chunk C: data statica (M1b)

- All four M1a exports fire together for the first time:
  constans_aestimare (scalar images, case-style folding),
  chorda_decodere (string bytes — "salve\n" → 73616c76650a00),
  symbolum_nodi (&-chain resolution), plus formam offsets for member
  addends. The export package was priced exactly right.
- **Relocatio settled as ADDITIVE** (slot's prior bytes = addend):
  &acies_plena[1] emits addend 04 in the image + relocatio to the
  base symbol. One mechanism for plain/member/element addresses;
  vocabularium §VI updated. MedullaRelocatio needed NO new field.
- **decodere's SilvaPiscina resolved by encapsulation**: demissio
  owns a transient silva piscina (created/destroyed inside
  demissio_currere; decoded bytes are memcpy'd into datum images
  immediately, so lifetime is sound). No API churn.
- Float static images via a small demissio-side float evaluator
  (the public aestimator is integral-only — folium/-/+/parenthesis/
  conversio coverage suffices for corpus initializers); f32/f64 bit
  images through unions, LE-deterministic on this host.
- Local congeries: HYBRID — all-constant initializers become one
  anonymous $congeries_N image + single copia (the common case,
  beautiful dumps); mixed initializers become $zeri_N copia (C89
  zero-fill semantics for unlisted members) + per-element stores.
  char arrays from strings = padded $chorda_N + copia.
- Function-scope statics: $functio.titulus mangling per the sealed
  scheme, sibling-scope collisions suffixed; sedes carries the
  module symbol index and the identifier/locus paths route through
  locus $mangled.
- Tentative definitions: find-or-create datum; later initialized
  declaration of the same symbol writes into the existing image.
  Pure extern declarations skipped.
- File-scope failures cannot sistere (no functio context): _notare
  interns the causa at module level — fusor counts causae, so the
  honesty bar covers file scope too.
- statica.c (16 data incl. fn-pointer table, string globals, local
  statics) lowers with ZERO sistere; golden pinned + blessed byte
  by byte (42=2a, -7=f9ff.., 2.5=..0440, 1.5f=0000c03f all verified
  LE). Suite 3/3; amalgam VERIFICATUM hospes 28/28.

## 2026-07-09 — Chunk D: fusor + corpus contact (M1b)

FIVE REAL FINDS on first corpus contact (the budgeted real-bugs day,
delivered again — the M0b lesson holds; every one found by fusor's
classification table + the -causa origo probe, the 20-minute
instrument reborn):
1. **ambiguus_canonica returns an INDEX** into interpretationes (locus
   species INDEX), not a node — _canonicus only handled the node case,
   so 442 retained-ambiguus nodes fell through as "generis ignoti
   (54)". Genus-numbered causae found it in one run.
2. **sizeof(local-expression) can't go through the public aestimator**
   post-analysis — scopes are closed, locals resolve to nothing.
   Demissio now reads the inner expression's UNdecayed type from the
   typationes (that's what naturalis is FOR) → _mensura_typi.
3. **Incomplete arrays completed by initializers** (x[] = "...", 
   x[] = {...}) — semantica's "initiatores non probantur" parca leaves
   acies incompleta; _mensura_completa computes from the initializer
   (string: decoded+1; congeries: element count × elemsize). Dissolved
   THREE causa rows incl. the "staticum ante declarationem" cascade;
   corpus data 3,054 → 8,653 in lib alone.
4. **static T* p = NULL fails the public aestimator** (NULL =
   ((void*)0); casts to non-integral types rejected) — 46 modules.
   Fix: strip conversio/parenthesis wrappers, aestimate the core.
5. **Float static tables need a binarium evaluator** (1.0/3.0) —
   extended the demissio-side float evaluator (+,-,*,/).
- **Corpus definition, principled**: fusor lowers .c ONLY (571 = all
  573 findable minus 2 over-tectum) — demissio's corpus is
  TRANSLATION UNITS; percursus parses .c+.h (750) — a parser's corpus
  is every parseable file. The delta is by design, recorded.
- Residuum fully attributed (per-file -v + -causa probes): POSIX
  faces (1160 accessus incompletae + locals), nested-chain park
  (unflipped (T)(x) forks: vocatio sine typo 205 + poison downstream
  ~870), stb_image vendored (imago.c forma rows), semantica-diagnosed
  identifiers (126), small tails (16 notae/sistere, all named).
- Apex memoriae 9.7 GB (demo_52 data-dense: dump text ~3x in memory
  during the round-trip) — survives; optimization on measurement only.

## 2026-07-10 — M2a: stem-mangling + distillatio linearum

**Stem-mangling gap closed** (found by conexio's first world-link,
see officina_conexio.worklog.md): new `_titulum_symboli` chokepoint —
file-scope statics (profunditas 0 + REPOSITIO_STATICA) get
`$<stirps>.<name>` per the SEALED vocabulary §II; `_titulum_dati`
always prefixes (anonymous data are inherently module-private).
Function-scope statics cascade automatically (their prefix is the
containing functio's — possibly already stem-mangled — title).
SIX sites route through the chokepoint (identifier value + locum
staticum + vocare callee + global locus + functio definition +
global datum) — definitions and references MUST share the path.
Goldens re-pinned + blessed: scalaria/fluxus/aggregata byte-identical
(no statics), statica pure renames ($statica_c.chorda_0 etc.;
extern $numerus correctly bare).

**demissio_lineas_colligere** (M2a deliverable): origo → (via, linea)
distilled WHILE the front-end lives — parsura->expansio is public
(fundus-medulla's "not reachable from nodus alone" resolved at the
parsura level); descent helper skips synthetic tokens
(byte_offset == -1). Result = MedullaLineae (medulla-side, no silva
types: origo pointers as OPAQUE KEYS — per-module maps, so
arena-reuse address collisions across TUs are impossible). Consumer:
M2b flight recorder; this IS proto-indicium's line table.

## 2026-07-10 — membrum in rvalore aggregato (last real demissio gap)

The M1b residual class "accessus sine inscriptione basis"
(calendarium/toml, `fasti_differentia(...).dies_totales`): `.` access
required `_ut_locum` on the base, and a call result has no locus.

THE FIX IS NOT A SPECIAL CASE — it's the house convention made
visible in one more place: **the value of an aggregate-typed
expression IS its address**. Already true everywhere: _vocationem
returns arca_reditus (the return-temp address), _assignationem's
aggregate `=` returns locus.index ("valor = inscriptio", its own
comment), by-value args COPIA from _ut_valor. So the `.` branch of
_ut_locum now falls back: locus attempt fails AND base type is
aggregate → `inscriptio_basis = _ut_valor(basis)`. Handles calls,
ternary-of-struct, (a=b).m uniformly; chains (f().a.b) compose
through the recursion. Verified no double-evaluation: _ut_locum on a
VOCATIO base returns invalid WITHOUT emitting.

Regression: aggregata.c `membrum_fructus` — `facere(n,n+1).y +
duplicare(facere(3,4)).x` exercises BOTH offset paths (y=+4 ADDERE,
x=0 no-ADDERE fast path) + by-value copy from a call rvalue. Golden
re-pinned + blessed.

Corpus effect: sistere 2,604→2,476 in 53→36 plagulis — SEVENTEEN
files cleared, the pattern was all over the fasti consumers, not
just the 2 named suites. Residual 9 instances of the cause: ALL
inside lib/imago.c's stb_image vendored park (expander-relative
lines 6662-6757) — cause EXTINCT in live corpus. Circuli 578/578
byte-idem; amalgama VERIFICATUM (hospes 61/61); suite 69/69.

## 2026-07-10 — parenthesis devorabat conversionem (sputnik pecunia)

M2d find, the best kind: WRONG ANSWERS, right exit paths everywhere
else. sputnik_interpres EXITUS-1 with exactly 3 failing asserts,
all pecunia*numerus multiplication (750/500/5997); subtraction and
division passed. fusor -textus showed the lowered site: multiply
present, `(s64)` cast GONE — the f64 product passed raw to
_valor_pecunia's s64 param (callee canonicalization keeps the low
bits of the DOUBLE = garbage cents).

ROOT CAUSE: _expressionem's PARENTHESIS case did
`redde _expressionem(internum)` — an EARLY RETURN that skips the
function tail where the node's ANNOTATED conversion
(conversio_expressionis) is applied. Semantica hangs the f64→s64
conversion on the PAREN node (the cast/initializer operand); the
early return dropped it. The cast case then saw
_typus_finalis(internum) == s64 (the annotation!) == naturalis →
no-op. Two mechanisms conspiring: annotation skipped where it
lived, then assumed-already-applied one level up.

Repro proved it's BROADER than casts: `s64 x = (a * b);` — implicit
initializer conversion of any PARENTHESIZED expr — also dropped.
Survived M1b's 571-TU corpus bar because byte-identical round-trip
checks FORM not MEANING (the bars-have-blind-spots lesson, 2nd
firing) — and division passed by accident (sputnik divides in s64,
no float chain).

FIX: two lines — `fructus = ...; frange;` so the tail applies the
paren node's own conversus. No double-application: the inner node
applies only its own annotation, and the cast case's no-op is now
CORRECT (value genuinely already converted).

Regression: scalaria.c pecunia_exemplum — BOTH shapes (implicit
`(cents * n)` init + explicit `(long)(cents * n)`), golden
re-pinned + blessed (integrare.f64.s64 present twice). sputnik
PRAETERIIT 16.1M instr, all 189 asserts.

## 2026-07-11 — M3 chunk ②: distillator radicis (root-site line table)

_lineam_colligere now walks silva_token_radix(lexema) before
distilling (via, linea): an EXPANSIO token carries its lexical
fields FROM THE MACRO BODY (definition site — silva_token.c copies
corpus fields), so the old table pointed halt reports into credo.h
instead of at the assert line. The root of the origo chain = the
top-level source invocation, which is the line a user (and a
stepping debugger) wants. FONS tokens are their own root — real
function bodies unaffected. The FULL expansion stack (root→…→
spelling, with nomen_macro per frame) is deliberately NOT distilled
here — that's indicium's table (M3 chunk ③), built in the same
collect-before-destroy window.

API note: silva_token_radix takes non-const; house -Wcast-qual
forbids the cast, so the union dance (pattern from
machinula_lineas_praebere) converts. Cost of the walk: per distinct
origo node, pointer-chase depth ≤ ~2 in practice — invisible
(sweep +0.7s TOTAL including all wiring, within noise).

Seal demo (ephemeral probatio, deleted after): a wild read inside a
macro BODY reported [probatio_m3_lineae_scratch.c:23] (invocation)
instead of :11 (definition); ring showed credo_aperire walking
lib/credo.c:73-76 line-by-line. First real data through
machinula_lineas_praebere ever — the seam is now exercised on every
cursor/interpretare run (DECISUS 9, always-on).

## 2026-11-03 — M5 T1: limina (B4)

- Argument types come from `_typus_finalis` (the annotated conversion),
  so variadic promotions are already applied (7L -> s64, float -> f64).
- argumenta_fixa = numerus_parametrorum (+1 for %reditus) only when the
  callee type is prototyped AND variadic; clamped to the argument count
  (a short call would otherwise make medulla_emittere refuse the
  instruction and silently drop the call).
- Signatures attach at `_symbolum_internare` (the four sites that intern
  a semantica symbol: call, locus, static address, lvalue) — so function
  addresses taken without a call (qsort comparators) carry signatures
  too. Unprototyped / implicit declarations get none.
- HFA: recursive (struct = sum, union = max, array = n x elem), no
  bitfields, then size == count x base size (catches padding, e.g.
  {double; float} = 16 bytes, 2 members, not HFA anyway by mixed base).

## 2026-11-03 - M5 T2: float branch conditions (E15) + E17 census

**E15.** `ramus` reads its condition as an integer word, so `if (d)` with
`d = -0.0` (bits 0x8000000000000000) took the true branch. All nine
condition sites (si / dum / fac-dum / per / ternarius / both operands of
&& and ||) now go through `_conditionem(d, nodus)`: `_ut_valor`, then, if
the condition's final type is f32/f64, `%c = inaequalis.fT x, 0.0`. The
switch site already compares s32 and is untouched. `!x` already lowered
to `aequalis.T x, 0`, which machinula compares as floats, so it was right.
No golden changed (no float conditions in the pinned fixtures).

**E17 census** (decides Task 7). Question: does demissio ever feed an
s32-written register into a 64-bit use without `extendere`? Method: a
one-off script (scratchpad m5_censura_e17.py) over `fusor.sh -textus
lib/` (430 modules / 11992 functions; 408 / 11508 under ./lib/). Per
function, flow-insensitively: the set of types each register is written
with (parameters included; comparisons write i32, arca/locus i64,
conversions their TO type), against every use whose width is 64
(.i64/.s64 operands, conversion FROM types, legere/scribere/copia
addresses, typed vocare args, register callees, redde in s64/i64
functions). Script sanity-checked on a planted module: the four planted
uses were found, the use behind extendere was not.

Result: **129 sites, all of them shift counts** - operand 2 of
`sinistrorsum.i64` / `dextrorsum.i64` written as s32 (64 blake2b.c, 64
argon2id.c rotations, 1 sigillum.c). C promotes a shift's operands
separately, so the count stays int; that is correct. No other use of
any kind: no s32 index into an address, no s32 argument passed as s64,
no s32 returned as s64, no mixed-width register. s8/s16: 0.

Consequence for Task 7: the plan's "zero sites" branch applies, with one
named exemption. The backend refuses a function with an s32-written
register in a 64-bit use ("registrum s32 in usu 64"), EXCEPT the count
operand of a 64-bit shift: aarch64 LSLV/LSRV/ASRV read the count mod 64,
and a count >= 64 is undefined behavior in C anyway, so the upper 32 bits
never matter. No sxtw is needed anywhere.

## 2026-11-16 — "magnitudo inaestimabilis" was silva's, not ours (M5b I.6)

The plan expected to classify the `sizeof` stops by operand form and
fix them here (around the MAGNITUDO_EXPRESSIONIS case). The
classification showed one class, independent of form: the operand's
recorded type was the ERROR type by the time we asked for it,
because silva's constant evaluator had re-typed it after the scopes
were closed (silva_c89_semantica worklog, same date). The fix is in
silva; this file is unchanged. The comment at our case ("NON per
aestimatorem: scopi post analysim clausi") was describing the same
hazard from our side.

Fixture `fixa/magnitudines.c` + golden `magnitudines.medulla`:
eleven functions with a `sizeof` where flow analysis visits it
(conditions, initializers, loops, the table-length idiom, a string
literal). Zero stops; the machine returns the values clang gives for
the same file (pinned in the machine suite).

Tool: `fusor.sh -causa` now prints the function beside the line. The
line alone was useless for this cause: it is the line of the first
token, and `magnitudo` is a macro, so every hit read `latina.h:42`.

## 2026-11-16 — `sizeof(T)` of a block-scope type; the test helper now uses the real pipeline (M5b I.6b)

Second half of the "magnitudo inaestimabilis" story, again fixed in
silva (its worklog, same date): `sizeof(T)` where `T` is declared
inside the function. Our MAGNITUDO_TYPI case is unchanged - it still
asks silva's constant evaluator, which now finds the type recorded
during analysis.

`fixa/magnitudines.c` gained six functions (typedef struct, the same
in an initializer, `typedef int`, a struct tag, an array typedef, use
in an inner block); golden regenerated, clang's values pinned in the
machine suite.

**The lowering suite's `_demittere` helper changed:** it parsed
without an oraculum and analysed without the clausura, which is not
what fusor, cursor and interpretare do. On that path a local type
name stays undecided and `sizeof(T)` stops regardless of silva's
fix. The helper now parses with an oraculum and calls
`silva_c89_semantica_analysare_clausa`. The four older goldens
(scalaria, fluxus, aggregata, statica) are byte-identical under the
new path.

## 2026-11-17 - M5b I.7: officina's lexicon, one function

`officina_lexicon_componere` builds the system text the world
launchers hand to silva: ISO file + newline + POSIX file +
`OFFICINA_LEXICON_SUFFIXUM`. cursor, fusor and interpretare each had
their own copy of the concatenation; they now call this.

The suffix is `#undef __ARM_FEATURE_SHA2`. silva's lexicon defines
that macro on purpose so examen judges the NEON branch of
lib/sigillum.c (Fran's decree 2026-10-20, include/postulata_neon.h).
The launchers load the whole POSIX file, so lowering took the NEON
branch and stopped on `vld1q_u32` (24 suites). With the suffix,
lowering takes the portable branch. Named difference: the
interpreter runs the portable SHA-256, a clang binary the vector
one. probatio_sigillum already compares the two natively.

NOT changed: `officina/instrumenta/praeparator.c`. It composes the
lexicon per file through silva and is shared with legatus (the
language server) and vindex, whose verdicts must keep judging the
vector branch. Consequence: an interactive session that loads
sigillum.c still stops on `vld1q_u32`. An opt-in field set only by
sessions would close that; not built.

Plant: suffix reduced to a newline -> unit section "lexicon
officinae" red and launcher section "cursor sigillum" red.

## 2026-11-30 — M5b II.1: address constants in static initialisers; an incomplete image is never read silently

**The fault.** A file-scope initialiser that `_imaginem_scribere`
could not evaluate was only NOTED (`_notare` outside a function =
a module cause the fusor counts) and the bytes stayed zero. Nothing
halted at run time. Inside a function the same failure is a SISTERE.
Found through five root suites whose assertions failed interpreted:
`offsetof` tables read 0 for every member (sonitus, calendarium,
cantus through sonitus).

**Three forms were not evaluated; all three are now.**
1. `&` of a member path on a NULL base, the lexicon's `offsetof`:
   `(size_t)&(((T*)0)->a.b[2])`. New `_locus_nullus` ->
   `_via_nulla` -> `_basis_nulla`. Tried BEFORE the relocation
   branch; the result is a plain integer of the field's width. The
   base must be a null pointer constant: `&((T*)8)->b` is NOT taken
   (clang folds it to 12; we leave it incomplete rather than return
   a bare offset).
2. Address plus or minus an integer constant: `octeti + 3`,
   `5 + octeti`, `octeti + 7 - 1`. A BINARIUM case in
   `_inscriptio_statica`, addend scaled by the element size of the
   address side. `integer - address` is refused.
   lib/fiducia_diffisa_tabula.c (1258 rows of `octeti + n`) was
   lowered with every pointer zero until now; no red suite pointed
   at it because both fiducia suites stop earlier at `pipe`.
3. The address of a FUNCTION-LOCAL static in another local static's
   initialiser (`{ "x", NIHIL, politica_mala }` in
   probatio_unitates.c). `_locum_staticum` refused every symbol with
   depth > 0; it now takes the datum symbol from the local's sedes
   (`index_symboli_moduli`). An automatic local is still refused.

**The rule (Fran, 2026-11-30).** A global whose initialiser is still
unevaluable is recorded in `Demissio.manca`; every later use of it in
the same module (value or address, the two global-reference sites)
emits SISTERE `datum initiatore inaestimabili: <titulus>`. The module
note stays, so the fusor count is unchanged in meaning.

**Limits, named.**
- A use BEFORE the initialised definition (a tentative declaration
  first, the table later) is not caught: the pass is single and in
  source order.
- A use from ANOTHER module is not caught. Decided with Fran: it is
  done together with the ledger wish for unresolved external data
  (01M7NECY), by withholding the definition, so the medulla text
  format gains no word. No instance in the world today
  (lib/tabula_nodorum_data.c is outside it).
- Pointer difference inside one object
  (`(char*)&s.b - (char*)&s.a`) stays unevaluable; the test uses it
  as the incomplete case.

**Tests.** fixa/inscriptiones.c (nine functions, clang's values
8 12 3 16 8 54 14 15 22 pinned in the machinula section
"inscriptiones"); demissio sections for the golden and "imago
statica incompleta" (two readers halt by name, a third function is
untouched, a non-null base is not an offset).

## 2026-12-22 - `long` gets its slot width from the type's size (M6 II.3)

`_typus_medullae` mapped `long` / `unsigned long` to 64-bit slots by
name. It now reads `typus->magnitudo_octetorum` (silva's host record,
M6 II.1): 4 bytes gives S32 / I32, otherwise S64 / I64. The same change
in `officina_indicium.c` `_tag_de_typo`. Nothing else needed touching:
all 36 callers go through this one table, and layout, `sizeof`,
literal types and conversions already come from silva's typing. The
remaining S64 / I64 constants in the file are addresses and scaled
indexes, which stay 64-bit on every host.

Before the change, under the Windows record: struct layout, array
stride and the mixed-sign comparison were ALREADY right (silva), while
wrapping at 32 bits, the store width, the lowered text and the debug
tag were wrong (7 red checks). Suite:
probationes/probatio_officina_forma_hospitis.c (13 programs under
"windows", "macos", "linux" and the default record).

Limits, stated so nobody trusts more than was shown:
- a forced record on another host is sound for lowering and plain
  computation only. Built-ins that write through a `long*` (sscanf
  "%ld") use the HOST's long. The tools always use the build host for
  both record and C89 header, so they agree by construction; only the
  suite forces a record, and its programs include no header.
- nothing here has run on real Windows (officina does not build under
  cl yet).
- `long double` stays a 64-bit float slot everywhere. Right on the Mac
  and on Windows (8 bytes there, certified in II.2); wrong on Linux
  (16). Left named by Fran's word, question 01MA5Y794SXAB33V6A4J0P5WD3.

## 2026-12-22 - M6 II.6: a header the host does not have is refused by name

**Why it needs a mechanism.** Officina's system lexicon is ONE text
processed before the source: every declaration is always visible and
a program's `#include <x.h>` selects nothing. An unknown angle
include is recorded by silva's expander and skipped. So `#include
<unistd.h>` on Windows would pass silently and the program would fail
later, or not at all, where `cl` refuses the file at that line.

**How.** The composed host lexicon ends with an absence mark listing
the titles of absent sections (silva_lexicon_hospitis). 
`demissio_capita_absentia_ex_lexico(posix, hospes)` reads it and
keeps a process-wide list, minus the 15 ISO C89 headers (the POSIX
PART of stdlib.h is absent on Windows, stdlib.h is not) and minus any
header a live section still names. `officina_lexicon_componere` calls
it for the native host, so cursor, fusor, interpretare and
census_nativus need no change. `demissio_currere` looks through the
unit's recorded inclusions (angle form, unresolved) and, on a hit,
lowers the unit so that EVERY function in it stops at entry with
`caput <unistd.h> in hospite windows abest`. That keeps lowering's
rule (it never fails; what cannot be done becomes a named stop) and
the body is still lowered, into a dead block.

**Limits.**
- The stop is at run time, at the first function of that file that
  is entered, not at load. A file whose functions are never called
  does not stop the program.
- praeparator's path (legatus, vindex, sessio) composes its own
  lexicon and does not set the list: no refusal there yet. Belongs
  with the tools (plan-2 Task 7).
- Process-wide state, like silva's host form and the built-in table
  switch: a tool that composes a foreign host's lexicon must call the
  function itself (the test does).
- Only headers the supplement names are refused. A header no section
  knows at all still passes silently, on every host, as before.

**Tests.** probatio_officina_forma_hospitis, section "capita
windows": the Windows lexicon (C89 + POSIX, each with its
supplement) is composed on every host; programs with headers get the
Windows values (`struct stat` 48 bytes, `st_size` at 20, `O_CREAT`
256, `ENAMETOOLONG` 38, `int64_t` 8 bytes with `long` 4); `io.h`,
`direct.h`, `process.h` are known and `_WIN32` is defined;
`unistd.h`, `windows.h` and `sys/socket.h` stop with the header
named; with the list cleared the same program runs. On Windows only,
a round trip through the real runtime: `mkdir`, `open` with
`O_CREAT | O_BINARY`, `write`, `stat` (size 12, regular file),
`unlink`, `rmdir`. This section was written after the code; I did
not see it red. The certifier's plant covers the values.

**Run.** Mac 689 checks; Windows 708 (the port's runner, files copied
over uncommitted).

## 2026-12-23 - Windows-form golden files (M6 II.7b)

probatio_officina_demissio now pins the host form per section. The
lowering reads the form through `silva_c89_formam_hospitis_ponere`,
so a Mac can paint and check what Windows lowers: six files
fixa/*.windows.medulla, sections "(forma Windows)". Measured: the
files painted on the Mac equal native Windows output byte for byte
(the suite ran there with the files copied in and painted nothing).
On Windows the section setup pins "macos" for the old LP64 golden
files and the teardown resets to native. To repaint a Windows file:
delete it and run the suite on any host (it prints AUREUM FIXUM).
probatio_officina_machinula's qsort section runs
ordinatio.windows.medulla on Windows.

## 2026-12-28 - a decimal constant converted to another type (M6 2b.6)

`(int)8.0f` was 0, `int a = 8.9;` was -858993459. `_ut_operandum`
returned the literal as a bare floating immediate whatever the final
type was; the caller then moved it with an integer type and got the
low bytes of the double. Implicit conversions (initialiser,
assignment, argument, return, compound assignment) and casts were all
hit. Second half of the same bug: a `float` literal widened to
`double` kept the double's digits (`0.1f == 0.1` was true), and the
static evaluator ignored types altogether (`static double x = 1 / 2;`
was 0.5, `= (int)8.9` was 8.9).

- Found through probatio_quadratum: `altitudo / (i32)LATUS_PARS` with
  `#define LATUS_PARS 8.0f` stopped as a division by zero. Present on
  every host since M1; no passing suite showed it.
- Now `_fluitantem_convertere`: same type or final f32 = immediate
  as before (no older golden file changed); f32 to f64 = rounded
  immediate; to an integer = a visible `integrare`. The static
  evaluator rounds or truncates by the type of every node.
- Tests: fixa/constantes.c (values from clang), run in
  probatio_officina_machinula "constantes fluitantes"; 11 of its 14
  functions were wrong before.
- Still refused by name, not wrong: `static int k = (int)8.9;` and
  `int v[(int)4.0f];` (silva's constant evaluator is integer only).
