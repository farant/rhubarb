<!-- issue 00403 | source: tabularium 01M5AJK8WXZXEVXZFKGC7Y381Y | written 2026-12-15 -->
# insula: one medium finding (library audit of 2026-10-18)

slug: insula-branch-init-unchecked-element
tabularium id: 01M5AJK8WXZXEVXZFKGC7Y381Y
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, insula, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
MEDIUM (1):
- insula_ramum_initiare [initialise a branch] adds whatever element
  the STML string holds under the parent without checking that its
  element name and id match the branch, and returns VERUM [true].
  Because the branch node is still m[issing] (cut off in the original).
  (lib/insula.c:1473-1476: initiatio_mutator calls
  stml_liberum_addere(parens, e) with no nodus_est check;
  lib/insula.c:1508-1510: `mutare(...) && x.bene`)

Probes [sondae]: build/sonda/insula_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: insula: 1 media (audit 2026-10-18)

corpus: MEDIA (1):
- insula_ramum_initiare adds whatever element the STML string holds under the parent without checking that its element name and id match the branch, and returns VERUM. Because the branch node is still m (lib/insula.c:1473-1476 (initiatio_mutator: stml_liberum_addere(parens, e) without nodus_est check); lib/insula.c:1508-1510 (mutare(...) && x.bene))

Sondae: build/sonda/insula_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/insula.c:1466-1476 (initiatio_mutator) still calls
  `stml_liberum_addere(parens, e);` when the branch is absent, with no
  nodus_est check that e's element name and id match the branch
  (nodus_est exists at :101 but is not used here). Not run.
suggest: keep
