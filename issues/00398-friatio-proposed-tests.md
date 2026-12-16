<!-- issue 00398 | source: tabularium 01M5AJH5MWDNXJ047KSS695JQ6 | written 2026-12-15 -->
# friatio: eight proposed tests (library audit of 2026-10-18)

slug: friatio-proposed-tests
tabularium id: 01M5AJH5MWDNXJ047KSS695JQ6
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, friatio, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
friatio is the hashing library (SHA-1, SHA-256, CRC-32, FNV-1a, djb2).

PROPOSED TESTS (8; cases that behave correctly but are not tested):
- sha1_addere / sha256_addere [feed more data]: incremental against
  one-shot with chunk sizes of 128 or more, after an unaligned prefix
  (for example 1+130, 63+200, 64+64+64)
- sha1_addere / sha256_addere: carry in the 64-bit bit count: 2^29+3
  bytes in unaligned chunks, plus one call with mensura [length] =
  2^29+5 (the mensura>>29 path)
- sha1_friare / sha256_friare [one-shot hash]: padding boundaries,
  lengths 55, 56, 57, 63, 64, 65, 119, 120, 127, 128, with high-bit
  data, compared with embedded hashl[ib values] (cut off in the
  original)
- crc32_addere: zlib-style chaining: passing a finalized CRC back into
  addere, and addere(0, ...) compared with zlib.crc32(0, ...)
- sha256_finire / sha1_finire [finish]: calling finire twice on the
  same context
- friatio_fnv1a_literis / friatio_djb2_literis: high-bit bytes (0xC3
  0xA9, runs of 0xFF) and embedded NUL; equality with the chorda
  [string] variants and the oracle values
- friatio_fnv1a / friatio_djb2 / crc32_calculare(_chorda): {0, NIHIL}
  empty input
- sha1_finire / sha256_finire: guard bytes around the digest buffer,
  and the digest aliasing the input buffer

Probes [sondae]: build/sonda/friatio_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: friatio: 8 probationes propositae (audit 2026-10-18)

corpus: PROBATIONES PROPOSITAE (8; casus recte se gerentes sed non probati):
- sha1_addere / sha256_addere - incremental vs one-shot with chunk sizes of 128 or more, after an unaligned prefix (for example 1+130, 63+200, 64+64+64)
- sha1_addere / sha256_addere - 64-bit bit-count carry: 2^29+3 bytes in unaligned chunks, plus one call with mensura = 2^29+5 (the mensura>>29 path)
- sha1_friare / sha256_friare - padding boundaries, lengths 55, 56, 57, 63, 64, 65, 119, 120, 127, 128, with high-bit data, compared with embedded hashl
- crc32_addere - zlib-style chaining: passing a finalized CRC back into addere, and addere(0, ...) compared with zlib.crc32(0, ...)
- sha256_finire / sha1_finire - calling finire twice on the same context
- friatio_fnv1a_literis / friatio_djb2_literis - high-bit bytes (0xC3 0xA9, 0xFF runs) and embedded NUL, equality with the chorda variants and the oracle values
- friatio_fnv1a / friatio_djb2 / crc32_calculare(_chorda) - {0, NIHIL} empty input
- sha1_finire / sha256_finire - guard bytes around the digest buffer, and the digest aliasing the input buffer

Sondae: build/sonda/friatio_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: probationes/probatio_friatio.c changed once since (5a0f3e61e,
  2026-10-21, adding MD5 and AWS SigV4); a grep found no padding-length
  sweep, double-finire or 2^29 carry case. Not checked case by case.
  Not run.
suggest: keep
