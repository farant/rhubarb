<!-- issue 00388 | source: tabularium 01M5AJEM33SWA11Y9W788FP7T4 | written 2026-12-15 -->
# credo: one low finding (audit 2026-10-18) - i32 failure messages printed with %d

slug: credo-i32-failure-message-signed-format
tabularium id: 01M5AJEM33SWA11Y9W788FP7T4
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, credo, media
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
credo is the test framework. LOW (1):
- CREDO_AEQUALIS_I32 / CREDO_INAEQUALITAS_I32 [assert equal /
  unequal, i32] failure messages format unsigned i32 with %d, so values
  >= 2^31 print as negative; the pass/fail verdict itself is correct.
  (lib/credo.c:379-380 (snprintf(buffer_primus, 64, "%d", valor_primus)
  in _credo_notare_integrum_i32) and lib/credo.c:445-446 (same in
  _credo_notare_integrum_inaequalitas_i32))

Probes: build/sonda/credo_*.c (./tools/sonda.sh VIA). Report:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: credo: 1 humilia (audit 2026-10-18)

corpus: HUMILIA (1):
- CREDO_AEQUALIS_I32 / CREDO_INAEQUALITAS_I32 failure messages format unsigned i32 with %d, so values >= 2^31 print as negative; the pass/fail verdict itself is correct. (lib/credo.c:379-380 (snprintf(buffer_primus, 64, "%d", valor_primus) in _credo_notare_integrum_i32) and lib/credo.c:445-446 (same in _credo_notare_integrum_inaequalitas_i32))

Sondae: build/sonda/credo_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: already done
evidence: rhubarb dd41b2c2e. _credo_notare_integrum_i32
  (lib/credo.c:867) and _credo_notare_integrum_inaequalitas_i32
  (lib/credo.c:933) now format with "%u" (lines 879-880, 945-946).
  The remaining "%d" calls (e.g. 857, 923) are in the neighbouring
  signed-value functions.
suggest: close
