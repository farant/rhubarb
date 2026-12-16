<!-- issue 00178 | source: tabularium 01M2KPNTT0R9B3H0H9ZRTW7BEH | written 2026-12-15 -->
# html: an html5lib ORACLE (tree-construction .dat, MIT) with a RISING pin + wild fixtures (FONTES.md) + the lexer's raw-text table — measure how far the simple builder is from HTML5 parity

slug: html5lib-oracle-rising-pin
tabularium id: 01M2KPNTT0R9B3H0H9ZRTW7BEH
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-15   last event: 2026-09-16
tags: html, oraculum, html5lib, fixurae, lexator, materia
within: (none)
blocked by / blocks / follows / relates to: partly fulfils
  (implet-partem) the decree "html O7: derived-view annotations
  (synthesis / exemplar / sedes) in the html register, materia
  untouched — design approved by Fran 2026-09-15" (decree, no status)

## Description

Fran 2026-09-15 after H11 (html-arbor-plan 'named for later').

WHY: the byte gate cannot see a FALSE tree (the lexer is total, the
builder places every token once — wild pages pass by construction);
structure needs an oracle.

THE .dat FORM (html5lib-tests/tree-construction/*.dat, ~60 files):
sections '#data' (input, several lines), '#errors' (to be ignored),
'#new-errors' (likewise), '#document-fragment <context>' (option: a
fragment parse inside a given element — NO html/head/body synthesis),
'#script-on'/'#script-off' (variants; without one = script-off),
'#document' (the expected tree: lines '| ' + indentation of 2 spaces
per level; '<tag>' in lower case; attributes in alphabetical order on
their own lines 'name="value"' (value DECODED, without quotes); text
'"..."' (entities decoded); comments '<!-- x -->'; doctype '<!DOCTYPE
html>'; template 'content' pseudo-node; foreign '<svg svg>' / '<math
math>').

TWO NAMED DIFFICULTIES: (I) the expected tree SYNTHESIZES
html/head/body, which the simple builder never invents (H4) — a
comparison rule to be decided: start with the '#document-fragment'
cases (no synthesis), then documents with 'exuere' [strip] (head's
children + body's children against our top-level children when the
input does not name html/head/body); (II) expected values are DECODED
(lower-case names, decoded entities, attributes without quotes) — a
cooked view to be derived (H3: parity = form, normalised values
derived): lower-case ASCII name, numeric entities + a small table of
named ones (amp lt gt quot apos nbsp...), quotes stripped, attributes
alphabetical.

STEPS: (a) vendor the .dat under probationes/fixa/html/html5lib/ with
LICENSE (a fetch to be asked for — one tarball); (b) a .dat reader;
(c) a serializer of our tree into the expected form (cooked view);
(d) comparison + a rising pin N/M (the md model 1270/1324) by
mechanism: note how many cases fail through 'implied closes' /
'adoption agency' / 'foster parenting' / 'foreign' (spec par. 6.1);
(e) 5–10 wild fixtures (Gutenberg from the local mirror without
network; W3C; a minified page) under FONTES.md (URL, date, licence)
into totality/computus/the STML ratio; (f) the lexer's raw-text table:
xmp, iframe, noembed, noframes, plaintext (closed at
lib/html_lexema.c:192-195) once the oracle shows it. New gate =
probatio_html_oraculum; ORACULUM_OMNIA=1 / ORACULUM_EXEMPLUM=N (the md
custom).

## Notes

- 2026-09-15: O1 DONE 2026-09-15 (steps a + b). Fixture from a LOCAL
  copy (golang.org/x/net@v0.30.0 html/testdata/webkit, WebKit BSD,
  2024-10; Fran chose the local copy over a fetch) under
  probationes/fixa/html/html5lib/ (54 .dat + README, 428,448 bytes);
  probationes/fixa/html/FONTES.md. CORRECTION: 1,708 examples, not
  1,625 — grep without '-a' SILENTLY skipped three files carrying NUL
  (domjs-unsafe, plain-text-unsafe, pending-spec-changes-plain-text-
  unsafe: 83 examples). Reader html/fontes/html_exempla.{h,c} = a
  mirror of support.py TestData (title = the stripped line starting
  '#'; one '\n' per section, two before the next '#data'; the fragment
  context on the following line); gate probatio_html_exempla 125
  assertions: the in-memory contract, the whole manifest pinned (54 /
  428,448 / 1,708 / 184 fragments / 8 script-on / 27 script-off, the
  three NUL files by name), 6 edge cases. NOTES FOR O2: empty input
  (tests1 #62); expected-tree text carrying '\n' is written across TWO
  lines (tests3 #7) — the serializer must not assume one node per line;
  foreign contexts 'svg desc' / 'math mi' (two words). Next O2: the
  cooked-view serializer + comparison + probatio_html_oraculum rising
  pin.
- 2026-09-16: O2 DONE 2026-09-15 (steps c + d).
  html/fontes/html_coctum.{h,c} = the COOKED VIEW (a serializer of our
  tree into html5lib's '| ' form: lower-case names + an svg camelCase
  table; namespaces '<svg svg>' '<math math>' with HTML integration
  points (foreignObject/desc/title, mi/mo/mn/ms/mtext, annotation-xml
  encoding); attributes lower-cased/stripped/decoded/sorted/first-kept;
  contiguous texts joined, CR->LF, NUL cooked (U+FFFD in raw/foreign/
  attributes/comments, deleted in the body), the first newline after
  pre/listing/textarea dropped, RCDATA decoded; comments and bogus
  '<!-- data -->'; doctype name + identifiers; template 'content';
  CDATA text in foreign; malformed OMITTED). probatio_html_oraculum:
  the STRIP rule (html/head/body removed from the expected tree when the
  input does not name the opening tag, subtree one level up; fragments
  never stripped, the context gives the namespace); script-on 8
  skipped; total pinned 1,700. FIRST NUMBER: 887/1700 (52%), fragments
  77/184, 0.19 s, rising pin 887. Two defects of mine before the pin
  (svg/math own namespace; NUL): 778 -> 887. Failure classes (first
  diverging line): element differs 242 (tbody/tr synthesis, adoption
  agency), text 127 (script-data escape state, entities without ';'),
  level 118 (implied closes: head by body, table p full), foreign 81
  (svg/mathml attributes, breakout), entities 28 (table 57 vs 2,231),
  comments 17 ('--!>'), attributes 13. The cheapest climbs = builder
  tables + lexer states (O2b in the plan, Fran orders); dear ones = the
  mechanisms of par. 6.1 (the measure itself).
- 2026-09-16: O2b BURN-DOWN DONE 2026-09-15 (Fran: 'burn them down'; 6
  commits c6bb1a9f, 456af65a, 95d0010e, 3c49f663, cfc60454 + O2
  cfbb2064): pin 887 -> 930 (builder tables, the nisi flag) -> 985
  ('--!>' cooked view; script-data escape in lib/html_lexema.c) ->
  1047 (lib/entitates_html table of 2,231 generated, shared with md) ->
  1054 (p/li/dd/dt/button scope by visibility levels — a quadratic
  stack walk killed the depth pins, 489 s; rule H1 relaxed with a
  reason) -> 1086 (html_alienum: namespaces per level, a self-closing
  tag closes in foreign content, breakout). Fragments 77 -> 82. 64%.
  REMAINING = the dear mechanisms of par. 6.1: adoption agency
  (formatting elements to reopen) and table synthesis (tbody/tr, foster
  parenting) — IT STOPS HERE (Fran). Next: O3 wild fixtures (each fetch
  to be asked for), O4 the lexer's raw-text table (title in SVG not raw
  also named). Tool defects found: silva.Editio applies the C form to
  .sh (01M2KTVFG0); lldb -batch hangs in a forking test (the crash
  report in DiagnosticReports is better).
- 2026-09-16: O4–O6 DONE 2026-09-15 (f0a4d0d1, 70ebb821, fae9d589): the
  raw-text table + plaintext (1112), tokens ignored by the DOM ->
  element-malformed widened (frameset/select, doctype after content,
  repeated html/body, </body></html> never close; 1189), end tags in
  three classes (own / in scope / 'any other end tag' stopping at
  special; 1195 = 70%). CHEAP PIECES EXHAUSTED. O7 = a DESIGN
  CONVERSATION (Fran) — proposal: derived-view annotations in the html
  register, materia untouched: (I) 'an element without bytes' through
  slots appended to the element — exemplar:referentia (cloned: adoption
  agency, name and attributes from the referenced element, all token
  slots absent -> the emitter emits nothing) and synthesis:index
  (tbody/tr/html/head/body invented by the spec, the name from a small
  table, no synthetic token — rule H4 kept); (II) 'a node whose DOM
  place is elsewhere' through sedes:referentia [placement reference]
  (foster parenting: the node stays in the byte tree where its bytes
  are, the cooked view moves it before the referenced table; spec par.
  2.4 proposed a substrate mechanism — this is cheaper and more honest:
  the parse tree = the byte tree with DOM annotations). materia already
  has REFERENCE and INDEX; the register is appended (the seal moves,
  canon rules, computus gold). Algorithms: adoption agency (the list of
  active formatting elements, steps 8/3) medium; table modes (in table
  / in row / in cell, foster parenting, clear-to-context) larger.
  Suggested order: synthesis (tbody/tr/html/head/body) first — it also
  makes the oracle's strip rule unnecessary.
- 2026-09-16: O7a DONE (ef802131, 2026-09-15): slot synthesis:index
  appended to the element (19 slots, seal 0ae63151 -> a69b019f),
  html/head/body wrappers and tbody/tr/colgroup FICTITIOUS elements
  without tokens (HtmlSynthesis), WHATWG modes 'before html'..'after
  head' in the builder, a fragment entry html_arbor_parsare_fragmentum
  (the context on top under the stack; never a breakout in a fragment —
  x/net '!p.fragment'), the oracle's strip rule retired. Oracle 1195 ->
  1299/1700 (76%), fragments 85 -> 131; a climb of 106, two named
  regressions, both PLACEMENT (O7b): a comment after </body> goes to
  html (tests18 #34), head content after </head> goes to head (tests7
  #4). The stml gate = O7's acceptance (whole round trip + annotation
  re-read). NO substrate changes. Next O7b: table modes +
  sedes:referentia (foster parenting, '<table><div>' before the table,
  text in a table, the 2 regressions).
- 2026-09-16: Gate 14 probatio_html_circuitus (974da919, Fran: 'are we
  doing round trip byte for byte for the whole html5lib test corpus?'):
  the WHOLE corpus (1,708 cases, fragments through the fragment entry,
  script-on included) through direct emission (byte for byte == input:
  ALL) and the STML round trip (two cycles + comparer + re-read emitted
  == input: 1,672 the same; 36 refused, NUL reason pinned — the limit of
  the raw form 01M2KPJ0HW; closing sequence NONE in the corpus; any
  other reason = a failure). 0.3 s. Before, the byte law held on 14
  pages + totality, the STML round trip on only 35 cases. O7b/O7c will
  be proven here.
- 2026-09-16: O7b DONE (fef160d9, 2026-09-16): slot sedes:referentia
  appended to element/text/reference/comment (23 slots, seal a69b019f
  -> 5bf2be5d, 'id' in the canon for element and document). Sedes = the
  DOM parent of a node whose bytes lie elsewhere; cooked view: before
  the child of the sedes that is a table and contains it, otherwise
  after all. Sources: foster parenting (table modes per level, O(1)),
  content after '</body>'/'</html>' (RULE O5 REVERSED: they close, the
  top then open = a later sedes), head after '</head>'. Oracle 1299 ->
  1398/1700 (82%), fragments 131 -> 152, NO regressions (a climb of 99).
  The corpus round trip carried all references and refused the first run
  (the body-close bytes removed were lost — while the oracle praised
  it): Fran's gate did its job. Both O7a regressions healed. Next O7c:
  adoption agency + exemplar:referentia (adoption01 2/18, the rest of
  tests1, formatting elements).
- 2026-09-16: O7c (adoption agency + exemplar + precedent) 51cfe7db: pin
  1398 -> 1504 of 1700 (88%), fragments 152 -> 155, no regressions. The
  O7 series complete (O7a ef802131, round trip 974da919, O7b fef160d9,
  O7c 51cfe7db): 1195 -> 1504. What remains: a long tail — template.dat
  22, plain-text-unsafe 14 and tests19 23 (frameset after content, a
  real body not to be removed), webkit01 12, svg.dat 0/8 (svg title raw
  in the lexer — a lexer limit), tests4 fragments with a raw context
  (lexer state from the context), '<image>' -> img. Next: the foreign
  tail (svg title, font breakout by attributes), then O3 wild fixtures
  (ask per page).

## Original (Latin)

titulus: html: ORACULUM html5lib (tree-construction .dat, MIT) cum pinna CRESCENTE + fixurae silvestres (FONTES.md) + tabula textus crudi lexatoris - distantia aedificatoris simplicis a paritate HTML5 mensuranda

corpus: Fran 2026-09-15 post H11 (html-arbor-plan 'nominata post'). CUR: porta octetorum arborem FALSAM videre nequit (lexator totalis, aedificator omne lexema semel ponit - paginae silvestres per constructionem transeunt); structura oraculum poscit. FORMA .dat (html5lib-tests/tree-construction/*.dat, ~LX plagulae): sectiones '#data' (initus, lineae plures), '#errors' (ignorandae), '#new-errors' (idem), '#document-fragment <contextus>' (optio: parsura fragmenti in elemento dato - NULLA synthesis html/head/body), '#script-on'/'#script-off' (variantes; sine scripto = script-off), '#document' (arbor exspectata: lineae '| ' + indentatio II spatiorum per gradum; '<tag>' minusculis; attributa ordine alphabetico lineis suis 'nomen="valor"' (valor DECOCTUS, sine citationibus); textus '"..."' (entia decocta); commentaria '<!-- x -->'; doctype '<!DOCTYPE html>'; template 'content' pseudo-nodus; alieni '<svg svg>' / '<math math>'). DUAE DIFFICULTATES NOMINATAE: (I) arbor exspectata html/head/body SYNTHESIZAT quae aedificator simplex numquam fingit (H4) - regula comparationis decernenda: incipe a casibus '#document-fragment' (nulla synthesis), deinde documenta cum 'exuere' (liberi head + liberi body contra liberos nostros summos cum initus html/head/body non nominat); (II) valores exspectati DECOCTI (tituli minusculi, entia decocta, attributa sine citationibus) - visio cocta derivanda (H3: paritas = forma, valores normalizati derivati): titulus minusculus ASCII, entia numerica + tabula parva nominatorum (amp lt gt quot apos nbsp...), citationes exutae, attributa alphabetice. GRADUS: (a) vendere .dat sub probationes/fixa/html/html5lib/ cum LICENSE (fetch rogandus - unus tarball); (b) lector .dat; (c) serializator arboris nostrae in formam exspectatam (visio cocta); (d) comparatio + pinna crescens N/M (md exemplar 1270/1324) per mechanismum: notare quot casus per 'clausurae implicitae'/'adoption agency'/'foster parenting'/'alieni' cadant (spec par. VI.1); (e) fixurae silvestres V-X (Gutenberg ex speculo locali sine rete; W3C; pagina minificata) sub FONTES.md (URL, dies, licentia) in totalitatem/computum/rationem STML; (f) tabula textus crudi lexatoris: xmp, iframe, noembed, noframes, plaintext (lib/html_lexema.c:192-195 clausa) cum oraculum id ostendat. Porta nova = probatio_html_oraculum; ORACULUM_OMNIA=1 / ORACULUM_EXEMPLUM=N (mos md).

## Audit (2026-12-15)
verdict: partly done
evidence: steps a–d and f are built (the notes);
  html/probationes/probatio_html_oraculum.c:42 `PINNA_PRAETERITA 1510`
  of TOTALIS_PINNATUS 1700 (line 44), up from 1504 in the last note.
  Step (e), wild fixtures (O3), was not checked in
  probationes/fixa/html/FONTES.md.
suggest: rewrite — retitle to the long tail plus O3 wild fixtures
