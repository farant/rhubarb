<!-- issue 00275 | source: tabularium 01M4BH3E7XEQ5EJPVH52BPRSBB | written 2026-12-15 -->
# oratio gate: cut probatio_oratio_oraculum (44 s) out as its own verdict

slug: oratio-oracle-test-own-verdict
tabularium id: 01M4BH3E7XEQ5EJPVH52BPRSBB
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-07   last event: 2026-10-07
tags: fabrica, oratio, porta, verdictum
within: fabrica slice 5: gates as verdicts - common granularity first (causes, enumerations, silva.py outside), then aedilis, fabrica, generata, oratio, pythonica (clausum, closed)

## Description
fabrica-5 T8 (2026-10-07, Fran: 'record, don't migrate'): the oratio
gate reads the whole corpus (all *.md files handled, all .c/.h for the
identifier lint, the house link index) - only 3 of 150 commits touched
none of these: maximum reuse ~2%, so a verdict for the whole gate is
useless. Time (96.6 s): probatio_oratio_oraculum 44 s, _stml 26.7 s
(reads the md corpus), _canon 7.2 s, _vocabula 3.9 s, the rest ~15 s.
The oracle reads its own fixtures, not the corpus - but through raw
fopen: first, a channel into the reads log [liber lectionum] (as in
T5a: via the lint pilot, reads in oratio/probationes), then its own
judgment action (key: oratio sources, glossary, oracle fixtures) -
~44 s saved on commits that do not touch oratio.

## Notes
(none)

## Original (Latin)
titulus: porta oratio: probatio_oratio_oraculum (44 s) ut verdictum proprium excidere

corpus: fabrica-5 T8 (2026-10-07, Fran: 'record, don't migrate'): porta oratio tota corpus legit (omnia *.md tracta, omnia .c/.h ad lintrum identificatorum, index nexus domus) - solum III ex CL commissionibus nihil eorum tetigerunt: reusus maximus ~2%, verdictum totius inutile. Tempus (96,6 s): probatio_oratio_oraculum 44 s, _stml 26,7 s (corpus md legit), _canon 7,2 s, _vocabula 3,9 s, ceterae ~15 s. Oraculum fixa sua legit, non corpus - sed per fopen crudum: primum canalis libri lectionum (ut T5a: via pilota lintri lectiones in oratio/probationes), deinde actio iudicium propria (clavis: fontes orationis, glossarium, fixa oraculi) - ~44 s servati in commissionibus quae orationem non tangunt.

## Audit (2026-12-15)
verdict: partly done
evidence: Step one done: probatio_oratio_oraculum.c includes
  lectiones.h and reads through `lectiones_fopen` (line 273). Step two
  not seen: the oratio gate is still one `<porta titulus="oratio">` in
  oratio/compile_probationes.sh:5, and aedificatio.stml has no action
  for probatio_oratio_oraculum.
suggest: rewrite to the remaining step: the oracle's own judgment
  action
