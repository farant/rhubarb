<!-- issue 00197 | source: tabularium 01M32SDEXG9Z94100D25WJ915K | written 2026-12-15 -->
# A home-grown text stack: FreeType + HarfBuzz + ICU + PDF in one C89 tree (Fran's cause; Latin names not yet sealed)

slug: home-grown-c89-text-stack
tabularium id: 01M32SDEXG9Z94100D25WJ915K
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-21   last event: 2026-09-29
tags: visio, textus, fontes, pdf, unicode, consilium, lapide
anchored to: project-specs/text-stack-visio.md (path anchor)
within: "in-house PDF and font layer" (a regio [region], no status;
  01M37H5EAG9SY62NYG6MT4JSP7)
blocked by / blocks / follows / relates to:
  blocked by: "text stack: Latin names of the layers (Unicode core, font
    parser, shaper, outlines, rasterizer, cache, layout, display list,
    PDF)?" (apertum, open)
  blocked by: "text stack: order of steps - the body's (rasterizer 3) or
    the addendum's (PDF first, rasterizer 6)?" (apertum, open)
  blocked by: "text stack: chorda {i32, i8*} = the stack's string type,
    or its own type {unsigned char*, size_t}?" (clausum, closed)
  blocked by: "text stack: where the oracle corpora live (HarfBuzz
    test/shape with restrictively licensed fonts, Unicode bundles,
    FreeType goldens) - outside the tree, and the gate returns 'exit 2'
    when the corpus is absent?" (apertum, open)
  blocks: "tabularium arc 13: measured progress written by the gate (a
    'progressus' attribute on a step with an oracle)" (pendens, pending)
  contains (these are within this ticket):
    - "text stack: Latin names of the layers ..." (apertum, open)
    - "text stack: order of steps ..." (apertum, open)
    - "text stack: chorda {i32, i8*} = the stack's string type ...?"
      (clausum, closed)
    - "text stack: scope of scripts for 1.0 - Latin/Greek/Cyrillic/
      Hebrew only, or Arabic + USE, or let the Lapide corpus decide
      (Indic too)?" (apertum, open)
    - "text stack: gamma and subpixel positioning policy (taste;
      recurring 'render-and-look' sessions) - who judges, by what
      rite?" (apertum, open)
    - "text stack + addresses: identity sentence splitter
      (sententia_fissio or oratio_sententiae) and key normalisation
      (NFC, spaces, quotations) written once?" (apertum, open)
    - "text stack: where the oracle corpora live ...?" (apertum, open)
    - "text stack: the collation sister (UCA with tailorings,
      calendars) - part of the stack, a separate library, or deferred
      until printed indexes?" (apertum, open)
    - decision "text stack: chorda is the stack's string type; offsets
      and cluster values i32; a ceiling of 4 GiB per buffer accepted"
      (a recorded decision, no status)
  related (this ticket side a): "Text addressing: sentence locations
    from hash + minting order with redirects ..." (parcatum, parked)

## Description
Fran's document 2026-09-21: project-specs/text-stack-visio.md (formerly
stack.md at the root; moved by Claude, NOT committed). Thesis: one C89
text stack - font parsing, shaping, rasterization, Unicode, paragraph
layout, PDF writer/reader - in place of vendored FreeType/HarfBuzz/ICU;
60-100 thousand lines; oracles per layer already exist (Unicode
conformance bundles, the HarfBuzz test/shape corpus, FreeType output).
Addendum: the Lapide/Brighton case, the rhubarb substrate already
present, the order of steps REORDERED (first consumer = PDF, not the
screen).

