<!-- issue 00168 | source: tabularium 01M1YYN00E7HTWTCR453PV8BEQ | written 2026-12-15 -->
# oratio: classification by SLOTS (umbrae) — a reading declares what it expects in the sentence; an umbra node = a known unknown from another kind's schema

slug: oratio-slot-based-classification-umbrae
tabularium id: 01M1YYN00E7HTWTCR453PV8BEQ
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-07   last event: 2026-09-08
tags: oratio, resolutio, stml-exemplaria, natura, visio
within: (none)
blocked by / blocks / follows / relates to: governed by (regit) the
  decree "oratio: the SUDOKU model — a constraint solver over candidate
  lists, never statistical guessing nor a total model (decisions
  36–42)" (decree, no status); continued by (continuat) "oratio:
  CLAUSE — a structure between sentence and word ..." (wanted, open)

## Description

(E.g. a verb expects subject/object, an adverb a verb.)

Fran's thought (2026-09-07, after T19b): 'a lot of classifiers would
have sort of slots, for example a verb might have subject and object
slots or an adverb might have a verb slot, and then if there is in the
same sentence something that qualifies to fill that slot that would
end up being one of the possible classifications ... "umbra nodes"
that represent known unknowns based on genera/schema of other nodes
will be a recurring pattern not just in this domain.'

= valency/argument structure: a reading (analysis-<class>) declares
RELATION slots (head, subject, object, governor) with conditions (kind
+ captured accidents); a sibling that satisfies the conditions fills
the slot, and the filling recommends the reading. Today the
resolutio.stml rules write this BY HAND per pair of classes (an
adposition governs a case = the adposition's object slot; agreement =
the adjective's head slot). Generalisation: slots in DATA per kind
(partes/valentiae.stml or the glossary canon), patterns generated from
the declarations; umbra [shadow] = an existential pattern fragment
(<**> inside the sentence — free Latin order) or an ordered one (the
sibling-course gate — English adjacency) with captured accidents.

Tension: preference by the number of filled slots = arithmetic on the
data plane (decree 30 forbids it) — it would be a law of the C
executor, not STML. MUTUAL filling (head <-> modifier) = a constraint
network = dependency parsing in shadow (spec par. 12 out of scope by
name; this is the bridge). GLR analogy: a forest of readings keeps all
(a packed forest at word level), not derivations; closer: Constraint
Grammar (Karlsson) but it reorders, never deletes. The same pattern
elsewhere: canon (required attributes/children = known unknowns of a
schema), natura relations of kinds, C calls (parameters = argument
slots). Signal to pull: hand-written rules > 12 (T19d).

## Notes

- 2026-09-07: Fran's refinement: an umbra is NOT a schema thing but a
  TREE NODE — 'more like an ambiguus node for the ast'. House
  precedent: the AMBIGUUS branches of the silva tree
  (arbor-stml-exhibita par. 3: alternatives share tokens by
  transclusion). Umbra = a node under a reading (analysis-<class>) that
  carries an expected but not yet identified dependent: relation
  (head/object/subject/governor), conditions as slots (expected class,
  case/number/gender captured from the reading itself — from the
  source codes: WORDS TRANS = accusative object, PREP ACC = object in
  that case, ADJ = agreeing head), candidates (a list — ambiguity as a
  list) and filling (a reference by word/analysis ordinals; empty = a
  FINDING). Born in the parts pass (data per class in C, reason named),
  filled by GENERIC patterns per relation (condition in the TREE, not
  in the rule: <umbra><casus>$c</casus></umbra> + a sibling
  <analysis-substantivi><casus>$c</casus></> — the T17 mechanism
  generalised), bound by reponere (the decreed verb). A filled umbra =
  a dependency edge (the tree grows structure without a parser); a
  reading whose umbra cannot be filled (bona adjective without a head)
  yields. Same in materia: a node 'known unknown with conditions, to be
  bound later' — a C call to an undeclared function, an md reference
  link before its definition, css var(). Design fork: hand-written
  agreement rules (T19d) or umbra first? Proposal: the sibling-course
  gate (T19c) is needed by both, then ONE umbra (the adposition's
  object — a rule that already exists, as a comparison) before 12
  hand rules.
- 2026-09-07: Fran's decision (2026-09-07): umbra = the right direction
  (T19c sibling-course gate, then one umbra as a skeleton, agreement as
  an umbra, not hand rules). Fran's long extension: a SEMANTIC LAYER —
  'mentioning certain types of things implies other subjects, and
  filling those subjects implies that one of the definitions /
  semantics for the word is more likely to be correct' = umbra at the
  SENSE level: a word sense (a WORDS reading already carries its own
  sense — bona/bonum/bonus distinct readings; Moby none) carries umbrae
  of expected things (frame: instrument, place, agent of some kind);
  filling by other words' senses recommends a sense (word-sense
  disambiguation by frames, selectional preferences). Condition types
  = natura kinds (35 models, 464 kinds, relations, glosses per
  language) — the 'later natura-adjacent layer' of spec par. 12 now has
  a path: the same umbra node, conditions typed by natura kinds instead
  of accidents. Prerequisite: an inventory of senses with typed
  relations (natura has kinds, not lexical senses; WORDS sense is text
  only). Not now.
