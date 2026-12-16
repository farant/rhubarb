<!-- issue 00438 | source: tabularium 01M5AJY23PRH5M0TEBSF3BFDNZ | written 2026-12-15 -->
# utf8: three medium-severity findings and ten proposed tests (library audit of 2026-10-18)

slug: utf8-walkers-mishandle-invalid-sequences
tabularium id: 01M5AJY23PRH5M0TEBSF3BFDNZ
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, utf8, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Medium-severity findings (3):

- utf8_proxima_runa [next code point]: reproduced exactly.
  prox_adv=2/3/4/3/3 where decodere advances 1. One proxima step
  against numerare=2/3/4/3/3. In C3 41 and E2 28 A1, a valid ASCII
  rune ('A', '(') is swallowed. On [the text breaks off here in the
  original] (lib/utf8.c:259: 'redde ptr + longitudo' [return ptr +
  length], with no utf8_est_continuatio check of
  ptr[1..longitudo-1])
- utf8_prior_runa [previous code point]: reproduced. E2 82 AC 80 80
  gives 1, a pointer to continuation byte 0x82 in the middle of
  U+20AC, so the backward walk is 5,1,0. 'A' 80 gives 0 (skips 'A').
  C3 A9 80 gives 0 (skips the [breaks off] (lib/utf8.c:279-285: 'dum p
  > initium && est_continuatio(*p) && retro < 3: p--' [while p is past
  the start, is a continuation byte, and fewer than 3 steps back,
  step back], with no check that longitudo_byte(*p) == retro+1)
- utf8_numerare_runas [count code points]: 1 for every case in the
  set. Truncated or broken sequences count once per byte (E2 82 41 =
  3, F0 9F 98 = 3), so invalid input is counted unevenly.
  (lib/utf8.c:133,154,161,183,189, where (*ptr) += 2/3/4 on rejection,
  counted by lib/utf8.c:223-228)

Proposed tests [probationes propositae] (10; cases that behave
correctly but are not tested):

- utf8_decodere [decode]: the rejection set: overlong (C0 80, C1 BF,
  E0 80 80, E0 9F BF, F0 80 80 80, F0 8F BF BF), surrogates (ED A0 80,
  ED BF BF), a[breaks off]
- utf8_decodere: a lead followed by a non-continuation (C3 41, E2 28
  A1, F0 9F 41 41): -1, advance exactly 1, the next call decodes the
  ASCII b[yte; breaks off]
- utf8_decodere: a sequence cut by finis [the end pointer] (F0 9F
  98|end, E2|end) in exact-size heap buffers
- utf8_decodere: boundary scalars 7F, C2 80, DF BF, E0 A0 80, EF BF
  BF, F0 90 80 80, F4 8F BF BF, and the surrogate neighbours ED 9F BF
  ([breaks off]
- utf8_decodere: NIHIL ptr, NIHIL *ptr, *ptr == finis, *ptr > finis
  (inverted range): -1 and *ptr unchanged
- utf8_codere [encode]: an invalid runa (-1, S32_MIN, 0xD800, 0xDFFF,
  0x110000, S32_MAX): returns 0 and leaves a sentinel-filled buffer
  untouched. [breaks off]
- utf8_longitudo_byte / utf8_est_continuatio [sequence length from
  lead byte / is a continuation byte]: all 256 byte values against the
  header's bit-pattern table (C0/C1 -> 2, F5..F7 -> 4, 80..BF and
  F8..FF -> 0)
- utf8_numerare_runas: negative mensura (-1, S32_MIN), NIHIL datum
  with mensura > 0, embedded NUL (41 00 42 = 3)
- utf8_prior_runa: ptr < initium [the start] (currently returns
  initium, i.e. moves FORWARD), ptr == initium, a run of continuations
  back to initium (80 [breaks off]
- utf8_proxima_runa: a 4-byte lead at finis-1 (clamps to finis), ptr
  == finis, ptr > finis, NIHIL

Probes [sondae]: build/sonda/utf8_*.c (run with ./tools/sonda.sh VIA).
Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: utf8: 3 media, 10 probationes propositae (audit 2026-10-18)

corpus:
MEDIA (3):
- utf8_proxima_runa: Reproduced exactly. prox_adv=2/3/4/3/3 where decodere advances 1. One proxima step against numerare=2/3/4/3/3. In C3 41 and E2 28 A1, a valid ASCII rune ('A', '(') is swallowed. On  (lib/utf8.c:259 (redde ptr + longitudo; no utf8_est_continuatio check of ptr[1..longitudo-1]))
- utf8_prior_runa: Reproduced. E2 82 AC 80 80 gives 1, a pointer to continuation byte 0x82 in the middle of U+20AC, so the backward walk is 5,1,0. 'A' 80 gives 0 (skips 'A'). C3 A9 80 gives 0 (skips the (lib/utf8.c:279-285 (dum p > initium && est_continuatio(*p) && retro < 3: p--; no check that longitudo_byte(*p) == retro+1))
- utf8_numerare_runas: 1 for every case in the set. Truncated or broken sequences count once per byte (E2 82 41 = 3, F0 9F 98 = 3), so invalid input is counted unevenly. (lib/utf8.c:133,154,161,183,189 ((*ptr) += 2/3/4 on rejection) counted by lib/utf8.c:223-228)

PROBATIONES PROPOSITAE (10; casus recte se gerentes sed non probati):
- utf8_decodere - Rejection set: overlong (C0 80, C1 BF, E0 80 80, E0 9F BF, F0 80 80 80, F0 8F BF BF), surrogates (ED A0 80, ED BF BF), a
- utf8_decodere - Lead followed by a non-continuation (C3 41, E2 28 A1, F0 9F 41 41): -1, advance exactly 1, next call decodes the ASCII b
- utf8_decodere - Sequence cut by finis (F0 9F 98|fin, E2|fin) in exact-size heap buffers
- utf8_decodere - Boundary scalars 7F, C2 80, DF BF, E0 A0 80, EF BF BF, F0 90 80 80, F4 8F BF BF, and the surrogate neighbours ED 9F BF (
- utf8_decodere - NIHIL ptr, NIHIL *ptr, *ptr == finis, *ptr > finis (inverted range): -1 and *ptr unchanged
- utf8_codere - Invalid runa (-1, S32_MIN, 0xD800, 0xDFFF, 0x110000, S32_MAX): returns 0 and leaves a sentinel-filled buffer untouched. 
- utf8_longitudo_byte / utf8_est_continuatio - All 256 byte values against the header bit-pattern table (C0/C1 -> 2, F5..F7 -> 4, 80..BF and F8..FF -> 0)
- utf8_numerare_runas - Negative mensura (-1, S32_MIN), NIHIL datum with mensura > 0, embedded NUL (41 00 42 = 3)
- utf8_prior_runa - ptr < initium (currently returns initium, i.e. moves FORWARD), ptr == initium, run of continuations back to initium (80 
- utf8_proxima_runa - 4-byte lead at finis-1 (clamps to finis), ptr == finis, ptr > finis, NIHIL

Sondae: build/sonda/utf8_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/utf8.c:253-259 utf8_proxima_runa still returns `ptr +
  longitudo` (clamped to finis) with no continuation-byte check;
  utf8_prior_runa (lines 278-285) still steps back over up to 3
  continuation bytes with no check of the lead byte's length.
  utf8_numerare_runas not re-run.
suggest: keep
