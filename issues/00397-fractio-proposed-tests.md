<!-- issue 00397 | source: tabularium 01M5AJH1W7NBEH1BAN09R7VW21 | written 2026-12-15 -->
# fractio: nine proposed tests (library audit of 2026-10-18)

slug: fractio-proposed-tests
tabularium id: 01M5AJH1W7NBEH1BAN09R7VW21
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, fractio, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
fractio is the exact-fraction (rational number) library.

PROPOSED TESTS (9; cases that behave correctly but are not tested):
- fractio_compara / fractio_potentia / fractio_pavimentum /
  fractio_tectum / fractio_rotunda [compare / power / floor / ceiling /
  round] on a zero-filled Fractio (0/0): a memset-0 Fractio:
  compara(0/0, x) for x in {0, 1/2, -3} in both orders;
  aequalis(0/0, 0); potentia(0/0, 0); pavimentum/t[ectum] (cut off in
  the original)
- fractio_transcribe [copy into another pool]: a big value (for
  example 3^80/2^70) copied into a second piscina [memory pool], the
  source pool destroyed, then the copy printed and compared
- fractio_ex_chorda [parse from string]: the no-slash failure path:
  "-", "+1", " 1", "12a", "0x10", "1.5", "--1"; and exitus [the output]
  left untouched (pre-set sentinel 4242) in eac[h] (cut off in the
  original)
- fractio_ex_chorda: a chorda [string] that is not NUL-terminated:
  "1/23" with mensura [length] 3 gives 1/2, "12" with mensura 1 gives 1,
  in an exact-size heap buffer; embedde[d] (cut off in the original)
- fractio_ex_s64_s64 / fractio_nega / fractio_inversa: the S64_MIN
  boundary with a real piscina: MIN/-1 = 2^63, 1/MIN = -1/2^63,
  MIN/MIN = 1, 2/MIN = -1/2^62, nega(nega(MIN)) aequ[alis] (cut off in
  the original)
- fractio_adde / fractio_subtrahe [add / subtract]: fast-path overflow
  edges: MAX+1, MIN-1, MIN-MAX, MAX-MIN, MIN+MIN, 1/MAX+1/(MAX-1);
  cancellation to zero (1/MAX-1/MAX, b... (cut off in the original)
- fractio_potentia: (+-1)^S32_MIN, (-1)^S32_MAX, 0^S32_MIN give FALSUM
  with exitus untouched, (-2/3)^-3 = -27/8 (denominator positive),
  S64_MI[N] (cut off in the original)
- fractio_tectum / fractio_rotunda: tectum(-1/2), tectum(-1/3),
  rotunda(-1/2), rotunda(+-49/100), rotunda(+-51/100), huge halves
  (2^k+1)/2 for k=64,100 both (cut off in the original)
- fractio.h (documentation): state the piscina precondition: 'piscina
  numquam NIHIL' ['the pool is never NIHIL'] (or list which functions
  tolerate NIHIL for fast-path values)

Probes [sondae]: build/sonda/fractio_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: fractio: 9 probationes propositae (audit 2026-10-18)

corpus: PROBATIONES PROPOSITAE (9; casus recte se gerentes sed non probati):
- fractio_compara / fractio_potentia / fractio_pavimentum / fractio_tectum / fractio_rotunda on a zero-filled Fractio (0/0) - memset-0 Fractio: compara(0/0, x) for x in {0, 1/2, -3} in both orders; aequalis(0/0, 0); potentia(0/0, 0); pavimentum/t
- fractio_transcribe - big value (e.g. 3^80/2^70) copied into a second piscina, source piscina destroyed, then the copy is printed and compared
- fractio_ex_chorda - no-slash failure path: "-", "+1", " 1", "12a", "0x10", "1.5", "--1"; and exitus untouched (pre-set sentinel 4242) in eac
- fractio_ex_chorda - chorda not NUL-terminated: "1/23" with mensura 3 -> 1/2, "12" with mensura 1 -> 1, in an exact-size heap buffer; embedde
- fractio_ex_s64_s64 / fractio_nega / fractio_inversa - S64_MIN boundary with a real piscina: MIN/-1 = 2^63, 1/MIN = -1/2^63, MIN/MIN = 1, 2/MIN = -1/2^62, nega(nega(MIN)) aequ
- fractio_adde / fractio_subtrahe - fast-path overflow edges: MAX+1, MIN-1, MIN-MAX, MAX-MIN, MIN+MIN, 1/MAX+1/(MAX-1); cancellation to zero (1/MAX-1/MAX, b
- fractio_potentia - (+-1)^S32_MIN, (-1)^S32_MAX, 0^S32_MIN -> FALSUM with exitus untouched, (-2/3)^-3 = -27/8 (denominator positive), S64_MI
- fractio_tectum / fractio_rotunda - tectum(-1/2), tectum(-1/3), rotunda(-1/2), rotunda(+-49/100), rotunda(+-51/100), huge halves (2^k+1)/2 for k=64,100 both
- fractio.h (documentation) - state the piscina precondition: 'piscina numquam NIHIL' (or list which functions tolerate NIHIL for fast-path values)

Sondae: build/sonda/fractio_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: no commit to lib/fractio.c or probationes/probatio_fractio.c
  since 2026-10-19, so none of the nine tests has been added;
  include/fractio.h has no "numquam NIHIL" precondition (grep). Not run.
suggest: keep
