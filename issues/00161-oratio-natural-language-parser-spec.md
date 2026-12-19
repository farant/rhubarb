<!-- issue 00161 | source: tabularium 01M1NH3F46XYRCNB7ANF6J8ZKM | written 2026-12-15 -->
# oratio: a natural-language (prose) parser in materia with part-of-speech classification across languages — spec v1+v2 written, nothing built

slug: oratio-natural-language-parser-spec
tabularium id: 01M1NH3F46XYRCNB7ANF6J8ZKM
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-04   last event: 2026-09-07
tags: oratio, materia, lingua, partes, vocabularium
within: oratio - prose parser (region)
blocked by / blocks / follows / relates to: (none)

## Description

Interview, 24 answers (project-specs/oratio-interview.md) + spec
(oratio-spec.md, v1 + v2 code course). Doctrine: moderate realism
(classes earned by function, edge cases by analogy with the first
class, ambiguity as candidate lists at every layer, the unknown = a
finding, not a failure).

Stages:
I flat tree (bytes of plain text; paragraph/sentence/word with parts;
corpus gate = md paragraph extents; split gate against sententia_fissio
[the existing sentence splitter], then replacement behind the same
API);
II Latin vocabulary (WORDS [Whitaker's Words] vendored verbatim, a
sealed message table, a folded key u/v i/j; glossarium.stml; a lint
vocabula.sh over identifiers (nexus.tsv, 9,867 words) + silva
comments);
III parts of speech (17 UD classes in Latin, kind of analysis per
class, attributes classes/languages, the CIRCSE + LLCT oracle CC BY-SA
to vendor, COVERAGE pinned; ITTB/PROIEL/Perseus/UDante NC fetched into
build/, reported only);
IV English (Moby PD, light morphology, EWT oracle);
V resolution through STML branches (pin first);
VI lemmas in res_fts records.

Home oratio/, md form; silva.Oratio queries only; the WORDS sense
derived. Semantics = a later layer adjacent to natura. Next: T1
(register, lexicon, cursor, pythonica registration) when Fran orders
it.

## Notes

- 2026-09-04: T1 DONE (2026-09-04): oratio/ born in md form — register
  6 kinds / 16 slots (spaces as tails under the owner's rule; the spec's
  'spatium' kind omitted as built), lexicon of 12 'or-' kinds (its own
  PUNCTUM), cursor, pythonica tables, gate
  probatio_oratio_registrum 130 assertions, planted fault red. Next T2
  oratio_lexema.
- 2026-09-04: T2 DONE: oratio_lexema, a whole-stream lexer; Unicode
  threshold, two exceptions from real text (NBSP space, General
  Punctuation punctuation, U+2019 apostrophe); md corpus 1,134 files /
  6.7 M lexemes byte-exact in 0.7 s; gate 75, planted fault red. Test
  texts: ../gutenberg-mirror (75 Latin out of 49k), ../lapide (_lt =
  Latin, html). Next T3 oratio_arbor.
- 2026-09-04: T3 DONE: oratio_arbor — two passes per paragraph
  (elements with tails, then v1 sentences with an abbreviation table
  and initials); 16 sentence cases (the sententia_fissio list included)
  green on the first run; corpus 81,844 md paragraphs byte-exact, 155k
  sentences, 1.9 M words, 1.45 s; gate 68, planted fault red. Next T4
  oratio_stml + canon + arbor.sh.
- 2026-09-04: T4 DONE: oratio_stml + oratio.canon (seal b27fe13a; the
  sign admits stray joiners after a number suffix — a corpus finding)
  + arbor.sh; parents fixed after parsing
  (materia_arbor_patres_figere — a law for all materia parsers); stml
  (22) and canon (64) gates green, both planted faults red; corpus
  SAMPLED every fifth (word-per-node tree: full STML round trip 40 s;
  ORATIO_CORPUS_TOTUS=1). Next T5 totality + computus.
- 2026-09-04: T5 DONE: totality (386, green on the first run — the tree
  is total by construction; plant in the lexer) + twin computus over 5
  vendored Gutenberg fixtures (3 Latin, 2 English, FONTES.md, gold
  pinned). Measure: STML projection ~34x the source, write+read ~10x
  the parse (a node per word). silva.metiri .txt. Next T6 split
  (sententia_fissio against oratio over the corpus).
- 2026-09-04: T6 DONE — STAGE I COMPLETE (T1–T6, 7 gates, all born
  red). Split measured: fissio 38,899 / oratio 36,762 / common 35,922
  (92.3% / 97.7%); English exact; 3 classes (fissio treats end of line
  as a terminator — verse; '?' '!' before lower case; oratio end of
  paragraph). Replacing sententia_fissio behind the same API = Fran's
  decision (verse mode first). ./oratio/sententiae.sh. Next stage II
  T7: WORDS vendored + cooked + sealed.
- 2026-09-04: DECREE after stage I (Fran, 2026-09-04): a layer for the
  FORM of text (prose/verse/title/table/index) before the sentence
  reader, separate from it — an INDEX slot 'forma' on the paragraph
  (the lowering rule), the reader consults it; special cases as
  numbered data; criterion 'read the text sentence by sentence' ->
  ambiguity at the join; UD oracles (CIRCSE verse) + hand-judged
  fixtures. Work T6b before T7. Spec decisions 23–25.
- 2026-09-04: T6b COMPLETED (4ecec894 + 95d13b6f) — STAGE Ib: INDEX
  slot 'forma' on the paragraph (register 17 slots, seal b27fe13a ->
  93c1c9cf), oratio_forma with a DATA rule table (10 rows, first
  holds, none = prose), a line-wise reader in verse/tables/indexes,
  ./oratio/formae.sh, gate probatio_oratio_forma (171) with hand-made
  judgements fixa/iudicia pinned (8/8, 8/8, 25/25, Cicero 10/14).
  Lessons: Gutenberg prose wrapped with a ragged margin (width <= 64
  for verse); equal stanzas by a punctuated rule (threshold 70); column
  0 from the lexeme column; '**' markdown is not a list mark. Open
  DATA: two spaces after '?' '.' before lower case = an editor's
  terminator (Cicero 4/14) — a candidate rule, to be measured first.
  Propertius 731 units (T6: 52); split 93.0%/95.7%. NEXT: T7 (vendor,
  compile, seal WORDS).
- 2026-09-04: T7 COMPLETED (98949558) — STAGE II open: Whitaker's
  WORDS (mk270/whitakers-words@1f2f0fb0) vendored VERBATIM under
  oratio/vocabularium/la (LICENTIA.txt, FONTES.md, column law from the
  Ada), oratio_vocabularium cooks 4 sources into one message stream
  (header + 39,335 stems, 1,797 inflections, 343 addons, 79 uniques)
  committed as la.bin (3,816,483 bytes, seal f598155c06f52682, cook 24
  ms, review 3 ms); ./oratio/vocabularium.sh; gate 77 (cook == committed
  byte for byte, pins, changed sources stop with file and line; planted
  fault in the translation column RED). Findings: ADDONS are triples by
  POSITION (sense lines 'TACKON ...'/'PACKON ...' fake headers);
  INFLECTS final '--' comments, first record ADV; records to be pinned
  by lookup. NEXT: T8 lookup (hash table by the folded key u/v i/j,
  stem + ending, tackons/addons, WORDS order).
- 2026-09-04: T8 COMPLETED (1e60c1ee): oratio_vocabularium_la — loads
  la.bin in 22–25 ms into hash tables by folded key (v/u i/j, ligatures,
  macrons), quaerere(forma) in WORDS order with the agreement rule
  transcribed from words_engine-word_package.adb (part VPAR/SUPINE->V,
  key, declension 0 0 / d 0, gender X/C, degree from the key, NUM exact
  key, PREP case; uniques -> stem + ending -> -que -ne -ve only when
  nothing found), lemma v1 = first form; ./oratio/quaere.sh; gate 94
  with a corpus measure: Latin fixtures 95.1% known (Cicero 95.8%), ~8
  us per word. Pinned FINDING: 'sum' is MISSING from mk270's
  DICTLINE.GEN (compounds only, INFLECTS 19 forms of esse) — 'erat'
  'sit' 'fuit' unknown; a supplement in T9 (glossary) will move the
  pin. Lesson: empty final stems are nothing, internal stems (Bdl).
  T8b numbered data: tackons with a base, prefixes, suffixes, the full
  dictionary form. NEXT: T9 glossarium.stml + canon + reader (house
  entries incl. sum; technical terms permitted).
- 2026-09-04: T9 COMPLETED (b6068902): house glossary
  oratio/glossarium.stml (by hand; sum 77 forms — the T8 finding closed
  in use; Vergilius; 16 technical terms unknown-permitted from
  nexus.tsv) judged by the canon oratio/grammatica/glossarium.canon
  (registered <glossarium>; 17 UD classes in Latin + universal
  accidents, spec par. 5, enumerated there — stage III vocabulary
  already pinned); oratio_glossarium reader (the same folding as the
  WORDS table), oratio_vocabularium_la with the glossary as FIRST
  SOURCE (glossarium_ponere, ORATIO_ANALYSIS_GLOSSARIUM); quaere.sh
  appends; gate 84 (canon live with 3 mutations, reader, folding both
  ways, integration, corpus 95.1% -> 96.3%). Lesson: a planted fault is
  invisible until the data exercises the path (Vergilius). NEXT: T10
  vocabula.sh + silva.vocabula() — a report on identifiers and comments
  (known/ambiguous/UNKNOWN with file:line); the report feeds the
  glossary and measures T8b.
- 2026-09-04: T10 COMPLETED (01a5a48d) — STAGE II COMPLETE:
  oratio_vocabula + ./oratio/vocabula.sh [-symbola|-commenta|-omnia]
  [-machina] [-omnes] + silva.vocabula(fons) — identifiers (nexus.tsv
  sites, split at '_' and at a CAPITAL boundary) and comments (lib +
  silva/fontes via silva_lexare_cruda and the oratio tree), each word
  looked up once, glossary first; status known/ambiguous/permitted/
  unknown, sites and first site; gate 69 (thresholds only). FIRST-DAY
  REPORT: identifiers 10,060 words, 5,515 unknown (55%); comments
  14,205 / 5,736; 559 ms. Unknowns = abbreviations (tok idx ctx ptr
  len), English (max after count), C keywords in comments of generated
  grammars (arbor2/lapifex), vendor (sqlite), HOUSE WORDS that WORDS
  does not know (transponere 2,153 sites, lexema, lista, xar).
  FOLLOWING DECISIONS: the glossary grows from the report (house words
  first, then abbreviations permitted or renamed); an 'only falling'
  pin on unknowns over identifiers after the first glossary pass; T8b
  stays parked (no addons at the top). NEXT: a glossary pass from the
  report, then stage III T11 partes_registrum.
- 2026-09-04: GLOSSARY PASS I (db5492a1) from the T10 report: 77
  entries — house words and late Latin that WORDS lacks (lexema lista
  machinula resultus registrum parsura parsator octetus sceletum
  instructio pixelum coloratio specificator importatio ordinatio
  syntaxis bloccus subscriptio indentatio scopus selector imparilis;
  verbs parso evaluo processo registro transpono), 15 house proper
  names, 36 C/API/formatter terms permitted. Deliberately left unknown:
  common English words in identifiers (count found first name text ...)
  — the lint names them — and abbreviations (tok idx ctx ptr aed sem cx
  tt) — FRAN'S DECISION: permit or rename. Identifier unknowns 5,515 ->
  5,409 / 10,062 (knotapel 2,425, include 832, lib 509, silva 464);
  'only falling' PIN 5,409 in probatio_oratio_vocabula; comments not
  pinned. NEXT: stage III T11 partes_registrum.
- 2026-09-05: FRAN'S DECISION (6a16b2d6): the Latin lint corpus =
  HOUSE — knotapel/ deliberately stays English, vendor/ foreign,
  archivum/ earlier generations: EXCLUDED in one place
  ORATIO_VOCABULA_EXCLUSA (the -omnes-viae tool, silva.vocabula
  (omnes_viae=) scan everything). House identifiers 7,469, unknown
  3,022 (40%); pin 5,409 -> 3,022. Open for Fran: abbreviations (tok ctx
  aed sem ptr idx) permit or rename. NEXT: T11 partes_registrum.
- 2026-09-05: FRAN'S DECISION 26 (3c476ee7): abbreviations are kept
  (36 permitted: tok idx ctx ptr len arg attr elem decl def sym tmp buf
  cfg fn err val msg op aed intern expr param cnt min max pos dir ref
  mod info opt lit seq ms) and glossary entries carry a CONTEXT —
  contextus="latinus|anglicus|ambo" (absent = ambo): latinus =
  identifiers and comments, anglicus = English prose (worklogs, md — its
  lint to come), ambo = both; the Latin lint ignores English-only
  entries. Whole English words found in identifiers stay deliberately.
  House unknowns 3,022 -> 2,987 / 7,469, pin moved. NEXT: T11
  partes_registrum (stage III).
- 2026-09-05: T15a (warm-up after decision 26, 2026-09-04): ENGLISH
  CONTEXT. Moby Part-of-Speech II (Gutenberg #3203, public domain;
  found in the mirror ../gutenberg-mirror) vendored VERBATIM at
  oratio/vocabularium/en (3,237,558 bytes, 233,356 records, CRLF, sign
  '\' — the spec named '×' of the CD edition; seal cc81458b820a3625)
  WITHOUT cooking (the source is one table, the reader reads it
  directly, the gate pins bytes + the source seal).
  oratio_vocabularium_en: the record law asserted on every line (CRLF,
  one sign, form and codes non-empty — stops with the line), code
  letters outside the legend COUNTED, do not stop (one: cowardic\Ne),
  197,387 words indexed, 35,969 phrases counted, legend I/o never
  occur, 1,231 CP437 records. Gate probatio_oratio_vocabularium_en 81
  (planted fault: '!' removed from the legend RED).
  oratio_vocabula_prosa: md tree, TEXT nodes ONLY (code spans, fences,
  link destinations, html, front matter never — the gate proves the
  absence of each); creare_anglice: glossary (English-allowed entries;
  Latin -> LATINUM) -> Moby -> Latin table = new status LATINUM;
  ambiguous never. Corpus = house WITH knotapel, without vendor/
  archivum/ generated (ORATIO_PROSA_EXCLUSA). ./oratio/vocabula.sh
  -prosa; silva.vocabula('prosa') (column prosa, number latinum).
  FIRST-DAY REPORT: 1,139 files, 62,524 words, 1.89M sites, 1.6 s;
  known 15,098, permitted 57, latin 11,254, UNKNOWN 36,115 (58%) — top
  of the list = regular inflections Moby does not carry (-s -ed -ing
  's), then house English terms (dkc vs xor6 methos voronoi npn sqrt
  mcp struct), hyphenated compounds, Unicode mathematics. LESSONS: the
  'word' arrow alone (bytes >= 0x80 letters) -> UTF-8 lead bytes are
  counted; a quadratic sort (21 s -> 3 s, counting sort); 'piscina' is
  in Moby in English; the identifier pin caught 'recordum' (a house
  word in a new API name) -> a glossary entry, pin 2,987 -> 2,986.
  FRAN'S DECISION 27 (4 choices, all as recommended): status latinum
  of its own; corpus with knotapel without generated files; Moby
  verbatim without cooking; morphology AFTER the report as DATA. NEXT:
  T15b morphology as DATA rows with the report's numbers + English
  glossary II, or T11 partes_registrum — Fran's choice. oratio gates
  14.
- 2026-09-05: T15b (2026-09-04, right after T15a): ENGLISH MORPHOLOGY
  AS DATA. ORATIO_REGULAE_EN in oratio_vocabularium_en.c — 25 rows
  (suffix, base substitution, doubling, minimum base, required Moby
  base codes, class or 'from base', reason with the report's numbers):
  plural 3, past 4, participle 3, possessive, contractions 6, adverb 3,
  comparative 2, superlative 2, compound; ORATIO_PRAEFIXA_EN (non multi
  semi pseudo ...) for compounds, parts by suffix rules, at least one
  real word. oratio_vocabularium_en_analysare: exact records ALWAYS
  first, then rules in table order, analysis {record, rule, base,
  class}; the judge takes the first analysis (lemma = base,
  OratioVerbum.regula, -machina column, the tool's rule table).
  Folding: U+2019 -> '. FINDINGS: Moby carries more than the legend
  (entries p, tried V, making N, simply v, I'm, don't) — the gate
  asserts 'exact first, rule after'; contractions 'm and n't 0 in the
  corpus; compound the biggest rule (13,508 words / 45,304 sites),
  plural -s 3,327 / 135,056, possessive 1,129, -ed 644, -ing 570.
  Glossary pass II: 117 entries (ENGLISH PROSE: proper names with
  possessives, computing English with EXPLICIT plurals — rules look up
  Moby bases only —, abbreviations, struct/sizeof ambo, Roman numerals
  ii–xxx numeral ambo, house Latin internamentum diagnostica friatio
  amalgama). Prose unknowns 58% -> 30% (rules) -> 26.2% (pass II); known
  73.8%. PROSE PIN = a ceiling on the unknown share 29% + a floor on the
  known share 70% (not an 'only falling' number: prose brings new words
  every day; red = a broken rule or glossary section) — a deviation from
  what was said, reason in the worklog. Identifier pin 2,986 -> 2,950
  (ambo entries). Gates: vocabularium_en 160 (planted fault: plural
  codes 'A' RED), vocabula 165; pythonica healthy. Tail of unknowns
  now: Unicode mathematics (s² ζ₈), FILE NAMES in prose without
  backticks (silva.h 298 — a style finding), knotapel codes, compounds
  with an unknown part, won't. NEXT: T11 partes_registrum (stage III).
- 2026-09-05: T11 partes_registrum (2026-09-04) — STAGE III OPEN. 17
  analysis-<class> kinds APPENDED after numerus (register 23 kinds /
  146 slots; seal 93c1c9cf -> 87b35173, reason T11 named in the canon):
  kind = ORATIO_GENUS_ANALYSIS_PRIMUM + OratioClassis (UD order; titles
  ORATIO_TITULI_CLASSIUM = the glossary canon's 'classis' options, the
  gate guards; oratio_classis_genus/_titulus/_ex_titulo,
  oratio_genus_classis). 5 common slots first in every kind (lemma TOKEN
  derived, lingua INDEX, fons INDEX, nativum = ONE derived lexeme — FRAN'S
  DECISION —, sensus), then the class's accidents as INDEX into APPENDED
  enumerations never to be reordered, with title series (OratioCasus 7
  with locative and vocative, OratioNumerusGrammaticus with dual,
  OratioGenusGrammaticum 4, OratioPersona, OratioTempus 7 with English
  past, OratioModus 4, OratioVox with deponent, OratioFormaVerbi 6,
  OratioGradus, OratioSpeciesNumeralis 4, OratioLingua,
  OratioFonsAnalysis). LAYOUT of accidents (Claude's choice, Fran
  approving): noun and proper noun case number gender declension; verb
  and auxiliary person number tense mood voice verb-form conjugation
  case gender; adjective + degree; adverb degree; pronoun + person;
  determiner case number gender; adposition case; numeral + kind; the
  rest the common slots only. Bytes of existing STML parses UNCHANGED
  (word slots reserved since T1, absent lists not written; seal
  attribute the same length) — computus gold and the STML gate
  unmoved. Canon: 17 kind rules + 129 slot rules inside their kind (the
  drift guard demands each one; generated once from the table, to be
  maintained by hand; REGULAE_MAXIMAE 512, now 182). Gates: register 860
  (contiguity, helpers, layouts, enumeration ends, glossary canon
  drift, materia round trip with analysis; planted fault: verb slots
  14 -> 13 RED), canon 219 (a hand-built analysis judged 0 defects;
  mutations degree under noun and case under adverb REFUTED by name).
  LESSON: the slot-count enumerator _NUMERUS collided with the accident
  'numerus' -> _NUMERUS_LOCORUM. oratio gates 14/14. NEXT: T12
  partes_la.c — WORDS codes -> class + accidents (one code, several
  analyses), annotation pass after the tree (analyses, classes,
  languages), glossary forms with explicit accidents, selection
  [classes~=].
- 2026-09-05: T12 partes_la (2026-09-04): FIRST ANNOTATED WORD.
  oratio_partes_la: source analysis (WORDS stem+inflection, unique
  form, tackon, glossary) -> universal OratioDescriptio (class, 12
  accidents as enumeration indexes, -1 = not given, lemma, nativum
  VERBATIM 'N 1 1 ACC S C' / 'TACKON que' / 'glossarium verbum', sense,
  source, language). Decisions from the corpus: a noun's nature N/L ->
  proper noun (Roma, Caesar), the STEM's gender beats the ending's 'C'
  (puellam F), stem DEP/SEMIDEP -> deponent voice, INF -> mood + form
  infinitive, FUT PASSIVE PPL -> gerundive, SUPINE, PREP case from the
  ending or stem, subordinating conjunctions = a DATA list (ut cum si ne
  quod quia ...), -que/-ve -> coordinating conjunction, -ne -> particle,
  glossary class by name + accidents by titles, unknown-permitted ->
  unknown. Enumeration titles AGREED with the glossary canon (genitivus;
  locative before vocative; persons I II III) and guarded IN ORDER in
  the register gate. oratio_partes: oratio_partes_annotare after the
  tree (one query per word, a node per description with kind FIRST +
  class, accidents by slot TITLE (oratio_partes_locus, no manual
  table), classes/languages derived distinct in order, 'ignotum' only
  without analysis, written once, materia_arbor_patres_figere LAST —
  the round trip went red without it). SECOND SUBSTRATE CHANGE:
  MateriaArborFrons.nodum_ornare (9th field, last; the writer calls it
  after the node's element, the reader ignores node attributes) — the
  oratio front mirrors classes/languages onto <vocabulum> so that the
  selection '[classes~=verbum]' matches; the canon declares the
  attributes. DEFECT FOUND: selection '~=' had an unsigned underflow
  with a value longer than the attribute (every word matched) — a guard
  in lib/selectio.c; root suite green. INDEX projected as text '<casus(>
  0'. Tool ./oratio/arbor.sh <x.txt> -partes. Gate probatio_oratio_partes
  171 (code tables, 20 forms against the decision, the tree 'Puella
  amat. Xyzzy virumque.' node by node, projection + STRUCTURAL/FAITHFUL
  round trip + canon 0 defects + number selection, corpus; planted
  fault: stem gender removed RED). FIRST-DAY REPORT: Hilarius 1,678
  words / 10,352 analyses / 5.2% unknown / 81 ms; Propertius 4,423 /
  27,819 / 4.6% / 176 ms; Cicero 13,214 / 114,876 / 2.9% / 858 ms — 6–9
  analyses per word, WORDS PRONOUNS (quis 215 PACK entries) dominate:
  faithful to the source, useless as a candidate list -> deduplication
  by (class, accidents, lemma) or stage V ordering before the oracle.
  Identifier pin 2,950 -> 2,958 (reason: the renewed nexus indexes 70
  more words; no new unknown word against HEAD by a set difference of
  words; glossary entries genitivus glossarium subordinans). oratio
  gates 15/15. NEXT: T13 CoNLL-U reader + probatio_oratio_oraculum
  (CIRCSE + LLCT CC BY-SA to vendor, COVERAGE pinned per class, PRIMARY
  reported).
- 2026-09-05: T13 oracle (2026-09-04): UD TREEBANKS JUDGE. Vendored
  oratio/probationes/fixa/ud (CC BY-SA 4.0, LICENTIA + README verbatim,
  FONTES.md with commits and seals): UD_Latin-CIRCSE test (Seneca,
  Hercules Furens, 893 sentences, 11,503 tokens, u for v, 316 enclitic
  ranges) + UD_Latin-LLCT dev and test (850 / 884 sentences, 24
  thousand tokens each, medieval orthography; train NOT vendored —
  FRAN'S DECISION: dev/test splits only). NC treebanks (ITTB, PROIEL,
  Perseus, UDante) via ./oratio/oraculum.sh -petere into
  oratio/build/ud, reported only. oratio_conllu (10 fields or stops
  with the line; ranges a-b; empty nodes skipped; # text or
  reconstruction with SpaceAfter). oratio_oraculum (sentence parsed and
  annotated, elements with byte extents, gold forms found in the same
  text in the same order, a range by its words against the classes of
  one element; COVERAGE = PINNED, only rising, per mille per file,
  PRIMARY and LEMMA reported, unknown/unaligned counted, 5 uncovered
  examples per class: -exempla). Alignment: 0 unaligned out of 60
  thousand, 0 broken sentences. DAY ONE: CIRCSE 84.2%, LLCT 71.9 /
  72.5%; auxiliary, determiner, particle ZERO (WORDS does not
  distinguish them), proper noun 13–23% (unknown names). MAPPING PASS
  II from the table (DATA lists in oratio_partes_la.h with numbers as
  reason; SECONDARY descriptions appended after the primary, primary
  unmoved): sum + auxiliary; ORATIO_DETERMINANTIA + determiner;
  ORATIO_PARTICULAE + particle; subordinating adverbs/prepositions +
  subordinating conjunction (list extended: qualiter unde quam quatenus
  quomodo ...); ordinal + adjective; WORDS nature N (deus) + noun,
  nature L (Roma) stays; an unknown capitalised word -> proper noun,
  source 'regula' (value 4 of OratioFonsAnalysis appended), nativum
  'capitalis'. AFTER: CIRCSE 93.7%, LLCT 88.9 / 88.2% (pins
  937/889/882); primary ~68% everywhere = an unordered list (stage V);
  lemmas 89 / 65 / 65%. Gates: probatio_oratio_oraculum 104 (planted
  fault: PROPN removed from the UPOS table RED), partes 203. Lessons: an
  unknown lower-case word after a full stop does not start a sentence
  (the fixture was collapsing); WORDS 'rosam' participle before noun.
  oratio gates 16/16. NEXT: T14 (oratio/verba.sh, silva.Oratio,
  Prosa.sententia), then T16 English + EWT; stage V ordering = the
  lever for PRIMARY.
- 2026-09-05: T14 DONE 2026-09-05: tools and the pythonica face of
  stage III. ./oratio/verba.sh <x.txt>... [-machina] [-analyses] (a
  line per word: path index start end line paragraph sentence form
  classes languages lemma analyses; -analyses = a line per analysis
  node with accidents as option titles read from the tree by slot
  title, never re-derived; several files; sentence ordinals =
  sententiae.sh). silva.Oratio(path | text | bytes): sententiae(),
  vocabula(classis=, lingua=, ignota=, sententia=) — ANY candidate
  class matches —, ignota(), analyses(word | index) with an accidents
  dict. Prosa.sententia(n, intra=) delegates (md paragraphs
  concatenated, one parse, extents returned with line and column; an
  edit anchor). Gate = pythonica suite, 20 assertions, planted fault
  (word end -1) red. Measures: Cicero 13,214 lines 1.0 s, 131,161
  analyses 1.24 s. Findings: short punctuated capitalised lines = VERSE
  (sentences follow lines); os.path.exists('') = root; md element
  paragraphs include the mark. NEXT = T16 partes_en + EWT or stage V
  ordering.
- 2026-09-05: T14 committed 53632146 (oratio + pythonica gates).
  Identifier pin 2,958 -> 2,964, reason named: nexus.tsv is renewed by
  the watcher AFTER success, so the identifier words of new work hit the
  pin ONE COMMIT LATER (nine T13 words first seen in T14: glossary
  section TERMINI T13/T14 — ranga, permille, conllu, upos, misc, circse,
  llct; _treebank -> _thesaurus_arborum). Method: attribute unknowns to
  files via nexus.tsv (those sitting only in new files) before moving
  the pin. Also: Oratio._machina demands the '#' header (the wrapper
  with exit 1 confused a broken compile with 'nothing'); the plant
  ritual never while the tree is being written (the prose lint reads md
  files — 'sign missing').
- 2026-09-05: T16 DONE 2026-09-05 — STAGE IV COMPLETE. oratio_vocabularia
  {la, en} + one loader (la.bin, glossary, Moby from the root; tools and
  gates use the same); the annotator consults BOTH vocabularies, English
  readings after Latin (ambiguity as a list); oratio_partes_en: exact
  record -> description per class letter in Moby order, rules ->
  accidents from the title (plural by the base's class, past finite +
  participle, possessive genitive + particle + auxiliary, contractions);
  pass II DATA lists (auxiliaries, subordinators, particles, numerals,
  interjections) once per word with source regula; a wider capital rule
  (a capitalised word that no Latin source knows: Moby knew Herculem —
  CIRCSE had dropped 93.7 -> 93.5 before); sign = punctuation AND symbol
  in the oracle; the oracle tool iterates the whole list (4 literal had
  hidden EWT). EWT dev/test vendored (4a4d77f5, CC BY-SA): 77.1/77.0 ->
  91.3/91.8% (pins 913/918), primary 57%, lemmas 75%; Latin pins
  940/895/887. Gates partes 275 (plant: plural -> singular red), oracle
  115. NEXT = stage V (T17 resolutio.stml: ordering; primary 57%
  English / 68% Latin; Latin-first order harms English primaries) — a
  design conversation first.
- 2026-09-05: T17 DONE 2026-09-05 — STAGE V OPEN (walking skeleton).
  oratio/partes/resolutio.stml (rules = EXEMPLAR [STML pattern] over the
  sentence projection + an orders plan PER: praelatio vocabulum=
  analysis= regula=); oratio_resolutio (read/load the program, apply per
  sentence: projection with ordinals n= and lingua= + program -> read +
  expand together -> orders -> first rule wins ->
  materia_nodus_lista_permutare + restore summaries); projection
  decoration (oratio_stml_consilium_ornatum); canon: n in 21 elements,
  lingua, regula/consilium/praelatio (ONE root per canon — a second
  turns the judge to 'regula'); materia mutation verbs lista_permutare
  (permutation contract) + reponere (slot written) = substrate change
  III. PROVEN BEFORE C via bin/stml expandere: case capture binds to the
  preposition's first analysis and is not retried back (in urbem empty),
  the sentence root pairs ONE greedy per sentence -> TWO literal rules
  (accusative, ablative), one pair each; findings for the pattern spec:
  floating sibling course + capture retry (gates). Raw -> resolved
  primary: CIRCSE 67.4 -> 67.9, LLCT 67.8 -> 68.0 / 67.7 -> 67.9, EWT
  56.6 -> 56.7 / 56.9 -> 57.0; pins 678/679/679/566/569 per mille only
  rising; projection +4.2% (computus gold renewed). Gates resolutio 87,
  oracle 127, materia node 92; oraculum.sh -regulae cumulative table;
  -crudus; silva.Oratio(crudus=). NEXT = T18 language rule (sentence
  lingua=anglica -> English readings first), then agreement; the
  sibling-course gate to be pulled when the oracle shows a loss.
- 2026-09-07: T18 DONE 2026-09-07 — a document-language rule.
  resolutio.stml: 'lingua-documenti-anglica' FIRST = a chain of two
  steps inside one rule (EXEMPLAR floating <sententia lingua="anglica"/>
  -> EXEMPLAR de= floating <vocabulum n="$v"><analyses><* n="$a">
  <lingua>1</lingua></></analyses></vocabulum> -> PER); element * with
  an attribute and a child works (the STML reference does not document
  it); executor unmoved; probe in the seam itself (verba.sh), not a
  hand-composed document. Found and corrected: (I) Moby case variants
  before lower case (In\N before in\PvAN) -> a CASE RULE in the English
  analyser (raw EWT 56.9 -> 60.1); (II) the census counted analyses ->
  VOTES of words (Latin treebanks: English-judged sentences 21 -> 0);
  (III) the oracle counted the sentence as the document -> document
  census per treebank (like the tools). EWT primary dev/test 56.6/56.9
  -> 67.8/68.0 (pins 677/679); Latin unmoved 678/679/679. Gates
  resolutio 5, partes, oracle; planted fault red. REMAINS: pass-II
  appended readings (auxiliary, particle, subordinator, symbol 0%
  primary) and Moby's first code not always the frequent use -> T19
  class-prior rules + agreement (the sibling-course gate in
  lib/stml_macros.c).

## Original (Latin)

titulus: oratio: parsator orationis (linguae naturalis) in materia cum classificatione verborum trans linguas - spec v1+v2 scripta, nihil aedificatum

corpus: Interview XXIV responsa (project-specs/oratio-interview.md) + spec (oratio-spec.md, v1 + v2 cursus codicis). Doctrina: realismus moderatus (classes functione meritae, casus marginales per analogiam cum classe prima, ambiguitas ut listae candidatorum omni strato, ignotum = inventum non fractura). Gradus: I arbor plana (octeti textus plani; paragraphus/sententia/vocabulum cum partibus; porta corporis = extenta paragraphorum md; porta fissionis contra sententia_fissio, deinde substitutio post API eandem) · II vocabularium Latinum (WORDS venditum verbatim, tabula nuntium sigillata, clavis plicata u/v i/j; glossarium.stml; lint vocabula.sh super identificatores (nexus.tsv MMMMMMMMMDCCCLXVII verba) + commenta silvae) · III partes (classes XVII UD Latine, genus analysis per classem, attributa classes/linguae, oraculum CIRCSE + LLCT CC BY-SA vendendum, COVERAGE pinnata; ITTB/PROIEL/Perseus/UDante NC petita in build/ relata sola) · IV Anglicum (Moby PD, morphologia levis, oraculum EWT) · V resolutio per bracchia STML (pinna primae) · VI lemmata in gesta res_fts. Domus oratio/ forma md; silva.Oratio quaestionum solum; sensus WORDS derivatus. Semantica = stratum posterius naturae adiacens. Proximum: T1 (registrum, lexicon, cursor, registratio pythonicae) cum Fran iubente.

## Audit (2026-12-15)
verdict: out of date (rests on details no longer true)
evidence: the title says "nothing built", but oratio/ exists with 50
  files in oratio/fontes, tools (arbor.sh, sententiae.sh, verba.sh,
  oraculum.sh, vocabula.sh), oratio/partes/resolutio.stml (48 rules)
  and oratio/census/. The notes record stages I–V built through T18.
  The ticket is still marked parked.
suggest: rewrite — either close as the spec's build log, or retitle to
  what remains (stage VI: lemmas in res_fts records)
