<!-- issue 00017 | source: tabularium 01KXJ2WQ0QRVW4FNGJ69NW8WXR | written 2026-12-15 -->
# Batch lookup of several symbols in one legatus request

slug: legatus-batch-symbol-lookup
tabularium id: 01KXJ2WQ0QRVW4FNGJ69NW8WXR
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-15   last event: 2026-07-15
tags: legatus, mcp, messis-2026-07
within: none
blocked by / blocks / follows / relates to: none

## Description
Several symbols in one request. Deliberately WEAK: parallel calls are
enough, and it should not go into the record without saying so
honestly. From legatus's book of requests.

## Notes
(none)

## Original (Latin)
Batch-symbolum multiplex

Plura symbola uno rogatu. DEBILE consulto: vocationes parallelae
sufficiunt - in acta ne cadat sine honestate. Ex libro postulationum
legati.

## Audit (2026-12-15)
verdict: still valid
evidence: the symbolum tool takes a single "titulus"
  (officina/instrumenta/legatus.c:5489-5498, 6108-6125, rejecting
  titles of 128 characters or more). Only diagnostica takes several
  paths separated by commas (legatus.c:5480-5487). The ticket calls
  itself deliberately weak.
suggest: keep, or close as not wanted (parallel calls suffice)
