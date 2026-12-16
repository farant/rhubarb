<!-- issue 00604 | source: tabularium 01M7DG3NS59S29ZX6PNP8D83X1 | written 2026-12-15 -->
# M5b: a reentrant machinula (an interpreted run inside a native run)

slug: reentrant-interpreter-vm
tabularium id: 01M7DG3NS59S29ZX6PNP8D83X1
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-14   last event: 2026-11-14
tags: officina, machinula, m5b
within: compiler (a regio, i.e. an area of the codebase)
blocked by / blocks / follows / relates to: none

## Description
machinula_currere [the interpreter VM's run function] is not
reentrant: native code cannot enter the interpreter again. This is
the foundation for callbacks and for mutual recursion between native
and interpreted code (today a function that calls an interpreted one
is refused by name, e.g. fixa/nativum/recusanda.c).

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: M5b: machinula reentrans (cursus interpretatus intra cursum nativum)

corpus: machinula_currere non reentrat: codex nativus interpretem iterum intrare nequit. Fundamentum callbackorum et recursionis mutuae inter nativum et interpretatum (hodie functio quae interpretatam vocat recusatur nominatim, e.g. fixa/nativum/recusanda.c).

## Audit (2026-12-15)
verdict: still valid, with one detail out of date
evidence: machinula_currere (officina/fontes/officina_machinula.h:133)
  is still documented as a top-level run that clears stack/halt
  state; no reentrancy found (grep for reentr/re-entr in
  officina/fontes finds nothing). The section II REPORT
  (officina/phase-log.md:7221-7341) still lists "machinula_vocare
  re-entrans" as section III, only sketched. OUT OF DATE: the example
  "fixa/nativum/recusanda.c" - since M5b II.8 (phase-log.md:7051ff)
  mutual recursion compiles and recusanda.c now refuses through
  setjmp ("dorsum: aedificatum interpretis solius"), not because it
  calls an interpreted function (see the file's own header comment).
suggest: rewrite - drop or replace the recusanda.c example (the
  refusal text for a call into an interpreted function is now
  "vocat $x interpretatum", II.9); keep the want
