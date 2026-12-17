<!-- issue 00080 | source: tabularium 01KYJQ7THMCM2YEVJ7JZFG5R8K | written 2026-12-15 -->
# Fluxus of forms: a provenance lattice as a framework - five analyses from one foundation

slug: fluxus-provenance-lattice-framework
tabularium id: 01KYJQ7THMCM2YEVJ7JZFG5R8K
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-27   last event: 2026-07-27
tags: silva, examen, fluxus, visio, lint, annotationes
within: none
blocked by / blocks / follows / relates to:
  - extends: Comment annotations: C89 with deep types (a TypeScript-shaped vision) [parked work, parcatum = parked] (01KXTX7FA3261E985ASTS74MFG)
  - fulfils: examen: a 'servat' (retains) contract - pointer lifetime (stack/arena) as the second member of the contract family [wanted, apertum = open] (01KYCVNJ0HJ77TJ5HQJVK45P9W)
  - is extended by: Fluxus intervals (step 2): interval analysis over the CFG - the framework's quantitative domain [wanted, impletum = fulfilled] (01KYMBTDGPKWFNADGC01GTN8PR)
other fields: {"signatura": "Fable 5"}

## Description

From a conversation 2026-07-27 after code 80. The 'CFG step 2' arc for villa/62 builds not one rule but a FRAMEWORK: a small finite lattice per variable, classification at DEFINITION events (FLUXUS-1 already carries: variable/kind/node + DEFINITIO_LOCI for escape), join at confluences, query at USE sites. Change the lattice, and new analyses are cheap.

NEXT STEPS (nearly free after forms):
1. Clock provenance {EX_HOROLOGIO, ALIA} [from the clock / other] - a ROOT fix for the i64 family: subtracting two clock values into a signed type fires AT THE DECLARATION, before any comparison. The memory rule 'time differences are signed' becomes the machine's.
2. The string trap {EX_CHORDA, ALIA} [from a chorda / other] on character pointers - chorda.datum to strlen/printf %s = a latent fault caught today only by review.

WITH ONE NEW MECHANISM (edge refinement - TRUE/FALSE edges in FLUXUS-0 are ALREADY TYPED, unused):
3. NULL discipline {NIHIL, NON_NIHIL, FORTASSE} [null / not null / maybe] - dereference before the guard.
4. Resource typestate {APERTUM, CLAUSUM} [open / closed] - double close, use after close, a leak on early return (tcp/http/processus).

STRATEGIC: the annotations layer (01KXTX7FA3) has always lacked a half - declarations without a prover. Fluxus is intra-functional; annotations = the inter-procedural glue ('this function returns clock time') - true gradual typing: annotations declare, fluxus proves, all erasable. The same pattern as servat/pointer lifetime (01KYCVNJ0H).

Why this house uniquely bears it: ZERO threads (an analysis is never invalidated by concurrent mutation) + the calibration ritual (specimens before the predicate + a corpus of 228 sites as a measured regression).

Honest limits: nothing inter-procedural without annotations, no heap shape, aliasing = escape-to-unknown only.

## Notes

- 2026-07-27: THE FIRST STEP SHIPPED the same day the framework was named (commit 9cff786): a fixed point of forms over FLUXUS-1 is live - FluxusEventum carries fons_valoris [value source] + forma, blocks carry vectors of forms, lattice join, permanent escape, a two-phase plan of candidates. Code 80 carries the variable's form; 62 subsumed. Census 228 -> 18 -> triage: a network fault (01KYJS4YKW), a cloned stock (01KYJS5KPH), 12 tolerate-candidates. The framework is now proven - the following lattices (clock, string, NULL, typestate) come by swapping the classifier and the lattice; edge refinement (NULL) needs one new mechanism.
- 2026-07-27: TRIAGE DONE (commit ad03d57, Fran's decision: annotate): 11 tolerates with invariants verified and NAMED in the reason - the annotations layer did its exact job (an exception machine-proven, human-documented, at the site itself). The grey site flatura:540 resolved (an early guard excludes wraparound). Final census: 5/3 = pure intended residue (the http fault + the generators' stock), IRRITUM [void] 0. A full circle: framework born (morning), found a fault (census), triage (reading sites), annotation (tolerate), residue = only the board's own items. A side FINDING: a tolerate silently vanishing when there is an angle bracket in the reason (01KYJTRPCX).