- 2026-09-08: SKELETON BUILT (2026-09-07): the adposition-object umbra.
  Register 24 kinds / 170 slots (seal 54a5e44f): slot 'umbrae'
  LISTA_NODUS last in the 17 analyses, kind 'umbra' after the analyses
  (relation class case number gender filling-word filling-analysis,
  all INDEX; not written = free/empty), ORATIO_GENUS_ANALYSIS_ULTIMUM
  closes the classes. Annotator: an adposition reading with a case ->
  an object umbra in that case (_umbras_ponere). The T17 adposition
  rules turned into 'umbra-obiectum-accusativi/-ablativi' (ANY reading
  with an umbra of case c + a following noun in case c; cases literal
  because a capture in the umbra would bind to the first reading);
  orders <impletio vocabulum= analysis= umbra= ad-vocabulum=
  ad-analysis=/>; the executor validates, prefers both readings (first
  wins), reorders, then BINDS (sets filling-*, the filler's index
  returned by the 'preferred first' law; a repeated binding = repeated).
  Canon: umbrae/umbra/impletio declared, the drift guard knows filling.
  Measure: the T17 rule numbers + 1 per mille in Latin (729/771/772),
  English unmoved — the mechanism proven through the tree by the same
  metric. Remaining: head umbrae (adjective/determiner agreement — LLCT
  determiners 2,096 at 0%), the law 'filled umbrae win' in the
  executor, English umbrae (to + verb, have + participle).
