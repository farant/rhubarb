<!-- issue 00531 | source: tabularium 01M5YXYTTXV4QATJTRFR781MFZ | written 2026-12-15 -->
# tools/auditio.c has about ten pre-existing lines over 72 columns that the commit gate does not catch

slug: auditio-long-lines-pass-commit-gate
tabularium id: 01M5YXYTTXV4QATJTRFR781MFZ
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: (none)
within: sound: the sound system (synthesis, mixing, output) - spec in the sexta worktree, PROPOSED (parcum, tractum = being worked)

## Description
Found in F2 (2026-10-27): formator -vitia [the formatter's fault
report] names lines 10, 15, 166, 191, 1036, 1123, 1946-1948 of
tools/auditio.c as too long, and glomus [cluster/block] 156 - all from
before F2; yet silva.commissio [the commit tool] committed the path
(and 3b once let a long line through too). Two things: (1) fix the
lines; (2) find out why the formatter gate does not reject them
(perhaps it only judges changed lines?).

## Notes
(none)

## Original (Latin)
titulus: tools/auditio.c: ~10 lineae > 72 praeexistentes; porta commissionis eas non capit

corpus: Inventum in F2 (2026-10-27): formator -vitia in tools/auditio.c lineas 10, 15, 166, 191, 1036, 1123, 1946-1948 nimis longas et glomus 156 nominat - omnes ante F2; silva.commissio tamen viam commisit (etiam 3b olim lineam longam transmisit). Duo: (1) lineas sanare; (2) cur porta formatoris eas non reicit (fortasse solum lineas mutatas iudicat?) - inquirere.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/auditio.c (3077 lines) still has 8 lines over 72
  characters: 10 and 15 (74, both named in the ticket), 277, 1693,
  2815-2817, 2829. The others the ticket named (166, 191, 1036, 1123,
  1946-1948) no longer exceed 72 at those numbers (the file has
  changed). Why the commit gate lets them through was not
  investigated.
suggest: keep (refresh the line list)
