<!-- issue 00624 | source: tabularium 01M9VDNMRXQ7Y84N2TQHZ00GBB | written 2026-12-15 -->
# officina M6 step 1: the interpreter on Linux x86-64 (plan officina-m6-plan-1)

slug: officina-m6-step-one-linux-interpreter
tabularium id: 01M9VDNMRXQ7Y84N2TQHZ00GBB
kind: parked work
status: tractum (in hand)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-12-14   last event: 2026-12-14
tags: officina, m6, linux
anchored to: project-specs/officina-m6-plan-1.md
within: officina M6: an x86-64 back end - an app with the interpreter/compiler built in should run across platforms (apertum: open)
blocked by / blocks / follows / relates to:
  contains:
  - officina M6 I.1: the arena (regio) on Linux - perfectum (done)
  - officina M6 I.2: an amalgam for both hosts - perfectum (done)
  - officina M6 I.3: a host-aware lexicon reader - perfectum (done)
  - officina M6 I.4: certified Linux sections - pendens (pending)
  - officina M6 I.5: the officina suite on Ubuntu - pendens (pending)
  - officina M6 I.6: one program end to end - pendens (pending)
  - officina M6 I.7: sweep and Linux baseline - pendens (pending)
  - officina M6 I.8: REPORT - pendens (pending)

## Description
Plan project-specs/officina-m6-plan-1.md, approved by Fran 2026-12-14
(decisions D0-D4; D5 to be proposed with task 2). Eight tasks: the
arena on Linux, an amalgam for both hosts, a host-aware lexicon
reader, certified Linux sections, the officina suite on Ubuntu, one
program end to end, a sweep + Linux baseline (crepido), REPORT. Runs
in WSL2 Ubuntu 24.04 (alien, ~/code/rhubarb-quinta); writing and
commits in quinta (Mac).

Signature: Fable 5.2.

## Notes
(none; history: 2026-12-14 status set to tractum)

## Original (Latin)
titulus: officina M6 gradus 1: interpres in Linux x86-64 (planum officina-m6-plan-1)

corpus: Planum project-specs/officina-m6-plan-1.md, a Frano probatum 2026-12-14 (decreta D0-D4; D5 cum opere 2 proponitur). Opera VIII: regio in Linux, amalgama utriusque hospitis, lector lexici hospitis conscius, sectiones Linux certificatae, suita officinae in Ubuntu, programma unum a capite ad calcem, verrimentum + crepido Linux, RELATIO. Cursus in WSL2 Ubuntu 24.04 (alien, ~/code/rhubarb-quinta); scriptura et commissiones in quinta (Mac).

## Audit (2026-12-15)
verdict: still valid (in hand)
evidence: project-specs/officina-m6-plan-1.md exists with Tasks 1-8
  (lines 227-392). officina/phase-log.md in this checkout logs I.1
  and I.2 only; I.3 is perfectum in the ticket store but not logged
  in this checkout (likely still only in quinta). Tasks 4-8 show no
  outputs here (no silva/fontes/systema_linux.h, no "hospes non
  arm64" in officina/compile_probationes.sh, no
  cursor_transitus_linux.txt).
suggest: keep
