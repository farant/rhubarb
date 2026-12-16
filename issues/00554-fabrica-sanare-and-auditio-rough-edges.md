<!-- issue 00554 | source: tabularium 01M600YC150C4QA4G55723HG24 | written 2026-12-15 -->
# Small rough edges: fabrica sanare should accept action names; -siccum is slow (over 2 minutes); auditio has no help flag

slug: fabrica-sanare-and-auditio-rough-edges
tabularium id: 01M600YC150C4QA4G55723HG24
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-28   last event: 2026-10-28
tags: fabrica, auditio, ergonomia

## Description
From the merge of 2026-10-27:
- 'sanare -siccum' (fabrica's repair command, dry run) shows action
  names, but 'sanare' accepts only artifact paths ('artifact produced
  by no action');
- -siccum (dry run) on the merged tree takes more than 120 s;
- auditio has no help flag (you have to read the source).

## Notes
(none)

## Original (Latin)
titulus: rudia minora: fabrica sanare nomina actionum accipere; -siccum tardum (>2 min); auditio -auxilium

corpus: Fusio 2026-10-27: 'sanare -siccum' nomina actionum monstrat, 'sanare' solum vias artificiorum accipit ('artificium a nulla actione productum'); -siccum in arbore fusa ultra 120 s; auditio vexillum auxilii caret (fons legendus).

## Audit (2026-12-15)
verdict: still valid
evidence: lib/fabrica_sanare.c:2594-2621 matches the names given only
  against actions' output paths and fails with "artificium a nulla
  actione productum"; tools/auditio.c has no -h, -auxilium or --help
  (grep). The -siccum time was not measured.
suggest: keep
