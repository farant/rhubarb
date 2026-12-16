<!-- issue 00409 | source: tabularium 01M5AJN7KKM8RTT7WCM8BJ6S8E | written 2026-12-15 -->
# manus_ludus: one medium finding (library audit of 2026-10-18)

slug: manus-ludus-stale-failure-cause
tabularium id: 01M5AJN7KKM8RTT7WCM8BJ6S8E
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, manus_ludus, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
MEDIUM (1):
- ManusLudus.causa [the failure cause] is never cleared (only creare
  [create], which sets it empty, and causam_ponere [set cause] write
  it). premere [press] writes its own cause only when causa is already
  empty, so after any earlier failure, a later f[ailure reports the old
  cause] (cut off in the original). (lib/manus_ludus.c:277 `si (m &&
  chorda_vacua(m->causa))`)

Probes [sondae]: build/sonda/manus_ludus_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: manus_ludus: 1 media (audit 2026-10-18)

corpus: MEDIA (1):
- ManusLudus.causa is never cleared (only creare, which sets it empty, and causam_ponere write it). premere writes its own cause only when causa is already empty, so after any earlier failure, a later f (lib/manus_ludus.c:277 'si (m && chorda_vacua(m->causa))')

Sondae: build/sonda/manus_ludus_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/manus_ludus.c:277 still `si (m && chorda_vacua(m->causa))`;
  causa is written only at :27 (causam_ponere) and :55 (creare,
  chorda_nulla); nothing clears it between presses. Not run.
suggest: keep
