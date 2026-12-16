<!-- issue 00426 | source: tabularium 01M5AJRC4STNZPRCM04PBVFBK1 | written 2026-12-15 -->
# silex: one medium-severity finding (library audit of 2026-10-18)

slug: silex-renovare-restores-removed-vendored-file
tabularium id: 01M5AJRC4STNZPRCM04PBVFBK1
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, silex, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Medium-severity findings (1):

- renovare [refresh the vendored copy] brings back a vendored file
  that you deliberately removed and committed, whenever its header is
  still in the closure. include/X.h -> lib/X.c is pulled in
  automatically, so the path is classified AD[the text breaks off
  here; from the evidence, ADDENDA, "to be added"]
  (lib/silex.c:4830-4834: ADDENDA when the path is neither in tunc
  [the earlier snapshot] nor on disk; :4610-4612: plagula-remota [the
  removed-file record] deletes it from tunc)

Probes [sondae]: build/sonda/silex_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: silex: 1 media (audit 2026-10-18)

corpus:
MEDIA (1):
- renovare brings back a vendored file you deliberately removed and committed whenever its header is still in the closure. include/X.h -> lib/X.c is pulled in automatically, so the path is classified AD (lib/silex.c:4830-4834 (ADDENDA when path is neither in tunc nor on disk), :4610-4612 (plagula-remota deletes from tunc))

Sondae: build/sonda/silex_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/silex.c about 4845-4849 still classifies a closure path
  that is not in tunc as "clausurae nova, numquam vendicata" ->
  SILEX_RENOVATIO_ADDENDA when not on disk; lib/silex.c:4610-4627
  still deletes the path from tunc on a 'plagula-remota' record. I saw
  no check of removed paths between the two. Probe not re-run.
suggest: keep (refresh line numbers)
