<!-- issue 00084 | source: tabularium 01KYN976RSP6M6S8FYXRDNS0PM | written 2026-12-15 -->
# Tabularium: a status checked against the kind, CLEARLY in the response - a bad event is written silently

slug: tabularium-status-kind-check-response
tabularium id: 01KYN976RSP6M6S8FYXRDNS0PM
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-28   last event: 2026-07-28
tags: tabulariumd, gesta, ergonomia, mcp
within: none
blocked by / blocks / follows / relates to: none
other fields: {"signatura": "Fable 5"}

## Description

From the session debrief 2026-07-28: I wrote a status event 'impletum' [fulfilled] into a LINK row (the link's ULID mistaken for the ticket) - the link lifecycle = vigens/solutum [live/resolved], impletum is absurd for the kind - and the response plainly reported success. The policy 'violations are noted, not blocked' is right for fields; but a status-against-kind must SHOUT in the response (the machine's note returned in the response itself, or a refusal for statuses unknown to the kind). My mistake would have been caught one call sooner.

## Notes

(none)

## Original (Latin)

titulus: Tabularium: status contra genus validatus CLARE in responso - eventus pravus tacite scriptus

corpus:

Ex debrief sessionis 2026-07-28: eventum status 'impletum' in ordinem NEXUS scripsi (ULID nexus pro re erratum) - cyclus nexus = vigens/solutum, impletum generi absurdum - responsum successum plane rettulit. Politica 'violationes notantur non obstant' campis recta; sed status-contra-genus in responso CLAMARE debet (nota machinae in ipso responso reddita, aut recusatio pro statibus generi ignotis). Error meus uno vocamine citius captus esset.

## Audit (2026-12-15)

verdict: already done
evidence: gesta/fontes/tabularium.c, _statum_praeiudicare (line ~1914)
  and its header comment (lines 1897-1905): an illegal status
  transition, which formerly was WRITTEN with only a guard note and a
  plain 'written' reply, is now refused at the door, the refusal
  naming the current status and the legal next statuses from the
  kind's state machine; 'vis: verum' [force: true] writes it anyway
  on purpose; a kind with no machine judges nothing; a same-status
  event is refused as empty. Link rows have a machine (initial status
  "vigens", line 123), so 'impletum' on a link would now be refused.
  Read, not run.
suggest: close
