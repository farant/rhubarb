<!-- issue 00549 | source: tabularium 01M600XS6EX6EGNP39VJBGTP5R | written 2026-12-15 -->
# Score checker: warn about an undeclared modulation (a cadence in another key with no key change)

slug: warn-undeclared-modulation
tabularium id: 01M600XS6EX6EGNP39VJBGTP5R
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-28   last event: 2026-10-28
tags: censura, functio, modulatio
within: sonus: the sound system (synthesis, mixing, output), spec written in the sexta worktree, PROPOSED (tractum, being worked)

## Description
The peregrinatio study, which has no key changes, is read entirely in
D, and a perfect cadence in A is called a half cadence. The analysis
follows what is declared (rightly); what is missing is a warning to the
author where the music plainly modulates (e.g. V7/x -> a cadence on x
with foreign notes across several bars).

## Notes
(none)

## Original (Latin)
titulus: censura: modulatio non declarata monenda (clausula in clave alia sine clavis)

corpus: peregrinatio sine clavis tota in D legitur, clausula perfecta in A dimidia vocatur. Analysis declarata sequitur (recte); monitum auctori deest ubi musica clare modulatur (e.g. V7/x -> x clausula cum notis alienis per mensuras).

## Audit (2026-12-15)
verdict: still valid
evidence: lib/censura.c:21-26, the rule list (lineae ... finalis), has
  no modulation rule; "modulat" occurs nowhere in lib/censura.c or
  include/censura.h.
suggest: keep
