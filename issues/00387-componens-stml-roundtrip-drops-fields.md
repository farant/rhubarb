<!-- issue 00387 | source: tabularium 01M5AJEFZBA5VMRE794PYRM7VS | written 2026-12-15 -->
# componens: one medium finding (audit 2026-10-18)

slug: componens-stml-roundtrip-drops-fields
tabularium id: 01M5AJEFZBA5VMRE794PYRM7VS
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, componens, media
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
MEDIUM (1):
- STML serialization drops the claudit and spatium fields, and
  componens_aequalis [component equality] does not compare them, so a
  round trip loses them without any test noticing. (lib/componens.c:366
  (componens_ad_nodum [component to node]), nodus_ad_componens,
  componens_aequalis)

Probes: build/sonda/componens_*.c (./tools/sonda.sh VIA). Report:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: componens: 1 media (audit 2026-10-18)

corpus: MEDIA (1):
- STML serialization drops the claudit and spatium fields, and componens_aequalis does not compare them, so a round trip loses them without any test noticing. (lib/componens.c:366 (componens_ad_nodum), nodus_ad_componens, componens_aequalis)

Sondae: build/sonda/componens_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: rhubarb dd41b2c2e. componens_ad_nodum (lib/componens.c:366)
  does not write the c->spatium field (its only 'spatium' is a local
  separator string) nor claudit; nodus_ad_componens (line 490) reads
  id, partes, actio, titulus and the bounds but neither field;
  componens_aequalis (line 599) mentions neither. Not re-run.
suggest: keep
