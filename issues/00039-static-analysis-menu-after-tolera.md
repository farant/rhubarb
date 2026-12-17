<!-- issue 00039 | source: tabularium 01KXQ82Z9ZDQXFGZ5MH1J52A46 | written 2026-12-15 -->
# Static analysis menu: the fruit left hanging after TOLERA

slug: static-analysis-menu-after-tolera
tabularium id: 01KXQ82Z9ZDQXFGZ5MH1J52A46
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-17   last event: 2026-07-18
tags: examen, silva, lint, ergonomia
within: flow analysis (a region)

## Description
Conversation of 2026-07-17 after the TOLERA arc [TOLERA = the
in-comment suppression annotation; IRRITUM = its "void/stale"
counterpart]. The substrate now: a 100% typing table, a two-way
interval engine, the funnel's seat, TOLERA/IRRITUM, oracle
calibration + diff, ratchet legs (normal + inverted), the foreignness
table, comment trivia. The recipe by rule: seat -> calibration ->
census of the corpus -> adjudication (sound | TOLERA) -> ratchet leg.

RANKED:
(1) COMPARISONS phase II (-Wsign-compare parity + strict tautology:
unsigned >= 0 is always true — it would have caught the DEAD GUARD
directly; the seat already exists = the parent-comparison suppression
itself);
(2) NARROWING (-Wconversion truncation: the widths are ALREADY
computed — one predicate + calibration);
(3) CHORDA.DATUM in str* / printf %s [chorda = the house's
length-counted string type; .datum its data pointer] (a PURE house
rule, inverted oracle — house trap #2 "string not NUL-terminated"
from the critical warnings; a known function call + a .datum access
+ a chorda type from the table);
(4) SWITCH without break (the aggregate-body grammar of M2.0 makes the
rule trivial — a non-empty group without a terminator; TOLERA for an
intended fall-through; later an INVARIANT query selector);
(5) unused variables (-Wunused parity via the symbol links — a symbol
with no use sites).

HORIZON: rules that need a CFG (uninitialised variables, NULL flow) —
the officina's [the compiler workshop's] marrow ALREADY has basic
blocks; analysis on the IR = its own future arc.

## Notes
- 2026-07-17: NEW CANDIDATES from the VANA adjudication [VANA = the
  "vain/tautological comparison" check] (2026-07-17) — things only
  contact with real bugs could teach: (1) SENTINEL PRODUCERS: a
  function of unsigned type that returns a negative constant (return
  (i32)-1) — VANA catches the consumers (dead tests), this would catch
  the PRODUCER even with no test at all; tcp.h / tls.h /
  biblia_invenire_librum would have fired at birth; even lying
  headers (doc says "-1", type is unsigned) are machine-detectable
  because comments are CONTENT (the silva pin). (2) UNSIGNED <= 0: a
  semantic degradation, not a tautology (<= 0 becomes == 0, not
  always-the-same) — VANA is blind to it by construction; the
  midpoint-circle error-term bug was EXACTLY this shape (error <= ZERO
  meant as a sign test); probably rare in the corpus, a high signal,
  TOLERA-able. (3) FORMAT SIGNEDNESS: %d with i32 / %u with s32 —
  clang does NOT HAVE -Wformat-signedness (a GCC-only flag!) — a pure
  inverted oracle, imprimere=printf is house knowledge; before the
  surgery, tests printed i32 n with %d. COVERAGE NOTES: .m files are
  outside the walk (the invisible tls twin — a grep side-counter or a
  sweep warning "N outside"); the selection bug (deref of NIHIL [NULL]
  after xar_obtinere) is a LIVE argument for the already-parked "IR
  horizon" (nullability flow analysis).
