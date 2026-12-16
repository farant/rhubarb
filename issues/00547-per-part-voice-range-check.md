<!-- issue 00547 | source: tabularium 01M600XG3P2P6GDZ1GSCMZ2GRZ | written 2026-12-15 -->
# Score checker: a range per part (pars ambitus="60..79"), with ordinary SATB ranges under the chorale style

slug: per-part-voice-range-check
tabularium id: 01M600XG3P2P6GDZ1GSCMZ2GRZ
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-28   last event: 2026-10-28
tags: censura, choralis
within: sonus: the sound system (synthesis, mixing, output), spec written in the sexta worktree, PROPOSED (tractum, being worked)

## Description
The range rule of censura (the score checker) knows only the
instrument's range; the study generators checked the SATB ranges
themselves. Wanted: a voice range per part in censura.

## Notes
(none)

## Original (Latin)
titulus: censura: ambitus per partem (pars ambitus="60..79"; SATB ordinarii sub stylo choralis)

corpus: Regula ambitus solum ambitum instrumenti novit; generatores studiorum ambitus SATB ipsi probaverunt. Ambitus vocis per partem in censura.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/censura.c:669-720, _ambitus, takes the range only from
  the instrument (an instrument's ambitus="N..M", include/carmen.h:179)
  or from censura_ambitus_ordinarius; there is no range on a part. (A
  workaround exists: a separate instrument per voice.)
suggest: keep
