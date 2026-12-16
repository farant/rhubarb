<!-- issue 00404 | source: tabularium 01M5AJKAQEGT8AX12BYRQKPG3P | written 2026-12-15 -->
# internamentum: two medium findings, seven proposed tests (library audit of 2026-10-18)

slug: internamentum-audit-findings
tabularium id: 01M5AJKAQEGT8AX12BYRQKPG3P
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, internamentum, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
internamentum is the string-interning library.

MEDIUM (2):
- chorda_est_internata [is the string interned]: reproduced. UBSan
  reports a null load at lib/friatio.c:24, then ASan SEGV at 0x0 in
  friatio_fnv1a <- tabula_dispersa_continet:429 <-
  chorda_est_internata:172. tabula_dispersa_inv... (cut off in the
  original). (lib/internamentum.c:172: no '!s.datum' guard, unlike
  :84; root at lib/tabula_dispersa.c:404)
- chorda_internare / chorda_internare_ex_literis [intern a string]:
  reproduced. Each refusal costs usus_delta=16 and alloc_delta=1; 10000
  refusals cost 160000 bytes. {datum NIHIL, mensura 0} costs 0 because
  of the :84 gu[ard] (cut off in the original). (lib/internamentum.c:97
  and :139: allocation before the emptiness check at :108 / :146; the
  entry guards at :84 and :127 lack 's.mensura == ZEPHYRUM' [zero] /
  'cstr[0] == 0')

PROPOSED TESTS (7; cases that behave correctly but are not tested):
- chorda_internare: pointer stability and identity across table growth
  (for example 20000 distinct keys from the 128-slot start, then
  re-intern all (cut off in the original)
- chorda_internare: true FNV-1a 32-bit hash collisions (Python-oracle
  pairs such as c693596/c1170850)
- chorda_internare: embedded NUL and prefix keys ('a', 'a\0', 'a\0b',
  '\0', '\0\0'), and the length-1 key 0x00
- chorda_internare_ex_literis: equivalence with chorda_internare in
  both call orders, including high bytes 0x80/0xFF/0xC0 0x80 and case
  differences
- chorda_internare: caller buffer clobbered after interning, and
  aliasing (interning *canonica itself, or a sub-slice of a canonical
  copy)
- internamentum_globale [the global intern table]: repeated calls
  return the same object; intern then vacare [empty] then re-intern
  gives a new pointer
- internamentum_vacare: vacare twice on an empty intern table;
  numerus/est_internata after vacare; two intern tables sharing one
  piscina [memory pool] stay independent

Probes [sondae]: build/sonda/internamentum_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: internamentum: 2 media, 7 probationes propositae (audit 2026-10-18)

corpus: MEDIA (2):
- chorda_est_internata: Reproduced. UBSan reports a null load at lib/friatio.c:24, then ASan SEGV at 0x0 in friatio_fnv1a <- tabula_dispersa_continet:429 <- chorda_est_internata:172. tabula_dispersa_inv (lib/internamentum.c:172 (no '!s.datum' guard, unlike :84); root at lib/tabula_dispersa.c:404)
- chorda_internare / chorda_internare_ex_literis: Reproduced. Each refusal costs usus_delta=16 and alloc_delta=1; 10000 refusals cost 160000 bytes. {datum NIHIL, mensura 0} costs 0 because of the :84 gu (lib/internamentum.c:97 and :139 (allocation before the emptiness check at :108 / :146); entry guards :84 and :127 lack 's.mensura == ZEPHYRUM' / 'cstr[0] == 0')

PROBATIONES PROPOSITAE (7; casus recte se gerentes sed non probati):
- chorda_internare - pointer stability and identity across table growth (e.g. 20000 distinct keys from the 128-slot start, then re-intern all
- chorda_internare - true FNV-1a 32-bit hash collisions (Python-oracle pairs such as c693596/c1170850)
- chorda_internare - embedded NUL and prefix keys ('a', 'a\0', 'a\0b', '\0', '\0\0'), and length-1 key 0x00
- chorda_internare_ex_literis - equivalence with chorda_internare in both call orders, including high bytes 0x80/0xFF/0xC0 0x80 and case differences
- chorda_internare - caller buffer clobbered after interning, and aliasing (interning *canonica itself, or a sub-slice of a canonical copy)
- internamentum_globale - repeated calls return the same object; intern then vacare then re-intern gives a new pointer
- internamentum_vacare - vacare twice on an empty intern; numerus/est_internata after vacare; two interns sharing one piscina stay independent

Sondae: build/sonda/internamentum_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: no commit to lib/internamentum.c or its test since
  2026-10-19. chorda_est_internata (:165-175) still passes s straight
  to tabula_dispersa_continet with no s.datum guard; the entry guard at
  :84 is still `si (!intern || !s.datum)` with no mensura == ZEPHYRUM
  check, and the allocation at :97 precedes the emptiness check. Not
  run.
suggest: keep