- 2026-07-17: FLOW ANALYSIS — a sketch of scope (conversation
  2026-07-17): today we have NOTHING — the interval engine has no
  flow (a guard if(n>0) narrows nothing), the two-sided guard
  suppression = syntactic imitation. SEAT: on the silva side, over
  the tree (the dependency-direction law: the officina consumes silva
  [the C parser library], never the reverse; examen [the linter] /
  pulsus / vectis [the ratchet] are on the silva side; the pin
  code-is-a-database = a queryable CFG for solarium, "show paths where
  the return is unguarded"). Two engines at two altitudes = the
  natural end state (AST for lint / query, marrow for MC/DC).
  INCREMENTAL STEPS, each with a calibration oracle: (0) CFG +
  reachability — consumers: switch fall-through [ALREADY on the board
  — pulling that = building this], unreachable code, missing return
  on a path (all clang parity: -Wimplicit-fallthrough /
  -Wunreachable-code / -Wreturn-type); (1) first dataflow:
  initialisation (small lattice, oracle -Wuninitialized /
  -Wsometimes-uninitialized); (2) interval narrowing on edges —
  EXISTING ExamenIntervallum + meet/join + widening [the real subtlety
  is here — SIMULATE BEFORE BUILDING]; the existing type fallback =
  the top element of the lattice (today's behaviour = the floor, never
  a regression); retires the guard hack, reduces the non_negativum
  heuristic; (3) nullability with a summary table of house APIs
  (xar_obtinere / piscina_allocare nullable — modelled on the
  foreignness table; WITHOUT interprocedural analysis in v1), oracle =
  clang static analyzer / scan-build. The selection bug = the class's
  proving corpus. Steps 0-1 = single-step arcs; step 2 is bigger.
- 2026-07-17: ITEM 1 DONE (commit 923d2a9): the BARE STRING check
  (code 59) is LIVE — the first pure inverted-oracle check (no clang
  flag can exist). Seat: the CALL argument loop; a type-aware
  predicate (the base must resolve to the tag "chorda" — the field
  name alone is not enough, RegioClicca!), sees through casts /
  parentheses, TOLERA-able; a position mask of 20 readers with no
  bound; the printf "%s" family deferred BY NAME to the format-sign
  check (a shared format->argument map). FIRST HARVEST: the
  calibration census (grep) said ZERO, the first contact with the
  corpus found ELEVEN — a closed parenthesis in a cast beats the regex
  [^)]*; grep never sees through casts, the tree always does. 6 atoi
  on entity properties (biblia_visus / arx_caeli — reading past the
  length, now chorda_ut_i32) + 5 strstr in the http test (luck of the
  next byte, now chorda_continet). Census 59 = 0 after adjudication;
  58 = 46 unchanged; the ratchet holds, amalgamation verified, suites
  30/30 + 12/12. Two strikes in the semantics worklog: a struct cast
  into the pool always (addere_plenum keeps the pointer, does not
  copy); censuses estimate, the tree is the truth.
- 2026-07-17: SECOND ITEM DONE (commit 1c4c2e5): the FORMAT SIGN
  check (code 60) + a LIVE FORMAT MAP. The format->argument map
  (adjacent fragments + decoded escapes — even \045 for '%' correctly;
  star widths consume but are not judged; unknown conversion =
  nothing judged) is a SHARED engine: it also closed the deferral end
  of the string check ("%s" with chorda.datum -> code 59; the "%.*s"
  idiom is silent). Direction: see the decision (only
  %u-with-signed; census 60 = 0 = a clean wall). TWO STRIKES: the
  first predicate suppressed the %d direction BY ITSELF (non-negativity
  of an unsigned is VACUOUS — exemptions per direction must be
  asymmetric); our own SIGNORUM check caught a mixed s32/i32
  comparison in my fix while I was writing it — walls guard their own
  masons. Left on the board: sentinel producers, unsigned <= 0,
  fall-through (= CFG step 0).
- 2026-07-17: THIRD ITEM DONE (commit eaf245d): SENTINELLA (code 61) +
  DEGRADATA (code 62) — two checks, two opposite verdicts, the
  census-as-experiment pattern. 61 LIVE AND REAPING: a sentinel
  producer (a negative constant through a cast in an unsigned
  function; the bare form = parity with 54, the cast is what clang is
  silent on — the cast evaluator does NOT fold, manual stripping);
  census 4 = 2 frozen + TWO real bugs fixed in the same arc (sputnik
  0xFF corrupt escapes + 3 dead consumers [VANA tail 46->43];
  sententia_iterator_index a sentinel WITHOUT any consumer — exactly
  the case the check was built for). Standing census 61 = 2. 62 BUILT,
  MEASURED, DORMANT (decision 01KXRBS0VQ): census 228 = the emptiness
  idiom (mensura <= 0) OWNS the shape; the needle (arithmetic sign
  intent) is statically indistinguishable; the separator = def-use
  chains = CFG step 2; after _degradata_vigil FALSE, the re-arm
  condition written at the seat, the code number reserved (ABI is
  append-only). MENU NOW: fall-through (= CFG step 0, the biggest
  pull — wants recent context), narrowing, unused variables; VANA tail
  43 in question 01KXQ9NF8J.
- 2026-07-17: THE MENU IS EMPTY (the menu-final arc, commits
  fe37d55 / 3aa7a2c / 3c69914): codes 68 ANGUSTATIO [narrowing] +
  69/70 INUTILIA [unused] live, all walls clean in curated code. 68:
  calibration revealed three clang sub-flags under -Wconversion; first
  census 87 = three classes of false positives that taught the
  recursive _angustatio_capit (tables of negative constants via the
  exact evaluator, ternary arms, structural width); second census 0;
  the alternative diff '|' of the hooks grew. 69/70: a use flag on the
  symbol, set in _nexum_ponere — (empty) x uses for free;
  capsula_libri TU found DEGRADED (REJECT, 293 unknown types — the
  examen's supplied headers do not fully resolve what clang -Iinclude
  resolves; a pre-existing matter) -> a poison guard per symbol + TU
  ABSTENTION (unknown types => the symbol layer is not judged). Final
  census: all rows in probationes/fixa/ (load-bearing parse fixtures)
  — RECOMMENDATION: fixa/ outside the census's jurisdiction like
  vendor/. A PROCESS SLIP noted in the RELATIO: a grep-carried chain
  let a red commit through once (the 3aa7a2c fix); new discipline = a
  gate on the script's exit. REMAINDER OF THE THREAD: flow analysis
  step 1+ (initialisation, -Wuninitialized), code 62 re-arm (step 2),
  MC/DC horizon.
