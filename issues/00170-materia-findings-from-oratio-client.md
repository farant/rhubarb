<!-- issue 00170 | source: tabularium 01M24Z4Q5YGSSMW2A00DVQJJE6 | written 2026-12-15 -->
# materia: findings from oratio as a client — ordinal references do not survive reordering, the kind table is kept by hand, the cost of STML re-projection per stage

slug: materia-findings-from-oratio-client
tabularium id: 01M24Z4Q5YGSSMW2A00DVQJJE6
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-10   last event: 2026-09-15
tags: materia, oratio, substratum, referentiae, canon, futurum
within: (none)
blocked by / blocks / follows / relates to: follows (sequitur) the
  decree "materia: node REFERENCE — a new value kind (non-owning), an
  id="nodN" anchor in writing, resolution after reading, comparison by
  relative path; setting verbs fix the parent" (decree, no status)

## Description

From oratio as a client of materia [the shared parse-tree substrate]
(2026-09-10, Fran's question 'how good a substrate is materia').

STATUS: oratio is a real client — 331 materia calls (lists, node
ponere/reponere/appendere [set/replace/append]), the whole tree
(words, readings, umbrae, alternates, clauses) in nodes and slots under
the canon (26 kinds, 192 slots), rules = STML patterns over the STML
projection of the tree, orders written back into nodes; the only
scratch per sentence is in C tables.

FRICTION in three places:
(a) ORDINAL REFERENCES — an umbra seeks its partner (word, reading) by
index; every reordering of a readings list demands a manual remap
(_ligationes_remittere; it bit twice: stale indexes) -> a substrate
reference kind that survives reordering (node identity in a
serialisable projection);
(b) the KIND TABLE is kept by hand (offsets, numbers in
oratio_registrum.c; a test carrying numbers by hand) and the canon's
seal moves with every slot added -> generate the table from the canon;
(c) each stage re-projects the tree into STML and applies the patterns
again (projection ~30x the source; the oracle gate ~1 min) -> a cost
growing with more stages (the decider will add a stage).

Suggested order: (a) first — a whole class of errors vanishes and the
decider will demand stable references.

## Notes

- 2026-09-10: (a) REFERENCES: the materia half BUILT 2026-09-10 (decree
  01M260XYXB): kind MATERIA_LOCUS_REFERENTIA + value kind
  MATERIA_VALOR_REFERENTIA, writing id="nodN"/'#nodN', the reader
  resolves after the tree, the comparer by relative path, setting verbs
  fix the parent; materia 6/6, 3 plants red. The oratio half follows
  (umbra/alternate ordinals -> one reference with mirrors,
  _ligationes_remittere deleted, canon 'id' in analysis kinds, 9 pins
  identical). A new measure for (c): Perseus oracle 5.7 s — resolution
  81%, STML writing of the sentence 17%, stml_legere 19%,
  stml_expandere 42%; ordinal remapping 0.2%.
- 2026-09-10: (a) REFERENCES: BOTH halves built — materia d32e3c5b,
  oratio T33 b112e3ac (2026-09-10). The class of stale-ordinal errors
  removed: _ligationes_remittere and the fix-up block deleted; a
  measure against the previous worktree found a third, SILENT staleness
  (an alternate's ordinal never remapped after the fix-up: 27/11,290
  dispute orders carried a false winning reading — now right). Remaining
  (b) the hand-kept kind table (this very tranche changed it by hand:
  offsets, pin 190, seal 305a78a5, canon) and (c) re-projection per
  stage (measured: STML writing 17% + stml_legere 19% + expandere 42% of
  the oracle run).
- 2026-09-15: (b) KIND TABLE: BUILT 2026-09-15 (tranche I, oratio). A
  C89 library materia_coctor (materia_registrum_coquere: an STML
  <registrum> declaration -> .h/.c text in memory;
  materia_coctio_aequalis first diverging line), the tool
  materia/instrumenta/coctor.c + ./materia/coquere.sh <declaration>
  [-scribere] (the canon materia/grammatica/registrum.canon judged
  first; exit 0 fresh | 1 STALE | 2 refusal), declaration
  oratio/grammatica/oratio.registrum.stml -> oratio_registrum_coctum.
  {h,c} (kind enumeration + tables; hand tables deleted, aliases
  PRIMUM/ULTIMUM #define). Fran's decision: C89, usable without Python.
  DELIBERATELY NOT GENERATED: slot enumerations (the client's form:
  oratio's analyses share a common enumeration, type titles genitive)
  and pins (the slot count in the test, the seal in the canon) — gates
  moved by hand. Acceptance: tables equal row by row (191/26), seal
  c4752e42 unmoved (canon 271/271), register 1121/1121 with a staleness
  gate (byte for byte), birth gate 64/64 with hand-derived fixtures.
  Remains tranche II: css and md; then a thin Python wrapper. (c)
  re-projection per stage STAYS open.
- 2026-09-15: (b) TRANCHE II 2026-09-15: css and md migrated (tables
  equal row by row 45/21 and 94/28; seals fb55041d, ba282b8a unmoved;
  css_registrum.c and md_registrum.c DELETED — an empty TU is not
  allowed in C89; companions CSS/MD_GENUS_NUMERUS -> _NUMERUS_GENERUM
  renamed). The staleness gate moved into the library:
  materia_registrum_recens(piscina, radix, via, &rancor) — ONE call in
  the register tests of the three clients and in the tool's compare
  mode; titles carry the subtraction (css tok_nomen). css/md plants red
  at rancor.recens, back to green. Python wrapper
  silva.registrum_coquere(via, scribere) with a pythonica rule (oratio
  fresh rc 0; bad declaration rc 2). Point (b) of the wish FULFILLED;
  (c) re-projection per stage stays open (a split measure of
  rules/projection before a lever is chosen).
- 2026-09-15: (c) RE-PROJECTION MEASURED 2026-09-15 (a spike, temporary
  probe not committed; table in oratio_resolutio.worklog.md): per whole
  file, resolution in ms — Perseus writing 1028 / reading 1062
  (projection alone 855, rules alone 185) / expansion 2395 / orders 34 /
  decider 65 / laws 28; Seneca 1315 / 1345 (1124, 177) / 3396 / 46 / 62
  / 35; charters test 2267 / 2590 (2230, 182) / 7964 / 147 / 141 / 63.
  Projection bytes written 146–331 MB per run (52–125 KB per
  sentence-stage), rules 36–38 MB. LESSONS: writing + reading the
  projection = 34–43% of resolution = the gain of step I (hand over the
  tree, skip the text — the writer already builds the STML tree);
  reading the rules = 4% — the lever 'rules parsed once' RETIRED as a
  step of its own; expansion 52–60%, growing with projection size ->
  the next probe per RULE over a sample of sentences, the lever = a
  LEANER projection per stage (writing, reading, expansion all shrink
  together); decider and later laws <= 1%. Categorisation given to
  Fran: a representation seam (face III: cost, positional identity,
  projection schema), not only a question of cost.
- 2026-09-15: (c) STEP I BUILT 2026-09-15: THE TREE HANDED OVER.
  materia_arbor_proicere_nodum returns the STML tree the writer already
  builds (MateriaArborScriptura.arbor, the last field; scribere_nodum
  carries it too); law: stml_scribere over it == the writer's text byte
  for byte (plant: root for the wrapper red). Oratio: each stage parses
  only the rules, prepends the projection, expands — the projection's
  text is neither written nor read. INTERNING LAW: consilium.intern =
  cursus->intern (the machine compares interned identities; a foreign
  interning makes all rules silent — plant red in the resolution gate).
  Acceptance: orders -machina -decreta -lites of seven treebanks BYTE
  FOR BYTE THE SAME; Perseus oracle 7.1 -> 5.6 s. Remaining under (c):
  step II (orders name nodes by anchor, not ordinal — identity across
  the seam) and a per-rule probe of expansion (52–60%) before a leaner
  projection.
- 2026-09-15: (c) EXPANSION PER RULE MEASURED 2026-09-15 (a spike,
  temporary probe reverted; table in oratio_resolutio.worklog.md).
  Perseus 300 sentences: normal expansion 1.04 ms per stage run,
  projection alone 0.12 ms (fixed cost 12%), the sum of single rules 3x
  normal (fixed cost paid 48 times). FLAT distribution: the dearest rule
  4% of the sum, the top ten 27%; per sentence stage 3 (18 loose head
  rules, 14 of them umbra-caput-case-direction) ~58% of expansion,
  stage 1 19%, stage 2 19%, projection 12%. Cost ~ rules x projection
  bytes (one pass per rule). LEVERS in order of cost: (I) a language
  guard — 14 English rules never match in a Latin sentence, ~13% of
  expansion; a lingua attribute on the rule + a skip in the stage loop;
  gate = the same orders in Latin AND in EWT. (II) a leaner projection
  per stage — slots no rule names skipped (lemma nativum sensus
  alternae auctor habitus ...), the inclusion set derived FROM THE
  PROGRAM (element names in EXEMPLAR against register titles) — data,
  not a hand index; gate = byte identity of nine treebanks (a strict
  pattern across a skipped sibling would match where it used to fail).
  (III) a multi-pattern pass in the machine (48 passes -> one indexed) —
  the machine itself, the deepest; loose literal order stays BY
  MEASURED DECISION (T27/T28). Probe: sentinel i32 -1 never negative;
  atexit printing chordas after pools are freed crashes.
- 2026-09-15: (c) PLAN written and committed 2026-09-15 (6e93c223):
  project-specs/proiectio-macrior-plan.md — tranche a, a language guard
  for rules (oratio), b a VIEW (materia: loci_admissi in the plan, a
  visio=partialis wrapper, the reader refuses), c derivation of the
  admitted set from the program (oratio); each gate = the orders of
  nine treebanks and EWT byte for byte the same; spec materia par. 9
  'Visio', oratio par. 2 decisions 60–61. Step II (anchors) and the
  multi-pattern pass named after the plan. Next: tranche a with Fran's
  consent.
- 2026-09-15: (c) TRANCHE A BUILT 2026-09-15 (decision 60):
  single-language rules marked with a lingua attribute (12 English, 6
  Latin; 30 neutral), canon; OratioRegula.lingua; _regula_linguae_cursus
  in the stage loop; a count of skips regulae_omissae_lingua in the
  census, summed in the oracle, row REGULAE-OMISSAE-LINGUA. Acceptance:
  nine treebanks byte for byte the same (EWT skips the 6 Latin rules);
  Perseus oracle 5.6 -> 5.2 s. Plant: an inverted comparison -> the
  skeleton law red. Remaining b (materia view) and c (derivation).
- 2026-09-15: (c) TRANCHE B BUILT 2026-09-15: the materia VIEW.
  MateriaArborConsilium.loci_admissi (flat b32 flags over the register's
  slots; NIHIL = all); the writer skips a non-admitted slot before
  touching it; wrapper visio=partialis + omissi=kind/slot ...; the
  reader REFUSES a wrapper marked with a view ('partial view: not a
  tree'). Tree gate: an omitted slot is absent, stamp, omissi starts
  with the kind, root without children, the serialised view shorter,
  the reader NIHIL with reason 'visio'; without a filter the bytes are
  the same, without a stamp. Plant: a misnamed stamp -> red. materia
  does not know what a slot means — the client's table. Remaining c:
  deriving the set from oratio's program + order identity.
- 2026-09-15: (c) PAUSED 2026-09-15 by Fran's decree: tranche c
  (deriving the admitted set from the program; gate nine treebanks byte
  for byte the same) stays in the plan, nothing rots — the scratchpad
  basis regenerable in 30 s. New order: materia clients HTML -> JS,
  then silva phase V. A boundary audit of the phase today: shim
  392/392 through materia with the cooked register + handed-over tree +
  view (16 s). materia rests as regards oratio: step II (anchors: the
  writer stamps an id on every node when asked — the plan flag does not
  yet exist, a change paired with oratio's executor) named, not urgent.

## Original (Latin)

titulus: materia: inventa clientis orationis - referentiae ordinales permutationem non supervivunt, tabula generum manu servata, pretium reproiectionis STML per gradum

corpus: Ex oratione ut cliente materiae (2026-09-10, quaestio Frani 'quam bene materia substratum est'). STATUS: oratio cliens verus - vocationes materiae CCCXXXI (listae, nodus ponere/reponere/appendere), arbor tota (vocabula, lectiones, umbrae, alternae, clausulae) in nodis et locis sub canone (genera XXVI, loci CXCII), regulae = exemplaria STML super proiectionem STML arboris, ordines in nodos rescripti; solum scriptorium per sententiam in tabulatis C. FRICTIO tribus locis: (a) REFERENTIAE ORDINALES - umbra socium (vocabulum, lectionem) indice petit; permutatio quaeque listae lectionum remissionem manualem poscit (_ligationes_remittere; bis momordit: indices obsoleti) -> genus referentiae substrati permutationem supervivens (identitas nodi in proiectione serializabili); (b) TABULA GENERUM manu servata (offsets, numeri in oratio_registrum.c; probatio numeros manu ferens) et sigillum canonis loco quoque addito movetur -> tabulam ex canone generare; (c) gradus quisque arborem in STML reproicit et exemplaria iterum applicat (proiectio ~XXX x fons; porta oraculi ~I min) -> pretium crescens gradibus multiplicatis (decretor gradum novum addet). Ordo suggestus: (a) primum - classis errorum tota evanescit et decretor referentias stabiles poscet.

## Audit (2026-12-15)
verdict: partly done
evidence: by its own notes (a) and (b) are done and (c) has tranches a
  and b built, with tranche c and step II paused by Fran on 2026-09-15.
  The cooked register is present (html/fontes/html_registrum_coctum.c,
  and oratio uses oratio_registrum_coctum). The paused items were not
  checked in code.
suggest: rewrite — retitle to the paused remainder (tranche c:
  deriving the admitted set from the program; step II: anchors)
