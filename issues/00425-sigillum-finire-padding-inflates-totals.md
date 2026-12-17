<!-- issue 00425 | source: tabularium 01M5AJRA5GAEE255H43FD7DEV2 | written 2026-12-15 -->
# sigillum: one medium-severity finding and six proposed tests (library audit of 2026-10-18)

slug: sigillum-finire-padding-inflates-totals
tabularium id: 01M5AJRA5GAEE255H43FD7DEV2
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, sigillum, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Medium-severity findings (1):

- sigillum_finire [finish the SHA-256 digest]: reproduced: 'post
  finire: massa_mensura=64 totalis=56 hex=ba7816bf...' [after finire:
  block size 64, total 56]. The digest is correct because bitae [the
  bit count] is captured at line 152 before padding. But the padding
  goes through sigill[the text breaks off here in the original]
  (lib/sigillum.c:160,167: padding via sigillum_addere inflates
  totalis; lib/sigillum.c:175: massa_mensura++ up to 64)

Proposed tests [probationes propositae] (6; cases that behave
correctly but are not tested):

- sigillum_addere: split invariance: 1-byte drip, 63/64/65-byte
  chunks, a partial add followed by an exact block fill, a partial add
  follow[breaks off]
- sigillum_computare: a digest table against Python hashlib for
  lengths 0..130 (including 55/56/57/63/64/65/119/120/127/128) over
  bytes that inc[breaks off]
- sigillum_hmac: key lengths 63, 64, 65 and 131 x message lengths {0,
  55, 56, 64, 65}; clavis == datum [key and data the same buffer];
  NIHIL key or data w[breaks off]
- sigillum_aequale: every single-bit flip across all 32 octets, first
  and last byte differences, a == b the same pointer, and NIHIL for
  either o[breaks off]
- sigillum_hex: digests whose bytes have zero nibbles (0x00, 0x0f,
  0xf0, 0xff patterns), into a 66-byte buffer prefilled with a guard:
  a[breaks off]
- sigillum_computare: datum NIHIL with mensura 0, and finire on a fresh
  context with no adds (both must give e3b0c442...b855)

Probes [sondae]: build/sonda/sigillum_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: sigillum: 1 media, 6 probationes propositae (audit 2026-10-18)

corpus:
MEDIA (1):
- sigillum_finire: Reproduced: 'post finire: massa_mensura=64 totalis=56 hex=ba7816bf...'. The digest is correct because bitae is captured at line 152 before padding. But the padding goes through sigill (lib/sigillum.c:160,167 (padding via sigillum_addere inflates totalis); lib/sigillum.c:175 (massa_mensura++ to 64))

PROBATIONES PROPOSITAE (6; casus recte se gerentes sed non probati):
- sigillum_addere - split invariance: 1-byte drip, 63/64/65-byte chunks, a partial add followed by an exact block fill, a partial add follow
- sigillum_computare - digest table against Python hashlib for lengths 0..130 (including 55/56/57/63/64/65/119/120/127/128) over bytes that inc
- sigillum_hmac - key lengths 63, 64, 65 and 131 x message lengths {0, 55, 56, 64, 65}; clavis == datum (same buffer); NIHIL key or data w
- sigillum_aequale - every single-bit flip across all 32 octets, first and last byte differences, a == b same pointer, and NIHIL for either o
- sigillum_hex - digests whose bytes have zero nibbles (0x00, 0x0f, 0xf0, 0xff patterns), into a 66-byte buffer prefilled with a guard: a
- sigillum_computare - datum NIHIL with mensura 0, and finire on a fresh context with no adds (both must give e3b0c442...b855)

Sondae: build/sonda/sigillum_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: partly done
evidence: commit 0d92a23d3 (sigillum: ARMv8 SHA2 path, "farcimen in
  loco", padding in place) rewrote finishing: lib/sigillum.c _finire
  now writes the 0x80, zeros and length directly into massa and no
  longer goes through sigillum_addere, so totalis is no longer
  inflated. massa_mensura still ends at 64 after finire (the
  per-byte `massa_mensura++` loop). The same commit added a 'via
  portabilis = via ordinaria' test over lengths 0..M and chunks
  I/VII/LXIII/LXIV/LXV/CC, which covers part of the proposed split
  tests; the hashlib table, HMAC, aequale and hex tests were not
  checked.
suggest: rewrite (drop the totalis part; keep only whether the
  post-finire state matters, and the untested HMAC/aequale/hex cases)
