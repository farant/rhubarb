<!-- issue 00195 | source: tabularium 01M32P1023ZESYY37MPHKS62X6 | written 2026-12-15 -->
# Text addressing: sentence locations from hash + minting order with redirects (a general library; first case Lapide, adopted into markdown)

slug: text-addressing-hash-mint-order-redirects
tabularium id: 01M32P1023ZESYY37MPHKS62X6
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-21   last event: 2026-09-21
tags: textus, inscriptio, identitas, lapide, oratio, md, visio
within: "stable textual deep-linking library" (a regio [region], no
  status; 01M37HJA1HK6ZWJE1JM6RGJ52A)
blocked by / blocks / follows / relates to:
  blocked by: "text stack + addresses: is the identity sentence splitter
    (sententia_fissio or oratio_sententiae) and key normalisation (NFC,
    spaces, quotations) written once?" (apertum, open)
  related (this ticket side a): "After the annotation ladder: entities
    &nomen; + projections (derived views)" (parcatum, parked)
  related (this ticket side b): "Rhubarb as a shippable artefact:
    cleaning up the markdown documents and the necessary building stones
    (order of steps)" (parcatum, parked)
  related (this ticket side b): "Home-grown text stack: FreeType +
    HarfBuzz + ICU + PDF in one C89 tree (Fran's cause; Latin names not
    yet sealed)" (parcatum, parked)

## Description
Fran's design, 2026-09-21 (conversation only; nothing built, nothing
decided).

SHAPE: c1.s4.pxyz7.abcd8.2 = chapter . section . paragraph . sentence .
discriminator. Sentence = hash of the text (Crockford alphabet,
truncated, in the manner of uuid5); paragraph = a Merkle hash over its
sentences; the discriminator .N is in MINTING order (not text order),
unique over the whole history (abcef.10 before abcef.3 is allowed);
section and paragraph are OPTIONAL in the address (a sentence is unique
per chapter: c1.abcd8.2 is enough), but addressable in themselves (c1.s4,
c1.pxyz7 = the start). A change of text = a new id + a redirect from the
old to the newest. DISTINCT from sententiae (01KYAJX10H): there the
locations are written by the author and the text is stable; here the
locations are derived from parsing and the text is LIVE (editions,
continuous revisions). First case: ../lapide (the commentaries of
Cornelius a Lapide, html, one file per chapter per language, 31
languages) - a continuous process of deep links.

