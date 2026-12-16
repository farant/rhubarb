<!-- issue 00023 | source: tabularium 01KXNT1ZPFRW9ZQ6BE3BPY8AH0 | written 2026-12-15 -->
# Reducers run on machinula: behaviour as data

slug: machinula-reducers-behaviour-as-data
tabularium id: 01KXNT1ZPFRW9ZQ6BE3BPY8AH0
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-16   last event: 2026-07-16
tags: gesta, machinula, officina
within: storage layer
blocked by / blocks / follows / relates to: none

## Description
Moved into a station of its own out of the K3 interview (Q1,
2026-07-16): reducers written as C89 source stored as tesserae
[pieces], parsed by silva, interpreted by machinula [the bytecode
interpreter]; the fold version is the seal [hash] of the reducer's
source; sandboxing through the M4b refusal flags; vindex [the checker]
verifies reducers against the event log. This would be the
interpreter's first production consumer. The seam is already named:
the 'reducer' field on a kind (K1), the 'fons' [source] field on an
action (K3 spec par VII), and the branch step in processes. It gets
its own officina-grade rite [full workshop procedure] when pulled in.

## Notes
(none)

## Original (Latin)
Reducers machinulae: mores-ut-data

Ex K3 interrogatione (Q1, 2026-07-16) in stationem propriam motum:
fons C89 ut tessellae, silva-parsatus, machinula-interpretatus; versio
plicaturae = sigillum fontis reductoris; sandbox per vexilla
recusationis M4b; vindex reducers contra acta depurat. Consumptor
productionis primus interpretis. Sutura iam nominata: campus 'reducer'
in genere (K1), campus 'fons' in actione (K3 spec par VII), ramus-
gradus in processibus. Ritus proprius officina-gradus cum trahitur.

## Audit (2026-12-15)
verdict: still valid
evidence: gesta/fontes/*.c has no "reducer" or "fons" field handling
  and no use of machinula; the only gesta mention is
  gesta/instrumenta/nota_frigida.c:2 (machinula cannot call sqlite,
  so that tool is native). gesta/phase-log.md:592 and :804 still
  name machinula reducers as a parked item.
suggest: keep
