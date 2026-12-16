<!-- issue 00504 | source: tabularium 01M5P0CEY3QKKY6BR0PB2VM8G7 | written 2026-12-15 -->
# xml rebuilt as a materia-based parser (polish: mixed content, empty attributes, char refs, depth)

slug: xml-rebuilt-as-materia-parser
tabularium id: 01M5P0CEY3QKKY6BR0PB2VM8G7
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-24   last event: 2026-10-24
tags: xml, materia, lector
anchors: lib/xml.c
within: none
duplicates (duplicat): "xml: a better parser and a materia client"
  (wanted, impletum [fulfilled])
blocked by / blocks / follows / relates to: none

## Description
[materia = the house parser framework.]

Fran 2026-10-23 (lector L2 T3, when codex chapter reading moved from
xml.h to html_lexema.h because xml.c loses mixed-content whitespace and
rejects `alt=""`): "at some point i think we need to update xml though
to polish/improve and make it into another materia-based parser".

Gathers the xml parks: audit 01M5AJYGJ2KP (12 medium / 8 low),
01M56KR98E6K (whitespace, recursion, empty attribute), 01M5P06KJ8VZ
(the lector find). Consumers today: lib/plist.c, lib/codex.c
(container/OPF/nav/NCX only).

## Notes
(none)

## Original (Latin)
titulus: xml rebuilt as a materia-based parser (polish: mixed content, empty attributes, char refs, depth)

corpus: Fran 2026-10-23 (lector L2 T3, when codex chapter reading moved from xml.h to html_lexema.h because xml.c loses mixed-content whitespace and rejects alt=""): "at some point i think we need to update xml though to polish/improve and make it into another materia-based parser". Gathers the xml parks: audit 01M5AJYGJ2KP (12 medium / 8 low), 01M56KR98E6K (whitespace, recursion, empty attribute), 01M5P06KJ8VZ (lector find). Consumers today: lib/plist.c, lib/codex.c (container/OPF/nav/NCX only).

## Audit (2026-12-15)
verdict: already done
evidence: xml_arbor spec and plan (985cccb49, 2026-10-29: "XML 1.0
  (ed. V) + Namespaces 1.0 ut cliens materiae octavus" - the eighth
  materia client) carried through P1-P17 (f90a6add4, 2026-10-30,
  closure); xml/ now holds the client (fontes, grammatica,
  probationes); P15 (815ed0ea6) migrated codex, horreum, plist to
  xml_documentum.h and deleted lib/xml.c.
suggest: close
