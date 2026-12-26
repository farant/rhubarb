# silva_c89_semantica worklog

## 2026-07-08 — Chunk A ships (typus + forma + aestimator)

Notes that don't belong in the header comment:

- **long long accepted as extension, deliberately.** C89 has no long
  long, but the corpus REQUIRES it (latina.h s64 = signed long long,
  ~624 uses, -Wno-long-long repo-wide). PRIMITIVUM_LONGUS_LONGUS[_
  INSIGNATUM] exist; the multiset mapper takes longi==2. When
  standard-tagging lands (recensio #5), these should carry EXTENSIO.
- **long double = 8 on Apple arm64** (AAPCS64 Darwin: long double is
  double). Linux arm64 would be 16 (quad) — if silva ever runs
  elsewhere, the forma table is the port point. Haruspex will verify.
- **sizeof(expr) in constant expressions = named park (M0b).** Needs
  the expression's TYPE, which is M0b's expression typing. Corpus
  array sizes are literals post-expansion (Roman numeral macros), so
  zero corpus load. Diagnostic fires if hit.
- **Interning is a linear scan** (sem->derivati, structural compare
  at creation). Complete-first rule; per-file type counts are small.
  If percursus -semantica shows cost, switch to a hashed key. The
  CONTRACT (pointer equality = identity) is unaffected.
- **Flat-table tag redefinition (Chunk A limitation):** two same-name
  structs in different scopes both register in sem->tags; second
  definition creates a NEW type and re-registers (last wins). Correct
  per-scope resolution arrives with scopus (Chunk B). Legal C that
  hits this: rare in corpus (block-scope struct defs are the
  const-strip unions, all ANONYMOUS — untagged, never registered).
- **Enum tags share the tag namespace with struct/union tags** (one
  C89 tag namespace) — deliberately one sem->tags table.
- **\x and \NNN character escapes = FALSUM (park).** Corpus uses
  none in constant-expression positions.
- Probatio landmine that bit: hand-counted fixture lengths. Use
  strlen. (The trailing NUL parsed as OCTETUS_IGNOTUS -> ERROR node
  — which is silva behaving exactly as designed.)

## 2026-07-08 — Chunk B ships (scopus + ambulatio integra)

- **B bar AMENDED honestly**: INTENTIO said "diagnostics 0" over the
  corpus; the sweep gives 818 in 524 files — ALL of class "typus
  nominatus ignotus" (probe-verified on filum.c/piscina.c): plain
  `size_t n;` declarations commit as DECLARATIO with an
  oracle-unknown type name (only cast/sizeof positions fork into
  ambigui — census). This is PRECISELY the systema gap; Chunk C's
  bar inherits "semantica diagnostica -> ~0". Amendment named here
  and in the phase-log.
- Corpus sweep: 729 files, zero crashes, 234,427 symbola,
  semantica cost invisible (~108s total vs ~112s baseline run).
- Scope model: params scope (prof 1) + body corpus scope (prof 2)
  nested — redeclaring a param in the body block is legal-shadowing
  by this model (lint's call, not ours).
- Same-scope redeclaration: same genus = lenient overwrite
  (tentative definitions); different genus = diagnostic + overwrite.
- Labels namespace: not implemented (nothing consumes it; lint owns
  goto/label legality) — park named.
- Block-scope struct tag redefinition now CORRECT via scoped tag
  tables (Chunk A's flat-table limitation closed).

## 2026-07-08 — Chunk C ships (systema + oraculum trivalens + clausura)

- **THE NUMBERS**: ambigui at commit 15,261 -> 3,401 (preload +
  trivalent precommit registration); post-closure residuum 411
  indecisa = 2.7% of the original mass (97.3% resolved). Semantica
  diagnostica 818 -> 110 in 26 files.
- **Residuum classified** (the bar's clause):
  (a) nested cast/paren CHAINS incl. GLR fork-as-reading packing —
      delineare.c 34 (s32 — known type!), scrutinium family ~85
      (values/i/magnitudo — known non-types!), elementa,
      pinacotheca_visus, nuntium... The already-named nested-cast
      resolver park, now BETTER CHARACTERIZED: per-fork examination
      defeats itself on packed fork-chains where forks appear AS
      readings of other forks. Minimal repro = the probatio's
      "catenae nidificatae" fixture (SCR_ELEM macro shape from
      scrutinium.h). Landing spot: post-M0a resolver look (chain-
      aware joint resolution, or resolve-inner-first fixpoint).
  (b) POSIX names (close, socket, ioctl, readdir families) —
      reactor 18, tcp_posix 11, iter_directoria, tessera_pons.
      Systema is ISO C89 by DECISUS; a systema_posix.h supplement
      is a named on-pull item (officina Wave-1b/3 timing).
  (c) diagnostics-only classes: ~55 roundtrip FIXTURE files with
      DELIBERATELY unknown types (test_two_unknown_ret.c...);
      ~15 praebenda basename-collision victims (silva_coquere's
      SilvaGen* — percursus 5-collision first-wins limitation, a
      harness item, not semantica).
- **Contagion bug found+fixed during classification**: the trivalent
  kill leaked through NESTED ambigui (outer reading absorbed
  non_typus from an inner ALTERNATIVE it doesn't choose -> both
  outer readings killed -> wrongful retention). Fix: _nodum_examinare
  special-cases AMBIGUUS - nominatus/ignotus still merge as ANY
  (old semantics), non_typus merges only if ALL inner readings carry
  it (fork wholly impossible). Proven by the minimal repro: 2 of 3
  forks rescued; the third is the deep-chain park.
- **decisum != versum**: recanonicare counts FLIPS only; resolutions
  agreeing with the canonical guess don't flip. The closure metric
  is silva_c89_ambigua_indecisa_numerare (sweep: 1,939 flips + 1,051
  confirmations + 411 indecisa of 3,401).
- **Stale-object trap, TWICE**: two build systems write different
  object names into silva/build (suite: <nomen>.o; percursus.sh:
  fons_<nomen>.o). Probes linked fons_* objects that predated fontes
  edits — a fix "didn't work" because it was never in the binary.
  When probing with hand-linked binaries after fontes edits: rm the
  relevant silva/build objects first, or rebuild via BOTH scripts.

## 2026-07-08 — M0b Chunk A ships (typatio: tabula + descensus + primaria)

- **Numbers**: suite 206 asserts (was 146); sweep 731 plagulae,
  **899,518 typationes, 0 ruinae**; walls unmoved (errores 0,
  fideles 730/731, ambigui 3,411, clausura 1,939/414 — the lexicon
  attach perturbed NOTHING on the parse side).
- **THE FIND — libc value-macros are invisible, and expression
  typing is what exposes them.** First sweep: diagnostics 110 →
  18,293 in 381 files. Cause: `NIHIL` expands to `NULL`, and NULL
  is a <stddef.h> macro silva never sees — it lexes as a plain
  IDENTIFIER, resolves against nothing, and fires "identificator
  ignotus" in nearly every guard expression in the monorepo (EOF,
  INT_MAX, SEEK_* likewise). M0a never saw this because
  DECLARATIONS never contain NULL — only expressions do. This is
  the dark twin of simulatio-2's "pleasant surprise": implicit
  extern-int self-heals unknown CALLEES, but value MACROS don't
  self-heal.
- **Fix — the lexicon channel earns its keep**: systema_c89.h
  already carried the macro surface (NULL/EOF/limits/SEEK_*); it
  reached only the SYSTEMA parse, not user parses. percursus now
  attaches systema as a LEXICON to the context under -semantica
  (the channel that discards everything but #defines — empirically
  "inert for typedefs" in M0a, which is exactly the property we
  want here). Diagnostics 18,293 → **1,026 in 52 plagulis** (-94%).
  Baseline (flags off) stays pristine — attach is -semantica-only.
- **THE SECOND FIND — a REAL LATENT BUG in latina.h, caught by
  typing on day one.** Post-lexicon residue (1,026) was dominated
  by `pl`/`f`/`FILUM` unknowns. Root cause: latina.h:402 read
  `#define FILE FILUM` — REVERSED vs every other rename (imprimere
  printf, liberare free). It only ever compiled by accident: with
  latina included before <stdio.h>, the macro rewrites stdio's OWN
  `typedef ... FILE;` into defining FILUM — so the monorepo's file
  type was literally NAMED FILUM inside the invisible system
  header, and include order was secretly load-bearing. Silva could
  never see that typedef → `FILUM* f;` retained decl/expr forks
  with canonical = MULTIPLICATION → typing walked `FILUM * f` as
  an expression → both identifiers "ignoti". Fran confirmed bug;
  fix = flip to `#define FILUM FILE` (order-independent, matches
  the house pattern). Root suite 93/94 after flip (the 1 = the
  known flaky probatio_tcp), silva suite 29/29, VERIFICATUM.
- **The flip improved M0a's closure numbers RETROACTIVELY**:
  ambigui retained 3,411 → 3,354, indecisa 414 → **355** — ~59 of
  what M0a classified as nested-chain-park residue were actually
  FILUM-bug forks. The park is smaller than its ledger said.
- Post-flip sweep: diagnostica **245 in 28 plagulis**; typationes
  900,320; symbola +203 (the f/pl file-handle variables now
  register). Residuum classified (diagnosticator cause census):
  (a) **POSIX (~120)** — tcp_posix 36, tessera_pons 25+25,
      iter_directoria/reactor/imago/filum; lexemes AF_INET,
      SOL_SOCKET, TCSAFLUSH, SIGTSTP, EINTR, DT_DIR, DIR, ssize_t,
      S_I*USR. The named systema_posix on-pull park — NOW KNOWN to
      need value-MACROS via the lexicon channel as well as
      prototypes via channel B (same two-channel shape as ISO).
      Includes the silva instrumenta's own dirent/mkdir uses
      (percursus/haruspex/infidelis, 13 total).
  (b) **latina-less standalone files (~112)** — roundtrip fixtures
      (62: deliberately-unknown types Color/MyType/i8-without-
      latina/redde-as-type), genera_biblia 20, knotapel demo_107
      17, silva probatio fixture content 12. Deliberate or
      out-of-world; existing M0a class extended to expressions.
  (c) **small tail (5)** — typedef-in-expression 4 (re-examine at
      Chunk D's post-closure re-analysis; suspected C1 canonical
      artifacts) + 1 mensura-non-constans.
- Amalgam gates caught two expected consequences: (1)
  tabula_dispersa_numerus had to leave the amalgamator EXCLUDENDA
  (first real caller — "the compile clamat" exactly as documented);
  (2) hospes's semantica fixture used an UNDECLARED x in
  `(foo)(x);` — M0b typing now correctly diagnoses it; fixture
  gained `static int x;` (the ==0 diagnostics assert stays
  meaningful).
- Instrument note: scratchpad "diagnosticator" (percursus copy +
  per-diagnosticum causa/lexeme/line printing) did the
  classification; throwaway, not committed. If cause-level
  diagnostics are wanted permanently, that's a percursus flag on
  pull.
- **LP64 limits correction**: systema's LONG_MIN/LONG_MAX/ULONG_MAX
  carried ILP32 values (long=32bit) — wrong for arm64 LP64. Types
  were always right (suffixes), values were not. Fixed.
- **Table simplification vs INTENTIO**: no custom friatio/comparatio
  needed — the default chorda FNV-1a hashes mensura bytes (binary-
  safe, chorda is not NUL-terminated by design), so pointer keys
  are just 8 pointer bytes wrapped in a chorda via the ordinary
  creare_chorda. Key bytes live IN the entry (SemanticaTypatio
  .clavis_octeti) — no cast-qual contortions.
- **Behavior change (aestimator)**: _folium_character_aestimare
  now decodes through the shared _fugam_decodere — \x/\NNN
  UNPARKED (both char literals and string lengths); multi-char
  literals ('ab') now FALSUM (previously returned first char —
  impl-defined anyway); L'...'/L"..." = named-park diagnostic.
- Integer literals beyond s64 wrap in _folium_integer_legere
  (ULONG_MAX's 18446744073709551615UL types correctly via suffix;
  the VALUE wraps to -1 — harmless for typing, aestimator caveat).
- Typing dispatcher policy: B/C genera (binarium/vocatio/accessus/
  congeries...) DESCEND into children and return NIHIL silently —
  primaries inside operators get typed in A, the operators
  themselves in B/C. vocatio's functio locus deliberately skipped
  (C89 implicit-int callee rule = Chunk C).

## 2026-07-08 — M0b Chunk B ships (UAC + operatores + auspex)

- **AUSPEX VERDICT: 2,147 expressiones, 3,753 assertiones, 0
  dissentientes.** Every primitive pair × every operator, size AND
  signedness, clang-certified — the same expression text flows
  through OUR pipeline (parse → typare) and through clang
  (compile-time asserts: sizeof in array bound + the signedness
  trick `(expr)*0 - 1 > 0`, an integral constant expression). TU
  compiled as C99 deliberately: the long-long C99-rank choice
  (DECISUS 4) is itself what gets certified. Gaps recorded: double
  vs long double (identical on Darwin), pointer-expression
  signedness (not constant expressions — sizes only), ternary
  composite pointer TYPES (sizes equal — probatio fixtures carry
  those instead).
- Suite 239 asserts (was 206). Sweep: **1,086,949 typationes**
  (+186k = the operators), diagnostica 265 in 30 plagulis.
  **Delta vs Chunk A fully classified: ZERO operator-class false
  positives over a million typed expressions.** +19 = typus
  nominatus ignotus for POSIX types in CAST position — a new
  sighting path (conversio typing calls typus_ex_specie now), same
  systema_posix park. +1 = a REAL BUG (below).
- **INTENTIO amendment (named): conversio (cast) typing pulled
  into B** — the chunk map had assigned it to neither B nor C;
  auspex's cast-literal probes required it, and it belongs with
  conversions anyway (it IS the conversion operator). Typus =
  species sine qualibus; internum's conversus = the cast target.
- **THIRD real bug found by typing — uuid.c:44 `(insignatus i8)`**:
  expands to `unsigned i8`, illegal (i8 is already a typedef of
  unsigned char). Never caught because it sits in the #else (Linux)
  arm and Apple compiles the __APPLE__ arm. Silva does NOT define
  __APPLE__, takes the #else arm, and type-checked code that no
  compiler on this machine has ever compiled. Fixed: `(i8)`.
  NOTE for config-query milestone: silva's taken-arm evaluation
  models a platform-neutral config — here a feature (free checking
  of the arm Apple never sees), but multi-config semantics remain
  that milestone's problem.
- UAC engine: C99 integer conversion ranks; LP64 representability
  = strict-size-dominance (long swallows unsigned int; long long
  does NOT swallow unsigned long → unsigned long long). Pinned:
  ul+ll → ull, i+l → long w/ operand conversus, float ladder
  (fp+i → float per C89), shifts = promoted LEFT (non-UAC),
  ptr−ptr → long (systema ptrdiff_t), null-constant → pointer
  (incl. `(void*)0` form), composite void* with qual merging,
  compound assignment implied-op conversions, return conversion
  via sem->reditus_currens (save/restore around bodies).
- Operand-class diagnostics are deliberately narrow (wrong CLASS
  only — poison absorbs silently, deep compatibility = lint).
  The zero-false-positive sweep validates the narrowness.

## 2026-07-08 — M0b Chunk C ships (postfixa + exparcata + est_implicitum)

- **COVERAGE DEBUT: 99.61%** (1,497,967 / 1,503,793 expression
  nodes typed, measured POST-closure against the final tree —
  deliberately, so the 5,826-node gap IS the canonical-relative
  flip class that Chunk D's two-pass closes; percursus now prints
  per-file `[expr coopertura N/M]` + the summary %).
- Suite 275 asserts; typationes 1,610,983 (+524k); VERIFICATUM.
- Shipped: vocatio (reditus; prototyped arg conversions via
  _ad_finem_annotare; variadic-extra + unprototyped default
  promotions incl. float→double and decay; callee designator decay
  annotated; arity NOT diagnosed — enforcement layer's); subscriptio
  (incl. commutative 1[arr]); accessus (one genus, ./-> via
  tok_operator; member = bare-token chorda compare over membra;
  BASIS QUALS PROPAGATE to member type — const struct → const
  member, pinned; incomplete tag = poison + diagnostic); magnitudo
  pair typed as size_t (unsigned long, systema).
- **est_implicitum shipped (INTENTIO amendment via the
  enforcement-layer question)**: unknown DIRECT-identifier callees
  synthesize `extern int f()` (non-prototyped) registered in the
  CURRENT scope with est_implicitum=VERUM and declarans = THE CALL
  SITE (folium-identificator, not a declaratio) — the datum that
  would be unrecoverable post-hoc. Field mirrored into silva.h's
  SemanticaSymbolum (vanilla int) + hospes reads it. Pinned:
  implicit vs declared, call-site declarans, non-prototypata type.
- **Retroactive improvement #2: indecisa 355 → 305** — implicit
  callees flow into the oracle as non-types via augere, killing
  more declaration readings. The nested-chain park ledger shrinks
  again without touching the resolver.
- **magnitudo-expressionis EXPARCATUM**: aestimator computes
  sizeof(expr) through the typing engine (aestimator↔forma↔typatio
  three-way recursion); sizeof(arr) = 16 pinned (UNdecayed by
  construction of naturalis).
- **Congeries context typing (DECISUS 6)**: type flows DOWN from
  the declarator; direct correspondence typed (nested congeries
  recurse; struct members positional; union first member; scalar
  braces legal); element conversions annotated ('a'→char member
  pinned); chorda-into-char-array recognized as legal.
  **THE ELISION MEASUREMENT: ZERO instances in the whole corpus**
  — generated tables are fully braced, as predicted. The M1-parked
  full elision walk costs nothing today.
- **Noise class found + silenced precisely**: typing the callee
  position unlocked "typedef in expressione/vocatum" × 2,155 —
  ALL inside retained-AMBIGUUS canonicals (the nested-chain park
  files: arbor2_glr_tabula 1,916, delineare 34, scrutinium
  family...). Real code cannot contain typedef-as-expression (it
  wouldn't compile); inside a retained fork it's pure canonical
  noise owned by closure/park machinery. Fix: _intra_ambiguum
  (pater chain, fixed at commit) guards ONLY the two typedef
  diagnostics — poison still applied, coverage unaffected,
  "identificator ignotus" left ungated (it found three real bugs).
  Post-guard arithmetic closes exactly: 265 − 4 + 151 = 412.
- Diagnostics 412 in 32 plagulis, all classified: ~154 ignotus
  (POSIX macros/fixtures) + 105 typus nominatus (POSIX types) +
  151 accessus structurae incompletae (struct stat/sockaddr/
  termios... — the systema_posix park's third face: types,
  macros, AND tag layouts) + small tail.

## 2026-07-08 — M0b Chunk D ships (bis-analysis + publica) — M0b CLOSED

- **COOPERTURA 100.00% (1,503,915/1,503,915).** The two-pass
  pipeline (sem₁ feeds closure, annotations discarded →
  recanonicare → sem₂ authoritative) closed the 5,826-node
  canonical-relative gap to zero. Second analysis cost: invisible
  (113s sweep, unchanged). Diagnostics 412 → 399 — the C-RELATIO's
  "re-examine at D" tail (typedef-in-expression C1 artifacts)
  evaporated with the flips, exactly as predicted.
- Publica: three silva.h rows (typus/conversio_expressionis,
  typationes_numerus — vanilla const-correct; canonical-relative
  contract stated in the section comment) + hospes content asserts
  through the public surface. VERIFICATUM 28/28.
- Officina spec-v2 §XII.8 RESOLVED: §VI rewritten (trivalent,
  M0a/M0b both shipped w/ certified numbers), §XI M0 bar restated,
  §XII.8 struck through with M1 named next.
- **M0b milestone summary**: 4 chunks, one day; probatio 146 → 275
  asserts; 1.6M typationes; auspex 3,753/0; THREE real bugs found
  (latina FILE/FILUM reversal, uuid insignatus-i8, value-macro
  invisibility); TWO retroactive M0a improvements (indecisa 414 →
  305 — a quarter of the nested-chain ledger was latent bugs and
  missing knowledge, not resolver limitation); elision measured
  ZERO. Demissio's input contract FROZEN.

## 2026-07-08 — Chunk D ships (haruspex + index + publica)

- **HARUSPEX VERDICT: 177 TU, 4,801 assertiones, 0 dissentientes.**
  clang consents to every sizeof/alignment/offsetof/enum-value
  semantica computed across include/, lib/, silva/tessera/
  saltuarius fontes. Design: each TU #includes the ORIGINAL file
  (textual inclusion works for .c too!) + appended compile-time
  asserts; clang -fsyntax-only = the verdict; .c-internal static
  types verified in-TU. Alignment asserted via the classic
  { char c; T t; } offsetof trick (C89 has no alignof).
- Provenance partition holds: systema types skipped by transitive
  by-value dependency check (corpus fact: 0 types embed systema
  types by value — praetermissa_systemate 0 in the full run, 1
  only when haruspex accidentally swept systema itself, now
  excluded: systema is silva-parsed, never clang-compiled).
- 34 praetermissa = function/incomplete typedefs (legitimately
  formless). Enum CONSTANT VALUES asserted too — the aestimator is
  clang-verified, not just the layout.
- TU naming traps found live: binary-vs-directory name collision
  (build/haruspex -> exta/ — the entrails, naturally); quoted
  #include resolves TU-relative (-I repo root); TU files must end
  .c regardless of source extension.
- Publica: manifest + CADENDA (TypusC89 full-def owned by silva.h;
  SilvaSemantica opaque, SemanticaScopus fully internal) + silva.h
  M0a section (vanilla; i32=unsigned int EXACTLY or the amalgam TU
  sees conflicting declarations) + hospes semantica block: all 11
  new public functions CALLED with content asserts incl. the
  closure fixture through the public API. VERIFICATUM first try,
  hospes 28/28.

## 2026-07-09 — M1a Chunk A (officina export package)

- **Nexus symbolorum**: use-site→symbol parallel table, the exact
  SemanticaTypatio pattern (pointer-bytes key embedded in the entry,
  creare_chorda FNV). Recorded at the ONLY two resolution sites:
  FOLIUM_IDENTIFICATOR expression case + the vocatio callee path
  (which bypasses the identifier case and does its own invenire —
  implicit synthesized callees get bound there too, so
  symbolum_nodi(callee)->est_implicitum works). Public rows
  silva_c89_symbolum_nodi (canonical-aware, canonical-RELATIVE like
  typatio) + nexus_numerus.
- **chorda_decodere**: public escape-decoding of folium-chorda into
  a caller piscina (upper-bound alloc = source length; single pass;
  fragments concatenated; embedded NUL fine — chorda is binary).
  Reuses _fugam_decodere via same-TU placement. NO trailing NUL by
  design: acies.numerus = octeti+1 already carries it; demissio
  zero-fills the datum image from the type.
- **FINDING — the L park is PRE-PARSER for strings**: `int* w =
  L"ab";` does not parse (numerus_errorum 1). The defensive
  datum[0]=='L' checks in _chordae_litteralis_octeti/_folium_
  character_aestimare are unreachable for STRING literals today
  (kept — cheap armor if the lexer learns L later). Probatio uses
  \q invalid-escape as the reachable decodere-FALSUM path instead.
- constans_aestimare + responsa_vacare needed NO fontes changes —
  both existed with prototypes; the gap was amalgam silva.h rows
  only (audit items (b)+(d) were cheaper than the sim priced).
- Gates: suite 308/308 (+22), silva 29/29, amalgam VERIFICATUM
  hospes 28/28 (all 5 rows called with content asserts), percursus
  UNCHANGED baselines (0 errores; coverage 100.00%; 399 diagnostica
  in 31 plagulis; 305 indecisa) — nexus recording is invisible to
  every existing gate.

## 2026-07-10 — COMPLETIO ACIEI PER INITIATOREM (C89 3.5.7)

Pulled by officina M2c: the "magnitudo inaestimabilis" sistere
class (arbor2_glr/scribere/compound/utf8) + capsula's wrong-exit
("initiator staticus inaestimabilis" — capsula_assets.mensura =
sizeof of a completed array → 0 → aperire NIHIL) + flatura's
"forma elementi ignota" ALL traced to one unimplemented clause:
"at the end of its initializer list, the array no longer has
incomplete type." Semantica typed symbols from declarator alone;
congeries typing flowed types DOWN but never the count UP.

Fix at the single declaration chokepoint
(silva_c89_declarationem_tractare, both file- and block-scope
route through it): declared type = incomplete ACIES + initiator
present → construct COMPLETED acies (typi shared — new node via
silva_c89_typus_acies, never mutate). Count: congeries top-level
NODE elements (elision measured ZERO in corpus — fully braced,
count == array count); string literal → decoded octeti + 1
(chorda_decodere). extern/tentative without initiator stay
incomplete — correct per the norm. Typedef guarded (cannot have
initializers anyway).

Gates: suite 29/29; percursus 100.00% coverage, 0 errores,
indecisa 9 (unchanged); diagnostica 455→463, classified: +7
accessus-incompletae (typing progresses deeper into POSIX files),
+1 inside the stb_image vendored park; **auspex 3,753/0 — clang
certifies every completed sizeof**; amalgama VERIFICATUM 28/28.
Officina: fusor sistere 2,659→2,604 in 68→53 plagulis
(magnitudo 94→29 instr; initiator staticus GONE); cursor Wave-0
**47→52/73** (arbor2_glr 101M instructions PASSES, arbor2_scribere,
compound, utf8, capsula incl. gzip inflation, flatura).

Note for the future standards-audit layer: this construct is
conforming C89 (ancient element-count idiom); the C99 cousins a
lint pass must distinguish: flexible array members, VLAs,
designated initializers. The :norma pseudo + standard-tag pin
(quaestio QC) is the named home for that query.

## 2026-07-11 — examen chunk A: the self-referential corpus lesson

While proving the "diagnostics firing unchanged" gate (percursus
pre/post diff via `git stash push` of just the two edited files), the
counts refused to match: baseline 619/46 vs post 588/45, plus ~470
extra symbols/typations post-change. Cause: **the percursus corpus
includes your own diff** — the edited semantica.{c,h} are corpus
members (bigger file = more nodes), and the NEW untracked
probatio_silva_examen.c is swept too: under the STASHED (old) header
its EXAMEN_CODEX_* references are unknown identifiers → 31
"identificator ignotus" diagnostics that vanish under the new header.
Per-file diff (`grep "diagnostica" | sort` both runs, diff) showed
the entire delta was that one self-referential file — every
pre-existing corpus file fired identically. Method note for future
gate-proofs: always diff PER-FILE, never totals; and expect your own
new test files to diagnose under the stashed baseline.

## 2026-07-13 — anonymous-tag baptism + renderer totality (legatus shakedown find #1)

Hover on `legatus_currere` returned a bare name: one parameter of
type `constans LegatusConfiguratio*` — a TAGLESS struct typedef —
made `silva_c89_typum_scribere` return irreddibilis, killing the
whole signature. Three changes:

1. **Baptism** (`_typedef_baptizare`): a typedef donates its name to
   an anonymous struct/union/enum tag at registration time (clang's
   pattern; first typedef wins, named tags untouched, qualificatus
   wrappers pierced). Called from BOTH registration paths — the
   organic `declarationem_tractare` est_typedef branch AND the
   API-injection `silva_c89_typedef_registrare` (which, note, has
   ZERO organic callers — nexus proved the two paths never meet).
   Safety argument: tag identity is NOMINAL (by declarans, not by
   titulus — header contract), and grep shows titulus is read only
   by the renderer and officina_indicium. examen diagnostics never
   print it → VECTIS TENET confirmed no differential drift.
2. **Renderer arms**: ACIES was falling through to ordinarius
   (`T[n]` / `T[]` now); anonymous aggregates that baptism can't
   reach (no typedef at all) render `structura <anonyma>` instead
   of failing; ENUMERATUS now appends its tag when present.
   The renderer can no longer fail on any valid type — only on
   TYPUS_C89_ERROR or buffer exhaustion.
3. **Side-find**: silva/compile_probationes.sh had been BROKEN since
   legatus chunk C — its instrumenta/*.c glob swept the amalgam-world
   nexus_ordines.c into the fontes world (silva.h not found). Nobody
   noticed because the officina runner was the daily driver. Fixed
   with an explicit documented skip. Law reaffirmed: one source
   cannot speak both spellings; flat instrumenta/*.c is presumed
   fontes-world by the runner.

Free consequence: officina_indicium writes tag.titulus when present,
so typedef'd-anonymous structs now carry real names into vindex too.
Bars: semantica 332/332 (new PROBARE block: baptism, no-overwrite,
function signature, arrays, placeholder), hospes 31/31, officina
12/12 suites (indicium pins unmoved), examen_vectis TENET.

## 2026-07-14 — macro domesticum in capite alieno (codex 54)

Implemented from the phase-log INTENTIO (capture-then-implement,
third proof: zero design reversals). Three implementation finds the
hot context did NOT have:

1. **Fons vias are BASENAMES** ("sqlite3.h", never "vendor/sqlite3.h")
— praebere is basename-keyed in BOTH loaders (examen.c AND
praeparator.c), and percursus row attribution ("viae sine '/'
omissae" in fundere) DEPENDS on it — do not "fix". The INTENTIO's
via rule therefore runs on the INCLUSION GRAPH's written directive
paths (exp->inclusiones[].via, "../vendor/sqlite3.h" as typed), not
on fons vias. Alienity propagates transitively (included-by-alien =
alien) in a SINGLE forward pass — parent edges are appended before
child edges (_includendum_processare writes, then recurses).

2. **ISO macros needed excluding** — the INTENTIO's literal rule
("definition fons non-alien") would fire on NULL/EOF/... (systema
lexicon = non-alien) used anywhere in vendor text, i.e. on every stb
TU regardless of include order. New SilvaFons.est_lexicon (set at
the ONE site lexicon fontes are born, _contextum_applicare in
silva_parsare.c); lexicon + synthetic fontes never "domestic" —
vendor code uses standard macros by right.

3. **cum_latina worlds = NAMED LIMIT** — where latina is concatenated
into the systema lexicon text (sessio/colloquium/vindex via
praeparator cum_latina), latina macros are est_lexicon -> check
silent there. The carrying channels (examen.sh, legatus push, MCP
diagnostica, percursus) all true-include latina (legatus PINS
cum_latina=0, legatus.c:~4332) -> latina.h = real praebere'd fons ->
domestic -> check live. Path back if a cum_latina judge ever needs
it: name-test against silva_latina_datum's lexeme set.

Rule detail: only the OUTERMOST expansion of each origo chain is
judged (invocation whose radix is FONS = the name physically written
in the vendor file); macros inside domestic macro bodies are the
definer's business. Argument-substituted tokens self-exclude (their
corpus token sits at the use site = alien). Dedup per (macro name,
alien fons). Message built in sem->piscina (causa contract relaxed,
comments updated in both header spellings); position 1:1 of the
judged file (include directive line is not in the vista).

Corpus: ZERO findings (imago/scrinium order correctly — prediction
held). Exclusiones re-pin 39->40 was phase-A baseline drift
(scrinium.c + probatio_officina_legatus.c = POSIX-lexicon class;
genera_biblia.c HEALED by smart-quotes fix), not this check.
scrinium.c judge cost 0.23s user = baseline-identical (fast path
exits at the edge scan for vendor-free TUs).

## 2026-07-16 — conversio signi (gradus DOMESTICUM)

The i32-unsigned wall gets a judgment tier (desideratum 01KXPXBQG7:
three -Wsign-conversion compiler errors AFTER examen said ACCIPE in
the QB arc alone). Finds at build time:

- SEAT REFINEMENT: the desideratum sketched a post-pass over the
  typationes table; code contact found `_conversionem_annotare` is a
  17-line funnel ALL ~35 conversion-recording sites flow through,
  with {nodus, naturalis, finis} in hand, parsura_currens set
  (positio materializes), and walk-order determinism (a hash-table
  post-pass would emit in nondeterministic order). One additive call
  in the types-differ branch; zero typing surgery.
- ENUM CALIBRATION FIND: clang gives non-negative enums UNSIGNED
  compatible types — `unsigned u = e;` is SILENT under clang
  -Wsign-conversion while our enum-as-int model would fire. C89
  enum type is impl-defined, so v1 EXCLUDES enumeratus entirely
  (named limit in _primitivum_integrale's comment). Calibrate
  against the live oracle BEFORE pinning asserts — this would have
  been a corpus false-positive class discovered the slow way.
- SILENT PROBE: the constant-fits suppression calls
  silva_c89_constans_aestimare on candidate nodes; its
  magnitudo-typi path reaches formam_computare which CAN emit
  diagnostics (incomplete types etc.). Guard = snapshot
  xar_numerus(diagnostica) before the probe, xar_truncare after if
  it grew. Total-count assert in the probatio pins "no leaked
  probe noise" on the common path.
- Differential quality: the conversio_signi.domesticum fixture
  agrees with clang line-AND-COLUMN exactly (13:12/23:13/30:13/
  36:12) — the radix-token positio materialization is byte-precise
  on this class. Vectis ②b also pins count parity (pins == oracle
  warnings) per fixture.
- addere refactor: silva_c89_diagnosticum_addere_cum_socio body
  became interior _diagnosticum_addere_plenum(+causa_structa);
  structured causa (both types named via silva_c89_typum_scribere,
  piscina sprintf) rides the STANDARD positio/provisionale path —
  the MACRO_DOMESTICUM manual-positio pattern was not repeated.

### Addendum, same day — the named tail arrived on schedule

First corpus contact: 217 firings, every one a false positive by
construction (whole repo compiles under -Wsign-conversion -Werror).
The INTENTIO's "per-intervallum = corpus-contact-only" clause was
the right call — the tail was real and had exact shape:

- 145 = vendored stb_image.h. The naive fons-via check NEVER fired
  because fons viae are BASENAMES (praebere) — the exact trap the
  MACRO_DOMESTICUM comment documents. Fix: factored its per-fons
  alienity table into _alienitates_computare (shared), cached on
  sem per-parsura (alieni_parsura key), queried by radix
  fons_index. DOMESTICUM tiers judge domestic code only.
- ~53 = clang's IntRange analysis we lacked. Built
  _intervallum_expressionis {latitudo, non_negativum}: constants
  exact (silent probe), ternary = arm union, comparisons/logical =
  {1,nonneg}, bit/arithmetic operators by widths, fallback = TYPE
  range from the M0b typationes table (the table paid off — every
  subexpression already carries its type).
- CALIBRATION LAW (fired three times today): clang's suppressions
  are HEURISTIC, not mathematical — subtraction keeps nonneg when
  both operands nonneg (u8-u8, (1<<n)-1, prod-128 all silent) even
  though 5-10<0; compound-assign LHS conversions (s += u) are
  silent while RHS (u += s) fires; non-negative enums are typed
  unsigned. Every predicate decision MUST be pinned against the
  live oracle first — two of three guesses were wrong.
- One DELIBERATE test revision: probatio_silva_semantica's M0b UAC
  fixture contains a true sign conversion (ul + ll) — its
  zero-diagnostics pin became a one-DOMESTICUM-row pin (clang
  agrees the row is real).
- Stale-binary strike (bench lesson N+1): ran silva/build/examen
  directly after editing fontes — only examen.sh relinks it;
  first "alien guard doesn't work" was a stale binary.

## 2026-07-17 — TOLERA (gradus severi) built; corpus law strikes again

- Self-referential corpus law, FOURTH strike (fragor/invalidum/
  scriptum before): the TOLERA machinery's own doc comments
  ("TOLERA irrita...", "TOLERA linea eadem...") parsed as directives
  with unknown codices. Grammar fix: the codex word must be
  non-empty uppercase — prose about TOLERA continues in lowercase,
  directives don't. Pinned in the unit suite.
- The severa fire path inherits ALL parity suppressions (cast/
  comparison/compound/alien) by construction — it sits after them
  in the same judgment. TOLERA lookup = lazy per-parsura comment
  scan over token trivia (spatia_ante/post), same caching shape as
  the alienity table.
- Adjudication of the 17 measured sites found TWO REAL BUGS
  (delineare dead clamp, color rounding drift) and 5 legitimate
  TOLERA sites (guarded digit arithmetic, mask construction). The
  hit rate argument for strict tiers made itself.

## 2026-07-17 — CHORDA_NUDA (codex 59) + the causa-lifetime strike

Tier shipped in one arc (VOCATIO seat: callee name captured before
symbol resolution, sink mask checked per arg after the subtree is
typed — typation READ via _typationem_invenire, never re-typed,
else conversion annotations duplicate).

STRIKE for the book: _diagnosticum_addere_plenum STORES the
causa_structa POINTER — it does not copy. First version passed a
stack buffer; the fixture printed garbage bytes ("H..%") because the
frame died before materialization. The house pattern (from the VANA
site): sprintf into piscina_allocare'd storage, pass that. Rule:
structured causae live in sem->piscina, always.

Also worth remembering: the corpus survey (grep) said zero misuse
sites; the shipped checker found ELEVEN. Cause: `atoi((character*)
ref.datum)` — the cast's closing paren terminates a `[^)]*` grep
pattern before it reaches `datum`. Single-line regex cannot see
through casts; the parser can. Surveys size the work, the tree is
the truth.

## 2026-07-17 — TOLERA invisible through latina expansion (found by codex 64)

The first live TOLERA demand of the CASUS_LAPSUS tier (the intentional
+=/-= fall-through in _expressionem_typare's assignment switch) refused
to absorb. Bisection by twin specimens: identical shape in plain C
suppressed; the latina form did not — and no IRRITUM fired, so the
comment never entered the table at all. Mechanism: an own-line comment
attaches as spatia_ante of the FOLLOWING token; when that token is a
latina keyword (casus/si/redde...), the carrier is the macro INVOCATION
lexeme, which expansion replaces in the final stream — the comment
becomes unreachable to a collector that walks parsura->lexemata only.
Dead end tried first: walking parsura->strata[0] — strata records only
POST-expansion generations (silva_expandere: strata pushes each
mutated exitus; the raw source stream is never retained), so that walk
was provably a no-op. Correct fix: per final token, ALSO examine
silva_token_radix(tok) — the use-site origin chain ends at the
invocation lexeme, which still carries its trivia. Dedup by (linea,
fons, codex) because multi-token expansions share one root. End-of-line
TOLERA on the fired line always worked (rides the colon/identifier);
own-line now works too. This affected ALL TOLERA-able tiers in Latin
files since the TOLERA arc shipped — nobody noticed because all 17
existing sites happened to sit above identifier-led lines. Also note:
_tolera_legere is single-line-strict (multi-line TOLERA comments do
not parse) — discovered en route, kept as-is, format is documented as
single-line.

## 2026-07-17 — tag.declarans repoints to definition at completion

`_tag_tractare` in-situ completion now sets declarans = the
defining node (it previously survived from the FIRST sighting — a
forward reference in the typedef-opaque idiom owned it forever).
Audit before the change: declarans has exactly two consumer roles,
both diagnostic POSITIONING (_declarans_typi for form diagnostics,
CAMPI_PARCATI seat); nominal identity is the interned TypusC89
pointer — no cross-sighting declarans comparison exists. So the
repoint is strictly better: form diagnostics land on the body that
declares the members. Enum path untouched (definitions allocate
fresh, declarans already correct; C89 forbids incomplete enums).
First consumer: legatus typedef-opaque corpus cards (same day).
VECTIS TENET — no pinned diagnostic position moved.

## 2026-07-22 — Contractus: the first semantic annotation family (codices 77-79)

Same-day loop closure: the extensionem caller-init bug bit in the
morning (chunk A), the annotation grammar shipped through the day
(A-D), and by night the vocabulary that catches the bug class is
live. <contractus param="NOMEN" modus="accumulat"/> on the
PROTOTYPE in the header — capita praebita means every consumer TU
sees its callees' contracts in its own parse; no index, no
interprocedural plumbing. The contract lives where C puts
interface truth.

Codex 77 (violatus) shipped with REAL DATAFLOW, not the planned
syntactic v1: the datorum extractor already had callee+arg-index
in hand at the &x site (the parametrum_constans seam, s04f) — a
twin seam parametrum_accumulat emits FLUXUS_EVENTUM_LOCI_ACCUMULAT
instead of DEFINITIO_LOCI, and the codex-71 streaming walk judges
it against the running may-state BEFORE the bits are set (after
the call the variable IS defined — the callee writes). Definite-
uninitialized only, clang-71-grade precision, ~40 lines.

Codex 78 (stalus): accumulat declared but the body never READS
the pointee / param nonexistent / modus outside vocabulary —
provable contradictions only. Codex 79 (absens, the add-me
advisory): in-out scalar-pointer shape without contract — census
first contact found 147 sites in 64 files (all true in-out
params: cursors, in-place truncations, bitmap words), too chatty
for the per-edit push → DORMANT behind _contractus_absens_vigil
(the codex-73 pattern); census-only until an adoption push.

The pointee scanner (78/79) is deliberately conservative:
exclusum on &p, p forwarded bare, p->f, p reassigned — IGNOTUM
means silence, never a false fire. Notably the extensionem
DEFINITIONS themselves are exclusum (they forward the pointers
down the recursion) — correct conservatism, the contract is
checked at the leaves that read.

BUG DURING BUILD: the parametra lista carries comma TOKENS as
elements — raw position 2 for the second param of f(a, b) while
the seam asks for argument ordinal 1; _parametri_index now counts
parametrum NODES only. (Same trap the extractor's own arg walk
already handled — "lexemata virgularum in lista".)

RESURRECTION TEST: the morning's bug verbatim against the real
contracted header fires 77 twice at the exact columns of
&minimum / &maximum. An hour of pointer-decoding at breakfast is
an edit-time push by midnight. Dogfood: silva_nodus.h's two
extensionem prototypes carry the first real contracts; corpus
contact clean (all fixed callers pass).

Battery 1345/1345; suite 33/33; amalgamare VERIFICATUM (the
silva.h clamat gate caught the forgotten enum extension — again);
VECTIS TENET. Futures named: wrapper API (extensionem initians +
_accumulare internum), scribit/legit modi, wrapper-propagation
(bottom-up over vocantes), 79 wake + adoption push.

## 2026-07-22 — E2: TOLERA into the grammar, one shared walk

TOLERA migrated to `<tolera codex="X" (>causa` (line capture =
the causa; bare `<tolera codex="X"/>` = sine causa, irritum still
fires). The ~90-line byte parser `_tolera_legere` and the
dedicated trivia walk `_toleras_ex_lexemate` are DEAD — the table
is now fed by filtering collected annotations for root element
"tolera". Side win: semantica now has ONE shared annotation walk
(`_annotationes_pigre`, cached per parsura like the tolerae/
contractus tables) feeding three consumers: the 74-76 pass, the
TOLERA table, and the contract table — previously the collector
ran twice per parsura, now once.

Semantics preserved exactly (byte-parity gate on all 8
TOLERA-bearing files: 3 live sources + 5 severum fixtures, old
binary+old form vs new binary+new form — identical -machina
output). Table shape unchanged: (linea, fons, codex,
habet_causam, usus); a->linea = comment start line = what the
old walk keyed on, so the "firing line or preceding" absorb rule
never noticed the change. Unknown codex attr still lands in the
table as -1 → irritum names it. NEW behavior (an upgrade, not a
break): a typo'd tolera (e.g. `<tolera codx=...`or malformed
STML) now fires codex 74 — under the old parser a typo made the
comment silent prose and the severe diagnostic would just
reappear unexplained.

Line-capture content survived the hard cases: `(1<<n)-1`,
apostrophes, brackets, inner asterisks all parse (probed via the
codex-74 oracle before converting). The self-reference law
(comment ABOUT tolera vs tolera directive) is now structural:
prose mentions don't start with `<`, so the old
uppercase-title heuristic is gone with the parser.

## 2026-07-28 — fluxus intervalla (gradus 2): three composed defects

The interval fixpoint shipped with three interacting bugs, each
invisible until the others were fixed, all measured via the
specimen ritual (expectations written before the engine):

1. **margo.origo carries the STATEMENT, not the condition.** For
   `si (p >= 5)` the VERUS/FALSUS edges' origo = the si node. The
   true condition seat is the LAST granule of the SOURCE block
   (conditions are granules since fluxus chunk 0) — and that rule
   is also correct for && / || segment blocks, where the last
   granule is the evaluated operand itself. Refinement reads the
   source block now, not origo.
2. **Signed overflow must SATURATE, unsigned must wrap to type
   range.** `i++` at a widened top produced imum = INT_MIN via the
   full-type-range fallback, destroying the lower bound everywhere
   downstream. Signed arithmetic overflow is UB → clamping to the
   type extremes is sound; unsigned wrap is real → full range.
   Conversion at a DEF site (implementation-defined wrap) keeps
   the full-range fallback — only ARITHMETIC nodes saturate.
3. **Widening only at back-edge targets.** The per-block visit
   counter widened EVERY often-visited block, so the VERUS-refined
   [0,9] at a loop body got widened to [0,max] one join later.
   Retro edge test: dest index <= source index (blocks are created
   in program order; every cycle contains such an edge) — heads
   widen, bodies keep their refinements. Termination argument
   unchanged.

Also: declarator name tokens are NOT folium-identificator nodes
(only uses are) — test finders must count uses only. Crement
DEFINITIO events carry fons_valoris = NIHIL; the operator comes
from the leaf's pater (POSTCREMENTUM / UNARIUM ++ --).

Mixed-stream logs lied AGAIN during diagnosis (child stderr
unbuffered vs parent stdout buffered) — stderr markers + separate
capture files was the fix; third firing of that law this week.

## 2026-07-28 — membra ut pseudo-variabiles: the discriminating wipe rule

The INTENTIO's mini-sim said "whole-def wipes member rows, then the
member event refines" — wipe-then-set. Specimen XXI (s.m++) measured
the hole: the whole-def that PRECEDES every member write (pin s19)
wiped the member's own pre-state, so the crement read [0,max] instead
of [3,3]. The fix is semantic, not mechanical: a whole-def whose event
node's PATER is an ACCESSUS is a *member write* — it touches exactly
one member, so sibling rows must survive (more precise AND sound) and
the written member's row must survive for crements (the following
MEMBRUM_DEFINITIO handles it). A whole-def from a real whole
assignment (pater = ASSIGNATIO/declarator) wipes all members — v1
c = d rule. UNIONS always wipe regardless: any member write rewrites
the bits of every sibling; that unconditional wipe is the entire
soundness argument that let us keep unions tracked (excluding them
would have cost a facta field + an every-constructor sweep — the
documented caller-init trap).

Also: bitfield members are never precise (est_campus → OMNIA at
_membri_typus) because `b.bits = 200` stores 200 mod 2^width — a
[200,200] def claim would be flatly false. Declared-type range is a
sound read floor; precision is not available without width modeling.

Static-name collision note: `_chordae_pares` already existed in
silva_token.c; the amalgamator's duplicate-definition gate caught the
new one in fluxus_datorum.c at first regen (now _membri_tituli_pares).
Static does not mean private once TUs merge.

## 2026-07-29 — flow brand tracking: ambient-field pattern (arcus fluxus)

The flow consultation threads NO parameters: `sem->stirpes_datorum`
+ `sem->stirpes_ambitus` are set ONLY around `_sedem_fluxus_iudicare`
calls inside the replay and NIHIL everywhere else, so
`_signatum_expressionis` and both probare functions serve typing
(blind) and replay (flow-aware) with identical signatures. The
blind-dedup branch inside the probare functions does a save/NIHIL/
restore of `stirpes_ambitus` to re-run the walk without flow —
stateful but contained to two places; emission happens only when
the blind judgment was silent, so typing-time diagnostics can never
double-fire. Trap avoided: semantica.h must NOT re-typedef
FluxusDatorum (C89 duplicate typedef) — the struct field uses the
raw tag `constans structura FluxusDatorum*` and the fluxus header
stays deliberately un-included. Known coarseness (named in
phase-log): the site re-walk uses one snapshot per triggering USUS
event; an embedded assignment between two flow-branded leaves of
the same expression could see off-by-one-event sibling state.

## 2026-09-25 — code 91 EXTENSIO_COMPILATORIS (silva-migratio T17b; lapide bugs/010)

Fran's decree: silva accepts `__attribute__` (T17a: built-in empty
macro), examen names its use in house code as a VIOLATIO, suppressible
by a declared `<tolera codex="EXTENSIO_COMPILATORIS" (>causa>`.

- NOT a parity code: clang -pedantic-errors accepts `__attribute__`, so
  this is a house violation (hence tolerable, unlike 89/90), and it can
  NOT live in examen_vectis's ② corpus (oracle-agreement) — gate ⑥ is
  examen-only, like ④/⑤.
- `_extensiones_examinare` walks three homes, because the expander
  erases the attribute and the expanded stream never carries it:
  extent laminae (code), consumed directive lines (`#define X
  __attribute__(…)` — an invocation inside a macro body leaves no
  extent), untaken branches (`#ifdef __GNUC__`: silva doesn't define
  it, so the classic portability branch is raw). `#if 0` skipped.
  Dedup by (line, column).
- Tolera matching was ALWAYS by line — the node only supplied a
  position. Split into `_tolera_absorbere_sedem(fons, linea, codex)`
  + the node wrapper; node-less findings use the former. (My T15b note
  "examen does not read annotations" was wrong; plan B corrected.)
- The pass runs BEFORE `_toleras_irritas_examinare`, so absorption
  marks the tolera used. Plant 1 showed the coupling: rule off → the
  four tolerae in the fixture become four IRRITUM rows.
- Message names the attribute (`__format__` → `format`); the layout /
  flow ones (packed, aligned, vector_size, mode, transparent_union,
  cleanup, noreturn, constructor, destructor, section, weak, alias,
  overloadable) add that silva erases them and its model is blind.
- A first plant (call removed) did not compile: -Werror on the unused
  static — the gate died before its section. Compiling plant: the
  matched name changed.
- The hand-written amalgam silva.h carries its own ExamenCodex enum
  (like 89/90): 91 added there, or the amalgam's excludenda harvest
  fails ('undeclared identifier').

## 2026-10-10 - mores credo (codes 92-95, credo II T7)

House rules for credo v2 section suites live here (Fran: libraries are an
ecosystem; workflow-specific patterns are an intended application). Only
files with a `CredoSectio` table with an initializer are judged; old-style
suites are silent. Pass `_mores_credo_examinare` runs post-walk, BEFORE
the TOLERA-irrita pass (so suppressions register as used).

How it gets its facts (reuse, not new parsing):
- table rows: declarations whose specifiers name `CredoSectio`, outer
  congeries -> rows -> fields 1..3 = probare/parare/purgare identifiers;
- per function (from `sem->fluxus_functionum`): call edges (callee symbol
  via nexus), VALUE references (FOLIUM_IDENTIFICATOR of a FUNCTIO not in
  callee position - `sutura.f = _fictum`), assertion calls
  (`_credo_notare*`, `_credo_necesse`, `credo_processus_iudicare`),
  hand-printed `--- ` titles (printf + decoded literal), c->suita uses;
- writes: `silva_c89_fluxus_datorum_aedificare` run a SECOND time with a
  credo policy (`_credo_symbolum_ligamen`: localis_automata := variable
  that persists - file scope or static, non-const at every array level,
  not from the system). All write forms come for free: ++, +=, member,
  &x / array decay to a non-const parameter (the T6 `sprintf(_ultima)`).
  Initializer events of a static's own declaration (DECLARATOR_INITIATUS
  node) are skipped: loaded once, not a per-section write.

Rule 92 per section: BODY = closure from probare over calls AND value
edges, plus everything parare/purgare install as values; RESET = closure
from parare/purgare over CALLS ONLY. Flag body-written persistent vars not
written by RESET. The value edge was not in v1: plant R1 (delete one T6
reset in probatio_fabrica_gradus) stayed GREEN because the counter is
incremented in a fake that parare installs into a sutura and fabrica's
library calls during probare - no call edge exists. Installing a fake is
not running it, hence "resets via calls only". Unit case added.

94: the access `x->suita` flagged when assigned, explicitly cast to a
pointer-to-non-const, or carrying an implicit conversion (init /
assignment / argument) to one. Cast operands ALSO carry the implicit
conversion, so the cast branch records the inner access and the access
branch skips recorded nodes (one violation = one diagnostic).

Gate coverage: unit cases in probatio_silva_examen (fire + silence each),
examen_vectis section VII (REICE at exact sites, clang ACCEPTS = rule
above the compiler, tolera, old suite silent, TOLERA_IRRITUM). Fixtures
there must INLINE their prelude: examen resolves only repository headers
(a local "praeludium.h" gave code 4 and hid 94). Plants: J1-J4 on the
judge, R1/R2 on real suites via examen-corpus - all red then green.

Limits (parked …JSV0E9): writes/resets in OTHER translation units are
invisible (fake world in fabrica_mundus_fictus.c - suites reset by direct
assignment for now; a `<reponit>` contract on a shared reset helper is the
fix); state set by parare that purgare never restores is not judged;
"fully assigned before any read" is not excused.

Adding an examen code (re-learned 2026-10-10, already in 85bce977's
message): `silva/amalgama/silva.h` is HAND-WRITTEN vanilla C89 and carries
its own copy of `ExamenCodex`. Add the code there too, THEN
`./tools/amalgama_excludenda_generare.sh silva` and `./silva/amalgamare.sh`.
Without the silva.h edit the excludenda harvest compiles the new .c against
the old enum ("use of undeclared identifier EXAMEN_CODEX_..." plus the
_assertum_codicum negative-size assert) and amalgamare refuses at porta 0.
Commissio's fabrica precheck names both steps but not the hand edit.

## 2026-10-14 - codex 96 CANALIS_PRAETERITUS (spec canalis-lectionum T1)

Why: fabrica keys test members by what they READ, and the read ledger
(include/lectiones.h) only sees calls that go through filum /
via_existit / iter_directoria. A test doing raw `fopen` on a fixture
kept a stale pass after the fixture changed (html oracle, ledger
...QT3PR64). 96 flags raw file-IO calls outside the channel.

Design points that are not obvious from the code:
- The name table is DATA, not code: `<gradus titulus="fopen"
  genus="canalis" pro="..."/>` rows in comments of systema_c89.h /
  systema_posix.h, collected by the same `_portabilitas_trivium` that
  feeds 86/87 (new field `GradusPortabilitatis.canalis`). The 86/87
  loop skips canalis rows (else every fopen would also be "obsoletum").
- `_canalem_examinare` is its OWN walk over the final token stream:
  it matches the EXPANDED token's text and reports at its radix in the
  main source. The 85-87 walk matches the radix (source) token and
  skips repeated radices, so it would miss `#define LEGERE(v) fopen(v,..)`.
  Planted: matching the radix instead loses the macro site (red).
- Calls only: identifier followed by `(`. `struct stat st;` and `stat`
  as a function pointer stay silent. A separate "not after `struct`"
  exclusion was written first and removed: `(` already covers it, so a
  plant on it would have stayed green (dead code).
- It runs BEFORE `_toleras_irritas_examinare` (next to credo 92-95):
  `<tolera codex="CANALIS_PRAETERITUS">` is absorbed per site through
  `_tolera_absorbere_sedem` like 91; after the irritas pass every
  tolerated 96 would be judged unused.
- Debt (ratchet, Fran option a): `silva_c89_semantica_debita_applicare`
  is PURE (text in). Callers that form verdicts read
  SILVA_VIA_DEBITORUM_CANALIS and apply it: examen.c (commit + edit
  hook), percursus.c (corpus gate), officina/instrumenta/legatus.c
  (legati). Listed file -> 96 demoted to DOMESTICUM; listed file with
  no 96 left -> REICE "linea delenda" (so a migration deletes its line
  in the same commit). The amalgam's hand header (silva/amalgama/
  silva.h) carries the enum, the prototype and the path define.

## 2026-10-21 - code 85 ignores implementation-reserved names (sonus S3, sexta)

With the new `postulata_atomica.h` lexicon section (systema_posix.worklog
same date), a file using `__atomic_load_n` got a false DOMESTICUM 85
("postulata platformae desunt: symbola POSIX ... __ATOMIC_RELEASE"):
everything defined after the POSIX limit counts as POSIX. New helper
`_nomen_reservatum` - a name starting `__` is reserved for the
implementation (C89 7.1.3); glibc never hides such names behind
feature macros, so neither registration site (symbols in
`_symbolum_...`, macros from lexicon definitions) puts them in
`posix_nomina`.

Tests (probatio_silva_portabilitas X, XI): reserved symbol + macro ->
no 85; mixed with an ordinary POSIX name -> 85 names only the ordinary
one. The macro site is only reached on examen's real path (lexicon via
`silva_contextus_lexicon_addere` AND the system parse via
`..._analysare_cum_systemate`): the first macro plant SURVIVED against a
test that used only the system parse (macros are expanded before the
semantic token scan) - XI was rebuilt on the real path, calibrated
(ordinary macro after the limit fires), and the plant went red.

## 2026-10-24 — code 97 SCRIPTURA_PRAETERITA (fabrica-8 T1.2)

Raw writes outside filum: `remove rename` (systema_c89.h), `unlink rmdir mkdir chmod symlink
utime` (systema_posix.h) as `<gradus genus="scriptura" pro="...">` rows, plus fopen/freopen whose
SECOND argument is a string literal starting with 'w'/'a' or containing '+' (`_modus_scribens`; a
non-literal mode stays silent here - 96 still names the call). Same walk as 96: code 96's scan
became `_canalem_examinare(sem, parsura, codex)`, called once per code with its own seen-sites
list, so `fopen(p, "w")` carries both 96 and 97. scriptura rows are silent in the 86/87
portability pass, like canalis rows. Severity DOMESTICUM while the sweep runs (decision: no debt
list - every occurrence is fixed, then the severity flips to VIOLATIO; only filum/lectiones keep
per-site <tolera>). Gradus rows wrap across comment lines; attribute values must stay on one line
(`_gradus_attributum` reads to the closing quote).
Tests: examen_vectis 'scriptura cruda (97)' - sites wb, a+, macro, unlink, rename; rb, function
pointer, tolerated mkdir silent; 86/87 silent. Plants (w not recognized, scriptura not parsed,
86/87 not silenced) red. Amalgam: enum hand-added to silva/amalgama/silva.h, regenerated.

## 2026-10-26 - tolera covers the line after its comment ends

`_tolera_absorbere_sedem` matched the comment's START line or the line
after it. A multi-line comment holding two `<tolera>` elements (one per
code: 96 + 97 on the same write-mode fopen in filum/credo) therefore
covered nothing - both elements carry the comment's start line, two
lines above the call ("TOLERA irritum" twice, tried on filum.c:771).
`ExamenTolera.linea_finis` = start + newlines in `a->crudum`; the line
right after it also matches. A blank line in between still does not
(test). Each element is still judged on its own: an unused second code
stays IRRITUM. Plant (match clause -> FALSUM) red at the new cases.

## 2026-11-04 — derived types interned by a flat table, not a linear scan (budget silvae, DOD audit #2b)

The 2026-07-08 plan said "if percursus -semantica shows cost, switch to a hashed key".

**The cost.** The DOD audit measured it:
- 12.3 M interning calls, 2.25 G scan steps, 14% of the run.
- Every miss walked the whole Xar: 61% of function-type requests are misses.
- Each step was an out-of-line `xar_obtinere` plus a deref of a scattered TypusC89.

**The table.**
- `SilvaSemantica.derivata` / `derivata_signa`: open addressing, power-of-two capacity, linear probing, load <= 1/2. MXXIV slots to start (an average TU has 361 derived types).
- `signa` is a dense i32 series holding signature | 1 (0 = empty slot). Probing reads only that series; `derivata[k]` is dereferenced only when the signature matches.
- Growth carries the stored signatures over, with no rehashing. The probe index is `signum >> 1`, because bit 0 is the occupancy mark.

**The signature.**
- Every field `_derivata_paria` compares feeds the signature, so paria-equal implies signature-equal.
- Mixing: golden-ratio multiply per word, pointers split into two words, fmix32 at the end so the low (index) bits see the high ones.

**Dropped from the audit's plan.** It proposed edge pointers on TypusC89 (`monstrator_ad`, `qualificatus_ad[3]`) plus a table for functions only. That would change the public struct, and any struct copy (`*novum = *exemplar`) would carry stale edges. One table covers all four kinds. If a profile ever shows interning again, pointer edges are the next step.

**Measured.**
- percursus -semantica: 609.93 -> 497.04 G instructions (-18.5%), cycles 206 -> 168 G.
- Old and new binaries over the SAME tree (the corpus includes these very files): 608.76 -> 496.67 G.
- The reports are identical (symbols, typed expressions, diagnostics per file) except preparation memory, +1.2 MB across 126: the 12 KB starting table instead of a Xar.
- More than the audit's ~90 G estimate: each scan step was also a cache miss.

**Testing seam: `derivata_larva`.**
- With a discriminating signature, two different types almost never reach `_derivata_paria`. It became a tiebreaker on 32-bit collisions (~0.1 per whole-repo run, my estimate).
- So plants dropping the parameter or qualifier comparison stayed GREEN: a comparator bug invisible to tests, which would surface once a month as a wrong type identity.
- `derivata_larva` (all ones from `creare`) masks the signature. The test sets it to 0: every type collides into one probe cluster, and paria alone tells them apart.
- `_internamentum_tabulae_probare` runs twice: a normal table with MMM of each kind (growth), and a fully colliding one with CCC.

**Plants, 9/9 red:**
- parameters, qualifiers, return type, parameter count, variadic, prototyped, or array count not compared;
- growth without carrying entries over;
- placement index without `>> 1`.

**Not done.** `_parametra_tractare` still allocates the parameter series before interning knows whether it's a hit. It's memory, not time; leave it.

## 2026-11-04 — analysare_clausa: closure in one place, second analysis only on a flip

Narrative and decision: silva/phase-log.md 2026-11-04 (M0b DECISUS 2 AMENDED).

**Code notes.**
- **Fingerprints (`_signa_analysis`) carry only what is stable across two analyses of one tree:**
  - tree node pointers (the same tree);
  - names and rendered types (`silva_c89_typum_scribere`; TypusC89 objects are per-analysis, so their pointers can't be compared);
  - tag declaring nodes;
  - diagnostic fields, including `causa` text and `via`.
- They reuse the `_signum_*` mixers from the interning table.
- Three channels give three words, so a difference names its channel (`SILVA_DISCREPANTIA_*`).
- **Arena shift.** PROBANS allocates a pad of 16..4096 bytes before sem₂, on top of the natural shift (sem₂ is allocated after sem₁). Address-dependent order would show up as a difference.
- **No printing in the library** (examen 96/97). The result struct reports; the tool prints `[bis discrepat] <via> (nodi n, symbola n, diagnostica n)`.
- **Oracle plant skipped on purpose.** The analysis can't reach the oracle at all: neither SilvaParsura nor SilvaCommissio carries one. The only route would be a global, which the hidden-static plants cover.
- **Plant P3 (a static adding a diagnostic on even calls)** was caught in the suite by an OLDER test (expected zero diagnostics) before the new PROBANS assertion. Applied by hand to the corpus run, it flagged all 374 sampled files in the diagnostic channel. Lesson: when a plant goes red, check WHICH assertion caught it.
- **Cost of the full verification run** (`-bis-probare 1`): 559.7 G against 390.7 normal. The gate's 1/8 sample costs ~+5%.

**Trap: new PUBLIC types.** A type that silva.h also declares has to go in `CADENDA_TYPEDEF` in `silva/instrumenta/principalia/amalgamator.c`, so its internal typedef is dropped from the amalgam.
- Otherwise the excludenda harvest fails with "typedef redefinition with different types": anonymous structs and enums are distinct types even when identical.
- The generator reports that as "compilatio fracta sine signis", which points nowhere near the cause.
- Macros shared with silva.h must be token-identical, so use digits, not Roman numerals (as `REPOSITIO_*` already does).

## 2026-11-04 — analysare_clausa: consumers migrated (bis step 3)

- **Converted:**
  - examen.c, silva_iudicium.c, renominare.c, nexus_percursus.c;
  - officina: cursor.c, fusor.c, interpretare.c, praeparator.c, probatio_officina_vindex.c;
  - probatio_silva_exemplaria_{inutilia,obsoleta}.c.

  Each one is now a single call with `SILVA_CLAUSURA_ORDINARIA`. `fructus` is NIHIL except in nexus_percursus, which keeps its `plagulae_sem2` count via `fructus.secunda`.
- **Left manual, on purpose:**
  - `silva_c89_politicam_imponere` (silva_c89_oraculum.c) uses `_politica_expressionis`, not the semantic closure.
  - The tests in probatio_silva_c89 / _scribere / _semantica / _commissio test recanonicare itself, before and after a flip. Folding them into the shared function would hide exactly what they test.
- **How to find the call sites:** grep `recanonicare *(` over the worktree. legati indexes the MAIN checkout, so `vocantes` returned 0 here. Not a bug in legati, just the wrong tree for worktree work.
- **Formatter needed two passes on two files** (ictus on desideratum 01M39WWS):
  - In interpretare.c, an untouched declaration block flipped to double spacing, and `-vitia` then flagged it. A second `-scribere` restored the HEAD layout.
  - fusor.c went the other way and converged in one pass.
  - Habit: after `-scribere`, compare the `-vitia` counts against HEAD copies per file.
- **Measured** (old examen binary from before the edit against new, 596 files, `-machina`): output and exit codes identical on every file; instructions -6.3% in total.
  - Instruction counts under `xargs -P 6` showed false regressions of up to +9%. Serial re-runs showed random +170 M spikes on BOTH binaries (kernel, page cache), and a steady state lower for the new binary on every suspect file.
  - Re-measure suspects serially before believing them.

## 2026-11-04 — token sweeps, step 1 (professiones, canal, standarda)

Per-pass instruction counts from a probe build (proc_pid_rusage around each post-walk pass, `percursus -semantica`, the whole tree) put the post-walk sweeps at ~40 G of 108.4 G of semantics. Step 1 takes the local wins only. Results are the same by construction.

- **`_in_chorda_quaerere`: memchr for the needle's first byte, then memcmp on the rest.** It used to call strncmp at every byte position; strncmp plus two PLT stubs were 77% of `_professiones_colligere`. It's equivalent because the needle has no NUL in its first n bytes, so `strncmp == 0` iff `memcmp == 0`. The bound is the last start position, `datum + mensura - n`, inclusive, which matters for a tag at the very end of a `//` comment: test XII c, plant C.
- **`_canalem_examinare`: one sweep for 96 and 97.**
  - The cheap filters (identifier, radix in the main file, '(' next) now run BEFORE `tabula_dispersa_invenire`, which used to be hashed for every identifier in every included header (56% of the pass).
  - 96 is emitted inline. 97 hits are collected (t0, t, gp) and emitted after the loop, each code with its own `visa`, so the order of diagnostics and tolera absorptions is exactly the old two-sweep order.
  - `_tolera_absorbere_sedem` matches the codex exactly, so the two codes never touch each other's tolerae anyway.
  - The old `i + I < m` guard before `_modus_scribens` is subsumed by the '(' test.
- **standarda:** the `fons_index` test now comes before `silva_token_standard`. This barely moved (8.01 -> 7.95 G). The cost is the per-token trivia walk itself (out-of-line `silva_token_ante/post/*_numerus`, `silva_token_radix`), not the standard lookup. That is step 2 (one shared trivia table) or inline accessors.
- **Measured** (probe, quinta at 31b086c0 plus this change):
  - semantics 108.42 -> 95.65 G (-11.8%);
  - `percursus -semantica` 389.1 -> 376.0 G (-3.4%);
  - professiones 16.25 -> 6.63 G, canal 4.06 -> 1.53 G, portabilitas_colligere 1.34 -> 0.75 G (it uses the same search helper).
  - examen over 596 files: -1.2% (examen's mix is different; the sweeps are a smaller share there).
- **Verified:**
  - examen old/new over 596 files: output, stderr and exit code identical.
  - Old probe binary against new on today's tree: percursus report identical apart from the `tempus` line. Against the s10 report, symbols and typings rose slightly only because this file grew.
- **Coverage gaps found and closed:** before this, no test had a comment with two tags (a priority swap would survive) and no test had a tag at a comment's end (an off-by-one in the search would survive). Dropping the sutura tag also survived, since sutura and no-profession both pass. Added portabilitas XII: vernaculum+sutura -> 0, vernaculum+portabile -> 0, `// <vernaculum/>` -> 1, `// <<vernaculum/>` -> 1.
- **Weak plant, caught.** The first boundary plant (`p <= ultima` -> `p < ultima`) stayed GREEN even with `// <vernaculum/>`, because the memchr window (`ultima - p + 1`) still reaches the last position. The loop bound only matters right after a false '<' match one byte before it. Case d (`<<`) hits exactly that, and both plants (loop bound, window minus one) are now red. Plants A (tag dropped), B (vernaculum before sutura), D (97 hits dropped -> forma), E (canal fons inverted -> forma) and F (standarda fons inverted -> examen) were all red.
- The corpus contains no 88 or 97 diagnostics (97 sites all carry tolerae), so the corpus diff can't see those codes. The suites (portabilitas, forma's fixa_custodiae 97 = II) are what guard them.

## 2026-11-04 — token sweeps, step 2 (one shared comment table)

After step 1, the sample showed professiones, standarda and the collector's lexemata sweep spending their time on one identical motion: load every token of the TU (headers included), call the out-of-line `silva_token_{ante,post}{,_numerus}`, look at every trivium. Three full sweeps produced three filtered views of the same data.

- **`_commenta_pigra(sem, parsura)`** is ONE lazy sweep per parsura, cached on SilvaSemantica (`commenta_parsura` plus four Xars, zeroed by `memset` in `creare`). It fills:
  - `commenta_fluxus` and `commenta_directivae`: SilvaCommentum = {trivium, proprium}, in the collector's own visit order (own trivia first, then the radix's if it is a different token);
  - `commenta_finis`: lexema_finis, own trivia only;
  - `sedes_alienae`: {sedes, linea}, standarda's emission order. Radices of the fluxus are deduplicated only when consecutive, then the finis radix (unless it equals the last fluxus radix), then each directive token's radix with no dedup, tagged with its line index.
- **Consumers:**
  - `_annotationes_pigre` calls the new `silva_annotationes_ex_commentis` (silva_annotationes.c): it reads fluxus and directives from the lists, walks extenta and rami directly as before (now `_extra_fluxum`, shared with the old path), then reads the cauda list. `silva_annotationes_colligere` is unchanged for identitates and hospes and shares `_ex_trivio` and `_extra_fluxum`.
  - `_professiones_colligere` reads the `proprium` entries of fluxus, then finis, then directives. That is its old order, which matters because the first professio per fons wins.
  - `_standarda_examinare` emits the `linea < 0` sites, then for each directive line emits its sites followed by `_standarda_variadica` (the old `_standarda_directivae` minus its radix loop). Same interleaving as before.
  - `_standarda_lexematis` and `_professionum_trivia_omnia` are gone.
- **Order was the whole design problem.** Each consumer had its own order (professiones: lexemata, finis, directives; collector: lexemata, directives, extenta/rami, finis; standarda: radix chain, finis, directives with the variadic check per line). Separate lists per origin, each in source order, let every consumer keep its own order without a global sort.
- **Measured** (probe, percursus -semantica): semantics 95.65 -> 82.14 G (-14.1%); run 376.0 -> 362.9 G (-3.5%); standarda 7.95 -> 0.60, professiones 6.63 -> 0.37, collector bucket 15.54 -> 15.62 (it now includes building the table). Peak memory +0.2 MB in praeparationes.
- **Verified:**
  - examen old/new over 596 files identical;
  - old probe binary against new on the same tree: report identical apart from `tempus`;
  - new semantica test "Commenta fluxus: collector idem" compares the old collector against the table path, annotation by annotation (fons, offset, modus, unitas, parsata), on a fixture with every kind of site: plain, radix-only, directive line, `#if 0`, untaken `#ifdef`, cauda;
  - new examen 89 cases: a `//` on a directive line, and `//` before a multi-token macro (once).
- **Fixture surprise:** a comment inside `#if 0` IS collected, because it is ante-trivia of `#endif` and the collector reads `regio->directiva_finis`. Only the untaken branch's raw laminae are skipped. 6 annotations, not 5.
- **Formatter counting trap:** don't swap HEAD copies of silva/fontes headers into the tree to count `-vitia`. `formator.sh` rebuilds itself from those very sources, and the build fails. Copy `silva/build/formator` aside first and run the binary directly.
- **Plants, first batch: 5/8 red. Three survivors, all fixture problems, not code:**
  - P1 (radix comments dropped) and P6 (consecutive-radix dedup off) stayed green because a comment on the SAME LINE as the previous token is that token's POST trivia. `return /* x */ M(v)` hangs x on `return`, not on the radix M. A scratch tracer (scratchpad s12/vestigium: which route, L/R/F/D/DR, reaches each comment) showed it. With the comment on its own line before the invocation, the radix is the only route (7-9 expansion tokens share it), and both plants are red. P1 failed on ORDER, not count: the radix comment also arrives later through the invocation lamina (extenta), so the order-by-order comparison is what catches it.
  - P3 (cauda list skipped) stays green, correctly. In a parse, EOF is always the last lexema, so the cauda route duplicates the fluxus. A parsura read back from STML (`silva_arbor_legere_parsuram`) has `lexemata == NIHIL`, and both collectors return before reaching the cauda. The branch is defensive, in the old collector as much as the new. The test keeps a round-trip case (both paths agree on 0).
- Final tally: P1, P2 (directives skipped), P4 (fluxus/directive order swapped), P5 (professiones skip directives), P6, P7 (standarda directive sites dropped), P8 (finis dedup removed) red; P3 unreachable by construction.

## 2026-11-05 — `_declaratorem_fn_invenire` descends canonically

The shared-subtree investigation (silva_annotationes.worklog.md, ledger 01M6MXQK) found GLR `ambiguus` wrappers kept in final trees (2,577 corpus-wide). This function searched a node's children in plain list order, so inside a wrapper it could enter the NON-canonical reading first. Corpus-wide no ambiguity lies ahead of a function declarator, so it never happened, but only by observation. Now it calls `_canonicum(nodus)` first, like the main walk. No test can reach the case (the grammar's fork shapes, `sizeof`/cast/decl-vs-expr, don't sit ahead of a declarator); the proof is no change: examen over 596 files identical, suites green.

## 2026-11-05 — main walk, item 1: bounds once per fixed-point, variable maps

Main-walk profile (probe with self/inclusive buckets; ledger 01M6N2XY): intervals 18.0 G, data flow 11.2 G of a ~64 G user walk. Item 1 takes the exact pieces only.
- **Bounds.** `_intervallum_variabilis_summum` (type bounds via `_fines_typi`/`_membri_typus`) was recomputed for every variable on every "unknown definition" event, for every member on a whole-object write, and per variable at widening. It is a pure function of the variable while the fixed-point runs, because no declarations are processed inside a function body. `_intervalla_computare` now fills `sem->fines` once (all n_var) just before its loop and clears `sem->fines_datorum` after; `_summum_variabilis(sem, datorum, v)` reads the table only for that datorum.
  - **Why the window is narrow:** `_intervalla_candidata_relicta_emittere` replays intervals AFTER the whole walk, when tag and type tables may have grown, so replays compute directly as before.
  - **Test consequence:** interval tests query through the replay, so the cache is visible only through fixed-point state (block-entry intervals after widening). LVI-e (unsigned loop counter after twenty int locals) is the case that catches a wrong-index cache; the first version of the test (int counter) let it through, because the wrong variable had identical bounds.
- **Variable maps** live on `FluxusDatorum` (`index_variabilium`, `index_membrorum`; see fluxus_datorum.c). The interval lookups delegate: `_intervalla_variabilis_index` uses `silva_c89_fluxus_datorum_variabilis` (same predicate). `_intervalla_membri_index` delegates only for a non-empty title, because `_chordae_pares_contractus` never matches a NIHIL title while data flow's `_membri_tituli_pares` matches len 0 with len 0; the empty/NIHIL case keeps the old linear loop.
- **Measured** (probe): intervals 18.02 -> 15.88 G, data flow 11.22 -> 10.92 G, run 362.7 -> 360.0 G (-0.75%). Small, as the counts predicted (88 M scan steps ~ 2 G). The big cost is the dense fixed-point itself (item 2).
- **Verified:** examen over 596 files identical, percursus report identical (old binary, same tree), intervalla LVI a-e (twenty locals ahead of the variable under test, so map and cache are live). Plants: map lookup misses -> red; key without member title -> red (LVI-c has two members written in the order a collision would expose); cache returns another variable's bounds -> red (LVI-e).

## 2026-11-05 — main walk, item 2: interval rows only for trackable variables

The interval fixed-point kept one interval per (block, variable) and copied and joined ALL n_var on every block visit and every edge: 335 M element operations corpus-wide.
- **Census** (scratch build hooked into `_intervalla_computare`, every function of the tree): 233,264 of 364,882 variables (63.9%) have no valid type bounds (pointers, structs, floats, u64), and NONE of them ever holds a VALIDUM interval at any block entry; contract seeds VALIDUM: 0. They are 61.5% of the element work. Their states are IGNOTUM (2.5 M cells) or OMNIA (4.8 M).
- **Why that's exact by construction:**
  - transfer writes them their bounds (OMNIA; the `summum_var.status != VALIDUM` guard comes before any other write);
  - refinement writes `lectum` (OMNIA), and `_intervallum_constringere` returns unless VALIDUM;
  - widening touches VALIDUM only; join keeps them in {IGNOTUM, OMNIA};
  - the ONLY reader of interval values is `_intervallum_lecti`, which returns the bounds (OMNIA) for IGNOTUM, so readers can't tell the two apart; the public `silva_c89_fluxus_intervallum_ad_punctum` goes through lecti too.
- **The trap:** they can't simply be dropped. An IGNOTUM -> OMNIA change at a block entry re-queues the block, visit counts drive widening of the TRACKED variables, so deleting the changes could alter results. Hence one bit per (block, untracked variable), with outgoing = entry | block's writes | edge's refinement writes, joined by OR (join(IGNOTUM,x)=x, OMNIA absorbing, equality ignores the fields of non-VALIDUM).
- **Block write masks are static** (they depend on events only): observed on the block's first visit (untracked positions in `currens` are always IGNOTUM before the events), then reset from the mask on later visits.
- **Edges refine `currens` in place.** `_intervalla_refinare` got an optional `RefinatioMemoria` (index + old value of the at most 2 positions it writes), restored after the join. This replaces the full `refinata` copy.
- **Rows:** `tf->introitus` is now n_bloci x n_tracti, plus `tf->omnia` bits. Replays (`_intervalla_replay`, `_defs_subtractionis_probatae`, `_intervalla_severa_examinare`) expand a row back to full via `_introitum_expandere`: tracked from the row, untracked IGNOTUM/OMNIA from the bit. That reproduces exactly the old states (every OMNIA of an untracked variable is (OMNIA,0,0)).
- **Tracked set:** valid bounds OR a VALIDUM seed (a u64 parameter with a contract; intervalla XXXIII covers it).
- **Differential before committing** (scratch build running the HEAD fixed-point into a private table next to the new one, every function of the tree): 50,247 functions, 623,390 blocks, 13.3 M cells. Old full rows vs new rows expanded: 0 mismatches. Visit counts per block: 0 mismatches.
- **Plants:**
  - In the differential: drop the block mask -> 3.1 M cells / 62 k visit counts differ; drop the entry bits -> 4.9 M / 165 k; drop the refinement-written bits -> 0. That path is unreached in the corpus: a refined variable has always been defined or seeded already, so its bit is set unless the code compares an uninitialised variable. It stays for exactness; no public reader can observe it, so no suite test can either.
  - Suites (intervalla): wrong row index in expansion -> red; VALIDUM seed not tracked -> red (XXXIII); refinement not restored -> red.
- **Effect** (probe): intervals 15.88 -> 11.05 G (-30%), run 360.0 -> 355.2 G (-1.3%). Peak footprint moved +28 MB (item 1 had moved it -30 MB): allocation granularity of the largest file. praeparationes are identical.
- **Script mishap, recorded:** the first splice searched `\n_intervalla_computare (\n` from the file start and hit the forward declaration at l.216, duplicating most of the file. Restored from HEAD (only this script's edits were uncommitted). Splice anchors for function bodies must search FROM the definition's comment.

## 2026-11-06 — typing census (measurement only)

The main-walk "typing" bucket is `_corpus_ambulare` (function bodies). Probe (scratchpad s19/probe; outermost body walks only, nested timers inflate by ~2 G): 16.7 G inclusive over 52,759 bodies, of which 4.1 G is the lazy annotation collection triggered inside the walk (already items 5a/5b) -> typing proper ~10 G.
- Time sampling (`sample`, 35 s of a whole-tree run; time, not instructions): the body walk is ~5% of samples; inside it, hashing dominates: `tabula_dispersa_invenire` 23% self (35% inclusive), `friatio_fnv1a` 11%, `tabula_dispersa_inserere` 8%, memcmp 2% - ~55% of typing once annotations are excluded.
- Call counts per run: node->typing table (`sem->typationes`) 17.3 M lookups + 6.9 M inserts (each insert looks up first: ~24 M lookups); node->symbol table (`sem->nexus`) 15.6 M + 8.3 M (~24 M lookups); `silva_c89_symbolum_invenire` 9.8 M calls / 22.9 M scope-table probes (string keys); `_orthographia_parametri_vocati` 2.66 M calls (one per call argument), each with its own symbol lookup and a walk to the k-th parameter (11.3 M steps); `_expressionem_typare` 6.35 M, `_elementum_ambulare` 2.50 M.
- Both side tables are general chorda-keyed `TabulaDispersa`s keyed by the node pointer's 8 bytes: `fnv1a` over 8 bytes + memcmp through function pointers, and `_typationem_ponere`/`_nexum_ponere` look up before inserting (two hash operations per new entry). Nothing iterates either table (lookups, inserts, `tabula_dispersa_numerus` only), so a different table type can't change output order.
- No pointer-keyed map exists in lib/ (`tabula_nodorum` is the knot table).

## 2026-11-06 — item 6 prototype: pointer-keyed side tables

Prototyped two replacements for `sem->typationes` / `sem->nexus` (scratch
s20/, patch.py) and measured percursus -semantica, fresh binaries, 3
interleaved runs each:

| variant | instructions (G) | vs HEAD |
|---|---|---|
| HEAD (tabula_dispersa, fnv1a over 8 pointer bytes, lookup-then-insert) | 346.24 / 346.38 / 346.42 | — |
| A: same table, pointer mixer as friatio + pointer compare as comparatio | 343.80 / 343.80 / 343.71 | −2.6 |
| B: open-addressing pointer→pointer map, 16-byte slots, find-or-insert slot | 339.57 / 339.50 / 339.80 | −6.7 |

Report output identical for both (typationes/nexus counts included).
Reading: the hash function itself is ~2.6 G; the rest (~4.1 G) is the
general table's machinery — 40-byte slots, two indirect calls, float load
factor per insert, double lookup on insert. B takes ~2/3 of typing's ~10 G.
Mixer: (p>>4) ^ (p>>32), xorshift-multiply 0x45d9f3b — low bits must be
good because the slot index is `h & mask`.

## 2026-11-06 — item 6 landed: typationes/nexus on tabula_monstratorum

`sem->typationes` and `sem->nexus` are now `TabulaMonstratorum*` (new lib,
see lib/tabula_monstratorum.worklog.md). `_typationem_ponere` and
`_nexum_ponere` make ONE `tabula_monstratorum_locus` call (find-or-insert)
instead of invenire-then-inserere; the 8-byte key copies are gone from
SemanticaTypatio/SemanticaNexus. All `_typationem_ponere` callers discard
its return, so returning NIHIL on failed growth is harmless.

Verification:
- percursus -semantica, fresh binaries, 3 rounds: HEAD 346.54 / 346.67 /
  346.41 G, new 339.80 / 339.96 / 339.97 G -> -6.6 G; report identical.
  Same as the inlined prototype, so the lib living in its own TU (one
  extra call per lookup outside the amalgam) costs ~nothing measurable.
- Shadow differential (scratch s20/diffpatch.py): HEAD-style tabula_dispersa
  tables kept beside the new ones, every lookup and every find-or-insert
  compared: 3,142 semantic contexts, 17.7 M lookups, 15.2 M find-or-insert,
  0 disagreements. Plant (shadow insert omitted for nexus): 241,644
  disagreements in the first 442 k lookups -> the detector works.
  (First run died at 64 contexts: shadow registry was a fixed array; made
  it a ring.)
- Suite plants 4/4 red then green: locus not recognising a present key,
  growth with the old mask (both probatio_tabula_monstratorum); typatio
  not stored, nexus not stored (both probatio_silva_semantica).

## 2026-11-07 — item 7 census: top-level declarations (measurement only)

Probe (scratchpad s21/probe; time buckets via mach_absolute_time, ~12 ns per pair; rusage instruction counts cost ~11 k instructions per read and swamp buckets this small, so time is the unit here) plus a 28 s `sample` of a stock `percursus -semantica` run.
- **Size.** User walk 4.57 s of a 30.5 s run. Top-level declarations: header 1.09 s (784,160 per run), main file 0.06 s (46,973); system walk declarations 0.36 s (572,658). About 0.27 s of that is the lazy annotation collection firing inside a declaration (first binary expression -> `_signata_binarium_probare` -> `_contractus_colligere`), which belongs to items 5a/5b. Net ~1.25 s, ~4% of run time; 94% of user-walk declarations come from headers, re-walked in every TU.
- **Kinds** (user, top level): 825 k declarators: 640 k function prototypes, 169 k typedefs, 15.5 k variables; 6.5 k declarations without a declarator (bare struct/enum).
- **Inside** (samples under `silva_c89_declarationem_tractare`, 1,375 incl. annotation collection): parameter specifiers of prototypes (`typus_ex_declaratore` -> `_typus_ex_specificatoribus_interior`, 312); typedef-name scope lookups by string at the specifier (`silva_c89_symbolum_invenire` inlined, 142, plus fnv1a); enum constant typing per TU (142); struct members via `_tag_tractare` (114); `_nexum_ponere` for typedef positions (71). Self time of the specifier loop is loads of fresh tree nodes (`v->genus`, `_canonicum`): cache misses, not waste.
- **Reading:** no single structural waste like items 5a/5b/6; the cost is the per-TU re-walk of header trees, spread over lookups, type construction and cache misses. The exact piece with weight is the string-keyed scope lookup, shared with function bodies: whole-run callers of `tabula_dispersa_invenire` from semantics ~505 samples (~2.2% of time). The structural lever (reuse header declaration results across TUs) depends on macro context and is a design question, not an exact piece.
- **Whole-run shares from the same sample** (time): parse pipeline 65% (GLR 21.5%, directive processing/expansion 17.8%, lexing 10.8%, construction 5.6%), semantics 21.8%. Side finds: `clock()` around every GLR segment (silva_parsare.c:603/606, `ms_glr`) is 2.3% of run time; expander macro-table lookups (`_generatio_interna` silva_expandere.c:3117, `_eventum_scribere` :230) ~3.7%.

## 2026-11-07 — item 8 census: scope lookups (measurement only)

Probe (scratchpad s22/probe: counts per call site and phase, mach time) over `percursus -semantica`.
- **Totals.** `silva_c89_symbolum_invenire` 9.85 M calls / 22.9 M scope-table probes (each probe re-hashes the string), 0.40 s incl. ~0.12 s timer overhead -> ~0.28 s (~1% of run time). Hits by depth: 3.6 M current scope, 0.9 M / 2.0 M / 1.3 M at 1/2/3 up; 1.48 M misses walk the whole chain. Registration 2.0 M (84% at file scope) 0.27 s; 260 k scopes created 0.02 s; tag lookups 73 k (negligible).
- **Per call site** (lookups / probes; phase):
  - `_orthographia_parametri_vocati` 2.66 M / 10.0 M, all during body typing. It re-finds the CALLEE by name for every argument, twice per argument (once for the signed-type check in `_contractus_argumentum_probare`, once in `_contractus_argumenti`'s fallback), although the call site resolved the callee symbol already (site in `_expressionem_typare` VOCATIO, 451 k calls, after implicit registration). Function names live at file scope, so 3.8 probes each: 44% of all probes.
  - `silva_c89_constans_aestimare` identifier leaf 2.22 M / 4.25 M: 1.75 M during FLOW analysis (`_fluxum_examinare` runs after `_corpus_ambulare` closed the body scope), 1.48 M of them misses (loop locals `i`, `k`, `j`, ...).
  - identifier leaves in `_expressionem_typare` 1.58 M / 3.15 M; typedef names in specifiers 2.93 M / 3.77 M (mostly top level, ~1 probe).
- **Latent scoping bug.** After the body scope closes, constant evaluation resolves names against parameters + file scope only, so a local that shadows an enum constant would be evaluated as that constant in flow analysis. Comparison against the typing-time binding (`sem->nexus`, node -> symbol) at the same call: in bodies identical (451,518; 47 unbound); in flow 1,477,138 differ - every one a local (name lookup NIHIL, binding = the local) - and 0 change the outcome (constant vs not, or value) anywhere in the corpus. Top level: 2,338 nodes never typed (no binding).
- **Proposal:** (a) pass the callee symbol from the call site down to `_contractus_argumentum_probare` / `_contractus_argumenti` / `_orthographia_parametri_vocati`, and compute the parameter spelling once per argument; (b) `constans_aestimare` reads the node's binding first and falls back to the name only when the node was never bound. Both exact on the corpus by the comparison above; (b) also fixes the shadowing case. Removes ~62% of probes; estimated ~0.2 s (~0.7% of time).

## 2026-11-07 — item 8 landed: callee passed down, constants read the binding

- **Callee once per call.** The VOCATIO case of `_expressionem_typare` keeps the callee symbol it resolved (after implicit registration) in `symbolum_vocati` and passes it to `_contractus_argumentum_probare`. `_orthographia_parametri_vocati` now takes the symbol, not a title, and is computed ONCE per argument: the signed-type check (gradus 3) and `_contractus_argumenti`'s typedef-refinement fallback both read it (`_contractus_argumenti` gained `orthographia` + `titulus_orthographiae`; it writes the parameter title exactly when the old fallback did). `_sedem_fluxus_iudicare` passes its `symbolum_fn` (from `silva_c89_symbolum_nodi`) directly instead of re-finding it by its own title.
- **Constants read the binding.** `silva_c89_constans_aestimare`'s identifier case asks `silva_c89_symbolum_nodi` (typing-time binding) first and falls back to the name only for nodes never bound. Flow analysis evaluates after the body scope has closed, so the name used to resolve against parameters + file scope only: a local shadowing an enum constant was folded as that constant (CFG folding via `_fluxus_aestimator_ligamen`). Tests: examen XVII `if (CLAUSA)` with `enum { CLAUSA = 0 }` flags (control); the same with a shadowing local, and with a shadowing local in a nested loop, are silent (both red on HEAD behaviour).
- **Differential** (scratchpad s22/diff: old name lookup beside the new path at every site, outcomes compared): 1,331,016 arguments, symbol and spelling identical; 33 flow-site calls identical; 2,217,816 constant evaluations, 1,477,141 bind to a different symbol (all locals that the name lookup misses), 0 change the outcome. Differential plant (callee not passed): 1,331,016 symbols / 1,289,021 spellings differ.
- **Plants** 6/6 red: binding ignored (examen), callee not passed (intervalla XLVI, signata), spelling not passed to the contract (intervalla), gradus 3 skipped (signata), flow-site symbol not passed (signata).
- **Effect** (HEAD vs new, 3 interleaved runs): `percursus -semantica` 340.06 -> 337.27 G (-2.8 G, -0.8%); report identical; examen over 596 files identical (outputs and rc). Scope lookups 9.85 M -> ~5.2 M by construction.

## 2026-11-16 — the constant evaluator's `sizeof expr` branch poisoned recorded types (officina M5b I.6)

Same family as the "latent scoping bug" above (11-07), one branch
that item 8 did not reach.

- **Symptom (officina):** 140 `sistere "magnitudo inaestimabilis"`
  in the corpus (64 in lib/, 76 in probationes/), 79 root suites
  stopped under the cursor. Nearly all were `magnitudo(local_array)`.
  The same operand lowered in a plain `return` and stopped in an
  `if` condition, a `while` condition or a declaration initializer.
- **Cause:** flow analysis (`_fluxum_examinare` ->
  `_intervallum_fluxus_expr`) asks `silva_c89_constans_aestimare`
  about every sub-expression of the conditions and initializers it
  visits. The MAGNITUDO_EXPRESSIONIS case typed the operand AGAIN
  with `_expressionem_typare`. Flow analysis runs after the body's
  scopes are closed, so a local name no longer resolves; the result
  is the error type, and `_typationem_ponere` overwrote the good
  recorded type with it. Anything reading the operand's type after
  analysis saw TYPUS_C89_ERROR (the lowering asked its size, got
  none, and stopped).
- **How it was found:** a throwaway `backtrace` in
  `_typationem_ponere` (in the amalgam, restored byte-identical)
  firing when a non-error type is replaced by the error type. Two
  stacks, both through `silva_c89_constans_aestimare` from
  `_intervallum_fluxus_expr`.
- **Fix:** the case reads the type ALREADY RECORDED for the operand
  (`_typus_notatus`, a pure read of the typationes table) and types
  afresh only when nothing is recorded yet (an array dimension
  evaluated mid-analysis, before the operand was visited).
- **Rule worth keeping:** a constant evaluator that may run after
  analysis must not write to the typationes table for a node the
  analysis has typed. `_expressionem_typare` is not memoised - every
  call re-types and re-records.
- Test: `probatio_silva_semantica` "typum operandi sizeof servatum":
  four functions, the recorded operand type of each `sizeof` is an
  array of 16 after analysis (three were the error type before).

## 2026-11-16 — `sizeof(type)` of a type declared inside a function (officina M5b I.6b)

The remainder of the entry above, through the other branch.

- **Symptom:** every `sizeof(T)` where `T` is declared INSIDE a
  function stopped the officina lowering - a block-scope typedef
  (struct, scalar, array) or a block-scope struct tag - in any
  position. `sizeof(T)` of a file-scope type worked, and so did
  `sizeof(g)` of a variable of a block-scope type. Three sites in
  xml/fontes, seven root suites.
- **Cause:** analysis never resolved the species of a
  MAGNITUDO_TYPI node; it only recorded the node's own type
  (size_t). The size was worked out later, by the constant
  evaluator, with `silva_c89_typus_ex_specie` - a scope lookup.
  After analysis the block's scope is closed: a file-scope name is
  still found, a block-scope name is not.
- **Fix, symmetric with the one above:** (1) when
  `_expressionem_typare` reaches a MAGNITUDO_TYPI node (scopes
  open) it resolves the species once and records the type against
  the SPECIES node in the typationes table; (2) the evaluator's
  MAGNITUDO_TYPI case reads that record first and falls back to the
  lookup only when there is none.
- **Costs:** one type resolution per `sizeof(type)` site during
  analysis; one more typationes entry per such site
  (`silva_c89_typationes_numerus` rises - the corpus tool prints
  it).
- **Recorded once:** if the species already has a record it is not
  overwritten, so a re-typing after the scopes close cannot poison
  it the way the operand of `sizeof expr` was poisoned.
- **A trap for tests:** `silva_c89_semantica_analysare` alone (no
  oraculum, no clausura) leaves `sizeof(T)` with a block-scope `T`
  UNDECIDED between "type" and "expression", so nothing is typed or
  lowered correctly whatever the evaluator does. The tools use
  `silva_c89_parsare` with an oraculum and
  `silva_c89_semantica_analysare_clausa`; a test of local type
  names must do the same. (The new silva test does; the officina
  lowering suite's helper was switched to it.)

## 2026-11-17 - I.6b follow-up: unknown type inside sizeof(type) is now reported

Side effect of resolving the species of `sizeof(type)` during analysis
(I.6b): `silva_c89_typus_ex_specie` reports an unknown type name, so
`sizeof(Unknown*)` now carries one EXAMEN_CODEX_TYPUS_NOMINATUS_IGNOTUS
at the name, as a declaration would. Before, the species was only
resolved by the evaluator after analysis, and plain analysis said
nothing. Kept on purpose (Fran, 2026-11-17) rather than silenced: a
silent special case would have been the one place an unknown type
name goes unreported. The result is recorded on the species node
(poison type included), so the evaluator does not resolve it again and
the diagnostic is not doubled. Test "sizeof typi ignoti" pins both;
plants: dropping the analysis-time resolution -> count 0, resolving
without recording -> count 2. This changed the oracle seal of 136
files; the pin moved (materia/instrumenta/oraculum_silvae.worklog.md).

## 2026-12-19 - forma hospitis: the target record (officina M6 II.1)

`SilvaFormaHospitis` holds the four things about C types that differ
between the house's hosts: size of `long`, size of `long double`, which
primitive `size_t` is, which primitive `ptrdiff_t` is. Named values:
"macos" and "linux" (same record: 8, 8, unsigned long, long) and
"windows" (4, 8, unsigned long long, long long). The names are the ones
`silva_lexicon_hospes_nativus()` returns.

How it reaches the code: `silva_c89_formam_hospitis_ponere(name)` sets
one process-wide pointer; `silva_c89_semantica_creare` COPIES the record
into `sem->forma_hospitis`, so an object's answers never move after it
is made. No call = the build host. The four analyse entry points are
unchanged. Places that read it: the primitive size table, the integer
literal typing, the two `sizeof` results, pointer subtraction.
`_truncare` reads the size from the primitive type itself (no `sem` in
its signature). Mixed-sign conversion and the interval ranges already
compared `magnitudo_octetorum`, so they follow without a change.

Measured on the real machine before writing the tests (cl 19.52,
default mode and -std:c11 agree): `2147483648` and `4294967295` are
UNSIGNED 4-byte (the C89 ladder: int, long, unsigned long), not
`long long`; `4294967296` is 8-byte signed; `0x80000000` unsigned 4;
`0x100000000` signed 8; `2147483648L` unsigned 4; `4294967296U`
unsigned 8; `4294967296L` signed 8; sizeof yields unsigned 8; pointer
difference signed 8; `(long)0x100000000` is 0; `struct {char; long;}`
is 8; `long double` is 8; `wchar_t` is 2 (header work, task 2).
The plan's task text said `2147483648` would be `long long` - wrong,
the tests pin the measured answer.

Not measured: a hex literal with bit 63 set under the Windows record
(typed `unsigned long long` here, by reasoning). Not changed: the LP64
literal rule (everything past `int` without a suffix stays `long`, even
where clang says `unsigned long`) - default answers were to stay as
they were. "linux" keeps `long double` = 8 (true value 16; stage 1 gap,
question 01MA5Y794SXAB33V6A4J0P5WD3).

silva.h is hand-written: the struct and the two functions were added
there, and `SilvaFormaHospitis` to CADENDA_TYPEDEF in amalgamator.c
(without it the amalgam fails with a typedef redefinition).