STEPS (the addendum's order): 1 Unicode core (+ a UCD table generator) ·
2 font parser + sanitizer · 3 shaper (Latin, Greek, Cyrillic, Hebrew) ·
4 paragraph and page layout · 5 subsetter + PDF writer = FIRST
RELEASABLE · 6 outlines + rasterizer + glyph cache · 7 PDF reader · 8
USE + Arabic + whatever the scope decision adds. (The body's step 9
'colour fonts' DROPPED OUT of the addendum's order.)

Claude's REVIEW (2026-09-21) - findings about the plan itself:
(F1) A HIDDEN EDGE: the PDF subsetter/writer needs PART of the outline
layer - closure of glyf composites, the CFF subr walk, gvar
instantiation (variable fonts cannot be embedded in PDF) - so 'body step
3 moves to 6 with nothing lost' is not quite true; the OUTLINE layer
must be split (outline parsing before 5; path extraction with the
rasterizer), or the first releasable restricted to STATIC fonts (Fran's
decision: which fonts do Golden Earth/lapide use?).
(F2) the diagram carries an edge 'glyph cache -> layout' which
contradicts the reordering (layout needs METRICS, not rasterized
glyphs).
(F3) A GAP OF OWNERSHIP: paragraph layout 'does NOT own the rich-text
model', but tagged PDF requires structure (headings, notes, reading
order); the page layer (columns, notes, running heads, marginal
apparatus), hyphenation (Liang + hyph-utf8), Knuth-Plass, printed
indexes (the first consumer of collation) are NAMED in the addendum but
NOT placed in steps.
(F4) splitter: the document says sententia_fissio carries identity; the
house has a successor oratio_sententiae (the substitution = Fran's
decision) and today it was measured to split falsely on Lapide's 'vers.'
(parked item 01M32P1023).
(F5) the substrate table is true in 22 of 23; 'mintid' (Crockford
base32) is ABSENT in the tree - Crockford exists only in the ULID encoder
of moneta [the id-minting library]; minting from a hash remains new
work.
(F6) oracle corpora 'outside the shipped tree' (restrictively licensed
HarfBuzz fonts) conflict with the cold-tree gate (01M1QEETQY) unless the
gate, with the corpus absent, returns 'exit 2 = nothing ran', never red
or green.
(F7) the rasterizer has NO text dependency ('paths from anywhere') and
its oracle (a supersampled reference) needs no fonts; imago_collatio +
specimen already exist - it can be built in parallel from day one.

WAITING FOR FRAN: (1) Latin NAMES of the layers (a ceremony; it blocks
the first commit of each step); (2) order of steps: the body's or the
addendum's (the body 'stands as written'); (3) scope of scripts - three
options in the addendum, 'none chosen' (blocks 8; touches 1 through Thai
dictionary line breaking and 4 through CJK kinsoku); (4) chorda = the
string type? (the body proposes {unsigned char*, size_t}; chorda {i32,
i8*} exists); (5) gamma/positioning policy (taste; 'render-and-look'
sessions = recurring human work); (6) the identity splitter + key
normalisation written once; (7) where the oracle corpora live; (8) the
collation sister.

PARALLELISM on day one (no dependency): the table generator · harness +
sfnt directory of the parser · rasterizer with an exact reference · the
DESIGN of the display list (a contract; 'before the PDF writer and
before the screen') · acquiring and pinning oracle versions. The Unicode
core decomposes best: after the generator + properties, 6 tasks READY at
once, each with ITS OWN conformance bundle (normalisation, case,
grapheme/word/sentence, UAX14, UAX9, UAX24). Critical path to the first
releasable: generator -> properties -> (normalisation, bidi, line
breaking) -> shaper (needs the parser) -> layout -> [page layer] ->
subsetter -> PDF writer.

## Notes
- 2026-09-22: The plan itself (project-specs/text-stack-visio.md, 332
  lines) was committed by Fran in be1a5eec on 2026-09-22 - now in
  history, no longer untracked. The plan's location for every step to be
  taken up.
- 2026-09-29: 2026-09-29: the first stone of the text stack BUILT - the
  library 'runae' [runes] (the Unicode core; Fran's D1) over utf8: width
  (UCD 15.1 pinned, the Ghostty rule, ICU 74.2 with 0 disagreements over
  every codepoint), grapheme breaks UAX #29 (GraphemeBreakTest
  1187/1187), drawable units and text measure (runae_unitas_proxima,
  runae_latitudo_textus, runae_columnam_quaerere). Consumers: tessera
  (wide cells + grapheme table), excerptum, saltuarius, folium (viewer of
  the Lapide corpus). Next stones, when something pulls them: line breaks
  (UAX #14, LineBreakTest), bidi, normalisation. Plan:
  project-specs/unicode-width-graphemes-plan.md; narrative
  lib/runae.phase-log.md.

## Original (Latin)
titulus: Acervus textus domesticus: FreeType + HarfBuzz + ICU + PDF in uno arbore C89 (causa Frani; nomina Latina nondum sigillata)

corpus:
```
Documentum Frani 2026-09-21: project-specs/text-stack-visio.md (olim stack.md in radice; a Claudio motum, NON commissum). Thesis: acervus textus unus C89 - parsatio fontium, formatio (shaping), rasterizatio, Unicode, dispositio paragraphi, PDF scriptor/lector - loco FreeType/HarfBuzz/ICU vendicatorum; LX-C milia linearum; oracula per stratum iam exstant (fasciculi conformitatis Unicode, corpus test/shape HarfBuzz, effusus FreeType). Additamentum: casus Lapide/Brighton, substratum rhubarb iam praesens, ordo graduum REORDINATUS (consumptor primus = PDF, non schermus).

GRADUS (ordo additamenti): I nucleus Unicode (+ generator tabularum UCD) · II parsator fontium + sanitizator · III formator (Latina, Graeca, Cyrillica, Hebraica) · IV dispositio paragraphi et paginae · V subsector + scriptor PDF = LIBERABILE PRIMUM · VI lineamenta + rasterizator + cache glyphorum · VII lector PDF · VIII USE + Arabica + quod decisio scopi addit. (Corporis gradus IX 'fontes colorati' ex ordine additamenti EXCIDIT.)

RECENSIO Claudii (2026-09-21) - inventa de plano ipso:
(F1) MARGO OCCULTUS: subsector/scriptor PDF PARTE strati lineamentorum eget - clausura compositorum glyf, ambulatio subr CFF, instantiatio gvar (fontes variabiles in PDF includi nequeunt) - ergo 'gradus III corporis ad VI movetur nihilo amisso' non plane verum; stratum LINEAMENTA scindendum (parsatio lineamentorum ante V; extractio semitarum cum rasterizatore), aut liberabile primum ad fontes STATICOS restringendum (decisio Frani: quibus fontibus Golden Earth/lapide utuntur?).
(F2) diagramma marginem 'cache glyphorum -> dispositio' fert qui reordinationi contradicit (dispositio METRICIS eget, non glyphis rasterizatis).
(F3) LACUNA DOMINII: dispositio paragraphi 'exemplar textus divitis NON possidet', sed PDF tagatum structuram (capitula, notas, ordinem lectionis) poscit; stratum paginae (columnae, notae, capita currentia, apparatus marginalis), hyphenatio (Liang + hyph-utf8), Knuth-Plass, indices impressi (consumptor primus collationis) in additamento NOMINATA sed NON in gradus posita.
(F4) fissor: documentum sententia_fissio identitatis portantem dicit; domus successorem oratio_sententiae habet (substitutio = decisio Frani) et hodie mensuratum est eum in 'vers.' Lapidis falso scindere (parcum 01M32P1023).
(F5) tabula substrati XXII ex XXIII vera; 'mintid' (Crockford base32) in arbore ABEST - Crockford in codificatore ULID monetae solo exstat; cusio ex hash opus novum manet.
(F6) corpora oraculorum 'extra arborem navatam' (fontes HarfBuzz restrictive licentiati) cum porta arboris frigidae (01M1QEETQY) confligunt nisi porta corpore absente 'exitus 2 = nihil cucurrit' reddat, numquam rubrum aut viride.
(F7) rasterizator NULLAM dependentiam textus habet ('semitas undecumque') et oraculum suum (referentia supersampled) fontibus non eget; imago_collatio + specimen iam exstant - a die primo parallele aedificari potest.

EXSPECTANT FRANUM: (1) NOMINA Latina stratorum (caerimonia; primum commissum cuiusque gradus obstat); (2) ordo graduum: corporis an additamenti (corpus 'stat ut scriptum'); (3) scopus scripturarum - tres optiones in additamento 'nulla electa' (obstat VIII; tangit I per fractionem linearum Thai dictionariam et IV per kinsoku CJK); (4) chorda = typus chordae? (corpus {unsigned char*, size_t} proponit; chorda {i32, i8*} exstat); (5) politica gamma/positionis (gustus; sessiones 'redde-et-aspice' = opus humanum recurrens); (6) fissor identitatis + normalizatio clavium scripta semel; (7) ubi corpora oraculorum habitent; (8) soror collationis.

PARALLELISMUS die primo (nulla dependentia): generator tabularum · harnesium + directorium sfnt parsatoris · rasterizator cum referentia exacta · CONSILIUM indicis exhibitionis (contractus; 'ante scriptorem PDF et ante schermum') · acquisitio et fixatio versionum oraculorum. Nucleus Unicode optime decomponitur: post generatorem + proprietates, VI opera simul PARATA, quodque cum fasciculo conformitatis SUO (normalizatio, casus, grapheme/verbum/sententia, UAX14, UAX9, UAX24). Semita critica ad liberabile primum: generator -> proprietates -> (normalizatio, bidi, fractio linearum) -> formator (parsatore eget) -> dispositio -> [stratum paginae] -> subsector -> scriptor PDF.
```

## Audit (2026-12-15)
verdict: partly done (step 1 begun; steps 2-8 not started)
evidence: project-specs/text-stack-visio.md and
  project-specs/unicode-width-graphemes-plan.md exist; lib/runae.c and
  include/runae.h exist with nine public functions (width, graphemes,
  drawable units, text width, column search). include/runae.h:7-8 lists
  normalisation, case, line breaks and bidi as still to be drawn in
  later, and none of them is declared. No font parser, shaper, outline,
  rasterizer, PDF writer or PDF reader header was found in include/
  (the font-like headers are bitmap fonts fons_6x8.h, fons_8x16.h,
  fons_visus.h and the drawn box glyphs glyphae_ductae.h). Of its
  blocking questions, the chorda one is closed and the names,
  order-of-steps and oracle-corpora questions are still open.
suggest: keep
