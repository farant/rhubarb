<!-- issue 00530 | source: tabularium 01M5YXR5NQ590V0Q0X93DMJDR6 | written 2026-12-15 -->
# transformare: the clang guard should compile ALL variants of a file (-D, #ifdef branches), not only the default

slug: clang-guard-compiles-all-variants
tabularium id: 01M5YXR5NQ590V0Q0X93DMJDR6
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: transformare, fabrica-8, custodia, variantes
anchored to: silva/transformare.c, materia/instrumenta/oraculum_silvae.c
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
Found in quinta's fusio_probare [merge test] 2026-10-27: sweep VIII
changed materia/instrumenta/oraculum_silvae.c to lectiones_fopen and
put the `#include` of lectiones.h inside the #else branch (live silva);
the clang guard [custodia, a before/after compile check in transformare
- the code-rewrite tool] compiled only the default variant, so the
-DORACULUM_PIGNUS build (frozen amalgam 7a4847b0, ISOLATION: amalgam +
libc only) was broken (implicit declaration) - the oraculum-silvae gate
went red, not the guard. Remedy: derive the file's variants from the
fabrica/aedilis actions that compile it (the -D flags via the clang
read recorded in the trace), and compile the guard for each; or at
least, #if/#ifdef branches detected in the file -> a WARNING 'variantes
non compilatae' (variants not compiled). Fran approved 2026-10-27.

## Notes
(none)

## Original (Latin)
titulus: transformare: custodia clang OMNES variantes plagulae compilet (-D rami #ifdef), non solum ordinariam

corpus: Inventum in fusio_probare quintae 2026-10-27: verritio VIII materia/instrumenta/oraculum_silvae.c in lectiones_fopen mutavit et <inclusio> lectiones.h in ramum #else (silva viva) posuit; custodia clang (ante/post) solum variantem ordinariam compilavit, ergo aedificatio -DORACULUM_PIGNUS (amalgama congelata 7a4847b0, ISOLATIO: amalgama + libc solum) fracta (implicit declaration) - porta oraculum-silvae rubra, non custodia. Remedium: variantes plagulae ex actionibus fabricae/aedilis quae eam compilant derivare (vexilla -D per lectionem clang in vestigio), custodiam per quamque compilare; aut saltem rami #if/#ifdef in plagula detecti -> MONITUM 'variantes non compilatae'. Franus approbavit 2026-10-27.

## Audit (2026-12-15)
verdict: still valid
evidence: the anchor silva/transformare.c does not exist (and never
  did in git history); the tool is
  silva/instrumenta/principalia/transformare.c, whose worklog (line 53,
  "the clang guard compiles ONE variant") still lists this as open
  (lines 69-70, "Ledger …MDR6"). No 'variantes non compilatae' warning
  anywhere in silva/, lib/ or tools/. materia/instrumenta/
  oraculum_silvae.c exists.
suggest: rewrite: fix the anchor path to
  silva/instrumenta/principalia/transformare.c; keep
