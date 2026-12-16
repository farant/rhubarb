<!-- issue 00419 | source: tabularium 01M5AJQXQ9PK90H0Y69CK662RS | written 2026-12-15 -->
# pseudoterminale: one low finding (library audit of 2026-10-18)

slug: pseudoterminale-close-wait-comment
tabularium id: 01M5AJQXQ9PK90H0Y69CK662RS
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, pseudoterminale, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
pseudoterminale is the pseudo-terminal (pty) library.

LOW (1):
- The close-wait comment in lib/pseudoterminale_posix.c says 'X gradus
  V ms' ('10 steps of 5 ms'), but CLAUDERE_GRADUS [close steps] on the
  next line is XX (20 steps). The loop in claudere [close] uses the
  macro, and the worklog agree[s with the macro] (cut off in the
  original). (lib/pseudoterminale_posix.c:43-44)

Probes [sondae]: build/sonda/pseudoterminale_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: pseudoterminale: 1 humilia (audit 2026-10-18)

corpus: HUMILIA (1):
- The close-wait comment in lib/pseudoterminale_posix.c says 'X gradus V ms' (10 steps), but CLAUDERE_GRADUS on the next line is XX (20 steps). The loop in claudere uses the macro, and the worklog agree (lib/pseudoterminale_posix.c:43-44)

Sondae: build/sonda/pseudoterminale_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/pseudoterminale_posix.c:48-49 (moved from 43-44) still
  reads "(X gradus V ms)" above `#define CLAUDERE_GRADUS  XX`. Not run.
suggest: keep (update the line reference)