## Original (Latin)

titulus: Fluxus formae: reticulum provenientiae ut compages - quinque analyses ex uno fundamento

corpus:

Ex colloquio 2026-07-27 post codicem 80. Arcus 'CFG gradus 2' pro villa/62 non regulam unam aedificat sed COMPAGEM: reticulum finitum parvum per variabilem, classificatio ad eventa DEFINITIO (FLUXUS-1 iam fert: variabilis/genus/nodus + DEFINITIO_LOCI pro effugio), iunctio ad confluentia, quaestio ad sedes USUS. Reticulo mutato, analyses novae viles.

GRADUS PROXIMI (prope gratis post formas):
1. Provenientia horologii {EX_HOROLOGIO, ALIA} - sanatio RADICIS familiae i64: subtractio duorum valorum horologii in typo insignato flagrat AD DECLARATIONEM, ante omnem comparationem. Regula memoriae 'differentiae temporis signatae sunt' machinae fit.
2. Decipula chordae {EX_CHORDA, ALIA} in monstratoribus characterum - chorda.datum ad strlen/printf %s = vitium latens hodie solum recensione captum.

UNO MECHANISMO NOVO (refinatio marginum - margines VERUS/FALSUS in FLUXUS-0 IAM TYPATI, inusitati):
3. Disciplina NIHIL {NIHIL, NON_NIHIL, FORTASSE} - dereferentia-ante-custodiam.
4. Typestate opum {APERTUM, CLAUSUM} - clausura duplex, usus-post-clausuram, effluvium in reditu praecoce (tcp/http/processus).

STRATEGICUM: stratum annotationum (01KXTX7FA3) dimidium deesse semper habuit - declarationes sine probatore. Fluxus intra-functionalis est; annotationes = glutinum inter-procedurale ('functio haec tempus horologii reddit') - typatio gradualis vera: annotationes declarant, fluxus probat, omnia erasabilia. Idem exemplar servat/vita monstratorum (01KYCVNJ0H).

Cur domus haec singulariter fert: fila ZERO (analysis numquam a mutatione concurrente invalidatur) + ritus calibrationis (specimina ante praedicatum + corpus 228 sedium ut regressio mensurata).

Limites honesti: nihil inter-procedurale sine annotationibus, nulla forma acervi, aliasing = effugium-ad-ignotum tantum.

## Audit (2026-12-15)

verdict: partly done
evidence: the foundation is built: silva/fontes/silva_c89_fluxus_datorum.h
  carries FluxusForma (FLUXUS_FORMA_IGNOTA / SUBTRACTIO / ALIA /
  MIXTA, lines 80-84) and a forma field on events (line 117); code 80
  EXAMEN_CODEX_SUBTRACTIO_COMPARATA (silva_c89_semantica.h:446) and
  the interval step (code 81 EXAMEN_CODEX_CONTRACTUS_INTERVALLI_VIOLATUS,
  :455, ticket 01KYMBTDGP fulfilled) exist. Of the four named next
  lattices, none was found as its own analysis: no clock-provenance,
  NULL-discipline (NIHIL / NON_NIHIL / FORTASSE) or resource-typestate
  (APERTUM / CLAUSUM) codes among the examen codes (searched
  silva_c89_semantica.h and the fluxus headers). Nearby but different:
  code 82 EXAMEN_CODEX_SIGNATUM_COMMIXTUM (:467, 01KYNXXVX9) gives
  annotated nominal typedefs (point/difference, e.g. Momentum/Mora),
  which covers part of the clock-difference case by annotation rather
  than by a provenance lattice; code 59 EXAMEN_CODEX_CHORDA_NUDA
  (:338) is a syntactic rule for chorda.datum passed to unbounded C
  readers, older than this ticket, not a flow lattice.
suggest: rewrite (record forms + intervals as done; keep the open
  items: clock provenance, string trap as a lattice, NULL discipline
  with edge refinement, resource typestate)