CONSEQUENCES (Claude's analysis): (1) the address is NOT computed from
the text alone - .N is registry state; so the MINTING LOG = the truth,
append-only, committed beside the text (the tabularium pattern: jsonl is
the truth, the projection is rebuildable). (2) redirects always go
FORWARD in minting order, so cycles are impossible by construction;
reverting a text mints a NEW id and never revives the old one. (3) a
short hash collides (5 characters = 25 bits: 500 sentences 0.4 %, 2000
6 %, 50000 with history 37 %) - the discriminator already absorbs this IF
the counter is kept per hash PREFIX, not per text; so the length need
never grow. (4) a paragraph should be hashed over the MINTED ids of its
sentences, not over the raw hashes - repeated litany paragraphs ('Ora
pro nobis') are distinguished for free; the same counter for paragraphs.

OPEN QUESTIONS: (a) edit versus delete+insert = an ALIGNMENT decision;
split (1 into N), merge (N into 1), delete (a tombstone to the surviving
paragraph) need their own redirect shapes; the decision is to be written
as an EVENT, never recomputed (a better heuristic does not rewrite
history); the author has power to correct; similitudo.h [the similarity
library] for punctuation. (b) the sentence splitter defines identity -
against the sententiae decision ('anchors never to parser output'); it
agrees if the log FREEZES the parse: a better splitter = ordinary
split/merge events, unchanged sentences keep their ids. Normalisation to
be frozen early and versioned (two public functions, the sententiae
pattern). (c) AMBIGUOUS grammar: C, S, P are in the Crockford alphabet -
'p1234' and 's1234' are valid hashes. Crockford excludes I L O U: type
letters taken from those never collide with a hash; or a prefix on every
segment. (d) ORDINAL chapter/section are fragile in live documents (an
inserted section renumbers those after it): the sentence is the
authority, s and p are HINTS (a mismatch is reported as 'moved', but
resolution still succeeds).

MEASURED in ../lapide (2026-09-21): Genesis 38 - the 'verse-N' anchors,
17 of them, are THE SAME in all 11 languages inspected, so section =
VERSE, from the author, language-independent (ordinal fragility belongs
to markdown only); 76 or 77 paragraphs per language; 520 of 551 commits
touch html; en + la files with history 2284, median 5 revisions, p90 11,
changes of few lines; the latest change to Genesis 38 = a search toggle
(page chrome, not text).

WHAT THE LAPIDE CASE ADDS: (i) LANGUAGE is part of the address - a hash
of the text, so Latin and English have nothing in common; uniqueness =
per chapter PER LANGUAGE; 'show the Latin of this sentence' = a SEPARATE
layer of links (verses for free, paragraphs mostly by position, sentences
by an aligner or by hand). (ii) the redirect log = a STALENESS detector
for translations: a translated sentence records the id of its source; a
redirect of the source flags the translation for review (31 languages:
four sentences to review, not the whole chapter). (iii) URL fragments do
NOT reach the server: a '#id' redirect must be resolved within the page -
an empty anchor for each historic id at the successor's location, with no
script; so uniqueness per chapter is right (chapter = file = page); a
move across chapters needs a table. (iv) hash over the COOKED text (tags
removed, entities decoded) - bold, links, page chrome do not disturb the
ids; the same law for markdown (both house parsers provide decoded
text). (v) splitter: oratio covers Latin and English; Japanese, Arabic
etc. need punctuation rules per script - start with la + en.

RECOMMENDATIONS: a FORMAT-BLIND library - input = ordered units of
cooked text under a chapter, with optional section keys; output =
addresses + log events. Lapide: html, then oratio, then the library;
markdown: md, then oratio, then the library (an honest adoption: the same
library, a different front). A GATE BORN RED = the git history of
Lapide: replay each file's commits through the library, every address
ever minted must resolve at HEAD; the same run COUNTS splits / merges /
deletions before any alignment rule ('census before rule'). New minting
is needed: nanoid coins random only (decision 01M274VT4R); sigillum.h
gives SHA-256; oratio_sententiae gives spans. LINK with the tabularium
thread of the same day: for markdown plans, a heading should be treated
as a SENTENCE and work anchored to its id, not to 's4'; meanwhile an
index of ULID mentions in markdown (676 mentions, 241 items of 697
cited, the reverse index today sees only code) is earlier and cheaper.

## Notes
- 2026-09-21: FRAN 2026-09-21 (conversation, part II): (1) SECTIONS =
  manual judgments of the editor (or at least should be allowed to be).
  (2) SENTENCES as automatic as possible, manual corrections perhaps
  needed - uncertain. (3) ADDRESS OF A WORK: a library of scholastic
  works, e.g. 'lapide.fr.ch1', 'augustine.city-of-god.ch5'; the language
  either always present or inferred from the reader's defaults or
  preferences.

  MEASURED (the oratio splitter over Latin Genesis 38, text extracted
  from html, 76 paragraphs): 259 prose sentences, of which 46 are bare
  numbers ('1.' '2.' - Vulgate verse numbers and fragments '16,') and 10
  end in 'vers.' (a false split: 'Secundo, vers.' | '16, Thamar
  dolose...'); 'S. Augustino' is held CORRECTLY. So about a fifth are
  artefacts, but concentrated in ONE abbreviation and ONE number
  pattern - curable by rules (an abbreviation index per corpus), not by
  per-sentence corrections.

  Claude's RECOMMENDATIONS: (a) PRINCIPLE - corrections of BOUNDARIES
  live in the text, corrections of LINEAGE in the log: a boundary is a
  property of the text (it migrates with the text, format-neutral),
  lineage a property of history. For a false boundary after an
  abbreviation: an NBSP after the period ('vers. 16') = typographically
  right AND a signal to the splitter 'it does not end here'; normalise
  NBSP to a space before hashing. Sections likewise in the text (keys
  written by the editor, not ordinals: Lapide already has 'verse-N',
  'synopsis', 'vulgate-text' - so keys are STRINGS, not numbers only).
  Lineage corrections (this sentence is that one's successor) = events in
  the log, by id; redirects follow. (b) TWO LAYERS of address: a LOCATOR
  path DECLARED by the work down to the unit of scope
  (author.work.[book|part|question...]; the Summa, the City of God and
  Lapide have different hierarchies which scholars already cite) + a
  universal machine within the unit (section?, paragraph?, sentence).
  Fran's 'chapter' plays a TECHNICAL role: scope of uniqueness = one
  registry = one page; the work declares which level that is. (c)
  LANGUAGE: addresses of STRUCTURE (down to section/verse) hold without
  language and are resolved by the reader's preference (the FRBR 'work'
  level); addresses of TEXT (a paragraph/sentence id) already determine
  the language (the hash exists only in one language's registry) - the
  canonical form should carry it, input should tolerate its omission.
  The segment is really an EDITION (two English translations are
  possible), the ordinary form = the bare language code. An optional
  segment IN THE MIDDLE increases ambiguity in the grammar (a two-letter
  code versus a slug): a mark of its own (e.g. '@fr' at the end) makes
  omission trivial. (d) TRAP: the Lapide corpus carries the suffix '_lt'
  for Latin, but ISO 639-1 'lt' = Lithuanian, Latin = 'la' (the html
  lang attribute rightly has 'la') - addresses should use 'la'.
- 2026-09-21: FRAN 2026-09-21 (part III): in markdown the form
  'something-spec.s4.abcd.1-.qyzr.1' = a RANGE (from sentence to
  sentence, the second end RELATIVE); '.1' is inferred if omitted.

  MEASURED: the plans in project-specs (47 files, 2333 KB, through
  md/extenta.sh): 6041 prose paragraphs = 43.2 % of bytes; 946 CODE
  FENCES = 52.3 %; 77 tables = 3.0 %; 600 headings = 1.2 %; 3817 list
  items. So 'sentence' covers less than half of a plan - a LAW OF UNITS
  is needed for non-prose blocks (a fence = one unit? a line? a table =
  a row?). File names: among tracked .md files 12 base names are shared
  by several files ('findings.md' 34, 'CLAUDE.md' 15, 'README.md' 14) -
  a work slug from the base name alone is NOT enough.

  Claude's ANALYSIS: (1) inferring '.1' is SAFE BECAUSE the counter
  follows minting order through history: bare 'abcd' = the first minting
  of the prefix forever; if it were text order, a duplicate inserted
  above would change the meaning. Canonical form = the shortest ('.1'
  omitted). (2) RANGE: a hyphen conflicts with slugs ('something-spec',
  'city-of-god'); the rule 'a segment ending in - opens a range' works
  but is fragile to read; the natural alternative in a dot grammar = an
  EMPTY segment ('abcd..qyzr', in the manner of git A..B). A relative
  second end forces the same scope by syntax (good). SEMANTICS under
  edits: each end follows its own redirects; cases: an end deleted
  (tombstone -> nearest survivor), order inverted after a transposition,
  MIDDLE sentences inserted (the range silently grows). So a range
  should carry a SEAL (Merkle over the ids of the included sentences
  when minted = the paragraph idea generalised to an arbitrary span);
  the resolver reports INTACT / CHANGED (k inserted, m edited) / BROKEN.
  For tabularium: 'the plan passage has changed since the work was
  written' = exactly the desired staleness signal. (3) SECTION in
  markdown: the heading ITSELF is a sentence with its own id - section
  key = the id of the heading sentence; retitling = an ordinary
  redirect, an ordinal 's4' is not needed. (4) TRACKING by OPT-IN: a
  file gets a registry when it is first cited (its whole state is minted
  then), then minting at COMMIT (a pre-commit hook, like the Latin check
  and lint); 1180 files not from day one. (5) TRAP of worktrees:
  per-prefix counters in parallel branches can mint the same '.2' (the
  distributed-counter problem that pushed Beads to hash ids); a small
  exposure (duplicates and collisions only) but real.
- 2026-09-21: FRAN 2026-09-21 (part IV): stable anchors for CODE other
  than line numbers? + semantically aware parsers and heuristics for
  choosing the parser per file.

  PRIOR ART (not to be forgotten): parked item 01KY3D7EJP, CLOSED
  2026-07-22 - code identity ALREADY SHIPPED as a PLANTED 'nid' (a ULID
  in an STML annotation in a comment, the formatter mints it on writing,
  ONE identity space for tabularium and code, a two-way ring; the index
  build/identitates.tsv carries the byte spans of the unit). Decisions
  there: granularity = TOP-LEVEL units only, on request, never
  everywhere (the MPS disease); minted once, then stable.

  TWO STRATEGIES, complementary: PLANTED (nid: identity independent of
  content, survives a total rewrite, no aligner, cost = a mark in the
  source, only what is wanted) versus DERIVED (hash + minting order: no
  mark in the source, EVERY unit citable at once, cost = registry +
  aligner + redirects, identity under heavy rewriting is a guess). Code
  has comments (a side channel invisible to the compiler); Lapide's prose
  has none; markdown has HTML comments. A possible promotion: a derived
  address cited often is promoted to a planted nid.

  MEASURED (lib/stml.c, proxy: lines ending in ';' inside function
  bodies; 175 bodies, 2928 lines): NOT unique within the FILE 71 %; NOT
  unique within their own FUNCTION 26 % ('redde FALSUM;' [return false]
  76, 'i32 i;' 62, 'redde NIHIL;' [return null] 56, 'frange;' [break]
  41). So a sentence hash in code is weak: the discriminator would carry
  almost all of the identity and aligning 76 identical sentences = mere
  positional guessing. CONCLUSION: the scheme carries over to code at the
  level of the DECLARATION (where the NAME is a key written by the
  author, like an editor's section key) and in COMMENTS (they are prose -
  oratio already parses them), NOT well in code statements; below a
  named unit = a relative range or a structural path.

  A SMALL AND VALUABLE GAP in tabularium: the 'symbolum' [symbol] anchor
  carries NO SEAL (the 'via' [path] anchor does, but of the whole file) -
  a note about a function does not know whether the function changed. A
  seal over the TOKEN STREAM of the definition (not the bytes) = immune
  to the formatter, which reformats whole files in pre-commit. The spans
  are already in the indexes.

  LINEAGE IN CODE IS OFTEN KNOWN, not to be guessed: renominare.sh [the
  rename tool] knows the old and new name at that very moment -> it can
  write an EXACT redirect (today a symbol anchor becomes 'unresolved'
  after a rename, with the most similar candidates); the formatter and
  Editio likewise. In prose the aligner guesses; in code the house tools
  testify.

  CHOOSING THE PARSER - measured (tracked files by suffix): .txt 3376,
  .md 1237, .c 1112, .h 408, .html 268, .sh 241, no suffix 163 (of which
  only 3 are '#!/bin/bash'; most are binary), .thistle 46, .stml 37. At
  the top level a table of suffixes + shebang covers almost everything
  (tools/diagnostica.sh is already a suffix dispatcher). The real problem
  = NESTED GUESTS: fences in md (946 in the plans alone, 52 % of bytes;
  a 'fence hook' named in md/CLAUDE.md but not designed), heredocs in
  bash (often python), script/style in html, prose and STML in comments.
  There the guest is mostly DECLARED by the host (the fence info string,
  the command before a heredoc, the type attribute) - heuristic = reading
  the declaration, sniffing only as a fallback. One registry of guests
  (name -> materia client) would serve three clients at once; the
  address path then crosses parser boundaries (plan.md . fence .
  function).

  STRUCTURAL PROPOSAL: addressable units should be DECLARED in the
  materia registry (a kind attribute, in the manner of 'diagnosticum'),
  derived by ONE walker - the address library stays format-blind and any
  new client gets units for free.
- 2026-09-21: CORRECTION (Fran 2026-09-21: 'did you look at the
  python?') - I had NOT; pythonica/README.md + silva.py read. The
  code-side machinery I said was 'to be built' ALREADY EXISTS for the
  most part:
  - normalisation by token stream = Editio.replace anchors (TOKEN
    SEQUENCE, whitespace indifferent; ambiguity REFUTED with named lines)
  - scope to a named unit = the 'intra=' parameter (selecta,
    replace_selecta, Prosa.elementum/saeptum)
  - code ALIGNER = silva.differre / differre_git (./silva/differre.sh
    -git): pairs of units KEYED by name, status ADDED/REMOVED/CHANGED,
    verdict cosmetic|documentary|substantive. TESTED today over
    lib/stml.c ad54e83c~1..17654a7b: 3 functions ADDED, 3 CHANGED
    substantive - exactly the closing arc. LIMIT: key = name, so a
    rename = REMOVED + ADDED (only renominare knows the lineage).
  - comment sentences = Commentum.sententia(n | continet=) through the
    oratio sentence reader (found there: the abbreviation table lacks
    'par.' - the same class as Lapide's 'vers.')
  - markdown sections = Prosa.sectio(titulus|incipit|continet, gradus)
    (the rule 'heading up to a heading of level <=' ALREADY in Python),
    .saeptum(lingua, n, intra), .elementum(n, intra)
  - a single writing point = .applicare() (guard against stale reads,
    format, check, diff against the text before; Fructus.unitates());
    Refactio across files; commissio = the commit point (gates,
    forbidden paths, git mv accepted)

  WHAT IS MISSING = DURABILITY: all anchors are resolved NOW and consumed
  after an edit ('thing consumed after edit - select again'; 'spans GO
  STALE (version)'). Nothing persists across sessions. So the address
  scheme = the DURABLE form of the selectors the python already
  resolves; FIRST CLIENT = pythonica: an address should be accepted
  wherever a name/title/fragment is accepted today, and .applicare()
  should emit EXACT lineage events (it already computes the difference
  of units).

  LIMIT OF THE POINT: .applicare() is not universal (Fran writes by
  hand; the Edit tool bypasses pythonica). The universal point = the
  COMMIT: exact lineage where pythonica acted, inferred through
  differre_git in pre-commit elsewhere.

  WHERE TO BEGIN - measured (silva.citata() today): path citations in
  markdown 6011 = present 3495, bare 1480, MOVED 453, ABSENT 583 (17 %
  moved or absent); symbols 2697, absent 149 (5.5 %); absences by
  directory: project-specs 516. Rot dominates at the level of the FILE
  and the SYMBOL, and both changes pass through pythonica's functions
  (git mv through commissio; renominare). So the redirect log should
  start from the coarse levels where lineage is EXACTLY known and rot is
  measured, before the sentence level.

  DIRECTION OF THE HOUSE: Python is migrating into C (silva.exemplaria
  DELETED 2026-09-18, 'a foreign parser in the middle of the chain');
  README: 'the truth stays in C'. The address library = C with a
  -machina output; pythonica = a thin face.
- 2026-09-21: FRAN 2026-09-21 (part VI): the scheme applied to internal
  markdown + non-prose 'figures' - does it imply a companion file
  (sidecar) or a data structure?

  Claude's ANSWER: YES, persistent state is unavoidable (the .N counter
  and redirects are not derived from the text), but MUCH smaller than
  'an order per sentence'.
  TRUTH (committed, append-only, grows with EDITS not with size): (1)
  lineage edges - edit 1:1, split 1:N, merge N:1, tombstone; each records
  its source (exact from a tool / inferred by the aligner / manual); (2)
  number assignments for DUPLICATE GROUPS (minting order != text order,
  so unrecoverable from the text); (3) manual lineage corrections; (4)
  minted ranges with a Merkle seal; (5) algorithm versions
  (normalisation, splitter, law of units); (6) seals of referenced
  figures and projections.
  CACHE (build/, rebuildable): id -> byte span of the present text; the
  reverse-link index. Spans are NEVER truth (they go stale with every
  edit).
  KEY INSIGHT: a live and unique unit NEEDS NO ORDER - its id is
  recomputed by hashing the present text; the occupied id space = live
  ids + ids named in edges; a new sentence with prefix 'abcd' is tested
  against both. So eager minting (Lapide: every id on a public page
  citable) costs nothing more. The exception = duplicates (rare in
  prose; in code 71 % - confirming that code statements fit badly). The
  FULL hash (not only the prefix) should be kept in the edges so that
  identity is verifiable.

  FIGURES - three kinds: (a) fence/table: a hash of the content like a
  sentence, OR an editor's key in the fence's INFO STRING (tested: the md
  parser keeps '<md-info!>c #ansa-lectoris' whole, the language derived
  separately - no parser change); (b) image/external file: the markdown
  text does NOT change when the image's bytes change, so the NAME is the
  key and the BYTES give the seal - the same pattern as code
  declarations; scholars cite figures by title, not by content; (c) a
  projected block: a reference in the file, a seal in the log.
  GENERALISED PRINCIPLE: the AUTHOR'S INTENT lives in the text (section
  keys, boundaries, figure keys, projection references); the MACHINE'S
  STATE in the log (lineage, counters, seals).

  WHERE IT LIVES: an event log PER DOCUMENT, a SELF-STANDING format
  (Lapide is a separate repository - it cannot depend on tabularium;
  tabularium keeps addresses as anchors and asks the library to resolve
  them). Document identity = ONE mark planted at the head of the file
  (an HTML comment in md, meta in html): at once an opt-in sign AND
  renames for free (the file carries its own identity; the log is keyed
  by document id, not by path). House precedent: 146 worklog companion
  files (x.c + x.worklog.md). The central alternative (one jsonl) trips
  on worktree merges: the repository LACKS .gitattributes, so not even
  tabularium.jsonl has 'merge=union' - parallel appends at the end of a
  file conflict (a separate gap, cheap to heal).
- 2026-09-21: FRAN 2026-09-21 (part VII): another option - the log IN
  the markdown file itself, a base64 line at the end (JSON perhaps
  compressed before base64).

  MEASURED (a synthetic log, the minimal-truth form): 250 edges, 256-bit
  hash: jsonl 51.8 KB -> zlib+b64 32.6 KB (63 %) -> binary+b64 25.4 KB
  (49 %); 128-bit hash: 36.2 -> 19.9 (55 %) -> 15.0 (41 %); 1000 edges
  128-bit: 144.8 -> 78.7 -> 59.9 KB. Compression helps LITTLE because the
  payload = hashes = random bytes; binary packing beats zlib. Scale: the
  plans in project-specs have median 37 KB, p90 98 KB - a tail of 250
  edges ~ half the document itself. Reducers: ONE hash per edge is
  enough (the successor is either live = recomputable, or the source in a
  later edge); 128 bits is enough.

  Claude's JUDGMENT: a VALID option with one real advantage - the file
  STANDS ALONE (rename, copy across repositories, a document that
  TRAVELS: pasted in a forum, sent to a translator - a companion file is
  lost). Precedents: inline source maps, the ZIP central directory, the
  PDF xref. BUT compressed base64 = the WORST encoding for a git-tracked
  file read by agents and edited by hand: (a) GIT - an opaque blob is one
  line, any change rewrites the whole line (compression avalanche), two
  branches touching the same document ALWAYS conflict and cannot be
  resolved by hand; plain lines merge by union; (b) AGENTS read whole
  files (the CLAUDE.md law) - the blob = pure context cost on every
  read, base64 nearly the worst for a tokenizer (the trap class of
  01KYCMQMED); a companion file is never read unless needed; (c) HAND - a
  huge last line is easily damaged, a checksum is necessary.
  IF EMBEDDED: lines of PLAIN TEXT in a trailing HTML comment (diffable,
  mergeable, grep-able). RECOMMENDATION: ONE FORMAT, TWO CARRIERS (in the
  manner of source maps): external as the ordinary one for documents
  resident in the repository; inline for a travelling copy;
  export/import converts; the planted document-id line = the index. The
  library reads the log through a storage SEAM, ignoring the carrier.
  LAPIDE: a published page MUST carry its redirect anchors IN ITSELF
  (fragments do not reach the server) and there the html itself is the
  source - so embedding is natural, but as plain working anchors, not a
  blob.

## Original (Latin)
titulus: Inscriptio textuum: loci sententiarum ex hash + ordine cusionis cum redirectionibus (bibliotheca generalis; casus oriens Lapide, domesticatio in markdown)

corpus:
```
Consilium Frani 2026-09-21 (colloquium solum; nihil aedificatum, nihil decretum). FORMA: c1.s4.pxyz7.abcd8.2 = caput . sectio . paragraphus . sententia . discriminator. Sententia = hash textus (alphabetum Crockford, decurtatum, more uuid5); paragraphus = hash Merkle super sententias suas; discriminator .N ordine CUSIONIS (non ordine textus), unicus per totam historiam (abcef.10 ante abcef.3 licet); sectio et paragraphus in inscriptione OPTIONALES (sententia per caput unica: c1.abcd8.2 sufficit), sed per se addressabiles (c1.s4, c1.pxyz7 = initium). Mutatio textus = id novum + redirectio a vetere ad novissimum. DISTINCTUM a sententiis (01KYAJX10H): ibi loci ab auctore scripti et textus stabilis; hic loci ex parsatione derivati et textus VIVUS (editiones, revisiones continuae). Casus oriens: ../lapide (commentaria Cornelii a Lapide, html, plagula una per caput per linguam, XXXI linguae) - processus continuus nexuum profundorum.

CONSEQUENTIAE (analysis Claudii): (1) inscriptio ex textu solo NON computatur - .N status registri est; ergo ACTA CUSIONIS = veritas, solum-appende, iuxta textum commissa (forma tabularii: jsonl veritas, proiectio reficibilis). (2) redirectiones semper ANTRORSUM in ordine cusionis, ergo cycli impossibiles per constructionem; reversio textus id NOVUM cudit, numquam vetus resuscitat. (3) hash brevis collidit (V signa = XXV bit: D sententiae 0.4 %, MM 6 %, MMMMM cum historia 37 %) - discriminator id iam absorbet SI numerator per PRAEFIXUM hash tenetur, non per textum; longitudo igitur numquam crescere debet. (4) paragraphus super ids sententiarum CUSAS hashetur, non super hash crudos - paragraphi litaniae repetiti ('Ora pro nobis') gratis distincti; paragraphis numerator idem.

QUAESTIONES APERTAE: (a) editio contra deletio+insertio = decisio ALINEATIONIS; scissio (1 in N), fusio (N in 1), deletio (tumulus ad paragraphum superstitem) formas redirectionis proprias poscunt; decisio ut EVENTUS scribatur, numquam recomputetur (heuristica melior historiam non rescribit); auctori potestas corrigendi; similitudo.h pro punctatione. (b) fissor sententiarum identitatem definit - contra decisionem sententiarum ('ancorae numquam ad exitum parsatoris'); concordat si acta parsationem CONGELANT: fissor melior = eventus scissionis/fusionis ordinarii, sententiae immutatae ids servant. Normalizatio mature congelanda et versionanda (duae functiones publicae, exemplar sententiarum). (c) grammatica AMBIGUA: C, S, P in alphabeto Crockford sunt - 'p1234' et 's1234' hash validi. Crockford I L O U excludit: litterae typorum inde sumptae cum hash numquam collidunt; aut praefixum in omni segmento. (d) caput/sectio ORDINALES fragiles in documentis vivis (sectio inserta sequentia renumerat): sententia auctoritas, s et p INDICIA (discrepantia = 'motum' nuntiatur, solutio tamen succedit).

MENSURATA in ../lapide (2026-09-21): Genesis 38 - ancorae 'verse-N' XVII in omnibus XI linguis inspectis EAEDEM, ergo sectio = VERSUS, ab auctore, lingua-independens (fragilitas ordinalis ad markdown solum pertinet); paragraphi 76 aut 77 per linguam; commissa html tangentia 520 ex 551; plagulae en + la cum historia 2284, mediana V revisionum, p90 XI, mutationes paucarum linearum; mutatio novissima Genesis 38 = commutator quaesitionis (chroma paginae, non textus).

CASUS LAPIDE ADDIT: (i) LINGUA pars inscriptionis - hash textus, ergo Latina et Anglica nihil commune habent; unicitas = per caput PER LINGUAM; 'monstra Latinam huius sententiae' = stratum nexuum SEPARATUM (versus gratis, paragraphi fere positione, sententiae per alineatorem aut manum). (ii) acta redirectionum = detector VETUSTATIS translationum: sententia translata id fontis sui notat; redirectio fontis translationem ad recensionem signat (XXXI linguae: sententiae quattuor recensendae, non caput totum). (iii) fragmenta URL ad servum NON perveniunt: redirectio '#id' intra paginam solvenda - ancora vacua pro quoque id historico ad locum successoris, sine scripto; ideo unicitas per caput recta (caput = plagula = pagina); motus trans capita tabulam poscit. (iv) hash super textum COCTUM (tags sublati, entia decocta) - litterae crassae, nexus, chroma paginae ids non agitant; lex eadem pro markdown (ambo parsatores domus textum decoctum praebent). (v) fissor: oratio Latinam et Anglicam tegit; Iaponica, Arabica etc. regulas interpunctionis per scripturam poscunt - incipe a la + en.

COMMENDATIONES: bibliotheca FORMAE CAECA - initus = unitates ordinatae textus cocti sub capite, clavibus sectionum optionalibus; exitus = inscriptiones + eventus actorum. Lapide: html, deinde oratio, deinde bibliotheca; markdown: md, deinde oratio, deinde bibliotheca (domesticatio honesta: bibliotheca eadem, frons alia). PORTA NATA RUBRA = historia git Lapidis: commissa cuiusque plagulae per bibliothecam replicare, omnis inscriptio umquam cusa ad HEAD solvatur; cursus idem scissiones/fusiones/deletiones CENSET ante regulam alineationis ullam ('census ante regulam'). Cusio nova opus est: nanoid monetae fortuita sola (decretum 01M274VT4R); sigillum.h SHA-256 dat; oratio_sententiae extenta dat. NEXUS cum filo tabularii eiusdem diei: pro planis markdown caput ut SENTENTIA tractetur et opus ad id eius ancoretur, non ad 's4'; interim index mentionum ULID in markdown (676 mentiones, 241 res ex 697 citatae, index reversus hodie codicem solum videt) prior et vilior est.
```

## Audit (2026-12-15)
verdict: still valid (parked design; nothing built)
evidence: no address library found - no header in include/ or source
  in lib/ minting hash-plus-order sentence ids or keeping a redirect
  log (searched for cusio / redirectio; hits are moneta.h, which mints
  ULID and nanoid only, and unrelated web code). Its blocker, the
  identity-splitter question (01M34TTTN94K33KTB3ZTWQ3YV0), is still
  open. One side detail has moved: the note of part VI says the repo
  lacks .gitattributes; one now exists (commit 8feff0823, 2026-12-09,
  "* -text" for line endings) but it still sets no merge=union.
suggest: keep
