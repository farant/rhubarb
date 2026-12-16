<!-- issue 00011 | source: tabularium 01KXJ2R4RW66W514PABJJNY9T5 | written 2026-12-15 -->
# The silva phase log is too big (407KB) for the "read the tail" re-entry step

slug: silva-phase-log-too-large
tabularium id: 01KXJ2R4RW66W514PABJJNY9T5
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-15   last event: 2026-07-15
tags: silva, meta, messis-2026-07
within: none
blocked by / blocks / follows / relates to: none
anchored to: silva/phase-log.md

## Description
The re-entry protocol step "read the tail" hits the 256KB read limit
(the offset has to be guessed). This is the most-read file of the
first five minutes of every session. A tail convention, or a yearly
split, at some point.

## Notes
(none)

## Original (Latin)
Phase-log silvae 407KB

Protocollum re-entry "lege caudam" limitem lectionis 256KB ferit
(offset divinandus). Plagula lectissima primorum quinque minutorum
omnis sessionis. Conventio caudae aut divisio annua aliquando.

## Audit (2026-12-15)
verdict: still valid (worse)
evidence: silva/phase-log.md is now 812085 bytes (about 812KB, twice
  the 407KB of the ticket); silva/CLAUDE.md:67 still says to read the
  TAIL first and :115 to re-read the whole log at each phase
  boundary. No tail convention or yearly split found.
  officina/phase-log.md is 399933 bytes and close to the same limit.
suggest: keep; rewrite the size (812KB) and add officina/phase-log.md
