<!-- issue 00231 | source: tabularium 01M3FNAKW9AC4Q230EP0AE8M4X | written 2026-12-15 -->
# silva GLR: statement-level error recovery so that every error in a unit is reported

slug: silva-glr-statement-level-error-recovery
tabularium id: 01M3FNAKW9AC4Q230EP0AE8M4X
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-26   last event: 2026-09-26
tags: silva, glr, diagnostica, lapide
within: c89 parser (region); formerly within "Phasis V: silva in
  materiam migrare" [Phase V: migrate silva into materia] (parked work,
  clausum = closed; that link is solutum = dissolved)
blocked by / blocks / follows / relates to: none

## Description
Title as filed also cites lapide bugs/001 request 4 [a bug report from
the lapide project].

Measured 2026-09-25 (T19b): two missing ';' in one function = ONE GLR
death; the ERROR node swallows the whole unit (the function) -
'parsura fracta (1 error)' [parse broken (1 error)]. Lapide (bugs/001
request 4) wants all errors. Remedy = recovery within the unit
(resynchronizing at ';' / '}' at statement level) - real parser work,
not a cleanup: smaller ERROR nodes, more deaths, and a change to the
shape of the tree and of the oracle that must be named. Signal to pull
it: a repeated complaint, or a client that needs many errors.

## Notes
(none)

## Original (Latin)
titulus: silva GLR: recuperatio erroris gradu SENTENTIAE - errores omnes in unitate nuntiare (lapide bugs/001 rogatum 4)

corpus: Mensuratum 2026-09-25 (T19b): duo ';' absentes in functione una = UNA mors GLR, nodus ERROR totam unitatem (functionem) devorat - 'parsura fracta (1 error)'. Lapide (bugs/001 rogatum 4) omnes errores vult. Remedium = recuperatio intra unitatem (resynchronizatio ad ';' / '}' gradu sententiae) - opus parsatoris verum, non purgatio: nodi ERROR minores, mortes plures, formae arboris et oraculi mutatio nominanda. Signum trahendi: querela iterata aut cliens qui errores multos poscit.

## Audit (2026-12-15)
verdict: still valid
evidence: silva/fontes/silva_parsare.c:342-355 recovers per top-level
  segment only (a segment ends at ';' at brace depth 0), so a whole
  function body is still one segment; no statement-level
  resynchronization inside a function was found. Not run.
suggest: keep parked
