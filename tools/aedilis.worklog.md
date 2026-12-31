# aedilis worklog

## 2026-07-21 — the `corpus` verb: headers declare their own bodies

Fran's instinct, and the taxonomy's actual answer: "which files
implement me" is a SITE-LOCAL fact about the header, so it belongs
in the header — the irregularia went to config only because the
gate discovered them via link failures and config was the fastest
channel. First engine change since Phase B, and a small one:

- New annotation verb for headers: `aedilis: corpus lib/x.c` —
  new origo AEDILIS_ORIGO_CORPUS. Semantics vs `obiectum`:
  corpus objects are WALKED (their includes join the closure;
  1MB cap still protects — biblia_dr/glr_tabula ride it), and an
  absent corpus is a REFUSAL (a header claiming a missing
  implementer is a rotted annotation, not a pending generation).
  caput field = the annotating file (self-documenting manifests).
- Annotations COMPOSE with the convention probe instead of
  replacing it (irregulare replaced probe wholesale) — so most
  rules shrank to their genuinely exceptional part: fenestra
  needs only the fenestra_textus line (probe still finds
  fenestra_macos.m by variant), nuntium_schema only the generare
  line, arbor2_glr only the tabula line, calendarium only
  sanctorale. Nine annotation lines across eight headers replaced
  ~20 config lines; irregularia section now EMPTY (mechanism kept
  for unowned headers / future per-variant splits).
- Migration proven semantics-preserving: --enumerare closures for
  tempus/nuntium_rotunda/libri byte-identical before vs after.
- The verb name deliberately echoes legati's corpus tool: the
  header is the declaration, the corpus is where the body lives —
  two tools, one word, one meaning.
- Differentia symmetry holds free: corpus objects are walked in
  the silva lane AND -MM'd in the union (the skip only exempts
  ANNOTATIO). Known pre-existing micro-asymmetry: cap-skipped
  objects still get -MM'd in the union — live-proven harmless
  (their headers are already in capita via other paths).

## 2026-07-21 — the Tier-1 batch: 23 launchers source derived truth

All tool launchers converted in three subtree passes (silva 12,
officina 7, loners: saltuarius/spectaculum/gesta-tabularium) —
each sources a committed <basis>_fontes_generata.sh; regeneration
line rides in each snippet header. Remaining census entries are
deliberately out: 5 compile_probationes suite runners (Tier 3
family) and 3 amalgamare (Tier 2's emitter).

**The load-bearing lesson**: a launcher's derivation targets are
NOT just its principal — they're everything the script compiles
against the lib set (silva fontes modules for arbor/auspex/
lustrum/generare, instrumenta modules for legatus/sonda/vindex,
subtree fontes globs for the rest). First-pass snippets from
principals alone under-derived exactly there; the link said so
loudly, per design.

**Latent break found and fixed**: silva/generare.sh had compiled
instrumenta/nexus_ordines.c since the LEGATUS era without linking
the amalgam it needs — dead since then, unnoticed because grammar
regeneration hadn't run. Named skip added (silva_amalgama
precedent); full regeneration now runs green and IDEMPOTENT
(fontes/ diff empty — determinism re-proven free).

