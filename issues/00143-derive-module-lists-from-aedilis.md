<!-- issue 00143 | source: tabularium 01M1F8M5XY66JDKMVTQ0PVH13C | written 2026-12-15 -->
# Hand-kept module lists bit three times in one day - derive them from aedilis

slug: derive-module-lists-from-aedilis
tabularium id: 01M1F8M5XY66JDKMVTQ0PVH13C
kind: wanted (desideratum)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-01   last event: 2026-10-12
tags: materia, css, aedilis, porta
within: none
blocked by / blocks / follows / relates to: none

## Description

On 2026-09-01, THREE times: (1) the exclusion glob of shim_probare.sh (amalgama_verificatio.o + instr_* broke the gate); (2) the module list of shim_probare.sh (materia_arbor_aequalitas missing - broken link); (3) the materia list of css/compile_probationes.sh (the same module missing).

Class: a hand-kept list against a new file. Known remedy: tools/stml_struere.sh derives its closure from 'bin/aedilis X --partes' [aedilis = the house build/dependency tool; --partes lists the parts] - shim_probare.sh and css/compile_probationes.sh (and materia/compile_probationes.sh) should do the same. Small cost; the whole defect class dissolves.

## Notes

- 2026-09-01: HIT: a FOURTH the same day: css/compile_probationes.sh RADIX_FONTES - canon.o needs similitudo.o (and stml_macros), which aedilis --partes would know; the hand erred twice (canon added, similitudo omitted -> linker: 'similitudo_optima_decurtata' missing).

- 2026-10-12: New instance 2026-10-12 (portae-declaratae [declared gates]): hand-kept -I lists in compile_tests.sh and silva/haruspex.sh broke when lib/portae.c included a crusta header (silva-m3 hid it through three commits) - parked item 01M4RNDGCDCXQMK08YVQWN5W01.

## Original (Latin)

### titulus

Indices modulorum manu tenti ter uno die momorderunt - ex aedilis derivandi

### corpus

Die 2026-09-01 TER: (1) shim_probare.sh globum exclusionis (amalgama_verificatio.o + instr_* portam fregerunt); (2) shim_probare.sh index modulorum (materia_arbor_aequalitas deerat - nexus fractus); (3) css/compile_probationes.sh index materiae (idem modulus deerat). Classis: index manu tentus contra plagulam novam. Remedium notum: tools/stml_struere.sh clausuram ex 'bin/aedilis X --partes' derivat - idem faciant shim_probare.sh et css/compile_probationes.sh (et materia/compile_probationes.sh). Pretium parvum, classis vitii tota dissolvitur.

## Audit (2026-12-15)

verdict: partly done
evidence: shim_probare.sh no longer exists anywhere in the tree.
  css/compile_probationes.sh and materia/compile_probationes.sh now
  run their suites through bin/fabrica from css/aedificatio.stml and
  materia/aedificatio.stml ("clausura aedilis" per test, cursores ad
  gradus T3, 2026-10-13); RADIX_FONTES and the hand-kept similitudo
  entry are gone. The 2026-10-12 -I instance is fixed:
  tools/vexilla.sh:95-120 derives RADICES_C89 from `bin/aedilis
  --radices`, used by compile_tests.sh:30 and silva/haruspex.sh:75.
  What remains is tracked by a ratchet: tools/radices_manu.tsv lists
  99 scripts "nondum derivatum" (not yet derived), e.g. briar/arbor.sh,
  compile_lector.sh, guarded by tools/vexilla_fumus.sh.
suggest: close (the three named scripts are derived; the remaining
  debt is held by the tools/radices_manu.tsv ratchet), or rewrite to
  point at that ratchet if a ticket is still wanted
