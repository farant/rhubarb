<!-- issue 00028 | source: tabularium 01KXP1BQJ97NNYVZA77T9Z5MQC | written 2026-12-15 -->
# A species column in the kinds table

slug: species-column-in-kinds-table
tabularium id: 01KXP1BQJ97NNYVZA77T9Z5MQC
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-16   last event: 2026-07-16
tags: gesta, k3, perf
within: mcp ergonomics
blocked by / blocks / follows / relates to: none

## Description
Affordances and excitation parse the species [the sub-kind: thing,
process, action and so on] out of the JSON data (a full scan of the
kinds; a LIKE query in the processes section of tabula). At IX [9]
kinds this costs nothing; at hundreds, a species column (a projection
of the fold) gives direct queries. Pull it in when kinds multiply.

## Notes
(none)

## Original (Latin)
Columna species in tabula generum

Affordantiae + excitatio speciem intra datum JSON parsant (percursus
plenus generum; tabula LIKE in sectione processuum). Ad IX genera
nihil - ad centena columna species (proiectio plicaturae) quaesita
recta dat. Trahere cum genera multiplicantur.

## Audit (2026-12-15)
verdict: still valid
evidence: the genera table is (titulus, datum) plus a later usor
  column (gesta/fontes/gesta.c:40-41, 87); no species column. Kinds
  are still read whole ("SELECT titulus, datum FROM genera",
  gesta.c:6071).
suggest: keep
