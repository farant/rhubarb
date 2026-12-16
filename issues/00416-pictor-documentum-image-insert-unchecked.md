<!-- issue 00416 | source: tabularium 01M5AJQQ3NYMYQ3APWWJF95N2V | written 2026-12-15 -->
# pictor_documentum: one medium finding (library audit of 2026-10-18)

slug: pictor-documentum-image-insert-unchecked
tabularium id: 01M5AJQQ3NYMYQ3APWWJF95N2V
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, pictor_documentum, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
pictor_documentum is the drawing application's document (with an
undo history of acts).

MEDIUM (1):
- pictor_documentum_imaginem_inserere [insert an image] ignores the
  result of the conjoined <imago> act. If that act fails it still
  returns the new layer id, leaves an empty layer in the log, and
  leaves a dangling <coniu[nctum]> [conjoined group] (cut off in the
  original). (lib/pictor_documentum.c:1587-1589
  `(vacuum)historia_actum_coniunctum(doc->historia,
  chorda_ex_literis(actum, doc->piscina)); redde id;`)

Probes [sondae]: build/sonda/pictor_documentum_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: pictor_documentum: 1 media (audit 2026-10-18)

corpus: MEDIA (1):
- pictor_documentum_imaginem_inserere ignores the result of the conjoined <imago> act. If that act fails it still returns the new layer id, leaves an empty layer in the log, and leaves a dangling <coniu (lib/pictor_documentum.c:1587-1589 '(vacuum)historia_actum_coniunctum(doc->historia, chorda_ex_literis(actum, doc->piscina)); redde id;')

Sondae: build/sonda/pictor_documentum_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/pictor_documentum.c:2887-2889 (moved from 1587) still
  `(vacuum)historia_actum_coniunctum(doc->historia, chorda_ex_literis(
  actum, doc->piscina)); redde id;`. Not run.
suggest: keep (update the line reference)
