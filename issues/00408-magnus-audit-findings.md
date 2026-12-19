<!-- issue 00408 | source: tabularium 01M5AJN5JSRPEHRATTMMNB661B | written 2026-12-15 -->
# magnus: one low finding, nine proposed tests (library audit of 2026-10-18)

slug: magnus-audit-findings
tabularium id: 01M5AJN5JSRPEHRATTMMNB661B
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, magnus, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
magnus is the big-integer library.

LOW (1):
- magnus_ex_chorda [parse from string]: the result is correctly
  inline (membra [limbs] NIHIL), but piscina_summa_usus [the pool's
  total use] grows by 11 bytes for "7" (8 bytes of limbs plus
  alignment), by 16 for S64_MIN, and by 8000 bytes over 1000 pars[es]
  (cut off in the original). (lib/magnus.c:469)

PROPOSED TESTS (9; cases that behave correctly but are not tested):
- magnus_residuum_parvum [remainder by a small number]: the whole
  function, currently NUDA [bare, untested] (lines 1084-1116 never
  run): -7 mod 3 = 2, -9 mod 3 = 0 (negative exact multiple), -1 mod
  (cut off in the original)
- magnus_divide: Knuth D6 add-back and the D3 qhat-overflow path with
  a NEGATIVE dividend and/or divisor (all four sign combinations, lv 2.
  (cut off in the original)
- magnus_ex_chorda: malformed bytes: embedded NUL ('12\0 3'), trailing
  NUL, trailing space, '--1', ':' and '/' (the ASCII neighbours of the
  (cut off in the original; of the digits)
- magnus_ex_chorda: leading zeros and canonical form: '-000' -> 0
  inline, '-' + 2999 zeros -> 0, '-00009223372036854775808' -> S64_MIN
  inlin[e] (cut off in the original)
- magnus_divide / magnus_nega / magnus_absolutum / magnus_multiplica:
  s64 boundary matrix: S64_MIN / -1 (= 2^63, leaves the fast path's
  range), nega/abs(S64_MIN), S64_MIN * -1, S64_MAX + 1, (cut off in
  the original)
- magnus_divide: quotiens [quotient] and residuum [remainder] pointing
  at the SAME Magnus (F300 / -1000003 -> 133235; -17/5 -> 3)
- magnus_apex_alternarum [peak of alternations]: testatus(big, 0)
  chooses the alternae path but reports apex 0; a small-path gcd after
  a big one resets the counter to 0
- magnus_potentia [power]: basis [base] 0, 1, -1 with exponent 2^32-1
  and 2^32-2 (must return quickly: 0, 1, -1/+1 by parity); 10^k round
  trip up to k = 1 (cut off in the original)
- magnus_signum / compara / aequalis / adde: a zero-initialised Magnus
  (memset 0 / static storage) acting as a valid 0

Probes [sondae]: build/sonda/magnus_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: magnus: 1 humilia, 9 probationes propositae (audit 2026-10-18)

corpus: HUMILIA (1):
- magnus_ex_chorda: The result is correctly inline (membra NIHIL), but piscina_summa_usus grows by 11 bytes for "7" (8 bytes of limbs plus alignment), by 16 for S64_MIN, and by 8000 bytes over 1000 pars (lib/magnus.c:469)

PROBATIONES PROPOSITAE (9; casus recte se gerentes sed non probati):
- magnus_residuum_parvum - Whole function, currently NUDA (lines 1084-1116 never run): -7 mod 3 = 2, -9 mod 3 = 0 (negative exact multiple), -1 mod
- magnus_divide - Knuth D6 add-back and the D3 qhat-overflow path with NEGATIVE dividend and/or divisor (all four sign combinations, lv 2.
- magnus_ex_chorda - Malformed bytes: embedded NUL ('12\0 3'), trailing NUL, trailing space, '--1', ':' and '/' (the ASCII neighbours of the 
- magnus_ex_chorda - Leading zeros and canonical form: '-000' -> 0 inline, '-' + 2999 zeros -> 0, '-00009223372036854775808' -> S64_MIN inlin
- magnus_divide / magnus_nega / magnus_absolutum / magnus_multiplica - s64 boundary matrix: S64_MIN / -1 (= 2^63, leaves the fast path's range), nega/abs(S64_MIN), S64_MIN * -1, S64_MAX + 1, 
- magnus_divide - quotiens and residuum pointing at the SAME Magnus (F300 / -1000003 -> 133235; -17/5 -> 3)
- magnus_apex_alternarum - testatus(big, 0) chooses the alternae path but reports apex 0; a small-path gcd after a big one resets the counter to 0
- magnus_potentia - basis 0, 1, -1 with exponent 2^32-1 and 2^32-2 (must return quickly: 0, 1, -1/+1 by parity); 10^k round trip up to k = 1
- magnus_signum / compara / aequalis / adde - zero-initialised Magnus (memset 0 / static storage) acting as a valid 0

Sondae: build/sonda/magnus_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: partly done
evidence: tests: probationes/probatio_magnus.c has no
  magnus_residuum_parvum case (grep), so the proposed tests still
  stand. The LOW item cannot be told without running: commit e8dcabb68
  (2026-10-29, "Magnus XVI octetorum", Magnus made 16 bytes) changed
  lib/magnus.c, and the pool-growth figures may differ now. Not run.
suggest: keep (re-measure the LOW item before acting on it)
