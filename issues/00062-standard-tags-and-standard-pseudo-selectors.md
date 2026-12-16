<!-- issue 00062 | source: tabularium 01KY47F797K2DJBHSFQMZ5ZWJA | written 2026-12-15 -->
# Populate the standard tags and add the standard pseudo-selectors (:c89 / :c99 / :extensio)

slug: standard-tags-and-standard-pseudo-selectors
tabularium id: 01KY47F797K2DJBHSFQMZ5ZWJA
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-22   last event: 2026-07-22
tags: silva, quaestio, grammatica, visio
within: C89 development stack (regio; link solutum); quaestio - query selectors (regio)
blocked by / blocks / follows / relates to: none
anchors: res 01KXJ2P8ZAZHTCJTRG3S62RKKA

## Description

DEFERRED BY NAME from the QC round (2026-07-22, Fran decided): the standard-family pseudos [pseudo-selectors] require a population of standard tags in the registry (each kind/construct classified as C89/C99/extension) which does not exist yet. The QC machine navigates the whole pseudo set WITHOUT them; an unknown pseudo = a clear compile failure (nothing is silently faked). This parked ticket = its own tract: populating the registry + the three pseudos activated + tests. "Pseudos = the pull that funds it" - take it up when a census of standards is really wanted (e.g. a C89 purity auditor by selector).

## Notes

(none)

## Original (Latin)

titulus: Tags-normae populatio + pseudos normae (:c89/:c99/:extensio)

corpus:

DILATUM NOMINE ex rotula QC (2026-07-22, Fran decrevit): pseudos familiae normae postulant populationem tags-normae in registro (quisque genus/constructus classificatus C89/C99/extensio) quae nondum exsistit. QC machina pseudo tota navigat SINE his; pseudo ignotum = fractura compilationis clara (nihil tacite fingit). Hoc parcum = tractus proprius: populatio registri + tres pseudos activati + probationes. "Pseudos = the pull that funds it" - tractio quando census normarum re vera desideratur (e.g. auditor puritatis C89 per selectorem).

## Audit (2026-12-15)

verdict: still valid
evidence: silva/fontes/silva_quaestio.c:94-107, the table of built-in
  pseudos (_pseudo_nativa), holds primus, ultimus, habet, non, vocat,
  definit, utitur, reddit, ambiguum, lectiones, sumptus, omissus -
  no c89/c99/extensio. Unknown pseudo still a clear failure
  (silva_quaestio.c:134, :907 "pseudo ignotum"). No standards
  population in the registry found. Decision 01KY53P50J records this
  ticket as the home of the "norma pseudos" tract.
suggest: keep