- 2026-09-08: T19d beta — HEAD umbra and STAGES built (2026-09-07).
  Annotator: an adjective/determiner reading with a case carries a head
  umbra (relation 1) with the reading's own case, number, gender. 14
  generated rules umbra-caput-<case>-{sequente,praecedente} [following,
  preceding] (gradus="2", cursus="fratrum" [sibling course] to
  <elementa>): case literal (a capture binds to the first reading and
  does not retry), number + gender captured in the umbra, filler <*
  n="$b"> = any reading of a neighbour with the same accidents; orders
  <impletio>. Executor STAGES: <regula gradus=> (ordinary 1, canon), the
  program runs stage by stage, each stage against a NEW projection
  (stage 2 sees stage 1's reorderings), claims persist, LAW: a filling
  order whose filler word is already claimed and whose filler reading
  is not the first = repeated. Both forced by 'Cum puella bona ambulat'
  (in one stage the nominative rule ran before the ablative). Probes:
  Puella bona ambulat (bona adjective NOM), Cum puella bona ambulat
  (both ablative), Hoc templum est (determiner + NOM; raw first GEN P),
  Hoc est (pronoun; an empty umbra = a finding). NUMBERS: CIRCSE 72.9
  -> 76.5 (adjective 78.6%, determiner 19.9%), LLCT 77.1/77.2 ->
  78.8/78.6 (determiner 0 -> 18.7/18.1% over 2,096/1,914 words), EWT
  unmoved (English readings without case); coverage unmoved; pins
  765/787/785/753/754. Gates: resolutio 6, partes 1b, oracle, canon.
  REMAINING: the law 'filled umbrae win' (C), English object umbrae (to
  + verb, have + participle), proper noun/pronoun fillers if the
  numbers demand.
- 2026-09-08: T19d gamma — the UMBRA LAW built and MEASURED
  (2026-09-07). Form kept: after all stages the executor orders each
  word's readings — readings all of whose umbrae are filled by a
  NEIGHBOUR (distance 1) first, the rest in their order; words decided
  by a <praelatio> (class rule, exception, language rule) untouched;
  bindings into a reordered word returned (impletio-analysis reponere).
  C (_umbris_ordinare), never arithmetic in STML. MEASURES (5
  treebanks, tables per class): (1) three stages with demotion,
  explicit decisions ignored: every treebank fell (CIRCSE -0.5, LLCT
  -1.5/-0.9, EWT -0.2/-0.4) — a chance binding of a Latin reading
  overturned the language rule ('a' + die ablative), overturned the
  'supra' exception; demotion dropped adpositions with no object of
  known case (a capital-rule proper noun WITHOUT case) (-11 LLCT); (2)
  the same with explicit decisions kept: EWT even, LLCT +0.3/+0.5,
  CIRCSE -0.5 (adjectives -4 from demotion); (3) promotion alone at any
  distance: LLCT +0.5/+0.5, CIRCSE -0.5 (Seneca's nouns yield to a
  distant adjective homograph bound — a preceding rule binds the FIRST
  matching word, not the nearest); (4) neighbour promotion alone: lowers
  no treebank — CIRCSE 76.5 (=), LLCT 79.2/78.9 (+0.4/+0.3), EWT
  unmoved; pins 765/791/789/753/754; Hilarius umbrae bound 532,
  discordant 0, words reordered 44. FINDINGS: (a) 'object not found' is
  true evidence against an adposition (cum venit, ante venit) but
  useless until fillers of UNKNOWN case (capitalised proper noun,
  unknowns) can fill a case umbra; (b) 'the NEAREST matching word'
  needs the pattern machine's 'strictus' [strict] gate (neighbourhood a
  substitute); (c) two filled readings stay in rule (case) order — 'in
  bona terra' comes out nominative; a word's case decided structurally
  could break the tie. Tools: verba.sh -analyses column 'umbrae'
  (silva.Oratio.analyses().umbrae), oraculum.sh -regulae -ab N; the
  oracle wrapper under set -u with an empty table fixed. Gate resolutio
  7 + pythonica.
