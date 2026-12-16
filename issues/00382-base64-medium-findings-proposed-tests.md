<!-- issue 00382 | source: tabularium 01M5AJCSKPFVB17BNQ0KV3H29D | written 2026-12-15 -->
# base64: four medium and one low finding, eight proposed tests (audit 2026-10-18)

slug: base64-medium-findings-proposed-tests
tabularium id: 01M5AJCSKPFVB17BNQ0KV3H29D
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, base64, media
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
(The body was written in English in the store; ticket text cut off
mid-sentence is marked [cut off].)

MEDIUM (4):
- base64_longitudo_codificata [encoded length]: 0, 0, 0, 4,
  1431655760, 1431655764, 0, 0 (re-run matches). Python gives the true
  values 4294967296.. and confirms that n=3221225469 -> 4294967292 is
  still correct. Some in [cut off] (lib/base64.c:47 ((n + II) / III) *
  IV in unsigned i32)
- base64_decodificare [decode]: Re-run reproduces it: ACC 66000066,
  660000666f6f, 666f00666f6f, 000000000000. A padded group in the
  middle still emits 3 bytes, and the total length check at lines
  237-248 only tr [cut off] (lib/base64.c:207 and :219 ('=' is skipped
  in any group, with no check that it is the final group); emission at
  :237-248)
- base64_decodificare: ACC 6600, 0000, 4140. I re-ran the 1024-case
  sweep and diffed it against Python myself: exactly 1 disagreement
  (pos 2, byte 61 '=' -> ACC:4140). That matches the prober's claim
  (lib/base64.c:207 (c == '=' does not force d == '='); lib/base64.c:70
  counts datum[len-2]=='=' as padding even when datum[len-1] != '=')
- base64_longitudo_decodificata [decoded length]: 0xFFFFFFFF,
  0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFE (re-run matches).
  base64_decodificare itself is safe, because the mensura % IV check at
  line 171 runs before it uses this (lib/base64.c:76 ((longitudo / IV)
  * III - padding wraps when mensura < 4))

LOW (1):
- base64_decodificare: datum NIHIL, mensura 0, which is the same as
  'error' (re-run matches). The encoder also returns {NIHIL,0} for "",
  so dec(enc("")) reports an error (lib/base64.c:165
  (codificata.mensura <= 0 returns the error result))

PROPOSED TESTS (8; cases that behave correctly but are not tested):
- base64_decodificare - Rejection branches: non-alphabet bytes (NUL,
  0x80, 0xFF, '-', '_', ' ', '\n', '\r') at each of positions 0..3 of a
  4-cha [cut off]
- base64_decodificare - Length not a multiple of 4 and unpadded input:
  "A", "Zg", "Zm8", "Zm9vY", "Zm9vYm", "Zm9vYmE"
- base64_decodificare - Over-padding and padding in positions 0 and 1:
  "====", "=AAA", "A=AA", "Z===", "Zm9v====", "AAAAA=AA"
- base64_decodificare - Non-canonical trailing bits: "Zh==" -> 66 and
  "Zm9=" -> 66 6f
- base64_decodificare - Sub-range chorda that is not NUL-terminated:
  mensura 4 out of a longer buffer "Zm9vXXXX", and exact-size input
  buffers
- base64_longitudo_decodificata - Empty chorda, NIHIL datum with
  mensura 8, and padded or unpadded 4-multiples, cross-checked against
  base64_decodificare( [cut off]
- base64_codificare - All 256 byte values in one block, and every
  length class n mod 3 over high bytes (0x80..0xFF) and NUL, compared
  to known [cut off]
- base64_longitudo_codificata - n=5 and the boundary pair 0xBFFFFFFD
  (-> 0xFFFFFFFC) / 0xBFFFFFFE (-> refusal)

Probes: build/sonda/base64_*.c (./tools/sonda.sh VIA). Report:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: base64: 4 media, 1 humilia, 8 probationes propositae (audit 2026-10-18)

corpus: MEDIA (4):
- base64_longitudo_codificata: 0, 0, 0, 4, 1431655760, 1431655764, 0, 0 (re-run matches). Python gives the true values 4294967296.. and confirms that n=3221225469 -> 4294967292 is still correct. Some in (lib/base64.c:47 ((n + II) / III) * IV in unsigned i32)
- base64_decodificare: Re-run reproduces it: ACC 66000066, 660000666f6f, 666f00666f6f, 000000000000. A padded group in the middle still emits 3 bytes, and the total length check at lines 237-248 only tr (lib/base64.c:207 and :219 ('=' is skipped in any group, with no check that it is the final group); emission at :237-248)
- base64_decodificare: ACC 6600, 0000, 4140. I re-ran the 1024-case sweep and diffed it against Python myself: exactly 1 disagreement (pos 2, byte 61 '=' -> ACC:4140). That matches the prober's claim (lib/base64.c:207 (c == '=' does not force d == '='); lib/base64.c:70 counts datum[len-2]=='=' as padding even when datum[len-1] != '=')
- base64_longitudo_decodificata: 0xFFFFFFFF, 0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFE (re-run matches). base64_decodificare itself is safe, because the mensura % IV check at line 171 runs before it uses this  (lib/base64.c:76 ((longitudo / IV) * III - padding wraps when mensura < 4))

HUMILIA (1):
- base64_decodificare: datum NIHIL, mensura 0, which is the same as 'error' (re-run matches). The encoder also returns {NIHIL,0} for "", so dec(enc("")) reports an error (lib/base64.c:165 (codificata.mensura <= 0 returns the error result))

PROBATIONES PROPOSITAE (8; casus recte se gerentes sed non probati):
- base64_decodificare - Rejection branches: non-alphabet bytes (NUL, 0x80, 0xFF, '-', '_', ' ', '\n', '\r') at each of positions 0..3 of a 4-cha
- base64_decodificare - Length not a multiple of 4 and unpadded input: "A", "Zg", "Zm8", "Zm9vY", "Zm9vYm", "Zm9vYmE"
- base64_decodificare - Over-padding and padding in positions 0 and 1: "====", "=AAA", "A=AA", "Z===", "Zm9v====", "AAAAA=AA"
- base64_decodificare - Non-canonical trailing bits: "Zh==" -> 66 and "Zm9=" -> 66 6f
- base64_decodificare - Sub-range chorda that is not NUL-terminated: mensura 4 out of a longer buffer "Zm9vXXXX", and exact-size input buffers
- base64_longitudo_decodificata - Empty chorda, NIHIL datum with mensura 8, and padded or unpadded 4-multiples, cross-checked against base64_decodificare(
- base64_codificare - All 256 byte values in one block, and every length class n mod 3 over high bytes (0x80..0xFF) and NUL, compared to known
- base64_longitudo_codificata - n=5 and the boundary pair 0xBFFFFFFD (-> 0xFFFFFFFC) / 0xBFFFFFFE (-> refusal)

Sondae: build/sonda/base64_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: rhubarb dd41b2c2e. lib/base64.c changed since the audit
  only to add base64url (a72825f99, ea60a1f8b). Still as described:
  base64_longitudo_codificata still returns ((n + II) / III) * IV in
  i32 (lib/base64.c:48); the decoded-length padding count still looks
  at datum[len-2] independently of datum[len-1] (~lines 67-74);
  base64_decodificare still skips '=' in c (and d) of any group with
  no check that it is the final group or that d is '=' too (~lines
  212-224); an empty input still returns {NIHIL,0}, the error result
  (~lines 165-170). No probatio_*.c contains the proposed test inputs
  ('Zh==', '====' not found). Not re-run.
suggest: keep
