<!-- issue 00845 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# oratio_resolutio.h still describes a per-sentence write-STML-then-read path removed in September; the census README's file and treebank counts disagree

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: oratio (fontes/oratio_resolutio.h; census/README.md)
platforms: all
found by: inventory/out/D06.md, Notes of sections "oratio_resolutio" and "census/"; Five most notable, item 4

## What is wrong
1. The head comment of `oratio_resolutio.h` (context resolution: the
   rule program that reorders each word's readings) says that for each
   sentence the subtree "is written to STML" (`in STML scribitur`), the
   rule program appended, and "one document is read and expanded"
   (`documentum unum legitur et expanditur`). Since 2026-09-15 ("ARBOR
   TRADITA", tree handed over) the sentence is projected in memory by
   `materia_arbor_proicere_nodum`; the code comment there says the text
   "is neither written nor read". Only the rule text is still parsed
   with `stml_legere`.
2. `oratio/census/README.md` says `metire.sh` runs "the eight files"
   and, under the rule discipline, that every variant is measured "on
   all nine treebanks". `metire.sh` loops over eight files from seven
   Latin treebanks and one English (two files are la_llct dev and
   test), so neither "nine treebanks" nor a match between the two
   statements holds.

## Where
- `oratio/fontes/oratio_resolutio.h:8-11` " * lib/stml_macros). Cursus
  per SENTENTIAM: subarbor sententiae in STML / * scribitur cum
  ordinalibus 'n' et lingua documenti / * (oratio_stml_consilium_ornatum),
  programma (regulae primae N; -I = / * omnes) appenditur, documentum
  unum legitur et expanditur, ordines"
- `oratio/fontes/oratio_resolutio.c:2086-2095` "ARBOR TRADITA
  (2026-09-15 ...): proiectio sententiae ut arbor STML a scriptore
  structa accipitur - textus nec scribitur nec legitur ..." then
  `scriptura = materia_arbor_proicere_nodum(scratch, sententia,`
- `oratio/census/README.md:14` "eight files and compare against the
  committed baseline."; `:59` "Every variant is measured on all nine
  treebanks."
- `oratio/census/metire.sh:6` the `for f in ...` list of eight .conllu files

## Why it matters
The header is the contract a caller reads; it describes a costly
text round trip (34-43 % of resolution time, per the code comment)
that no longer happens, so anyone profiling or changing the resolver
starts from a wrong model. The README's counts are what a measurement
is reported against.

## Suggested fix
Rewrite the "Cursus per SENTENTIAM" sentence of the header to say the
sentence is projected in memory (`materia_arbor_proicere_nodum`) and
only the rule program text is parsed. In census/README.md state the
corpus once (the eight files of metire.sh, which treebanks they are)
and make the rule-discipline line agree.

## How to verify
Read the header against `_sententiam_resolvere_gradu`
(oratio_resolutio.c:2031-) and the README against metire.sh's
file list.
