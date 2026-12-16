<!-- issue 00441 | source: tabularium 01M5AJY89AVK5SKCB5YFDW7BTY | written 2026-12-15 -->
# vicus_applicatio: one low-severity finding (library audit of 2026-10-18)

slug: vicus-applicatio-header-lists-three-kinds
tabularium id: 01M5AJY89AVK5SKCB5YFDW7BTY
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, vicus_applicatio, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Low-severity findings (1):

- The header lists the registered kinds as 'genera scriba, pictor,
  terminale registrata' [the kinds scriba, pictor and terminale are
  registered]. vicus_applicatio_aedificare [build the vicus
  application] registers eight kinds plus two systems and one layer.
  (include/vicus_applicatio.h:4-5 vs lib/vicus_applicatio.c:2563-2603)

Probes [sondae]: build/sonda/vicus_applicatio_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: vicus_applicatio: 1 humilia (audit 2026-10-18)

corpus:
HUMILIA (1):
- The header lists the registered kinds as 'genera scriba, pictor, terminale registrata'. vicus_applicatio_aedificare registers eight kinds plus two systems and one layer. (include/vicus_applicatio.h:4-5 vs lib/vicus_applicatio.c:2563-2603)

Sondae: build/sonda/vicus_applicatio_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: include/vicus_applicatio.h:4-5 still says "genera scriba,
  pictor, terminale registrata"; lib/vicus_applicatio.c (now about
  6866-6883) registers terminale, scriba, pictor, calendarium, agenda,
  contacts and more through aperiens_registrare /
  aperiens_fixum_registrare. The file has grown a great deal since the
  audit, so the gap between header and code is wider.
suggest: keep (refresh line numbers)
