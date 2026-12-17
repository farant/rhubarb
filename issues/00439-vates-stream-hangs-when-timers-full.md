<!-- issue 00439 | source: tabularium 01M5AJY45VXXAM06XP377BDNAQ | written 2026-12-15 -->
# vates: one medium-severity finding (library audit of 2026-10-18)

slug: vates-stream-hangs-when-timers-full
tabularium id: 01M5AJY45VXXAM06XP377BDNAQ
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, vates, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Medium-severity findings (1):

- vates_vocare_rivum [call the model with a streamed response] hangs
  when reactor_timer_adicere [add a reactor timer] fails (all
  REACTOR_TIMER_MAXIMA=128 slots active). finis [the completion
  callback] is never called, which breaks the header's promise 'ceteri
  defectus (etiam LIMES) per finem' [every other failure, including
  LIMES (rate limit), is reported through finis] / SEME[the text
  breaks off here in the original] (lib/vates.c:2541, in the LIMES
  branch of vates_vocare_rivum: 'vv->mora = reactor_timer_adicere(
  reactor, ZEPHYRUM, FALSUM, _iterum, vv); vv->mora_posita = VERUM;';
  the same pattern at lib/vates.c:~2480 in _vocationis_http_finis, a
  retry timer with no fallback on REACTOR_TIMER_ERROR)

Probes [sondae]: build/sonda/vates_*.c (run with ./tools/sonda.sh VIA).
Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: vates: 1 media (audit 2026-10-18)

corpus:
MEDIA (1):
- vates_vocare_rivum hangs when reactor_timer_adicere fails (all REACTOR_TIMER_MAXIMA=128 slots active). finis is never called, which breaks the header's 'ceteri defectus (etiam LIMES) per finem' / SEME (lib/vates.c:2541 (LIMES branch of vates_vocare_rivum: 'vv->mora = reactor_timer_adicere(reactor, ZEPHYRUM, FALSUM, _iterum, vv); vv->mora_posita = VERUM;'); same pattern at lib/vates.c:~2480 in _vocationis_http_finis (retry timer, no fallback on REACTOR_TIMER_ERROR))

Sondae: build/sonda/vates_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/vates.c:2536-2538 (LIMES branch) still does `vv->mora =
  reactor_timer_adicere(reactor, ZEPHYRUM, FALSUM, _iterum, vv);
  vv->mora_posita = VERUM;` with no check of REACTOR_TIMER_ERROR. The
  retry path (lines 2475-2477) now records `mora_posita = (vv->mora !=
  REACTOR_TIMER_ERROR)` but I saw no fallback that calls finis when the
  timer fails.
suggest: keep (refresh line numbers)
