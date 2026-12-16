<!-- issue 00180 | source: tabularium 01M2MCA5E4VZNPS2T51389PK1D | written 2026-12-15 -->
# html O8: a DOM as a derived tree (a second register) + selection through selectio.h + mutation in the byte tree — 'cheerio' in C; the other gaps, character encoding first

slug: html-dom-derived-tree-cheerio
tabularium id: 01M2MCA5E4VZNPS2T51389PK1D
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-16   last event: 2026-09-16
tags: html, materia, DOM, consilium, desideratum, O8
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description

Fran's discussion 2026-09-16 after O7c.

STATUS: no DOM as a structure — the byte tree holds the raw text (a
separate node reference, &amp; not decoded, letters as written);
html_coctum.c computes DOM values (lower-case names, decoded entities
including old forms, coalesced text, CR/NUL cooked, attributes
merged, template content, placement) but PRINTS them as html5lib
output — a printer, not a builder.

IDEA O8 = cheerio in C:
O8a a DOM tree (a small second register:
document/element/text/comment/doctype, decoded values, each node
refers to a byte node; the html5lib output becomes a walk over it — the
oracle goes on proving; the SOURCE attribute order is kept, only the
printer sorts);
O8b selection through the EXISTING selectio.h over the projected STML
tree (the handed-over tree);
O8c mutation in the BYTE tree (the first consumer of the parked
mutation design 01M0DKV2K1; an edit byte-identical elsewhere; new nodes
lexed by the lexer).
Motives: reformatting our own HTML assets (the briar face, silex),
clean text of wild pages for oratio.

OTHER GAPS in order of real-world relevance:
(I) CHARACTER ENCODING — BOM/meta charset/windows-1252 sniffing +
transcoding to UTF-8 before lexing, invalid UTF-8 -> U+FFFD (the first
thing O3 will show);
(II) the DOM triad;
(III) WHATWG serialisation of built nodes;
(IV) innerText-like text extraction (blocks, br, pre) for oratio;
(V) three cheap flags: quirks from the doctype (p before table — one
red case), scripting (noscript; 8 script-on cases skipped), form
pointer;
(VI) an index of parse errors with codes/positions (the html5lib
#errors sections = an oracle);
(VII) a sanitizer as a consumer;
(VIII) streaming — not needed.
NOT gaps: positions, fragments, namespaces, entities, byte-for-byte
round trip (which html5lib/lxml/Gumbo lack).

Estimate of the tail: ~4/5 of the 196 red cases are suite-only
(frameset, template in a table, innerHTML, NUL, foreign corners);
~20–30 plausible in the wild (misnested nobr/font, repeated html/body
attributes to merge, image), mostly by one node or attribute.

## Notes

(none)

## Original (Latin)

titulus: html O8: DOM ut arbor derivata (registrum alterum) + selectio per selectio.h + mutatio in arbore octetorum - 'cheerio' in C; hiatus ceteri: codificatio characterum primum

corpus: Discussio Frani 2026-09-16 post O7c. STATUS: DOM nulla ut structura - arbor octetorum textum crudum tenet (referentia nodi separati, &amp; non decoctum, litterae ut scriptae); html_coctum.c valores DOM computat (tituli minusculi, entitates decoctae etiam formae veteres, textus coalitus, CR/NUL cocta, attributa confusa, template content, collocatio) sed ut effusionem html5lib IMPRIMIT - impressor, non aedificator. IDEA O8 = cheerio in C: O8a arbor DOM (registrum parvum alterum: documentum/elementum/textus/commentarium/doctype, valores decocti, nodus quisque nodum octetorum refert; effusio html5lib fit ambulatio super eam - oraculum probare pergit; ordo attributorum FONTIS servatur, effusor solus ordinat); O8b selectio per selectio.h EXSISTENTEM super arborem STML proiectam (arbor tradita); O8c mutatio in arbore OCTETORUM (consumens primus consilii mutationis parcati 01M0DKV2K1; editio octetim idem alibi; nodi novi lexemata a lexatore). Motiva: reformatio assetorum HTML propriorum (briar facies, silex), textus mundus paginarum silvestrium pro oratione. HIATUS CETERI ordine relevantiae silvestris: (I) CODIFICATIO CHARACTERUM - BOM/meta charset/windows-1252 olfactio + transcriptio in UTF-8 ante lexationem, UTF-8 invalidum -> U+FFFD (primum quod O3 ostendet); (II) trias DOM; (III) serializatio WHATWG nodorum structorum; (IV) extractio textus innerText-similis (blocca, br, pre) pro oratione; (V) vexilla tria vilia: quirks ex doctype (p ante table - casus ruber unus), scripting (noscript; VIII casus script-on omissi), form pointer; (VI) index errorum parsationis cum codicibus/positionibus (sectiones #errors html5lib = oraculum); (VII) purgator (sanitizer) ut consumens; (VIII) fluxus - non necessarius. NON hiatus: positiones, fragmenta, spatia nominum, entitates, circuitus octetim (quem html5lib/lxml/Gumbo carent). Aestimatio caudae: ~IV/V casuum rubrorum CXCVI suite-solum (frameset, template in tabula, innerHTML, NUL, anguli alieni); ~XX-XXX silvestres plausibiles (nobr/font misnexa, attributa html/body iterata confundenda, image), plerumque nodo aut attributo uno.

## Audit (2026-12-15)
verdict: still valid
evidence: html/fontes has no DOM tree file (adaptare, alienum, arbor,
  coctum, computus, exempla, lexicon, registrum only), and no
  'charset' or 'windows-1252' handling in html/fontes or lib/html*
  (grep).
suggest: keep
