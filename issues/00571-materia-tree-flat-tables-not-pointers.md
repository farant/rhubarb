<!-- issue 00571 | source: tabularium 01M6FTG2WMQAYWXGQ03JBE9AY9 | written 2026-12-15 -->
# Should the silva/materia tree use indices into flat tables (nodes, tokens as SoA) instead of pointers?

slug: materia-tree-flat-tables-not-pointers
tabularium id: 01M6FTG2WMQAYWXGQ03JBE9AY9
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-03   last event: 2026-11-03
tags: silva, materia, performantia, data-oriented, budget-fusionis, arbor
within: -
blocked by / blocks / follows / relates to: answered by (respondet-ad)
  four notes, which have no status: "GRADUS II COMMISSUS 0c2ee775 -
  title seats, no tables per generation"; "GRADUS III COMMISSUS
  377f72a3 - lexer: classes, fast runs, trivia by interval"; "DOD
  audit materia + semantica (2026-11-03): measurements and order";
  "Conditional texture COMMISSA ecba89f1 - extents once per pass
  (-9.4% parse)"
other fields: natura = consilium (a design proposal); signed Opus 5.5

## Description

ORIGIN: conversation of 2026-11-02 (Jarred Sumner's remarks on
data-oriented design were given) after budget B2 F1.

PRESENT STATE (materia, the substrate of silva [silva = the house's
parser/analysis toolkit; materia = its syntax-tree layer]):
- MateriaNodus { s32 genus; i32 numerus_locorum; MateriaValor* loci;
  MateriaNodus* pater; } - loci (slots) = an array of tagged unions
  (node* | token* | list | index).
- MateriaToken ~64 bytes { chorda valor; MateriaToken**
  spatia_ante/post; numbers; genus; byte_offset; linea; columna;
  fons_index; vexilla } plus a C89 TAIL in the same allocation
  (origin, length, standard, splits; reached only through the
  silva_token_* functions).
- The origin root = a chain walked by silva_token_radix (61 call
  sites, 25 files).
