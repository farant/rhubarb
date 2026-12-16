<!-- issue 00413 | source: tabularium 01M5AJNFPHHKG8782VY6D9Y1T1 | written 2026-12-15 -->
# organum_montatio: one medium finding (library audit of 2026-10-18)

slug: organum-montatio-silent-null-return
tabularium id: 01M5AJNFPHHKG8782VY6D9Y1T1
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, organum_montatio, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
MEDIUM (1):
- organum_legere_viam / organum_legere_genus [read an organum (tool
  manifest) by path / by kind] return NIHIL with nothing on stderr when
  organum_basim_addere [add the base] fails (a manifest field title that
  is already in organum_commune [the common organum]), although the
  header says err[ors are reported] (cut off in the original).
  (lib/organum_montatio.c:111, also :139)

Probes [sondae]: build/sonda/organum_montatio_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: organum_montatio: 1 media (audit 2026-10-18)

corpus: MEDIA (1):
- organum_legere_viam / organum_legere_genus return NIHIL with nothing on stderr when organum_basim_addere fails (a manifest field title that is already in organum_commune), although the header says err (lib/organum_montatio.c:111 (also :139))

Sondae: build/sonda/organum_montatio_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: no commit to lib/organum_montatio.c since 2026-10-19, so the
  code is unchanged; lines :111 and :139 not re-read. Not run.
suggest: keep
