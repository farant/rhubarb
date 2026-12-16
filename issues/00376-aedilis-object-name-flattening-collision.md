<!-- issue 00376 | source: tabularium 01M5AJ9STPE08VPTJ2J7Q3WEHY | written 2026-12-15 -->
# aedilis: one medium finding (audit 2026-10-18)

slug: aedilis-object-name-flattening-collision
tabularium id: 01M5AJ9STPE08VPTJ2J7Q3WEHY
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, aedilis, media
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
aedilis is the build tool. MEDIUM (1):
- The comment on _obiecti_nomen [object file name] says that flattened
  object names cannot collide across directories. The mapping is not
  one-to-one ('/' becomes '__' and an existing '_' is copied
  unchanged), so two sourc [text cut off in the ticket]
  (lib/aedilis.c:1619)

Probes: build/sonda/aedilis_*.c (./tools/sonda.sh VIA). Report:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: aedilis: 1 media (audit 2026-10-18)

corpus: MEDIA (1):
- The comment on _obiecti_nomen says that flattened object names cannot collide across directories. The mapping is not one-to-one ('/' becomes '__' and an existing '_' is copied unchanged), so two sourc (lib/aedilis.c:1619)

Sondae: build/sonda/aedilis_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: rhubarb dd41b2c2e, lib/aedilis.c:1821-1856 (moved from
  1619): the comment still says '(collisiones basium trans
  directoria impossibiles)' and the code still maps '/' to '__' and
  copies '_' unchanged, so e.g. lib/a__b.c and lib/a/b.c both give
  lib__a__b.o. Whether any two real sources collide was not checked.
suggest: keep (fix either the comment or the mapping)