- 2026-07-18: STEP 1 LIVE (2026-07-18, the flow-1 arc complete — see
  closed parked item 01KXSETFAP): a dataflow substrate now exists
  (ordered events per block + variable table + may/must bitsets +
  successor-push fixed point + blamed-edge engine + fact seam). WHAT
  IT OPENS: (1) code 62 re-arm is FREE — the named condition (def-use
  chains) satisfied by a small extension (reaching definitions over
  the existing events); (2) step 2 = interval narrowing on edges
  (existing ExamenIntervallum + meet/join + widening; retires the
  syntactic guard suppression, sharpens 54/68; SIMULATE BEFORE
  BUILDING per the earlier note); (3) step 3 = nullability (same
  lattice shape: may-NIHIL / must-not-NIHIL; a summary table of house
  APIs on the foreignness model; oracle = scan-build,
  calibration-first); (4) liveness analysis / dead stores (fixed point
  BACKWARD — the exact dual of the existing engine; the bug class =
  lost updates); (5) typestate generalisation (initialisation IS a
  two-state typestate — the engine generalises to N-state protocols:
  pool destroyed-then-used, files open / closed); (6) solarium: the
  retained tables = query columns (reaching definitions as navigation
  — jump from a use to its definitions); (7) MC/DC horizon: the
  short-circuit edges ARE the condition outcomes — instrumentation
  points structurally present. THE PATTERN NOW: a new analysis = a new
  lattice + a transfer function; everything else (events, fixed point,
  blame, TOLERA, census, ratchet) EXISTS.

## Original (Latin)
titulus: Menu analyseos staticae: fructus pendentes post TOLERA

corpus: Colloquium 2026-07-17 post arcum TOLERA. Substratum nunc: tabula typationum 100%, machina intervallorum bifida, sedes infundibuli, TOLERA/IRRITUM, calibratio oraculi + differentia, crura vectis (normale + inversum), tabula alienitatis, trivia commentariorum. Recepta per regulam: sedes -> calibratio -> census corporis -> adiudicatio (sana|TOLERA) -> crus vectis. ORDINATI: (1) COMPARATIONES phasis II (-Wsign-compare paritas + tautologica severa: insignatum >= 0 semper verum - COHIBITIONEM MORTUAM delineare directe cepisset; sedes iam exstat = suppressio pater-comparationis ipsa); (2) ANGUSTATIO (-Wconversion truncatio: latitudines IAM computatae - praedicatum unum + calibratio); (3) CHORDA.DATUM in str*/printf %s (regula domus PURA, oraculum inversum - decipula domus #2 "chorda non NUL-terminata" ex commonitionibus criticis; vocatio functionis notae + accessus .datum + typus chorda ex tabula); (4) COMMUTATIO sine frange (grammatica corporum aggregatorum M2.0 regulam trivialem facit - grex non vacuus sine terminatore; TOLERA pro lapsu intento; postea selector INVARIANS quaestionis); (5) variabiles inutiles (paritas -Wunused via nexus symbolorum - symbolum sine sedibus usus); HORIZON: regulae CFG-egentes (non-initiatae, fluxus NULL) - medulla officinae blocos basicos IAM habet, analysis in IR = arcus proprius futurus.

## Audit (2026-12-15)
verdict: partly done
evidence: the five ranked items and the later candidates exist as
  examen codes in silva/fontes/silva_c89_semantica.h (CHORDA_NUDA,
  SIGNUM_FORMATI, SENTINELLA_INSIGNATA, COMPARATIO_DEGRADATA,
  SEMITA_SINE_REDDITU, CASUS_LAPSUS, SENTENTIA_INATTINGIBILIS,
  ANGUSTATIO, VARIABILIS_INUTILIS, PARAMETRUM_INUTILE,
  LECTIO_ININITIATA and its two variants), and the dataflow substrate
  exists (silva/fontes/silva_c89_fluxus_datorum.c). Code 62 is still
  dormant: silva_c89_semantica.c 16573 "_degradata_vigil = FALSUM".
  I found no nullability check or liveness / dead-store check
  (searched silva/fontes for nullabil, vivacitas, liveness).
suggest: rewrite — close this menu (its own note says "the menu is
  empty") and carry the remainder (code 62 re-arm, nullability,
  liveness, typestate) as its own item
