<!-- issue 00521 | source: tabularium 01M5XM9A8X2B07GR2S8ER986XH | written 2026-12-15 -->
# formator misreads operators on wrapped struct-initializer lines (a leading '-I' is read as a binary operator)

slug: formator-misreads-wrapped-initializer-operators
tabularium id: 01M5XM9A8X2B07GR2S8ER986XH
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: formator, silva, sexta
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
Original title in English: "formator [the house C formatter]: '-I' at
the start of a continued table line is read as a binary operator
(single space before a binary operator)".

Found 2026-10-26 in sexta (lib/acordum.c PROPRIETATES). A
struct-initializer row `{ "7sus4", "7sus4", -I,  VII,  X,   II,`
continued on the next line with `ADDITUM(V) | ADDITUM(VII) | ADDITUM(X)
},` made `./silva/formator.sh -vitia` report 'operatores: spatium
unicum ante operatorem binarium (6 pro 1)' ("operators: single space
before binary operator (6 for 1)") at the row's `-I` (and column 18) -
the same row on ONE line is CONFORMIS (conforming), as are all sibling
rows. So the unary minus after a comma in an initializer list is
classified as binary when the initializer spans lines. Routed around
with a named macro (ADDITAE_SUSPENSAE). Repro: any table row with a
leading unary -I that wraps.

## Notes
- 2026-10-27: HIT again 2026-10-27 (lib/acordum.c PROPRIETATES, 9-field
  rows wrapped): continuation lines like `      ADDITUM(II) |
  ADDITUM(VI) | ADDITUM(IX),` get 'operatores: spatium unicum ante
  operatorem binarium (5 pro 1)' at every '|' - and that is formator
  -scribere's OWN output (it aligned nothing; columns are measured
  wrongly on wrapped initializer elements). Routed around with named
  macros (single tokens per continuation line). The bug is broader
  than a leading '-I': any binary operator on an initializer
  continuation line.

## Original (Latin)
titulus: formator: '-I' in initiale tabulae linea continuata ut operator binarius legitur (spatium unicum ante operatorem binarium)

corpus: Found 2026-10-26 in sexta (lib/acordum.c PROPRIETATES). A struct-initializer row `{ "7sus4", "7sus4", -I,  VII,  X,   II,` continued on the next line with `ADDITUM(V) | ADDITUM(VII) | ADDITUM(X) },` made `./silva/formator.sh -vitia` report 'operatores: spatium unicum ante operatorem binarium (6 pro 1)' at the row's `-I` (and col 18) - the same row on ONE line is CONFORMIS, as are all sibling rows. So the unary minus after a comma in an initializer list is classified as binary when the initializer spans lines. Routed around with a named macro (ADDITAE_SUSPENSAE). Repro: any table row with a leading unary -I that wraps.

## Audit (2026-12-15)
verdict: still valid
evidence: reproduced 2026-12-16 with a 12-line probe file in my
  scratchpad: `./silva/formator.sh probe.c -vitia` on a wrapped
  initializer row (`{ "7sus4", "7sus4", -I,  VII,  X,   II,` then
  `ADDITUM(V) | ADDITUM(VII) | ADDITUM(X) },`) reports
  'operatores: spatium unicum ante operatorem binarium (6 pro 1)' at
  11:33 and '(4 pro 1)' at 11:18, i.e. on the continuation line's '|'
  operators. The leading '-I' on line 10 was not flagged in this
  probe. lib/acordum.c still routes around it (ADDITAE_SUSPENSAE, line
  110); lib/acordum.worklog.md:77 notes it.
suggest: rewrite: retitle to "formator misjudges binary operators on
  wrapped initializer continuation lines" (the second note's broader
  form); keep
