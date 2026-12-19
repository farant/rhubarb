<!-- issue 00545 | source: tabularium 01M600X8AT1QBVDSGC3RCRWNPK | written 2026-12-15 -->
# Sound: organ stops, a 16-foot pedal (an octave below) for the bass and a 4-foot stop for brightness

slug: organ-pedal-sixteen-and-four-foot
tabularium id: 01M600X8AT1QBVDSGC3RCRWNPK
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-28   last event: 2026-10-28
tags: sonus, instrumenta, choralis
within: sonus: the sound system (synthesis, mixing, output), spec written in the sexta worktree, PROPOSED (tractum, being worked)

## Description
The organ is a single 8-foot stop; the house chorales sound flatter
on it than on a church organ. Wanted: a 16-foot pedal for the bass part
and a 4-foot stop as an option for brightness.

## Notes
(none)

## Original (Latin)
titulus: sonus: organi registra - pedale 16' (octava infra) pro basso, 4' claritas

corpus: organum unum registrum 8' est; chorales domus organo sonant planius quam organum ecclesiae. Pedale 16' pro parte bassi et 4' optio claritatis.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/tibia.c:64-72, the one "organum" preset, unchanged
  since 2026-10-24: a fixed registration of 8' 4' 2 2/3' 2' (partial
  ratios 1 2 3 4). There is no 16' (sub-octave) partial, no pedal
  preset and no way to choose stops per part. The ticket's "a single
  8' stop" is loose: a 4' is already mixed in.
suggest: rewrite (ask for a 16' pedal/sub-octave voice for the bass
  and selectable registration; the 4' already exists as a partial)