- 2026-09-08: T19e — ENGLISH by evidence (2026-09-07 evening). The
  cursus="strictus" gate of the pattern machine built (0c7f133f:
  sibling course without skips, neighbourhood). Rules:
  nomen-proprium-capitale-anglicum (any element + a word with a capital
  reading, strict: sentence-initial excluded; EWT PROPN 19 -> 64%);
  umbrae by CLASS (an English reading without case): 'to' particle and
  have/do auxiliaries — moved from the prior lists into ambiguous lists
  with their titles — carry an object umbra of class verb, filled by the
  NEAREST verb (a real auxiliary filler before a verb: have been);
  without a filling the language rule prefers Moby's first (to
  adposition 89 -> 99%, have verb; verbs 67 -> 73%); prior for
  contractions ('s 'm 'll) by the vocabularium-en source. ORDER: the
  evidence rules BEFORE all class priors — the 'to' adposition prior
  was deciding before the umbra was filled (particles 70 -> 15%
  measured). Executor: a filler law within a stage — a filler word
  decided by an EXPLICIT rule at this stage with another reading does
  not fill (have a car: Moby 'a' DNVP verb); a structural decision of
  the same stage does not block (LLCT -0.2 when it blocked). Capital
  rule: a pronoun reading excludes (I'm, It's), not an apostrophe
  (Debra's, coverage pinned). MEASURED AND REMOVED: the determiner head
  umbra (the + noun: Moby is/it's nouns preferred, auxiliaries -9); a
  distant-verb rule for have/do (have to go the price). NUMBERS: EWT
  75.3/75.5 -> 78.6/79.0 (pins 786/789), coverage unmoved, Latin wholly
  unmoved (76.5/79.2/78.9); 33 rules. Gates resolutio 1 + 8, partes 1b,
  oracle. OPEN in English: initial proper noun, homographs saw/work
  after a pronoun, there is, possessive determiners PRON (EWT custom),
  like verb, ranges.
- 2026-09-08: T19f — fillers of UNKNOWN case (2026-09-07 night). Three
  rules after the exact ones: a Latin reading with an object umbra (any
  case) or a head umbra (any case/number/gender) is filled by a
  neighbouring capital-rule proper noun (nativum capitalis, without
  case) — in Lucca, sancti Petri; corpus invariant: an unwritten
  accident of the filler matches. NUMBERS: CIRCSE 76.5 -> 76.8, LLCT
  79.2/78.9 -> 79.6/79.1 (pins 768/795/790), EWT unmoved; Hilarius
  umbrae bound 560; 36 rules. DEMOTION measured a THIRD time over
  fillers and REJECTED: (d) Latin adposition prior removed (the object
  alone decides) CIRCSE +0.1, LLCT -0.4/-0.3; (d)+(ii) an empty object
  umbra demotes LLCT -0.7/-0.6; (d)+(iii) any empty umbra LLCT
  -0.6/-0.5. CAUSE: an unknown word has NO reading (class 'ignotum' = a
  summary sign, not a node) — it cannot be bound; 18% of charter nouns
  are unknown. NEXT: an analysis-ignoti reading for unknown words (the
  kind exists in the register, unused) — a change visible to the
  register (projection, computus gold, Oratio.ignota()) in a new
  session; then demotion a fourth time; a charter glossary /
  orthography normalisation.
- 2026-09-08: T19g 2026-09-08 (decision in the tree, decree
  01M1ZNHQ3F): first measure of binding accuracy per rule — forced
  decisions (filling + umbra law) are 69–72% right in Latin, the lowest
  third (priors 85–98, untouched order 80–92). By author:
  umbra-caput-nominativus-sequente 1,452/1,454 words at 73/59%;
  dativus-sequente 37/41% in charters; vocatives 25–55%; lex-umbrarum
  51–57%; ablative object 84–86, accusative 77–84; incerti-proprii
  object 99% charters, 57% Seneca; incerti-proprii head preceding 45%
  Seneca / 83% charters. So umbrae are good as EDGES, not yet
  trustworthy as class DECISIONS: a chance binding of a homograph (a
  noun with an adjective reading agreeing with a neighbour) turns the
  class. Next: an index of forms falsely forced per rule; the case
  order in stage 2 (dative before ablative) breaks ties — the first
  suspect.
- 2026-09-08: T19g bis 2026-09-08 — ERRATA INDEX: oraculum.sh -errata
  [-auctor R] tabulates false decisions per rule (form, gold class,
  ours, binding PARTNER through the parent + the bound umbra both ways
  — the nearest —, DISTANCE); the AUTHOR table splits accuracy by the
  partner's distance (neighbour 1 | distant). FINDINGS: (1) DISTANCE
  discriminates the head rules — charters genitive following 99%
  neighbour / 33% distant, accusative 84/52, Seneca nominative 82/70
  (three quarters distant): the sibling-course orders PREFER any skip
  while the umbra law lifts only neighbours (the 2026-09-07 law
  restricted, order preference never); object rules the opposite
  (accusative object 64 neighbour / 84 distant: an object legitimately
  beyond a modifier) — restriction for heads only. (2) UD CUSTOM:
  charters' head nominative 61% even as neighbour, dative 27% — meus
  noster vester suus alius omnis ipse iste suprascriptus qui are DET in
  UD, the adjective reading wins the tie by list order (the finding
  'two filled readings in order' now named and counted: data, not a
  rule). (3) Seneca: a long tail of noun/participle/verb forms bound to
  an adjective homograph at distance 2–13 (abstrusa->torta @10,
  arua->indica @13). NEXT: a strict gate for heads (14 rules in strict
  course, measure on 5 treebanks; loose only if they can bind without
  preferring — a rule attribute), a determiner-over-adjective law by DET
  lemma (data), the unknown reading.
- 2026-09-08: T19h 2026-09-08 — STRICT GATE for heads measured twice.
  (I) all 16 head rules strict: forced decisions 76% right but primary
  falls everywhere (76.8 -> 75.2; 79.6/79.1 -> 78.5/78.5) — decisions
  halved, undecided words fall back to raw order, worse with an
  adjective homograph than a 70% guess. REJECTED. LESSON LEARNED: a 70%
  decision is not a condition, but removing it is not free — the
  SUDOKU doctrine meets its numbers. (II) KEPT: a strict stage — 16
  copies in strict course at stage 2 (-proximo), loose ones at stage 3;
  a neighbour of any case beats a distant one of an earlier case. 52
  rules. 76.9 / 79.7 / 79.3, forced 72.3/69.4/69.4, pins 769/796/792 +
  723/694/694: small, positive everywhere. Cost: 16 more generated
  rules — an argument for a pattern (#@) of head rules. REMAINING in
  the errata index: the charters' DET custom (data), Seneca's homograph
  tail (loose rules binding without preference — a rule attribute,
  edges only).
- 2026-09-08: T19i 2026-09-08 — CERTAIN DETERMINERS + the EXPLICIT-CLASS
  LAW. Data: the determiner list split by the lemma's gold class in
  three treebanks — certain (DET without exception: ipse 708,
  suprascriptus 415, omnis, meus, vester, ille, noster, tuus, suus,
  alius, iste, idem, nullus, talis ... ~4 thousand) under the title
  'determinantia', ambiguous (is qui quis aliquis quisquam PRON; unus
  NUM in Seneca / DET in charters — a discordant custom) without a
  title; forms excepted by lemma + accidents (tantum quantum ceterum
  neuter/ACC S M adverbs, hic NOM S M adverb, toto noun; solus removed).
  Prior rule 17 before the umbrae. CIRCSE 76.9 -> 80.0, LLCT 79.7/79.3
  -> 83.9/83.2 (the biggest jump of stage V), EWT unmoved; prior 95%
  right; forced 76%. EXECUTOR: the explicit-class law — a preference
  decides the class, evidence chooses the reading within the class
  (itself or a twin: the determiner copy of a bound adjective reading);
  carrier by head only, filler by the head or object of a decided
  carrier; same lemma and language; once per stage. Measured twice
  before the form was kept: without lemma/language EWT -0.3 (die), the
  object carrier corrected 'in bona terra' accusative. DOCTRINAL
  FINDING: under 'first wins' a preference fixes the READING where it
  meant the CLASS — decision and cell are not the same; the law now
  distinguishes. Pins 799/838/831.
- 2026-09-08: T19j 2026-09-08 — Seneca's TAIL measured four times,
  nothing kept. (A) a strong head only (noun / proper noun / pronoun;
  weak refused): CIRCSE +0.2, LLCT -0.1/-0.3. (B) a weak head binds
  without preference, the umbra law does not count it: same numbers —
  the preference on a weak head is not where the charters' value sits.
  (C) a strong twin alone substituted: CIRCSE +0.1, LLCT -0.2/-0.1
  (sancta noun for adjective). (D) a loose-stage carrier whose raw
  first reading is a noun/verb: binds but is not preferred — CIRCSE
  -0.4, LLCT -0.2/-0.4. Before: noun-only head patterns LLCT -0.6/-1.2.
  LESSON LEARNED: a distant adjective binding at 70% beats those words'
  raw order, Seneca's too; charters lean on adjective heads in place of
  UNKNOWN nouns (18%). Executor returned to 1e2fdd9d. The tail waits for
  the unknown reading (unknown heads into the table) and a dimension
  beyond agreement (verb slots) for Seneca's long sentences.
- 2026-09-08: T19k 2026-09-08 — THE UNKNOWN READING (SUDOKU decree 37
  built): an unknown word carries one analysis-ignoti reading (lemma =
  the folded form, nativum ignotum, source regula, language NOT written
  — flag lingua_ignota), the summary 'ignotum' unmoved; rule 21
  umbra-obiectum-ignoti binds an unknown object. Unknown HEADS measured
  and removed (53–57% charters, 33–56% Seneca, -0.1 primary everywhere):
  an unknown head is not evidence. Executor: a decision on a
  single-reading word is not marked as VAIN — an honest partition:
  charters' forced 76 -> 71% (single-reading fillers were inflating
  it), pins moved with the reason named; primary unmoved 80.0/83.9/83.2.
  NEXT: demotion a fourth time (adposition prior removed + an
  adposition reading without an object demoted) now that unknown
  objects can be bound.
- 2026-09-08: T19l 2026-09-08 — DEMOTION a FOURTH time measured, the
  table now COMPLETE (unknown reading), and rejected. E1 adposition
  prior removed: CIRCSE -0.1, LLCT -0.3/-0.2 — object rules accept only
  noun fillers (cum eo, in ipsa without evidence). E3a object filler of
  any class (by case): LLCT +0.1/+0.1, CIRCSE -0.1. E3b + an explicit
  adposition reading with no object anywhere demoted: NOTHING changed —
  errata index: the other readings of an object-less adposition are
  worse (initial A = a capital-rule name, de noun, super verb, ad
  adverb); cum conjunction = 2 words in Seneca. LAW: a sound
  contradiction with no substitute in the table is worth nothing — the
  cell 'cum conjunction' needs evidence of its own (a finite verb it
  governs), not the absence of an object. Rejected four times: never
  again without a new dimension. NEXT: verb slots (subject/object of a
  finite verb; cum + finite verb = conjunction) — the perpendicular
  dimension that Seneca's tail and cum demand; a pattern (#@) for the
  32 generated head rules.

## Original (Latin)

titulus: oratio: classificatio per LOCULOS (umbrae) - lectio genus suum declarat quid in sententia exspectet (verbum subiectum/obiectum, adverbium verbum), nodus umbrae = ignotum notum ex schemate generis alterius

corpus: Cogitatio Frani (2026-09-07, post T19b): 'a lot of classifiers would have sort of slots, for example a verb might have subject and object slots or an adverb might have a verb slot, and then if there is in the same sentence something that qualifies to fill that slot that would end up being one of the possible classifications ... "umbra nodes" that represent known unknowns based on genera/schema of other nodes will be a recurring pattern not just in this domain.' = valentia/structura argumentorum: lectio (analysis-<classis>) loculos RELATIONUM declarat (caput, subiectum, obiectum, regens) cum condicionibus (genus + accidentia capta); frater qui condicionibus satisfacit loculum implet, impletio lectionem commendat. Hodie regulae resolutio.stml hoc MANU per par classium scribunt (adpositio casum regit = loculus obiecti adpositionis; concordantia = loculus capitis adiectivi). Generalizatio: loculi in DATIS per genus (partes/valentiae.stml aut canon glossarii), exemplaria ex declarationibus generata; umbra = fragmentum exemplaris existentiale (<**> intra sententiam - ordo liber Latinus) aut ordinatum (ianua cursus fratrum - Anglica adiacentia) cum accidentibus captis. Tensio: praelatio per numerum loculorum impletorum = arithmetica in plano datorum (decretum XXX vetat) - lex executoris C esset, non STML. Impletio MUTUA (caput <-> modificator) = rete condicionum = parsura dependentiarum in umbra (spec par. XII extra scopum nominatim; haec est pons). Analogia GLR: silva lectionum omnes servat (silva pacta gradu verbi), non derivationes; propior: Constraint Grammar (Karlsson) sed permutat, numquam delet. Idem exemplar alibi: canon (attributa/liberi necessaria = ignota nota schematis), natura relationes generum, vocationes C (parametri = loculi argumentorum). Signum pullandi: regulae manu scriptae > XII (T19d).

## Audit (2026-12-15)
verdict: partly done
evidence: umbrae are built: oratio/partes/resolutio.stml has 14
  subject/verb-object umbra rules (e.g. 'umbra-subiectum-sequente-
  proximo' at line 659, 'umbra-subiectum-sequente' at 1037), so verb
  slots now exist beyond the notes' last state. No partes/valentiae.stml
  exists (oratio/partes holds only resolutio.stml): the generalisation
  of slots into DATA, with patterns generated from declarations, is not
  built. The semantic (sense-level) umbrae are explicitly "not now".
suggest: rewrite — keep only the DATA generalisation (valentiae) and
  the sense layer
