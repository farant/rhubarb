<!-- issue 00407 | source: tabularium 01M5AJKGB6ARTA42J4D6B7KCHG | written 2026-12-15 -->
# lapifex_generare: one medium and one low finding (library audit of 2026-10-18)

slug: lapifex-generare-audit-findings
tabularium id: 01M5AJKGB6ARTA42J4D6B7KCHG
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, lapifex_generare, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
lapifex_generare is the grammar-to-parser-table generator of the
lapifex parser generator.

MEDIUM (1):
- lapifex_grammaticam_legere [read a grammar] accepts a <regula>
  [rule] whose titulus [name] matches a declared terminal. It builds a
  production with a TERMINAL as its left side and does not return
  NIHIL. (lib/lapifex_generare.c:230 `si
  (tabula_dispersa_continet(tabula_symbolorum, *tit)) perge;` and :253
  `prod->sinistrum = sinistrum_idx;` with no est_terminale check)

LOW (1):
- The header documents lapifex_first_obtinere [get FIRST set] as
  returning a 'Xar* de i32' [growable array of i32]. The struct comment
  and the code use s32 elements. The contradiction is real but only
  cosmetic: FIRST sets hold only non-negati[ve values] (cut off in the
  original). (include/lapifex_generare.h:108 against :50;
  lib/lapifex_generare.c:36)

Probes [sondae]: build/sonda/lapifex_generare_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: lapifex_generare: 1 media, 1 humilia (audit 2026-10-18)

corpus: MEDIA (1):
- lapifex_grammaticam_legere accepts a <regula> whose titulus matches a declared terminal. It builds a production with a TERMINAL as its left side and does not return NIHIL. (lib/lapifex_generare.c:230 'si (tabula_dispersa_continet(tabula_symbolorum, *tit)) perge;' + :253 'prod->sinistrum = sinistrum_idx;' (no est_terminale check))

HUMILIA (1):
- The header documents lapifex_first_obtinere as returning a 'Xar* de i32'. The struct comment and the code use s32 elements. The contradiction is real but only cosmetic: FIRST sets hold only non-negati (include/lapifex_generare.h:108 vs :50; lib/lapifex_generare.c:36)

Sondae: build/sonda/lapifex_generare_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: no commit to lib/lapifex_generare.c since 2026-10-19; :230
  still `si (tabula_dispersa_continet(tabula_symbolorum, *tit))
  perge;` followed by the left-side lookup with no est_terminale
  check. The recorded decision 'vita unitatum parsatorum C' (Franus
  2026-10-19) keeps lapifex_generare VIVA [alive], so the ticket still
  applies. Not run.
suggest: keep
