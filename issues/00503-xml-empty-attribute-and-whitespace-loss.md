<!-- issue 00503 | source: tabularium 01M5P06KJ8VZK2J571DDKF59QH | written 2026-12-15 -->
# xml.c: an empty attribute (alt="") breaks the parse; leading text whitespace and whitespace-only nodes are lost (mixed content)

slug: xml-empty-attribute-and-whitespace-loss
tabularium id: 01M5P06KJ8VZK2J571DDKF59QH
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-24   last event: 2026-10-24
tags: xml, lector, codex, vitium
anchors: lib/xml.c
within: xml: 12 medium, 8 low, 10 proposed tests (audit 2026-10-18)
  (parked, status clausum [closed])
blocked by / blocks / follows / relates to: none

## Description
Found 2026-10-23 in lector [the house reader app] L2 Task 3 (codex
[ebook] chapter text).

(1) xml_legere fails on an empty attribute value: `<img alt=""/>` ->
successus FALSUM [success false] (probe: `alt="x"` is OK). Likely
chorda_internare of an empty string, or the value reader returning
NIHIL.

(2) `_legere_contentum` calls `_praeterire_spatium` [skip whitespace]
before EVERY child, so a text node's leading whitespace is dropped:
`<i>tenetur</i> &amp; regitur` -> "tenetur& regitur"; `_legere_textus`
also drops whitespace-only text nodes (`<i>a</i> <i>b</i>` -> "ab").
Fine for data XML (plist), wrong for mixed-content documents.

(3) Numeric character references (`&#8212;`) are not decoded (copied
raw).

Users of xml.h: lib/plist.c, lib/codex.c. Fix candidates: an empty
value = a valid empty chorda; a whitespace-preserving read mode for
documents.

## Notes
(none)

## Original (Latin)
titulus: xml.c: attributum vacuum (alt="") frangit; spatia initialia textus et nodi solum spatiorum perduntur (contentum mixtum)

corpus: Found 2026-10-23 in lector L2 Task 3 (codex chapter text). (1) xml_legere fails on an empty attribute value: `<img alt=""/>` -> successus FALSUM (probe: alt="x" OK). Likely chorda_internare of an empty string or the value reader returning NIHIL. (2) _legere_contentum calls _praeterire_spatium before EVERY child, so a text node's leading whitespace is dropped: `<i>tenetur</i> &amp; regitur` -> "tenetur& regitur"; _legere_textus also drops whitespace-only text nodes (`<i>a</i> <i>b</i>` -> "ab"). Fine for data XML (plist), wrong for mixed-content documents. (3) Numeric character references (&#8212;) are not decoded (copied raw). Users of xml.h: lib/plist.c, lib/codex.c. Fix candidates: empty value = valid empty chorda; whitespace-preserving read mode for documents.

## Audit (2026-12-15)
verdict: superseded
evidence: lib/xml.c and include/xml.h no longer exist: deleted in
  commit 815ed0ea6 (2026-10-30, "xml_arbor P15: migratio - codex,
  horreum, plist ... ad xml_documentum.h; lib/xml.c et include/xml.h
  deleta"). The replacement is the xml/ materia client (xml_arbor
  P1-P17, 2026-10-29/30), whose commits claim the W3C suite passes
  (d81d90864: not-wf 922/922, valid+invalid 948/948) - claimed in the
  commit messages, not run here. Empty attributes, mixed-content
  whitespace and character references were not separately probed.
suggest: close (superseded by the xml_arbor rebuild; reopen against
  xml_documentum.h only if a probe shows any of the three faults)
