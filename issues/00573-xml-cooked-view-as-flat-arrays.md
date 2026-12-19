<!-- issue 00573 | source: tabularium 01M6G3Q03RC0F150FEXYSQD5VZ | written 2026-12-15 -->
# xml_coctum: store the cooked XML view as a structure of arrays (SoA, u32 indices) with source offsets in place of materia nodes, so the materia tree can be destroyed after cooking

slug: xml-cooked-view-as-flat-arrays
tabularium id: 01M6G3Q03RC0F150FEXYSQD5VZ
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-03   last event: 2026-11-03
tags: xml, memoria, data-oriented, musicxml
within: -
blocked by / blocks / follows / relates to: born of (natum-de)
  "musicxml: the reader holds ~105x the source's memory (Reger op.
  74: 16 MB of XML -> ~1.7 GB peak) - XML tree in a temporary pool,
  keep only the copy" (desideratum, impletum = fulfilled)
other fields: signed Opus 5.5

## Description

After the memory pass (sexta [sixth worktree] 2026-11-03, T1-T5):
Reger op. 74 xml_documentum is 601.5 MB = materia tree 392 MB +
cooked view ~210 MB (XmlCoctus 128 B x 1.21 M nodes = 147 MB, of
which ~96 MB are whitespace-only text nodes; children 35,
attributes 26).

(1) XmlCoctus into parallel arrays: kind (1 B), parent / first
child / sibling (u32), text = offset + length into the source (8 B)
-> ~20-24 B per node instead of 128 + Xar. Readers go through
accessors (xml_filius, xml_frater, xml_attributum...) - lib/musicxml.c
uses accessors only; xml_oraculum.c and probatio_xml_coctum read the
structure directly.

(2) The cooked view holds the materia node (nodus, ancora) for
xml_locus and for diagnostics: if source offsets were kept instead,
the materia tree could be cooked in a scratch arena and destroyed -
the kept document = cooked view + the text only. Estimate: 601 ->
<150 MB kept; the peak smaller as well if the tree is built in
parts. Belongs to sexta (xml); independent of the materia redesign
(question 01M6FTG2WM). The agent's ideas F1-F3 are in
xml_coctum_memoria_report.md.

## Notes
(none)

## Original (Latin)
titulus: xml_coctum: visio cocta ut structura tabularum (SoA, indices u32) cum offsets fontis pro nodis materiae - arbor materiae post coctionem destrui potest

corpus:
Post transitum memoriae (sexta 2026-11-03, T1-T5): Reger op. 74 xml_documentum 601,5 MB = arbor materiae 392 MB + visio cocta ~210 MB (XmlCoctus 128 B x 1,21 M nodi = 147 MB, quorum ~96 MB nodi textus spatii solius; liberi 35, attributa 26). (1) XmlCoctus in series parallelas: genus (1 B), parens/filius primus/frater (u32), textus = offset+longitudo in fontem (8 B) -> ~20-24 B per nodum pro 128 + Xar. Lectores per accessores (xml_filius, xml_frater, xml_attributum...) - lib/musicxml.c solum accessores; xml_oraculum.c et probatio_xml_coctum structuram directe legunt. (2) Coctus nodum materiae (nodus, ancora) tenet pro xml_locus et diagnosticis: si offsets fontis tenerentur, arbor materiae in scrinio coqui et destrui posset - documentum servatum = visio cocta + textus solum. Aestimatio: 601 -> <150 MB servata; apex quoque minor si arbor per partes. Sextae (xml); a redesigno materiae (quaestio 01M6FTG2WM) independens. Ideae agentis F1-F3 in xml_coctum_memoria_report.md.

## Audit (2026-12-15)
verdict: still valid
evidence: xml/fontes/xml_coctum.h:81-102 XmlCoctus is still the
  pointer struct (chorda titulus/spatium/localis/textus, Xar*
  attributa and liberi, XmlCoctus* parens, constans MateriaNodus*
  nodus, constans MateriaToken* ancora); no parallel arrays and the
  cooked view still points into the materia tree.
suggest: keep
