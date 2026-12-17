<!-- issue 00220 | source: tabularium 01M39WWSC19PRJKJ46ZNRHYFTF | written 2026-12-15 -->
# formator: -scribere is not a fixed point of -vitia on two-word storage-class declarations

slug: formatter-write-not-idempotent-two-word-types
tabularium id: 01M39WWSC19PRJKJ46ZNRHYFTF
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-24   last event: 2026-11-04
tags: formator, punctum-fixum, columnae
within: formator (region)
blocked by / blocks / follows / relates to: none (body names the
  related si-redde mangling ticket 01M363G5HF)

## Description
Title as filed: formator [the code formatter]: -scribere [write] is not
a fixed point of -vitia [the lint/fault check] - it realigns
'hic_manens integer' (a two-word storage class + type), then -delta
names that as a NEW divergence.

2026-09-24 (expeditio [campaign] T2): ./silva/formator.sh
gesta/probationes/probatio_gesta.c -scribere rewrote an UNTOUCHED
declaration pair in _ramo_insere (lines 91-92):
'hic_manens integer numerator = ZEPHYRUM;' /
'character id_ev[XVI];' got a second space of alignment
('integer  numerator', 'character  id_ev'); then -delta HEAD reported
exactly those two lines as +2 NEW findings '[columnae-binae] columna
titulorum non ordinata (ancora hic_manens integer l.91 + I + stellae 0)'
[two-columns: the name column is not aligned]. Writer and checker
disagree on a two-word storage class + type ('hic_manens integer' =
'static int'), so a -scribere pass creates findings instead of removing
them. Workaround used: restored the two lines to HEAD.

Test to write: format(format(x)) == format(x) AND vitia(format(x)) has
no finding that format introduced, over a fixture with
'hic_manens integer' and 'constans character*' columns. Related:
si-redde mangling 01M363G5HF.

Signed: Opus 5.5.

## Notes
- 2026-11-04: ICTUS [hit, i.e. it happened again]: 2026-11-04 fifth
  session (twice, step 3): -scribere on
  officina/instrumenta/principalia/interpretare.c realigned an UNTOUCHED
  declaration block (l.360: 'chorda via_sedis; / BibliothecaeSedes
  sedes;') from single to double space before the names; -vitia then
  flagged its own output (columnae-binae, '24 pro 23' [24 instead of
  23]). A second -scribere pass restored the single-space HEAD layout
  and is a fixed point thereafter. fusor.c l.427 the reverse: HEAD had
  a double space (3 vitia), one pass -> single (CONFORMIS [conforming]).
  So -scribere is not idempotent in one pass on two-word-class
  declaration blocks (chorda / BibliothecaeSedes / unsigned int).
  Workaround: run -scribere twice and diff -vitia counts against HEAD
  copies.

## Original (Latin)
titulus: formator: -scribere non est punctum fixum -vitia - 'hic_manens integer' (classis duarum vocum) realineat, deinde -delta eam ut divergentiam NOVAM nominat

corpus: 2026-09-24 (expeditio T2): ./silva/formator.sh gesta/probationes/probatio_gesta.c -scribere rewrote an UNTOUCHED declaration pair in _ramo_insere (lines 91-92): 'hic_manens integer numerator = ZEPHYRUM;' / 'character id_ev[XVI];' got a second space of alignment ('integer  numerator', 'character  id_ev'); then -delta HEAD reported exactly those two lines as +2 NEW findings '[columnae-binae] columna titulorum non ordinata (ancora hic_manens integer l.91 + I + stellae 0)'. Writer and checker disagree on a two-word storage class + type ('hic_manens integer' = 'static int'), so a -scribere pass creates findings instead of removing them. Workaround used: restored the two lines to HEAD. Test to write: format(format(x)) == format(x) AND vitia(format(x)) has no finding format introduced, over a fixture with 'hic_manens integer' and 'constans character*' columns. Related: si-redde mangling 01M363G5HF.

## Audit (2026-12-15)
verdict: still valid
evidence: the last note (2026-11-04) records a fresh hit; a commit of
  the same day (31b086c01) says 'Formator in interpretare.c gyris
  duobus convergit (ictus in 01M39WWS)' [the formatter converges in
  two rounds]. No later fix for two-word declaration alignment was
  found in silva/instrumenta/principalia/formator.worklog.md (last
  entry 2026-10-08). Not run.
suggest: keep
