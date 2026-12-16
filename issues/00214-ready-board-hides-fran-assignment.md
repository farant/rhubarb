<!-- issue 00214 | source: tabularium 01M35SD0TSDA0KQFF9TWP3HRCB | written 2026-12-15 -->
# parata: a design question assigned to Fran shows under AD COLLOQUIUM without saying it is assigned to him

slug: ready-board-hides-fran-assignment
tabularium id: 01M35SD0TSDA0KQFF9TWP3HRCB
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-23   last event: 2026-09-23
tags: tabularium, parata, vitium, assignatum, regio-tabularii
within: Gesta K4.5: affordantiae nuclei [Gesta K4.5: core affordances] (parked work, status tractum = in progress)
blocked by / blocks / follows / relates to: none

## Description
Title as filed: parata [the "ready" board]: a design question assigned
to Fran stands in AD COLLOQUIUM [for discussion] (the nature wins), but
the row does not say 'assignatum fran' [assigned to Fran] - the reader
does not know it is his.

Observed 2026-09-22 (the roots question 01M350PA4X, assigned to fran):
the COLLOQUIO [discussion] class takes 'quidquid assignatum' [whatever
is assigned] - correctly, it is a discussion; but the row's reason is
silent about the assignment, while EXSPECTANT FRANUM [waiting on Fran]
does say it. Small remedy: append the reason 'assignatum fran' in AD
COLLOQUIUM too (as in HOMINI [for a human]). A defect, not a design
question.

## Notes
(none)

## Original (Latin)
titulus: parata: quaestio consilii Frano assignata in AD COLLOQUIUM stat (natura vincit) sed ordo 'assignatum fran' non dicit - lector nescit eam suam esse

corpus: Observatum 2026-09-22 (quaestio radicum 01M350PA4X assignata fran): classis COLLOQUIO 'quidquid assignatum' - recte, colloquium est; sed causa ordinis assignationem tacet, dum EXSPECTANT FRANUM eam dicit. Remedium parvum: causa 'assignatum fran' in AD COLLOQUIUM quoque appendatur (ut in HOMINI). Vitium, non consilium.

## Audit (2026-12-15)
verdict: still valid
evidence: gesta/fontes/tabularium.c:3420-3426 puts any design question
  in PARATUM_COLLOQUIO 'quidquid assignatum'; the reason
  'assignatum fran' is appended only when the class is PARATUM_HOMINI
  (:3451-3456), so an assigned design question still shows no
  assignment in AD COLLOQUIUM.
suggest: keep (small fix as the ticket says)
