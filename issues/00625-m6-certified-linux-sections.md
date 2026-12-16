<!-- issue 00625 | source: tabularium 01M9VDPK2NN5R2PFBGCB98XYAP | written 2026-12-15 -->
# officina M6 I.4: certified Linux sections

slug: m6-certified-linux-sections
tabularium id: 01M9VDPK2NN5R2PFBGCB98XYAP
kind: task
status: pendens (pending)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-12-14   last event: 2026-12-14
tags: (none)
within: officina M6 step 1: the interpreter on Linux x86-64 (tractum: in hand)
blocked by / blocks / follows / relates to: none

## Description
Done when: silva/fontes/systema_linux.h carries the sections that
differ, the auspex [the certifier script] under clang 18 and gcc 13
on Ubuntu says SHAPES CERTIFIED, and a planted offset +4 turns red.

## Notes
(none)

## Original (Latin)
titulus: officina M6 I.4: sectiones Linux certificatae

corpus: Perfectum: silva/fontes/systema_linux.h sectiones differentes fert, auspex sub clang 18 et gcc 13 in Ubuntu FORMAE CERTIFICATAE dicit, planta offset +4 rubra.

## Audit (2026-12-15)
verdict: still valid (not started in this checkout)
evidence: silva/fontes/ holds systema_c89.h and systema_posix.h only;
  no systema_linux.h. Plan Task 4 at
  project-specs/officina-m6-plan-1.md:296.
suggest: keep
