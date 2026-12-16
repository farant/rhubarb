<!-- issue 00380 | source: tabularium 01M5AJAVEM406CXX4B5K9Z393K | written 2026-12-15 -->
# aemulator: two medium and one low finding (audit 2026-10-18)

slug: aemulator-utf8-residue-history-comments
tabularium id: 01M5AJAVEM406CXX4B5K9Z393K
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, aemulator, media
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
aemulator is the terminal emulator library. MEDIUM (2):
- A UTF-8 lead byte left pending at the end of one aemulator_scribere
  [write] call is glued to the next call's bytes without checking that
  they are continuation bytes, so valid ASCII that follows is swallowed
  i [text cut off in the ticket] (lib/aemulator.c cursum_imprimere:
  memcpy(iuncta + a->residuum_mensura, p, deest); p += deest; ... runa
  = utf8_decodere(&initium, iuncta + longitudo); (the short-chunk
  branch appends to a->residuum with no continuation check))
- The history section comment says lines enter history only when the
  WHOLE screen scrolls and that a region scroll never adds any. In the
  code, any scroll region whose top is row 0 (DECSTBM 1..k) adds l
  [cut off] (include/aemulator.h: 'Lineae quae schirmum primarium per
  volutionem TOTIUS schirmi relinquunt (LF/IND in imo, SU) in
  historiam intrant; volutio regionis, IL/DL et schirmum alterum
  numquam.' [Lines that leave the primary screen by a scroll of the
  WHOLE screen (LF/IND at the bottom, SU) enter history; a region
  scroll, IL/DL and the alternate screen never do.] vs lib/aemulator.c
  regionem_sursum: 'si (historia && summa == ZEPHYRUM && s ==
  &a->primarium) { historiam_addere(a, l); }' (called with VERUM from
  LF at regio_ultima and from CSI S))

LOW (1):
- The AemulatorCellula comment says an empty graphema means 'never
  written', but cells erased by EL/ED/etc. are also empty.
  (include/aemulator.h: 'chorda graphema;   /* UTF-8; vacua = numquam
  scripta */' vs lib/aemulator.c cellulam_vacare: 'memset(c, ZEPHYRUM,
  magnitudo(Cellula));')

Probes: build/sonda/aemulator_*.c (./tools/sonda.sh VIA). Report:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: aemulator: 2 media, 1 humilia (audit 2026-10-18)

corpus: MEDIA (2):
- A UTF-8 lead byte left pending at the end of one aemulator_scribere call is glued to the next call's bytes without checking that they are continuation bytes, so valid ASCII that follows is swallowed i (lib/aemulator.c cursum_imprimere: memcpy(iuncta + a->residuum_mensura, p, deest); p += deest; ... runa = utf8_decodere(&initium, iuncta + longitudo); (the short-chunk branch appends to a->residuum with no continuation check))
- The history section comment says lines enter history only when the WHOLE screen scrolls and that a region scroll never adds any. In the code, any scroll region whose top is row 0 (DECSTBM 1..k) adds l (include/aemulator.h: 'Lineae quae schirmum primarium per volutionem TOTIUS schirmi relinquunt (LF/IND in imo, SU) in historiam intrant; volutio regionis, IL/DL et schirmum alterum numquam.' vs lib/aemulator.c regionem_sursum: 'si (historia && summa == ZEPHYRUM && s == &a->primarium) { historiam_addere(a, l); }' (called with VERUM from LF at regio_ultima and from CSI S))

HUMILIA (1):
- The AemulatorCellula comment says an empty graphema means 'never written', but cells erased by EL/ED/etc. are also empty. (include/aemulator.h: 'chorda graphema;   /* UTF-8; vacua = numquam scripta */' vs lib/aemulator.c cellulam_vacare: 'memset(c, ZEPHYRUM, magnitudo(Cellula));')

Sondae: build/sonda/aemulator_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: rhubarb dd41b2c2e. lib/aemulator.c:1083-1100: the pending
  residue is still joined with the next 'deest' bytes and decoded
  with no check that they are continuation bytes (short-chunk branch
  1089-1092 likewise appends with no check). include/aemulator.h:251-
  253 still says a region scroll never enters history, while
  lib/aemulator.c:820 still adds history when summa == ZEPHYRUM on
  the primary screen. include/aemulator.h:155 still says
  'vacua = numquam scripta'. Not re-run.
suggest: keep