- Direct access: ->loci[ 1374 sites / 122 files; ->numerus_locorum
  438/86; ->byte_offset 332/82; ->fons_index 249/71; ->spatia_ante
  128/27.

EVIDENCE (tree walks wait on memory, not on instructions): F1
(454e2910) cut instructions -7.3% but cycles -12.9% in the
percursus -semantica run; the analysis before F1: -3.4% of
instructions but 8-9% of samples, "because the walk it removes is
cache-miss-bound". Heaviest consumers: examen-corpus (~100 s),
obsoleta (~83 s), inutilia (~65 s), full nexus, LSP/examination hook.
build/nexus.tsv ~166 MB.

PROPOSAL (a sketch, not measured):
1. An arena per parse: nodes in a flat table, reference = i32 index
   (kind perhaps in the upper bits - "packing" only after indices).
2. Tokens as a STRUCTURE OF ARRAYS: hot fields (fons_index,
   byte_offset, length, genus, precomputed root index) in parallel
   arrays; cold ones (valor, linea, columna) apart; trivia = an
   interval [start, end) into one trivia array, not an array of
   pointers.
3. Origin root precomputed (an index), not a chain found by walking.
4. "Seen" sets with dense keys (node/file index) = a bitset, not a
   tabula_dispersa (hash table).
5. Small arrays (1-3 items, e.g. the F1 triples) with inline capacity
   (a small xar [growable array]) - useful even without 1-4.

MIGRATION PATH: step 0 - every field access through accessors (the
silva_token_* functions already cover the tail; node ->loci[ do not)
- the silva gate/queries measure how many sites remain; then the
change of representation with no change of API. Likely order: tokens
(closer to having accessors) before nodes.

QUESTIONS FOR FRAN:
- May the materia/silva API (MateriaNodus*, MateriaToken* are public;
  120+ files) change to handles/indices? (Eskil: API first.)
- Scope: token SoA only (accessors, less risky) or the node arena as
  well?
- The deciding measure: percursus -semantica instructions + cycles,
  allocation count (aura), RSS of the corpus examination.
- How does this sit with "caching is cope": should F10/F11 (canon
  memo) and H1 (stml_macros memo) be redesigned first, or is the
  memory to be accepted?

## Notes
- 2026-11-03: MEMORY EVIDENCE from sexta [the sixth worktree]
  (memoria xml, 2026-11-02/03; Reger op. 74, 15.8 MB XML, 418
  thousand elements, 3.07 M tokens): the XML materia tree is 434.5
  MB = ~1.0 KB and ~19 allocations per element (token 64 B x 7.9 per
  element = 507 B; node head + slots 313 B; Xar lists 246 B - 61% of
  lists hold ONE element but weigh 160 B). Already committed (cheap
  steps): 72627062 "seen" in the cache (343.6 MB tabula_dispersa ->
  a transient pointer set ~96 MB; with indices it would be a bitset
  ~384 KB), 6dbb238c node+slots in one allocation (-1.44 M allocs),
  7c201159 exact xml lists. After: tree 392 MB (24.8x). Your proposal
  (indices + token SoA + trivia as interval + small inline lists +
  bitset "seen") is the same as our analysis: the estimate token
  64->48 B (~-50 MB), MateriaValor 24->16 B (~-42 MB) is timid;
  u32 indices with the kind in the upper bits would bring
  MateriaValor down to 8 B. Agents' reports: sexta's scratchpad
  xml_arbor_memoria_report.md (table per structure, eight ideas
  ranked). A deciding measure to add: allocations and MB of the Reger
  tree (probe build/musicxml/sonda_memoria.c in sexta).
- 2026-11-03: PARSE PROFILE (main d064d35f, 2026-11-03, load 2.6):
  percursus parse-only 2991 files / 78.3 MB: 30.8 s, 401 G
  instructions (~5100 instr/byte), IPC 3.7 - bound by instructions,
  NOT memory; -semantica: 73 s, 823 G, RSS 3.1 GB, peak 1.19 GB
  (apps/forum/assets/capsula_forum.c). 15 s sample (inclusive): GLR
  32% (_nodum_processare 27%), preprocessor 26%, lexer 17%,
  _regiones_texere 7%, _extentum_valoris 7%, silva_scribere_fontem
  4%. Generic containers: xar_addere 13%, xar_obtinere 11%,
  allocare_segmentum 6%, xar_creare 3%, tabula_dispersa ~10%
  (_generatio_interna, _fluxum_processare). Plain cause: _nodus_creare
  calls xar_creare for the predecessors of EVERY GSS node (one per
  shift/reduction; almost always a single predecessor) - a small
  array with inline capacity (first predecessor in the node, Xar only
  if ambiguous) + a deterministic LR path (single frontier, single
  action -> no GSS; Elkhound) = work private to silva, same API, no
  conflict with sexta (which is now changing materia_nodus /
  materia_diagnostica, not yet in main). Consequence: parsing first
  (internal), then the materia layout after sexta's merge.
- 2026-11-03: STEP Ia COMMITTED df58f9bb (quinta [fifth worktree]):
  first GSS predecessor in the node, Xar only for a second.
  percursus parse-only instr 400.9->364.0 G (-9%), cycles
  108.7->88.3 G (-19%), RSS 1128->714 MB; -semantica cycles -12%;
  stml.c 28.7->23.3 ms, alloc 1.04->0.58 M. Equivalence 482/483
  byte for byte. GAP found and closed: nodes with several predecessors
  (~1.01 M per percursus) were covered by no suite; a MERGED FRONTIER
  case ('void f(T bytes[16]);') added to probatio_silva_c89. Fran
  approved "steps 1-3" with before/after measurement; measuring
  script: scratchpad silva_mensura.sh (percursus parse+semantica
  /usr/bin/time -l, minimum of 7 timings over stml.c,
  silva_expandere.c, chorda.c, oratio_resolutio.c). Next: Ib, the
  deterministic LR path.
- 2026-11-03: STEP Ib COMMITTED 7dfcd325 (quinta): fast GLR path - a
  single-node frontier with one action per node -> a chain in a
  local array, the path through first predecessors into a stack
  array, with no index / pending reductions / ephemeral paths. It
  yields before the action takes effect (the chain is moved into the
  index, as in the general case). SilvaGLR.via_celer = a differential
  oracle (probatio_silva_ambiguitas). percursus parse-only
  instructions 364.2 -> 310.9 G (-14.6%); glr timing (min of 7)
  -21..-28%. Trees 482/483 byte for byte + parse COUNTERS the same (a
  new counter probe - the plant "chain not moved" kept the trees but
  shifted margins by -1/-2 in 16 files: output equivalence alone is
  not enough). The profile after Ib shows step II (expansion:
  _generatio_interna + tabula_dispersa_inserere ~10% of percursus)
  and the lexer (silva_lexare_cruda ~9% of its own). Next: step II,
  waiting on Fran.

## Original (Latin)
titulus: silva/materia: arbor per indices in tabulis planis (nodi, lexemata SoA) pro indicibus (pointers)?

corpus:
ORIGO: colloquium 2026-11-02 (sententiae Jarred Sumner de designo datis-orientato) post budget B2 F1.

STATUS HODIERNUS (materia substratum silvae):
- MateriaNodus { s32 genus; i32 numerus_locorum; MateriaValor* loci; MateriaNodus* pater; } - loci = series unionum signatarum (nodus* | token* | lista | index).
- MateriaToken ~64 octeti { chorda valor; MateriaToken** spatia_ante/post; numeri; genus; byte_offset; linea; columna; fons_index; vexilla } + CAUDA C89 eiusdem allocationis (origo, longitudo, standard, scissurae; per silva_token_* soli).
- Radix originis = catena per silva_token_radix (61 sedes, 25 plagulae).
- Accessus directus: ->loci[ 1374 sedes / 122 plagulae; ->numerus_locorum 438/86; ->byte_offset 332/82; ->fons_index 249/71; ->spatia_ante 128/27.

TESTIMONIUM (ambulationes arboris memoriam exspectant, non instructiones): F1 (454e2910) instructiones -7,3% sed cycli -12,9% in percursus -semantica; analysis F1 ante: -3,4% instructionum sed 8-9% exemplorum, 'quia ambulatio quam removet cache-miss-bound est'. Consumptores gravissimi: examen-corpus (~100 s), obsoleta (~83 s), inutilia (~65 s), nexus plenus, LSP/uncus examinis. build/nexus.tsv ~166 MB.

PROPOSITUM (adumbratio, non mensum):
1. Arena per parsuram: nodi in tabula plana, referentia = i32 index (genus fortasse in bitis superioribus - 'packing' solum post indices).
2. Lexemata ut STRUCTURA TABULARUM: campi calidi (fons_index, byte_offset, longitudo, genus, index radicis praecomputatus) in seriebus parallelis; frigidi (valor, linea, columna) seorsum; trivia = intervallum [initium, finis) in serie trivia una, non series indicum.
3. Radix originis praecomputata (index), non catena per ambulationem.
4. Ensembla 'visa' clavibus densis (index nodi/plagulae) = bitset, non tabula_dispersa.
5. Series parvae (1-3, e.g. triplae F1) cum capacitate interna (xar parvum) - etiam sine 1-4 utile.

VIA MIGRATIONIS: gradus 0 - omnis accessus campi per accessores (silva_token_* iam caudam tegunt; nodi ->loci[ non) - porta silvae/quaestiones mensurant quot sedes restant; deinde repositio sine API mutato. Ordo probabilis: lexemata (accessoribus propinquiora) ante nodos.

QUAESTIONES FRANO:
- Licetne API materiae/silvae (MateriaNodus*, MateriaToken* publica; 120+ plagulae) ad ansas/indices mutare? (Eskil: API primum.)
- Scopus: lexemata SoA solum (accessores, minus periculosum) an arena nodorum quoque?
- Mensura arbitra: percursus -semantica instructiones + cycli, computus allocationum (aura), RSS examinis corporis.
- Quomodo cum 'caching is cope': F10/F11 (canon memo) et H1 (stml_macros memo) prius redesignandi an memoria acceptanda?

## Audit (2026-12-15)
verdict: partly done
evidence: the commits the notes and linked notes name are all in HEAD
  (dd41b2c2e): df58f9bb (Ia), 7dfcd325 (Ib), 0c2ee775 (II), 377f72a3
  (III), ecba89f1, 72627062, 6dbb238c, 7c201159. But the proposal
  itself is not built: materia/fontes/materia_nodus.h:120 MateriaNodus
  still holds `MateriaValor* loci` and `MateriaNodus* pater`, and
  materia/fontes/materia_token.h:85 MateriaToken is still a pointer
  struct with `MateriaToken** spatia_ante/post` (no SoA, no arena of
  indices). No recorded decision in decreta.json answers the
  questions put to Fran (API to handles, scope).
suggest: rewrite - record steps Ia-III as done and narrow the ticket
  to the open questions for Fran (indices API; token SoA only or node
  arena too).
