<!-- issue 00412 | source: tabularium 01M5AJNDMXGM0KYQ15GWNHH78K | written 2026-12-15 -->
# numerus_romanus: four medium and one low finding, eleven proposed tests (library audit of 2026-10-18)

slug: numerus-romanus-audit-findings
tabularium id: 01M5AJNDMXGM0KYQ15GWNHH78K
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, numerus_romanus, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
numerus_romanus reads and writes Roman numerals (the house writes
numeric constants in C as Roman numerals).

MEDIUM (4):
- numerus_romanus_legere [read a numeral]: VERUM [accepted] for VIX=14,
  VIV=9, LXC=140, LXL=90, DCM=1400, DCD=900. I re-ran the exhaustive
  probe and got the same numbers: 6725600 strings, 4022 accepted, 2690
  canonical, 1332 non-canon[ical] (cut off in the original).
  (lib/numerus_romanus.c:96)
- numerus_romanus_legere: VERUM with valor 4400, 4040, 4554, 4554, 4549
  (a re-run confirmed). The exhaustive probe found 18 such strings.
  (lib/numerus_romanus.c:127)
- numerus_romanus_exprimere [express a number as a Roman-numeral C
  expression]: "(i64)(MMCXLVII * M * M + CDLXXXIII * M + DCXLIX) *
  MXXIV" (a re-run confirmed). The inner sum overflows int before the
  outer cast applies, and the pasted value comes out as 1... (cut off
  in the original). (lib/numerus_romanus.c:248)
- numerus_romanus_legere accepts non-canonical numerals where an
  additive letter is followed by a subtractive pair of the same place
  (VIX, VIV, LXC, DCD, MMMDCM), including values above 3999, which
  goes (cut off in the original). (lib/numerus_romanus.c:96: `si
  (!_par_subtractivum(v, w) || v >= limes)`; limes [limit] bounds only
  the pair's smaller letter, not the pair's value against the preceding
  additive group)

LOW (1):
- numerus_romanus_exprimere: "(i64)((IV * M + XCVII) * MXXIV) * MXXIV"
  (a re-run confirmed). The value is correct and there is no undefined
  behaviour. (lib/numerus_romanus.c:246)

PROPOSED TESTS (11; cases that behave correctly but are not tested):
- numerus_romanus_legere: lowercase input: xii=12, mcmxcix=1999, single
  i..m
- numerus_romanus_legere: mixed case Xii, iV, Mcm, mCM -> FALSUM
- numerus_romanus_legere: empty chorda [string] (datum non-NIHIL /
  NIHIL) and datum NIHIL with mensura [length] 5 -> FALSUM, *valor
  untouched
- numerus_romanus_legere: doubled five-letters VV LL DD and four-repeats
  IIII XXXX CCCC
- numerus_romanus_legere: illegal subtractive pairs IL IC ID IM VX VL VC
  VD VM XD XM LC LD LM DM; English words DID MILD VIM DIM MIMIC; MIX/mix
  VE (cut off in the original)
- numerus_romanus_legere: non-numeral bytes: A, 0, embedded NUL (X\0I),
  0x80/0xFF, U+216B, ' XIV', 'XIV.', 'xii\n'
- numerus_romanus_legere: slice of a longer buffer (XI from XIV, MM from
  MMMM) and exact-size heap buffers
- numerus_romanus_exprimere: sweep around INT_MAX: every n in
  (0x7FFFFFFF, 2147999999] and the same values * 1024
- numerus_romanus_exprimere: piscina [memory pool] NIHIL -> empty
  chorda, datum NIHIL, *compositum FALSUM; compositum NIHIL safe
- numerus_romanus_exprimere: i64 extremes 2^63-1, 2^63, 2^64-1,
  2^64-1024
- numerus_romanus_scribere [write]: n > 3999 extremes 4096, 0xFFFFFFFF,
  (i32)0-1, 0x80000000; piscina NIHIL

Probes [sondae]: build/sonda/numerus_romanus_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: numerus_romanus: 4 media, 1 humilia, 11 probationes propositae (audit 2026-10-18)

corpus: MEDIA (4):
- numerus_romanus_legere: VERUM: VIX=14, VIV=9, LXC=140, LXL=90, DCM=1400, DCD=900. I re-ran the exhaustive probe and got the same numbers: 6725600 strings, 4022 accepted, 2690 canonical, 1332 non-canon (lib/numerus_romanus.c:96)
- numerus_romanus_legere: VERUM with valor 4400, 4040, 4554, 4554, 4549 (re-run confirmed). The exhaustive probe found 18 such strings. (lib/numerus_romanus.c:127)
- numerus_romanus_exprimere: "(i64)(MMCXLVII * M * M + CDLXXXIII * M + DCXLIX) * MXXIV" (re-run confirmed). The inner sum overflows int before the outer cast applies, and the pasted value comes out as 1 (lib/numerus_romanus.c:248)
- numerus_romanus_legere accepts non-canonical numerals where an additive letter is followed by a subtractive pair of the same place (VIX, VIV, LXC, DCD, MMMDCM), including values above 3999, which goes (lib/numerus_romanus.c:96 (si (!_par_subtractivum(v, w) || v >= limes)) - limes only bounds the pair's smaller letter, not the pair's value vs the preceding additive group)

HUMILIA (1):
- numerus_romanus_exprimere: "(i64)((IV * M + XCVII) * MXXIV) * MXXIV" (re-run confirmed). The value is correct and there is no UB. (lib/numerus_romanus.c:246)

PROBATIONES PROPOSITAE (11; casus recte se gerentes sed non probati):
- numerus_romanus_legere - lowercase input: xii=12, mcmxcix=1999, single i..m
- numerus_romanus_legere - mixed case Xii, iV, Mcm, mCM -> FALSUM
- numerus_romanus_legere - empty chorda (datum non-NIHIL / NIHIL) and datum NIHIL with mensura 5 -> FALSUM, *valor untouched
- numerus_romanus_legere - doubled five-letters VV LL DD and four-repeats IIII XXXX CCCC
- numerus_romanus_legere - illegal subtractive pairs IL IC ID IM VX VL VC VD VM XD XM LC LD LM DM; English words DID MILD VIM DIM MIMIC; MIX/mix VE
- numerus_romanus_legere - non-numeral bytes: A, 0, embedded NUL (X\0I), 0x80/0xFF, U+216B, ' XIV', 'XIV.', 'xii\n'
- numerus_romanus_legere - slice of a longer buffer (XI from XIV, MM from MMMM) and exact-size heap buffers
- numerus_romanus_exprimere - sweep around INT_MAX: every n in (0x7FFFFFFF, 2147999999] and the same values * 1024
- numerus_romanus_exprimere - piscina NIHIL -> empty chorda, datum NIHIL, *compositum FALSUM; compositum NIHIL safe
- numerus_romanus_exprimere - i64 extremes 2^63-1, 2^63, 2^64-1, 2^64-1024
- numerus_romanus_scribere - n > 3999 extremes 4096, 0xFFFFFFFF, (i32)0-1, 0x80000000; piscina NIHIL

Sondae: build/sonda/numerus_romanus_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/numerus_romanus.c last changed 2026-10-08 (1efc58b23),
  before the audit; :96 still `si (!_par_subtractivum(v, w) || v >=
  limes)`; the (i64) prefix at :247-251 is added only outside the
  factor, as described. No commit to its test since. Not run.
suggest: keep