**Two self-inflicted verification lessons**: (1) ran the HEAD
version of a script from /tmp — BASH_SOURCE-relative paths made it
exit early and I read "0 errors" as "HEAD works" (marker-grep
cousin of the exit-code law: run the thing in its true habitat);
(2) fusor "FRACTUM" was my grep matching the corpus sweep's own
output — bare-running an unknown launcher as a smoke launched a
multi-minute sweep (know what a script DOES before bare-running
it; officina/CLAUDE.md had the cheap exemplars all along —
interpretare's fasti smoke → [BENE 13 instructiones]).

Derived lists trimmed hand fat repeatedly (internamentum off
nexus, tabula_dispersa/friatio off arbor-class, etc.). Config
inclusa grew to cover subtree header homes (silva/instrumenta,
officina/fontes, tessera/amalgama+fontes, saltuarius/fontes);
porta re-certified after.

## 2026-07-21 — self-hosting: aedilis_struere.sh derives itself

First of the Tier-1 conversions (29 scripts carry the hand
RADIX_FONTES pattern; census 2026-07-21). New GENERIC generator
tools/fontes_generare.sh (<exitus.sh> <fons.c>... → union of
closures → lib basenames snippet); aedilis_struere.sh now sources
the committed tools/aedilis_fontes_generata.sh — the spec's own
prophecy ("aedilis will one day emit its own") fulfilled. The
bootstrap egg is broken by COMMITTING the snippet: fresh checkout
builds from it; only regeneration needs bin/aedilis.

The derived list matched my hand list exactly (13) — including
selectio, which I originally discovered via a Phase-0 link error
and derivation now finds through stml.c's include. Config gained
silva/amalgama in inclusa so "silva.h" stops classifying as a
system header in the self-manifest; the amalgam then derives as a
real object (adjacent-dir probe) but the 1MB walk-cap keeps it
unparsed and the lib/-only snippet filter keeps the script's
special amalgam handling. Gate re-certified after the config
change. gesta/fontes_generare.sh predates the generic tool and
can migrate to it during the bench batch.

## 2026-07-20 — Phase C (consumers + seal)

**The first hand list is RETIRED — and aedilis's first act was to
trim it.** gesta/fontes_generare.sh derives the union of both
gesta probationes' closures via the new `--enumerare` query mode
and emits gesta/fontes_generata.sh (committed, sourceable);
compile_probationes.sh now sources it instead of carrying the
literal array. The derived list has 17 entries where the hand
list had 18: **utf8 was fat** — nothing in the gesta closure
references it, and the suite links and passes 2/2 without it.
Precedent set: first `source`-a-generated-snippet idiom in the
repo. Config gained `gesta/fontes` in inclusa (the Phase A gap —
tabularium.h now resolves).

**-plagulae derivation (EXPERIMENTAL, opt-in)**:
`./officina/interpretare.sh -derivare <functio> [args]` — sedes
from build/nexus.tsv, include/X.h → lib/X.c by convention
(irregular sedes → loud refusal, give -plagulae by hand), closure
via --enumerare, filter patterns as `<basis>.c` (substring-exact
against TU titles). Smoke: via_est_absoluta derived exactly
`chorda.c,chorda_aedificator.c,piscina.c,via.c` — 4 modules
instead of the whole lib/ world. Behavior verified IDENTICAL to a
hand-passed -plagulae run (including the pre-existing marshaling
limitation where chorda-by-value args print no result — that is
interpretare's own affair, not the seat's). Opt-in rather than
automatic because silently narrowing the default whole-world
lowering is a semantics change that deserves its own blessing;
also function-pointer escapes (callbacks registered in TUs outside
the static closure) are the known theoretical hole of
closure-as-execution-world.

**Where the arc lands**: all four phases sealed in one day.
bin/aedilis derives, manifests, emits, executes, and self-checks
against clang; the corpus gate certifies 119/119; two consumers
retire folklore (gesta list, bench filter); aedilis.stml holds
eight irregular rules + link truths that previously lived only in
compile_tests' link-everything. Deferred by name: suite adoption
(Fran's call, with track record now in hand), amalgamare list
regeneration (01KY0XRBEX rides the same --enumerare mode),
fabrica absorption, est_angulata upgrade (01KY118F).

## 2026-07-20 — Phase B (emitters + oracle + THE GATE) — sealed

**PORTA: 119/119 OMNES BONAE (149s).** Every root probatio:
derivation → emitted script → build → run (where runnable) →
differentia consensus vs clang -MM. Three gate rounds: 65 → 112 →
119; each round's failures became config truth or engine law.

**Shipped**: aedilis_scriptum_scribere (both postures — cache-
reusing with PRECISE staleness from the manifest's capita list,
not find-everything; solitarius hermetic, own object dir, always
recompiles; both executed live), --differentia / --solitarius /
--currere / --scribere flags, tools/aedilis_porta.sh (the corpus
gate), seven irregularia + CoreFoundation regula in aedilis.stml,
annotations in lib/tempus.c + both speculum probationes.

**Differentia had to learn the link/TU distinction**: clang -MM
sees ONE translation unit; aedilis computes the LINK closure
(tls.h arrives via walking http.c). The honest comparison is
capita vs the UNION of -MM over every closure source — extraction
+ resolution validated per TU, object discovery validated by the
gate's real links. Also: -MM prints paths AS WRITTEN
("lib/../vendor/sqlite3.h" from scrinium's ".." include) —
normalize through via_normalizare before comparing; that one fix
closed ~10 differentia failures from both directions.

**What the gate taught (engine law)**:
1. WALK-CAP 1MB: sources over 1MB are data-as-source (biblia_dr
   6.1MB — silva OOM-killed at exit 137) — recorded, compiled,
   linked, never parsed. Speculum's own LIMES precedent.
2. TEXTUAL .c INCLUDES: #include "persona_gen.c" (nuntium
   generated-code idiom) pours symbols into the includer — the
   convention-probed object for the same file must be purged
   post-fixpoint or the link sees duplicate symbols.
3. SELF-ANNOTATION HAZARD: include/aedilis.h's own enum comment
   /* aedilis: obiectum */ was a perfectly anchored annotation
   with an empty argument — the engine documented itself into a
   refusal. Never write the anchor in prose comments.

**What the gate taught (config truth — the fabrica absorption
beginning in practice)**: irregular header→object rules for
fenestra.h (+fenestra_textus.c — declared-in-header, defined in
companion), biblia.h→biblia_dr.c, entitas_repositorium.h→_impl.c,
nuntium_schema.h→[schema, generare], arbor2_glr.h→[glr, tabula],
persistentia.h→[memoria, nuntium], calendarium_liturgicum.h→
[liturgicum, sanctorale], lapifex_c89.h→grammatica. Plus link
truth: tls_macos needs CoreFoundation (CFRelease) beyond Security.
And lib/tempus.c's platform-seam externs ("implementatae in
fenestra_macos.m" — its own comment confessed) got the second
real annotation in the tree.

**Emitted script shape**: repo-root guard, VEXILLA/INCLUSA from
config, shared flattened object cache (lib__tcp_posix.o) for the
cache-reusing posture, per-target dir for solitarius, vendor
compiled with its own flags and source-newer-only staleness,
absent-source loud guard (generata nondum?), link-flag dedup,
binary at build/aedilis/<basis>/<basis> (never clobbers suite
artifacts), provenance header (generatum/commissum/regeneratio
line). Annotated vexilla apply to the LINK line only (v1 —
compile-affecting annotations would need a distinct verb).

**Exit-code law violated twice more** (porta piped through tail →
exit 0 lie); porta_relatio.txt + explicit `echo $?` is the shape.
Porta debris (porta_*.err/.diff) lives in build/aedilis/.

## 2026-07-20 — Phase A (the engine) — sealed

**Shipped**: include/aedilis.h + lib/aedilis.c (the closure engine),
tools/aedilis.c rewritten as the CLI (silva extractor + -MM lane +
git provenance + manifest emission), aedilis.stml (repo config,
committed, uses the day-old raw-capture syntax), fixture mini-repo
under probationes/fixa/aedilis/, probatio_aedilis engine sections
(config/derivation/variants/refusals/manifest — all green first
run), compile_tests SOURCE_FILES += lib/aedilis.c (additive lib
registration, speculum precedent — NOT the suite-adoption decision,
which stays deferred).

**The load-bearing structure**: the engine is PURE — extraction is
injected via the AedilisExtractor seam (vitrea_missor precedent).
silva + clang -MM live only in bin/aedilis; the probatio drives the
engine with a table extractor over REAL disk fixtures (existence
probes are genuine, directives are faked). Engine deps: via, filum,
stml, tabula_dispersa, chorda — no silva.

**Config = aedilis.stml, radix = its dirname** — so the fixture
config IS a complete self-describing mini-repo and the real one
roots at ".". Sections: inclusa (plain captures), vexilla (raw
captures), variantes praelatio (ordered fallback words), nexus
regulae (per-object frameworks), vendor (per-fons flags),
irregularia (caput → obiecta).

**Variant probe order** (survey-derived, not spec-assumed): for
caput X.h, per praelatio word V: lib/X_V.m, lib/X_V.c; then base
lib/X.c. The decisive real case: praelatio "macos posix" finds
tcp_posix.c on macOS (no tcp_macos exists) — praelatio is a
FALLBACK CHAIN, not a single platform word. --varians V narrows
the chain to [V] + base.

**Live results**: lib/hospitium.c → 14 objects/126ms with
tls_macos.m carrying -framework Security; probatio_vitrea_hospes.c
→ 28 objects/213ms with all three frameworks on the right objects,
origo=oraculum on the .m-discovered entries, and the speculum
capsula via a REAL annotation now in the wearer (first live
annotation in the tree).

**Decisions made in-phase (Fran may veto)**:
1. Unresolved include = SYSTEMA, never refusal — angle/quoted are
   indistinguishable (silva strips the form, spike finding), so a
   typo'd house include classifies as system; it fails loud at
   compile and differentia (Phase B) flags it. est_angulata
   (01KY118F) would upgrade this to a refusal for quoted misses.
2. ANNOTATED objects are link-declared, NEVER WALKED — the wearer's
   generated 9.2MB capsula parsed for 17s before this rule; deps of
   generated objects belong to their generators. (absens objects
   were already unwalkable; this makes the semantics uniform.)
3. Vendor is OPAQUE — vendor/X.h → vendor/X.c convention probe,
   flags from rules, never walked (sqlite 8MB, stb single-header).
   Header-only vendor (stb) lands in capita, unwalked.
4. fabrica.tsv channel DEFERRED — its obiectum species is .o-name
   → source (excubitor's staleness domain), not caput → obiectum;
   aedilis channels are aedilis.stml + annotations; fabrica
   absorption remains the later milestone (interview Q8).
5. origo vocabulary: "configuratio" (not "aedilis.stml") for
   irregular-rule provenance — attribute-value cleanliness.
6. Engine walks house HEADERS too (transitive closure is the
   point); vendor and annotated objects are the only unwalked
   reachables.

**Gotchas**: -MM emits the source itself bare while the engine
passes "./"-joined paths — self-skip must SUFFIX-match (first
wearer run had lib/tls_macos.m as a phantom caput). stml lacks
textum_addere_ex_chorda — creare_ex_chorda + liberum_addere.
argumenta_parsere wants i32 argc (examen push caught the s32).
gesta scope (tabularium.h, -Igesta/fontes) not yet resolvable —
Phase C extends inclusa or scopes config when the gesta consumer
lands.

## 2026-07-20 — Phase 0 spike (sealed)

Spec of record: project-specs/aedilis-spec-v2.md (implement from it,
never from a summary). Park: 01KXJ2HV.

**Gate: PASSED.** `bin/aedilis lib/hospitium.c` prints exactly the 13
known includes (11 quoted + 2 angle), source order, matching both
`grep '#include'` and legati inclusiones. successus=1 errores=0.

**Shipped**: tools/aedilis_struere.sh (dedicated build — nexus.sh
mold; generic tools loop can't supply -Isilva/amalgama), minimal
tools/aedilis.c (parse one file → directives + annotations +
timings), probationes/probatio_aedilis.c (via + stml specimen pins,
44 asserts, suite-discovered automatically — compile_tests.sh
untouched), probationes/fixa/aedilis/annotatum.c (annotation
fixture).

**Spike findings (the reasons this phase existed):**

1. **stml attribute escaping is ABSENT — and asymmetric by design.**
   Every writer path emits attribute values RAW inside `="..."`;
   the reader scans to the closing quote and decodes no entities
   (stml.h: "No entity references"). Consequences, pinned in
   probatio_aedilis: values round-trip VERBATIM including
   `< > & ' =` and spaces; a double quote `"` is UNREPRESENTABLE
   (raw write → malformed document → value does not survive).
   Phase A: aedilis REFUSES LOUD on `"` in any attribute value.
   (CORRECTION same day, capture specimens: TEXT nodes are
   SYMMETRIC — `_scribere_evasus` escapes and `_unescape_entities`
   (stml.c:1377, text-parser-only call site) decodes on read, so
   element text is value-preserving for all five entities. The
   "No entity references" comment in stml.h is stale. Attributes
   remain the raw-no-decode lane.)

## 2026-07-20 — capture specimens (Fran's question, post-seal)

Scratch specimen (JXA-of-C-style: scratchpad program against
build/*.o) answered "can forward capture replace attributes for
quote-bearing values":
- `<via (>value` (plain capture): parses, captures to END OF LINE
  as a text child, pretty round-trip BYTE-STABLE. Text semantics:
  entity-escaped on write, decoded on read → value-preserving,
  but `&quot;` noise appears in the emitted file.
- `<tag!>anything <&"> here</tag>` (raw closed): fully VERBATIM
  both directions, round-trip stable — the true CDATA lane. Only
  unrepresentable content: the literal closing-tag text itself.
- `<tag! (>` (raw + capture): the WRITER can emit it, the READER
  rejects it (STML_ERROR_TAG_NON_CLAUSUM — raw scanner wants a
  closing tag). Writer/reader asymmetry; desideratum filed.
Design consequence for Phase A: manifests (machine-emitted) =
attributes for identity/provenance (refuse `"` there) + raw-closed
`<vexillum!>` children for flag units (one unit per element —
`-framework Cocoa` stays one line, quotes legal, emitter
interpolates without re-tokenizing). aedilis.stml (hand-written) =
captures welcome as authoring sugar; raw captures once the reader
learns them.
2. **SilvaInclusioVista strips the include form**: `<stdio.h>`
   arrives as bare `stdio.h`, indistinguishable from a quoted
   include. Phase A resolution-by-probe (includer-relative → -I
   list → else system) handles both correctly under house
   conventions; differentia-clausurae confirms corpus-wide.
   Desideratum filed for an `est_angulata` field silva-side.
3. **Annotation grammar must be ANCHORED, not substring.** The
   fixture's own header comment *quoting* "aedilis:" in prose was
   captured by the first substring scan (the fixture caught
   itself). Rule now: after the comment delimiter and whitespace,
   the comment must BEGIN with `aedilis:`. Phase A inherits this.
4. **Costs (open items 1+2 closed).** Amalgam silva.o: 0.3s at
   -O0, 2.4s at -O2 with FULL house flags (celer precedent) —
   cached thereafter; struere uses -O2. Parse via
   silva_c89_parsare_cum_contextu + latina lexicon: 1.108 ms/KB at
   -O0, **0.478 ms/KB at -O2** (hospitium.c 31.8KB → 15.2ms) — in
   line with the phase-log celer figure; fresh-parse decision holds
   with room to spare. Small-file floor ≈ 5ms/parse (latina lexicon
   parsed per call) — Phase A knob if closure walks ever care:
   reuse one SilvaExpansio via silva_parsare_cum_expansione.
5. **lexare_cruda comment scan**: 8098 lexemata / 0.8ms on
   hospitium.c; comment tokens carry delimiters in valor.

**Plumbing gotchas**: chorda.c/filum.c pull chorda_aedificator.o
(link set is piscina, chorda, chorda_aedificator, filum, silva.o);
`echo ===` dies in zsh (equals-expansion — use plain words);
annotation filter compares (i8) casts byte-wise since SilvaChorda
is not house chorda.

## 2026-07-21 — SOURCE_FILES middle path (dry run for suite adoption)

compile_tests.sh's 139-line hand-maintained SOURCE_FILES/
OBJC_SOURCES world replaced by a 5-line source stanza; the lists
now come from tools/compile_tests_fontes_generare.sh → committed
compile_tests_fontes_generata.sh (128 C + 4 ObjC). Structure
UNCHANGED — still necte-omnia, still one object set — this was
the dry run for adoption, not adoption.

**The audit verdict**: union of aedilis closures over ALL 122
linked principals (119 probationes + generare + capsula_generare +
nuntium_schema_generare) == the hand list EXACTLY. Zero fat, zero
gaps. vendor/sqlite3.c = lane difference (vendores manifest
section; --enumerare prints obiecta only), build/ speculum object
= per-target wiring, correctly excluded. Contrast gesta (utf8 was
dead weight): the root list had been kept honest by discipline —
now it's honest by derivation. Tier-3 (per-target adoption +
fabrica absorption) can be decided with this evidence in hand.

**Generator hardening beyond the generic fontes_generare.sh**:
(1) per-derivation failure checked OUTSIDE any pipe — the generic
one's `|| exit 1` inside a piped-$() subshell can truncate the
union silently (empty-check catches total failure, not partial);
(2) flat-basename collision guard — the suite compiles every
object to build/<basis>.o, two sources sharing a basename would
silently clobber; refuse loud with the colliding names.

Proof: full suite green 103/103 + 14 GUI apps, 133.8s.

## 2026-07-21 — AMALGAMA ARC INTENTIO (phases 0/A/B/C, then D)

Architecture (settled by the two-agent research, notes on
01KY0XRBEX): aedilis owns WHAT + ORDER (closure + derived include-
graph ordering); silva_amalgama stays the ONLY text engine (rename,
CADENDA, static injection, include lifting, gates). Product joining
them = derived manifest parts.

Decisions (Fran, 2026-07-21):
- D1: generic bundle = .h/.c PAIR (house shape; stb single-file
  rejected — fights the flag regime, no precedent).
- D2: feeding = GENERATED C SNIPPET the hand manifest includes
  (mechanism unchanged, compiler keeps enforcing; STML-loading
  rejected — new parser dep in a verified tool for no needed
  capability).
- D3: arc = 0/A/B/C (migration of the three amalgams); Phase D
  (generic bundler, Fran's original use case) = own pull after.
- D4: promotion riders IN-ARC: STML query CLI (jq-for-STML;
  replaces the ×3 hand-rolled section-aware awk) + renamer
  extraction as instrument. API-surface extractor = own named pull
  (4 consumers). All five candidates pinned on 01KY0XRBEX.

Phases:
- 0 SPIKE: (1) WHY does body order matter (S42 compile-proven in
  sim ④, mechanism unrecorded — permute CORPORA in a scratch
  manifest, read the breakage); (2) does topo over the include
  graph reproduce silva's hand CAPITA order (edges via legati
  inclusiones for the spike); (3) does the mechanism accept a
  degenerate manifest (empty rename/cadenda, no hand caput) — the
  Phase-D precondition.
- A ENGINE: fructus records include edges per caput/obiectum (raw
  edges, not baked order); manifest schema children; topo helper +
  loud cycle refusal; fixture pins; porta + speculum-consumer check.
- B EMITTER+AUDITOR: bin/aedilis --amalgama <scopus...> → auditor
  report vs hand manifest (derived-vs-hand buckets) FIRST, then
  committed generated snippet (file arrays in order).
- C MIGRATION: three manifests consume snippets (hand policy parts
  untouched); driver hygiene equalized (01KY2P5X: censor→tessera,
  newest_header→silva/officina); ALL amalgam gates re-run. Order:
  tessera → officina → silva (smallest first, deliverable last).

## 2026-07-21 — AMALGAMA Phase 0 RELATIO (spike: all three answered)

**Q1 — why does body order matter? IT DOESN'T.** Permutation
experiment (scratchpad/permutatio/): full REVERSAL of both corpora
lists → amalgam compiles CLEAN under the entire flag set. Full
reversal of both capita lists → 3 errors, all type-before-use
(FluxusFunctionis used by fluxus_datorum.h before fluxus.h defines
it). S42's "two topologies" folklore resolves to: HEADERS need a
topo sort; BODIES need only determinism. Phase A = ONE sort.
Caveat: body-freedom proven on silva's amalgam; per-project gates
re-verify at migration. Note: full header reversal produced only
3 errors because the hand-written silva.h owns most types and
precedes everything — for generic bundles (no hand header, Phase
D) the topo sort carries the full load.

**Q2 — does derivation reproduce the hand order? YES, as a valid
linearization.** The fontes include graph is fully populated
(headers declare their own edges — including exactly the edge
whose violation Q1 watched fail) and ACYCLIC (tsort clean). Hand
CAPITA order = valid topological linearization (0 violations).
Auditor check = "hand order valid against derived edges", NOT
order byte-equality; migration preserves the validated hand order
as tie-break so the byte-identical regeneration gate holds
trivially; new amalgams get pure derived order.

**Q3 — degenerate manifest accepted? NO (by inspection).**
via_capitis is read UNCONDITIONALLY (sprintf %s with the field, no
NIHIL guard = UB on NIHIL; silva_amalgama.c ~846). Latina inline
also unconditional — but that is CORRECT for house-tier bundles.
Phase D mechanism delta = one small allowance (via_capitis NIHIL →
skip verbatim-caput section), protected by the byte-identical
silva.c regen porta.

Shell gotcha: the session shell is zsh — unquoted $VAR does NOT
word-split (clang got 8 object paths as one arg); ${=VAR} forces
it. Scripts themselves are bash and unaffected.

## 2026-07-21 — AMALGAMA Phase A RELATIO (fructus edges + topo)

AedilisCaput gained `inclusa` (lazy Xar of resolved include vias;
NIHIL = never walked / directive-free). Recording: visa_capitum now
stores the stable AedilisCaput* (was NIHIL) so the walk finds the
including caput for free; edges recorded BEFORE the dedup/vendor
skips (an edge to an already-seen header must not be devoured —
pinned). Capita-only per the Phase 0 result (bodies order-free).

aedilis_capita_ordinare = batch Kahn: each round emits every ready
caput in discovery order (deterministic tie-break); dependency
outside the capita set counts as satisfied; a progressless round
refuses loudly with ALL cycle members named. Manifest: capita carry
<inclusio via="..."/> children.

Test net: fixture edge beta→gamma (chosen so every existing count
stays untouched; also covers the recorded-despite-dedup case since
gamma is already seen via lib/alpha.c when beta.h walks); 3-file
cycle scope (cyclus_a ⇄ cyclus_b); pins: exact topo order
[alpha delta librum gamma epsilon beta], alpha inclusa NIHIL,
cycle refusal naming both members, manifest inclusio round-trip.
First-run green.

Gates: probatio green; PORTA 119/119 (156s) on the new schema;
speculum consumer green (generator awk unaffected by child
elements, both probationes pass). Engine-parity proof: old-vs-new
binary emit BYTE-IDENTICAL closure parts for the wearer (62
entries) — the bundle's 78-vs-80 plagulae delta vs the memory note
predates Phase A (point-in-time number at 9bf8c7b), not a schema
effect.

## 2026-07-21 — AMALGAMA Phase B RELATIO (emitter flags + auditor)

CLI: --partes (fructus TSV: O/C/S/V), --aristae (edge dump),
--ordo (topo order, cycle = refusal exit 1). All return before
manifest emission (no side effects, --enumerare precedent). The
three amalgamator manifests gained --enumerare (CV/OV/CP/OP TSV
from the hand arrays — machine-readable truth from the artifact
itself; survives Phase C as a live loop-closure check). All three
amalgams regenerate BYTE-IDENTICAL with the edit (git clean).

tools/amalgama_auditor.sh = the Phase B product (eyes-tool,
differentia-mode, exit 0 unless operational): per project runs
amalgamare.sh (own gates), dumps hand lists, derives the union of
--partes over the OV+OP roots, buckets CONSENSUS/DERIVATA-SOLA/
MANUS-SOLA, validates the hand capita ORDER against derived edges.

**AUDIT VERDICT (first full run)**:
- ZERO MANUS-SOLA anywhere — aedilis sees everything all three
  manifests carry. Hand orders = valid linearizations ×3.
- silva: EXACT modulo one lane (latina.h = the mechanism's special
  inline, not a file-list entry). Corpora 23/23.
- tessera: derived-only lib/chorda.c + chorda.h = the DELIBERATE
  type-only exclusion (TesseraChorda owned by tessera.h; body dead
  weight dropped by hand). File-level dead-code policy the snippet
  consumer must be able to express.
- officina: derived-only silva/amalgama/silva.{h,c} = the
  hospes-duplex structural dependency (handled via PROOEMIUM, not
  file lists) + officina_indicium.h = public-header ownership lane
  (officina.h covers the indicium API).

**Phase C hinge**: findings shape the snippet format — derived
lists need per-file HAND OVERRIDES (exclude-body: tessera chorda;
external-dependency: officina silva.h; the latina lane stays
mechanism-special). Migration = snippet + small exclusion policy
in the manifest, not blind list replacement.

Auditor first-run crop: stale bin/aedilis silently lacked the new
flags ([ -x ] existence check ≠ freshness) — auditor now ALWAYS
runs aedilis_struere.sh. The excubitor class strikes the very tool
built to audit staleness; noted with due irony.

## 2026-07-21 — AMALGAMA Phase C RELATIO (migration of the three)

**All three amalgam manifests now consume generated lists — every
amalgam BYTE-IDENTICAL through migration** (git diff empty on all
three amalgama/ dirs + latina datum; the strongest possible
migration proof, enabled by preference-seeded stable topo).

Shape shipped: tools/amalgama_fontes_generare.sh emits
fontes_generata.h (four AmalgamaPlagula arrays, uniform names
CAPITA/CORPORA_VENDICATA/PROPRIA) next to each manifest;
amalgamator.c replaces ~60 hand lines with one #include; policy
lives in fontes_politica.sh per project (radices glob + exclusa
with named causes + servanda/excludenda macro names per basis —
the macros themselves stay in amalgamator.c, so the compiler still
enforces the pairing). Order: capita = stable Kahn (preference =
prior snippet, else --enumerare of the current binary = migration
seed); corpora = preference order (order-free, Phase 0); emitted
order re-validated against edges before write (defense).

Policy classes the audit predicted, now expressed: tessera
chorda.{h,c} = type-only exclusion; officina silva/amalgama/{h,c}
= external architectural dependency + indicium.h = public-header
ownership; silva sceleti/imparilis = fixture tables never
amalgamated; latina.h = mechanism lane (generator-global).

Hygiene (desideratum 01KY2P5X): newest_header ABI guard added to
silva + officina drivers (tessera's precedent); censor gate added
to tessera (officina's shape). All three drivers VERIFICATUM.

Post-migration auditor: MANUS-SOLA empty x3, orders valid x3,
DERIVATA-SOLA = exactly the seven documented lane entries. The
loop is CLOSED: --enumerare now prints the generated lists, so
every auditor run compares the consumed truth against fresh
derivation — drift clamat.

Steady state: add an include/new fontes file → regenerate snippet
→ amalgamare gates verify. The hand-maintained surface is now
pure policy with named causes.

## 2026-07-21 — excludenda harvest (rung 2 of the ladder)

tools/amalgama_excludenda_generare.sh: excludenda arrays now
COMPILER-HARVESTED to fixpoint, emitted as excludenda_generata.h
(same EXCLUDENDA_* macro names — policy mapping untouched); the
three manifests swapped ~190 hand-recorded names for one #include
each. bases_excludendae() joined fontes_politica.sh; friatio's
servanda stays hand (keep-only-one is policy, not a harvestable
fact).

**TWO-SIGNAL discovery** (the crop of the day): harvest-from-empty
needs more than unused-function warnings. friatio's servanda drops
fnv1a_literis/djb2 etc., so their CALLERS in tabula_dispersa hit
implicit-declaration ERRORS, not warnings — and those callers are
exactly what the hand lists had excluded. Signum A = unused
warning → exclude the function; signum B = implicit-decl error →
exclude the ENCLOSING CALLER (nearest preceding column-0
definition line). Compile failure with neither signal = loud
refusal (first version swallowed it and declared a false fixpoint
at zero names — silently-wrong caught by the vectis gate).

**VERDICT**: fixpoint in 4/7/7 rounds; harvested sets IDENTICAL to
the hand sets (tessera 34=34, silva 101=101, officina 105=105 —
set equality verified name-by-name) and all three amalgams
BYTE-IDENTICAL. (First comparison scared: "55 vs 101" — hand
arrays pack two names per line; the count was lines, not names.
Exit-code-law cousin: count the THING, not its container.)

Classifier: basis by longest original-name prefix; _-prefixed
static helpers by definition file (column-0 `name(` — the
no-space-before-paren form fired immediately: _format_duplex).

The M2 maintenance rule ("new consumer of an excluded fn → delete
its entry by hand") is retired: regenerate and the entry falls out
on its own.

## 2026-07-21 — AMALGAMA Phase D RELATIO (generic bundler) — ARC CLOSED

Fran's original use case ships: ./tools/amalgama_ligare.sh
<titulus> <fons.c>... → build/amalgamata/<titulus>/<titulus>.{h,c}
(generated, never committed — the consumer exports them). House
tier: API original, latina inlined, self-contained pair.

Mechanism delta = exactly the ~5 lines the Phase 0 spike predicted:
via_capitis NIHIL skips the verbatim-caput section; all three
existing amalgams byte-identical under the guard. The ligator
(tools/amalgama_ligator.c) builds a DEGENERATE manifest and feeds
the SHARED mechanism twice — capita-only run → .h (topo-ordered
concatenation), full run → .c — zero new emission code, S41
inherited free.

Driver refusals (all loud, all named): vendor in closure, textual
.c inclusion, Objective-C (proven firing on the fenestra closure),
absent/generated files, cycles, >512 entries. Gates per bundle:
full-severity standalone compile + consumer TU including only the
.h + nm symbol-set equality vs the union of individually compiled
objects (nothing lost, nothing invented).

**First-contact crop, S41 edition**: the very first bundle refused
on `_est_spatium` — a static defined in BOTH lib/selectio.c and
lib/stml.c. The class only amalgamation exposes (exire's struct-
field rename was the tessera-era sibling); fixed at source
(_est_spatium_selectoris), selectio green, FULL SUITE 103/103.
The bundler is already an instrument: every bundle run is a
cross-file static-collision audit of its closure.

Proof bundles: stml (9 capita + 9 corpora, 344KB) and json, both
VERIFICATUM. Named v2 futures (on pull): .m closures, vendor
passthrough, bundle-level renaming via the renamer extraction
(rung 3), stable-order preference for committed bundles.

## 2026-07-21 (evening) — harvest hardening under the first REAL new-vendor pull (silva+stml)

The annotationes chunk vendored stml+internamentum+selectio into
silva's amalgam — the first post-arc growth of a vendored set — and
it broke the harvest in four distinct, instructive ways:

1. **Classifier prefix-first was wrong.** chorda_internare* live in
   lib/internamentum.c; stml_quaerere* live in lib/selectio.c.
   Prefix-first filed them under the WRONG basis → exclusions landed
   in lists the amalgamator applies to a different file → never took
   effect → fixpoint stalled with "already known" names. Fix:
   definition-file grep FIRST (authoritative), prefix fallback.
2. **Signal B can cascade up LIVE chains.** Seed = stale hand
   SERVANDA (friatio kept only fnv1a; the new libs made the tabula
   literis path live). Signal B's premise "callers of dropped fns
   are dead-in-context" became false and the cascade swallowed
   stml_legere (a non_statica public!). Fix: PROTECTA guard — the
   harvest greps NON_STATICA from the manifest and REFUSES LOUD if
   any signal proposes excluding a protected name; the refusal
   points at the true seed. (Guard fired at gyrus 6 and led straight
   to the friatio line.)
3. **Signal A had a blind class**: self/mutually-recursive statics
   under excluded callers emit "-Wunneeded-internal-declaration"
   ("is not needed and will not be emitted"), not "unused function".
   Now both patterns harvest.
4. **Unused VARIABLES under excluded callers** (selectio cache,
   internamentum globals) — the mechanism drops functions only.
   Convention adopted instead of mechanism growth: singleton statics
   live INSIDE their accessor function (internamentum_globale
   restructured); wholly-dead subsystems drop at the POLICY level
   (exclusa_est lib/selectio.c, via retro documented). If a third
   exemplar appears, consider mechanism support.

Also: gyrus cap 10→30 with a monotonicity argument (lists only
grow, bounded by function count — the cap is a runaway backstop,
not a convergence bet); per-gyrus admonitiones/messis snapshots
kept in the station (the cascade was undebuggable from last-gyrus
state alone).

Plus a sibling tool birth: tools/silva_fontes_generare.sh — the 12
silva launcher snippets now derive from principals + the LIVE
fontes/*.c glob (a new module nobody #includes yet is invisible to
principal closures, and four launchers carried frozen glob
expansions from GRADUS-1; both variants break on the same event).
Principals persist in each snippet's "# principalia:" line.

Bootstrap note for future sessions: bin/aedilis links
silva/amalgama/silva.c. A failed amalgamare leaves a broken
committed silva.c → aedilis_struere fails → generators fail. Break
the loop with `git checkout -- silva/amalgama/silva.c` (HEAD is
always VERIFICATUM), then re-run the chain.

## 2026-07-22 — E3: aedilis verbs into the STML grammar

`/* aedilis: corpus lib/x.c */` → `/* <aedilis corpus="lib/x.c"/> */`
(verb-as-attribute; obiectum/corpus/vexillum unchanged as verbs).
The PURE MACHINE is untouched — the extractor in tools/aedilis.c
rebuilds the same "verbum arg" strings from the STML tree via the
amalgam's silva_stml_* API (stml was already inside the purity
boundary: config reading). Fixture table extractors unaffected.

TOMBSTONE pattern (first deployment): old-form "aedilis: ..." or
a malformed/ambiguous `<aedilis` now → loud refusal naming the
cure, machine refuses the file. Validated on live ammunition
within minutes: the porta caught THREE stragglers
(probationes/probatio_speculum*.c, probatio_vitrea_hospes.c) my
lib/include sweep had missed — under the old parser those would
have been silently accepted forever; under a silent new parser
their body declarations would have silently VANISHED from
closures (link failures far from the cause). The tombstone
converted both failure modes into a named one-line cure.

Gates: derivation parity 4/4 TUs byte-identical (corpus chains +
obiectum chain), PORTA AEDILIS 119/119, root 103/103. Alien
elements (nid/intentio/tolera) pass through the extractor
untouched — headers can now carry mixed annotation families
above the same unit.

## 2026-09-02 (night) — --corpus: one run for a whole directory

The silva corpus tests fetched each file's include closure through
`bin/aedilis <fons> --partes` in a popen, 156 times per test, three
tests per suite run; sampled, that was 26-49% of their wall time in a
blocking read. Each run parsed every header in the closure with silva
afresh — derivare dedups headers within a scope (`visa_capitum`) but
the extractor cached nothing across scopes, so a header in 156
closures was parsed 156 times. Now `--corpus <dir> --partes` derives
every `.c` in the directory in one process, name order, sections
`F<tab>via` then the usual O/C/S/V rows, and both modes go through
`_extractor_memor`: path → what `_extractor_silvae` returned, kept in
the main arena (derivare only reads the Xars, never mutates). A
refused source prints `RECUSAT<tab>causa` under its section and the
run exits 1 at the end; consumers treat an empty section as loud.
Proof: single-file output byte-identical to a pre-change snapshot for
all 156 lib sources, and every corpus section identical to the same
snapshot; 2.6 s for the directory against 18 s as separate runs.
Refusals: `--corpus` without `--partes`, a positional with `--corpus`,
an unreadable directory. Consumer side: `apparatus_clausuras_petere`
in silva/probationes/apparatus.c.

## 2026-09-25 — materia/fontes becomes an include root (silva-migratio T13a)

`aedilis.stml` never listed `materia/fontes`: every materia header was
classified `S` (system) and its body never joined a closure — for silva's
amalgam derivation and for every materia client alike. Added the root,
and a `corpus` annotation on `materia_arbor.h` for the comparator body
that has no header of its own. Of the 40 generated manifests in the
house only silva's amalgam manifest moved; the rest are byte-identical
(clients get materia through their own build scripts, not aedilis).
`aedilis.stml` is still covered by no gate (portae_debitae: INTECTA).

## 2026-09-29 — quoted includes resolved nowhere are NAMED (fabrica P1)

The 09-25 materia/fontes gap (above) was the general class, not a one-off:
an unresolved `#include "x.h"` is filed as a system header, so a manifest
whose headers live outside `<inclusa>` is silently incomplete. Measured
for the fabrica spec v2: briar 15 such includes (manifest 27 objects vs
79 linked), spectator 9, silex 2. silva has carried the include form since
b5e9a8f (`est_angulata`); aedilis never read it.

Change: `AedilisExtractor` gains `Xar** angulatae_out` (b32 per directive,
NIHIL = form unknown → the old rule). The fruit gains `inresolutae`
(quoted includes resolved nowhere); the manifest gains a section of that
name ONLY when non-empty (clean roots' manifests stay byte-identical);
`bin/aedilis` prints `AEDILIS CAUTIO: inclusio citata inresoluta ...` to
stderr, exit code unchanged (phase-A decree: report, never refuse — the
fabrica judges).

Deviation from plan 1a P1 Step 2 (which said the entry leaves
`systemata`): it STAYS in `systemata` too. Step 1 found no reader of the
manifest file's sections (speculum copies it whole), but ~12 consumers of
`--partes` (amalgama_fontes_generare/ligare/auditor, silva.py closures,
arbor/computus/diagnostica, speculum, census_recensere, briar runner...),
and speculum keeps every row that is not `S` — a new row class would leak
header names into its closure, and moving entries out of `S` could reorder
rows the committed amalgam manifests derive from. So `--partes` and
`systemata` are unchanged; `inresolutae` is a named subset.

## 2026-09-30 — `compilatio`: per-source compile flags (fabrica T8)

New aedilis.stml section, mirroring `<vendor>`:
`<compilatio><fons via="lib/sigillum.c"><vexillum! (>-O2</fons></compilatio>`.
The generated script's `compilare` takes an optional third argument
(`clang $VEXILLA $INCLUSA ${3:-} -c`), and the object NAME carries the
flags: `lib__sigillum__O2.o` (non-alphanumeric runs collapsed to `_`).
Why the name: objects in build/aedilis/obiecta are shared by name and
`vetustum()` is mtime-only — adding a flag would otherwise leave the old
-O0 object "fresh" forever. A different name makes a flag change a
different object; nothing to reason about. The old `lib__sigillum.o`
stays for any script generated before the rule.
Measured before choosing scope: sha256 over 46 MB 0.654 → 0.233 s
(2.8×); fabrica celer 2.65 → 1.37 s with sigillum alone, ~1.1 s with
every object -O2 (not worth the scope). Plant (renaming disabled) → the
three naming assertions red, flag/untouched-source assertions green.
Canon: aedilis.canon gains `compilatio` (reuses the global `fons`);
canon_examen checked live against a scratch copy with an unknown child.

## 2026-10-02 - gate: per-run clang -MM memo (274 s -> 203 s)

Measured the aedilis gate (tools/aedilis_porta.sh, 199 tests, serial)
with an instrumented copy: derivation 67 s, build 10 s (objects cached -
my "every header per object" guess was wrong), run 51 s, --differentia
141 s. --differentia re-derives and runs one `clang -MM` per source in
the closure: 2,729 invocations across the gate for only 201 distinct
sources. New option `--memoria-oraculi <dir>`: the raw -MM output per
source is stored under a path-derived key and reused (only successful
output stored). Within one gate run the tree is frozen and the flags
fixed, so a source's -MM cannot change; across runs it can - the gate
makes a FRESH dir per run (mktemp, trap rm). Proof: --differentia
output of all 199 tests byte-identical with and without the memo (153 s
-> 74 s); plant - a wrong memo entry for lib/xar.c surfaced as
"ORACULUM SOLUM: include/caput_fictum.h", so the memo is really read
and must never outlive a run. Remaining: derivation runs twice per test
(gate phase 1 and inside --differentia), and the loop is serial -
parallelism collides with the shared object cache (slice 2).

## 2026-10-12 - closure cache keyed by the EXTRACTOR's digest (circulus commissionis T5, P1)

- **Before:** the key of the thesaurus `build/aedilis/obiecta` was
  `sigillum(BINARY bytes ‖ aedilis.stml)` in both bin/aedilis and bin/fabrica.
  Any rebuild of bin/fabrica (which now links crusta, materia, portae and
  silva) made every closure cold. Measured: owed gates after a
  comment-only edit to lib/portae.c took 41 s cold against 5.5 s warm.
  The two tools also never shared a cache.
- **Now:** key = `sigillum("extractor:" ‖ digest ‖ aedilis.stml)`, where
  `digest` is the declared `aedilis` action's digest EMBEDDED AT BUILD
  TIME:
  - bin/aedilis uses its own provenance (`provenientia_aedilis`);
  - bin/fabrica uses a new provenance record `extractor`, written by
    tools/fabrica_struere.sh with `provenientia_scribere.sh extractor
    bin/aedilis aedilis` on both passes and linked through
    `<aedilis obiectum>` in tools/fabrica_ansae.c.
- **Results:**
  - both tools report the SAME key (`--clavis-thesauri` /
    `clavis-thesauri`), so the cache is shared;
  - an edit outside the extractor keeps the key: 4.8 s after the same
    lib/portae.c rebuild;
  - an edit to lib/aedilis_silva.c changes it, and restoring the file
    brings the old key back.
- **Why build time and not runtime:** a digest computed at runtime from
  the SOURCES would describe code the binary may not contain yet (source
  edited, judge not rebuilt). The cache would then store old-code results
  under a new-code key. The embedded digest always matches the compiled
  code.
- **Why the `aedilis` action** and not a new `extractor_aedilis` action as
  the spec said (Fran chose a declared action, option (a)):
  - its digest already covers the extractor (lib/aedilis*.c, silva), and
    over-covers only the small tools/aedilis.c front end;
  - bin/aedilis already embeds it;
  - a new generator writing a provenance file would have been judged
    stale after every commit, because provenance carries the HEAD
    commit.
- **Where the helper lives:** `aedilis_thesauri_praefixum` is in
  lib/aedilis.c, NOT lib/aedilis_silva.c, because the latter would have
  pulled the silva amalgamation into every root test link (and into the
  uuidtext log cache). Malformed or "ignotum" digests (bootstrap) fall
  back to the old binary key, and the two kinds of key are domain-tagged
  apart.
- **Gates and plants:**
  - probatio_aedilis_praefixum: 4 sections, 32 assertions;
  - fabrica fumus XLV: the live bin/aedilis and bin/fabrica are
    different binaries with the same digest-based key;
  - plants III went red, then green: fabrica keyed by its binary again;
    the digest key mixed with the binary; uppercase hex accepted.
- **Caught by the fresh-clone check (frigida_probare) during the T6
  merge:** in a COLD tree, pass 2 of fabrica_struere.sh wrote the
  `extractor` provenance strictly. `bin/fabrica digestum aedilis` failed
  because bin/aedilis's manifest (build/aedilis/aedilis/manifestum.stml)
  doesn't exist during bootstrap, so fabrica, compilator and radix all
  failed (rc 2). Fix: that line is ALWAYS tolerant, so "ignotum" falls
  back to the binary key, the designed bootstrap behaviour; the key is
  an optimisation, not a truth. None of the slice's gates could see
  this, because they all run in warm trees. That is exactly what the
  fresh-clone check is for.

## 2026-10-13 - `--radices`: one source of include roots (cursores ad gradus T6)

`bin/aedilis --radices` prints aedilis.stml's `<inclusa>` roots, in
order, one per line, read by aedilis_configurationem_legere (not grep).
tools/vexilla.sh `vexilla_radices PRAEFIXUM` turns them into
RADICES_C89 (-I flags, relative or prefixed); tools/cursor_communis.sh
uses them when the caller sets no INCLUDE_FLAGS. Converted:
compile_tests.sh (was a hand SUBSET, 8 of 32 roots - now the SAME roots
the probationes_radicis members compile with), compile_tools.sh (3 of
32), silva/haruspex.sh (two hand lists; keeps one named extra,
-I$RADIX_DIR, the generated TUs include 'silva/fontes/x.h'), and the
eight tool scripts T2-T4 had given hand lists. The other 118 scripts
with hand -I are named debt in tools/radices_manu.tsv (via, causa) and
gate vexilla VI is a ratchet: a script with hand roots NOT in the table
is red, a table row whose script has none is red - the table only
shrinks. aedilis_struere.sh stays hand (it builds bin/aedilis itself).
Plants IV red (--radices off, helper empty, hand root re-added, row
removed). The test came after the CLI this time - the plant is the red.

## 2026-10-22 — `--enumerare --plures <lista> [--manifesta <dir>]` (batch mode)

Why: the `generata` gate (= `bin/fabrica iudicare -plenus -omnia`) costs 14-20 s in a warm tree but 60-180 s in secunda/quarta. There the time is memo misses on generators with broad inputs, and the biggest, `fragmentum_compile_tests` (38 s), was `compile_tests_fontes_generare.sh` calling `bin/aedilis --enumerare` once per source: 381 processes. `amalgama_excludenda_generare.sh` (`excludenda_silva` 15 s) had the same loop, one process per silva source.

What: `--plures` reads sources (one per line) and computes every closure in ONE process with the extractor (per-run memory + thesaurus) shared. Each source's derivation gets its OWN piscina, destroyed after the source; the extractor keeps its memory in its own long-lived piscina and ignores the call's (lib/aedilis_silva.c), so this is safe. One piscina for all would peak at 1.18 GB; per-source piscinae peak at ~300-380 MB. Output = the concatenation of the single-source `--enumerare` outputs in list order. `--manifesta <dir>` writes `<dir>/<path with / -> __>.stml`, the name the scripts used. The single-source path's CAUTIO lines (unresolved quoted includes) are reproduced per source.

Parity (380 sources, the compile_tests list): stdout identical (9927 lines), stderr identical, all 380 manifests identical except the `generatum` timestamp (which differs between any two runs). Warm 35.0 → 2.5 s; cold (empty thesaurus) ~35-38 → 13.2 s. `fabrica iudicare -plenus` regenerated compile_tests_fontes_generata.sh, excludenda_generata.h and the 41 other aedilis-dependent artifacts: all 43 RECENS ("regeneratio congruit"). Read-trace memo is unaffected: the list is a mktemp path (absolute, outside the tree), which fabrica's lectiones collector skips.

Guard: tools/aedilis_porta.sh checks `--plures` = per-source calls (stdout + manifests, ignoring `generatum`) on 5 entries: simple, Objective-C-dependent (vicus), a tool, stml, and a duplicate. Plant (each source's first object skipped) → "FRACTA (plures)"; restored → bona.

Not converted: `amalgama_fontes_generare.sh` (uses --partes/--aristae, not --enumerare) and `fontes_generare.sh` (1-3 sources per call, little to gain).

Next layer (profile of the batch): silva lexing (`silva_lexare_cruda`), hash-table inserts and allocation in extraction, plus `clang -MM` for .m files.

## 2026-10-22 — `--plures` extended to `--partes` / `--aristae` (+ `--partes-ad` / `--aristae-ad`)

`amalgama_fontes_generare.sh` (fontes_silva / fontes_officina / fontes_tessera) ran aedilis TWICE per root, once with `--partes` and once with `--aristae`, with no `--thesaurus`, so every process was cold: silva's 23 roots took 46 processes and ~20 s; `fontes_silva` was 31 s in a cold secunda generata run.

- Output formats moved into single-definition appenders (`_obiecta_appendere`, `_partes_appendere`, `_aristas_appendere`, `_effusionem_emittere`). The single-source modes and `--corpus --partes` print through them, so the bytes cannot drift. Checked against main's pre-change bin/aedilis: --enumerare/--partes/--aristae on 4 sources and `--corpus silva/instrumenta/principalia --partes` (1640 lines), 0 differences.
- `_plures_currere` derives each source ONCE and serves every requested mode from the same fructus. A mode with `--partes-ad` / `--aristae-ad` goes to its own file (accumulated, then one filum_scribere); at most one mode may go to stdout.
- silva roots, the old loop against one `--plures --partes --partes-ad … --aristae --aristae-ad … --manifesta …`: 20.4 → 1.6 s; partes (858 lines), aristae (1472 lines) and 23 manifests identical (manifests ignoring `generatum`); no stdout/stderr. `fabrica iudicare -plenus` after switching the script: 43 RECENS, including the three fontes_generata.h.
- Guard in tools/aedilis_porta.sh extended: the batch with -ad files equals single --partes/--aristae calls. Plant (aristae routed into the partes buffer) → "FRACTA (plures partes/aristae)"; restored → bona.

## 2026-10-23 - `--nexus` and per-variant `-MM` oracles (testa-ios T3)

- **`--nexus`** prints the closure's link flags one per line (rules from the
  `nexus` section, in object order, then annotated flags, deduplicated). It
  is the same list the generated struere.sh puts on its link line: that
  loop moved into the public `aedilis_vexilla_nexus()` and the script
  writer calls it. Regenerated pictor's struere.sh is byte-identical.
  First consumer: `tools/ios/app.sh` (frameworks of `testa_ios`).
- Why not an `N` line in `--partes`: the silva conflator REFUSES unknown
  part kinds (`genus partis ignotum`), so every closure with a framework rule
  would have broken it. A separate opt-in flag has no old readers.
- **`<oracula>`** in aedilis.stml: `.m` sources get their headers from
  `clang -MM`, and plain clang only sees the macOS SDK, so `#import
  <UIKit/UIKit.h>` failed and aedilis refused `lib/testa_ios.m` as
  "plagula imparsabilis". `aedilis_oraculum_eligere(configuratio, via)`
  picks the rule whose variant is the file's base-name suffix (`_ios`), else
  "clang". A rule missing `varians` or `mandatum` refuses the whole config
  (fixture `probationes/fixa/aedilis_oraculum_mancum/`); a plant that
  skipped it instead went red.

## 2026-10-30 — link kept when its signature is unchanged (budget B1 E10)

The aedilis gate (446 tests) and the instrumenta gate (161 programs)
re-ran every generated `struere.sh` in full, and the final `clang ...
-o` always relinked, even when nothing had changed. The generated
script now carries the link inputs as `NEXUS_OBIECTA=( ... )` plus
`NEXUS_VEXILLA`. When `AEDILIS_NEXUS_SERVARE` is set, the link is
skipped if `nexus_signum` (the compile and link flags, plus `stat -f
'%N %i %m %z'` of every object and of the binary) matches
`<binary>.nexus`, written right after the last successful link.

Why identity and not `-nt`: aedilis restores objects from its
thesaurus, so an object can come back with an OLD mtime while holding
different bytes than what was linked. `-nt` would keep a stale binary.
The inode changes on any replacement. Planted: dropping `%i` makes
the gate's "same mtime, new inode" check reuse the binary (1110 instead
of 1010).

Opt-in on purpose. Only the two gates export the variable. Real tool
builds (struere actions, installers) link every time, exactly as
before, and never write a `.nexus` file. The script also regenerates
on every gate run (timestamp in the header), so "binary newer than
script" could never work; that's why the signature file exists.

Not done: the constant provenance stamp from the E10 idea. The stamp
source (`build/fabrica/provenientia/<prog>.c`) is rewritten only by
real builds (`tools/provenientia_scribere.sh`), not by the smoke test,
so it only recompiles programs whose real binary was rebuilt. Real
provenance stays covered by probatio_provenientia.c and fabrica-fumus
X.

Measured (load ~10): instrumenta 76 → 59 s, aedilis 162 → 108-128 s
(second runs).

## 2026-10-31 — existence probes memoized per derivation (budget B2 I1)

`_existit_sub_radice` resolved every include against every -I root, and
again for each source that includes it. Each probe was a stat() plus a
fabrica read-log line: porta_aedilis's book had 3.8 M lines for 17.9 k
unique paths; each silva corpus book 730 k for 10.5 k. Now a
via → exists table lives for ONE `aedilis_derivare` call (a thin public
wrapper around the old body, renamed `_derivare_interne`). The first
probe of a path still stats and still writes its book line, so fabrica,
which dedupes by first occurrence, sees the same set in the same order.

Scope decision: the analyst proposed per-PROCESS. That's wrong for
fabrica, which keeps one configuration for its whole run, derives
closures lazily, and lets generators create headers between derivations.
A per-process cache would keep reporting a generated header as absent.
Per-derivation is safe: nothing writes files during a single derivation.

Measured (`--corpus lib --partes`, warm thesaurus): 28.4 → 11.3 G
instructions, 5.35 → 2.8 s, book 721 k → 213 k lines; stdout IDENTICAL;
the book's first-occurrence order is IDENTICAL once thesaurus record
paths are excluded (their names include the aedilis binary hash, so the
new binary misses once, cold).

New test section "exstantia per derivationem" (probatio_aedilis, temp
radix in the credo area): derive with fons/nusquam.h absent, create it,
derive again; it must resolve. Plant: a long-lived per-process cache →
FRACTA at the second derivation. (A first plant variant that never reset
the cache crashed with SIGBUS instead, because it pointed into a freed
section pool; that's red, but not the assertion, so it was redone with
its own pool.)

## 2026-11-02 — budget B2 J6: commissum once per process / from the gate

`_commissum_obtinere` used to `system("git rev-parse --short HEAD")` twice
per derivation (manifest + struere.sh), ~29 of ~39 ms, ~611 derivations
per merge. Now: `AEDILIS_COMMISSUM` from the environment if non-empty,
otherwise git once, memoized in a static buffer. The value only lands in
comments (manifest `commissum=`, struere.sh header), never in a verdict.
Measured on probatio_xar: 48 -> 7 ms per derivation with the variable set;
outputs byte-identical apart from `generatum`.

Gate trap worth remembering: fabrica's EFFECT analysis of a gate script
(crusta/effectus.sh -clavis) decides whether the transit receipt can be
saved. My first guard (a) `sed` on build/aedilis/probatio_xar/struere.sh
-> "ingressus build/ sine domino", (b) `git rev-parse` in the script ->
"index et obiecta .git" ignotum, (c) `env -u` -> "mandatum ignotum".
Each silently costs the gate its receipt ("transitus non servatus") while
staying green. Fix: the gate gets HEAD from ONE aedilis derivation
written with `--exitus` into a mktemp dir (temp paths are skipped), sets
`AEDILIS_COMMISSUM= ` (empty = unset in the C) instead of `env -u`.
Check any gate-script edit with `crusta/effectus.sh -clavis <script> |
grep '^ignotum\|^dominus'` — aedilis_porta.sh must stay at 0.
instrumenta_fumus.sh already has 15 unknowns (never saves transits), so it
just calls git once.

Plant: env path copies a constant ("deadbeef") instead of the variable ->
"FRACTA (commissum)". Possible follow-up: a light HEAD resolver in lib/git
(git_aperire loads all pack indices eagerly today) so aedilis needs no git
fork at all.

## 2026-11-02 — budget B2 J7: emitted vetustum() compares the newest header once (lib/aedilis.c)

The emitted struere.sh used to test every header in $CAPITA against
every object (`for c in $CAPITA; do [ "$c" -nt "$obj" ]`): ~1 M `-nt`
tests per aedilis gate in the all-fresh case (probatio_vicus_iussa: 153
objects x 163 headers). Now the script finds the newest header ONCE at
the top (`_recens`) and vetustum() makes one comparison. Equivalence
('some header newer than obj' <=> 'newest header newer than obj'),
including the edges: a missing header never becomes the newest unless
all are missing (bash `-nt` is true when only the first file exists), and
then `[ missing -nt obj ]` is false, as before; empty CAPITA is guarded
by `[ -n "$_recens" ]`. probatio_vicus_iussa warm run: 150 -> 41 ms, same
decisions (0 recompiles). No committed file carries this emitter output
(the GENERATUM fontes_generata scripts come from a different emitter), so
nothing to regenerate.

New gate case in tools/aedilis_porta.sh: aedilis emits probatio_xar's
script into a mktemp dir (--exitus/--obiecta), closure objects copied
with `cp -p`; unchanged -> 0 recompiles, a missing header prepended and a
fresh header appended to CAPITA -> all recompile. Plant `-ot` in the
newest-header loop -> 0/7, FRACTA.

Plant mechanics trap: bin/fabrica links lib/aedilis.c, so a plant there
makes fabrica stale -> `fabrica sanare` refuses (exit 2) -> silva.porta
falls back to the raw gate WITHOUT rebuilding bin/aedilis -> "porta cum
planta VIRIDIS" (a false mute gate). Plant with a callable gate that runs
./tools/aedilis_struere.sh and then silva._porta_cruda('aedilis').

## 2026-12-12 - aedilis knows its host (fabrica on Ubuntu)

Fran approved two host-keyed facts in aedilis.stml, so that the build
tool gives the right answer on Linux and Windows without every caller
passing a flag. About ninety scripts call `bin/aedilis` bare.

- `aedilis_hospes()` names the system aedilis itself runs on: "macos",
  "linux", "windows", else "posix". Compile-time.
- `<variantes praelatio="macos posix" linux="posix" windows="windows"/>`:
  an attribute named after the host replaces the common preference
  there. `--varians` still beats both. Before this, a bare call on
  Ubuntu chose `memoria_processus_macos.c`.
- `<regula hospes="linux">` in the `nexus` section: the rule counts only
  on that host. With no `obiectum` its flags go to every link; that is
  how Linux gets `-lm` (macOS keeps the math functions in its system
  library). The flags travel as annotated link flags, so they appear in
  the manifest and the script the same way.
- Generated build scripts use bash arrays and about thirty install
  scripts run them as `sh build/aedilis/X/struere.sh`. On Ubuntu `sh`
  is dash and stops at the first array. The generated script now
  re-runs itself under bash when it finds it is not in bash. This adds
  one line to every generated script on every host; the first two
  changes leave Mac output as it was.

With these, `./tools/aedilis_struere.sh` and `./tools/fabrica_struere.sh`
run unmodified on Ubuntu 24.04 (clang 18) and `bin/fabrica iudicare`
judges `bin/fabrica` fresh. Not tried yet: `fabrica sanare`, any gate
through `fabrica probare`, and the other house tools. Generated scripts
call `clang` by name, so Ubuntu needs clang; the port sweeps use gcc.

## 2026-12-30: a tie recompiles

Generated `struere.sh` scripts asked "is the source newer than the object?".
On the Mac they run under bash 3.2, whose `-nt` compares whole seconds: a
source or header changed in the same second as the compile looked "not
newer", the old object stayed, and a program could mix two struct layouts
(seen after a quick commit switch; earlier hits in issues 00449 and 00517).

Now the question is turned round: keep the object only if it is newer than
its source and than the newest header. The hand-written scripts have done
so for months (`nt-aequalitas` lint); the generated one was the exception.
Vendor files the same. Price: a file compiled within the second of its last
edit is compiled once more on the next run.

Gate: `aedilis_porta.sh`, "caput recentissimum", two new cases (source tie
with an empty header list, header tie). Not covered: tools that restore an
OLDER time on purpose (`cp -p`), which no time comparison can see.
