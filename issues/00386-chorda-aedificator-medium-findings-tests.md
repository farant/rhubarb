<!-- issue 00386 | source: tabularium 01M5AJECXYGF53P3EKDTGN463A | written 2026-12-15 -->
# chorda_aedificator: five medium and four low findings, seven proposed tests (audit 2026-10-18)

slug: chorda-aedificator-medium-findings-tests
tabularium id: 01M5AJECXYGF53P3EKDTGN463A
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, chorda_aedificator, media
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
chorda_aedificator is the string builder. (Body written in English in
the store; text cut off in the ticket is marked [cut off].)

MEDIUM (5):
- chorda_aedificator_appendere_f64 [append a double]: r=FALSUM and
  nothing appended (reproduced). 1e130 @0 (131 chars) succeeds and
  -1e130 (132) fails, so the cut-off depends on the sign
  (lib/chorda_aedificator.c:139 (cstr[CXXXII]), :152 (mensura >=
  capacitas -> ZEPHYRUM), :376 (buffer[CXXXII]), :385)
- chorda_aedificator_appendere_evasus_json [append JSON-escaped]:
  r=VERUM with 1 byte appended (601 bytes for the second length),
  reproduced: necessaria_i32=2 / 602 (lib/chorda_aedificator.c:466
  (necessaria = s.mensura * VI), :177 (loop bound truncates silently))
- chorda_aedificator_appendere_chorda: r=FALSUM (reproduced)
  (lib/chorda_aedificator.c:328)
- chorda_aedificator_push_indentationem [push indentation]: gradus
  1000, then 0: the 5 excess pushes are silently dropped and push/pop
  balance is lost (reproduced) (lib/chorda_aedificator.c:570)
- chorda_aedificator_appendere_indentationem: VERUM with 0 (resp. 2)
  spaces (reproduced) (lib/chorda_aedificator.c:548)

LOW (4):
- chorda_aedificator_creare / all appendere_* (allocation failure):
  'ALLOCATIO PISCINAE FRACTA ... (indigentia 280 / 4136)' [pool
  allocation failed ... (need 280 / 4136)], exit 1 (reproduced)
  (lib/chorda_aedificator.c:46-48 (_crescere), :257-263 (creare), :474,
  :509)
- chorda_aedificator_appendere_f64: "3,14" (reproduced)
  (lib/chorda_aedificator.c:146)
- chorda_aedificator_appendere_evasus_json: VERUM with raw bytes
  copied. Python json.loads rejects the outputs for lone_cont,
  overlong, all256 and all256x4. The surrogate case only round-trips
  because P [cut off] (lib/chorda_aedificator.c:231-234)
- The header EXEMPLUM [example] calls
  chorda_aedificator_appendere_integer, which does not exist
  (include/chorda_aedificator.h:25)

PROPOSED TESTS (7; cases that behave correctly but are not tested):
- chorda_aedificator_truncare - never covered by the suite:
  longitudo_nova > len, == len, len-1, 0; rollback via signum =
  longitudo() then write then tr [cut off]
- chorda_aedificator_appendere_evasus_json - input lengths 80-86 around
  the n*6 <= 500 stack-buffer / piscina-buffer switch, with
  control-dense and quote/backslash m [cut off]
- chorda_aedificator_appendere_chorda / appendere_evasus_json -
  aliasing: appending spectare(a) to a, with and without forcing
  growth; overlapping suffix (datum+2)
- chorda_aedificator_appendere_f64 - NaN, +Inf, -Inf (produce
  'nan'/'inf', which are not JSON numbers); rounding: 2.5@0 -> '2',
  0.125@2 -> '0.12', -0.5@0 -> [cut off]
- chorda_aedificator_creare - capacitas_initialis 0 -> NIHIL; piscina
  NIHIL -> NIHIL; capacity 1 with 1000 appends grows byte-exactly
- chorda_aedificator_reset - after pushes and content, reset sets
  gradus to 0, keeps capacity, reuses the same buffer, and later
  appends start at off [cut off]
- all appendere_* / spectare / finire / longitudo / indentatio_gradus /
  destruere - aedificator == NIHIL

Probes: build/sonda/chorda_aedificator_*.c (./tools/sonda.sh VIA).
Report: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: chorda_aedificator: 5 media, 4 humilia, 7 probationes propositae (audit 2026-10-18)

corpus: MEDIA (5):
- chorda_aedificator_appendere_f64: r=FALSUM and nothing appended (reproduced). 1e130 @0 (131 chars) succeeds and -1e130 (132) fails, so the cut-off depends on the sign (lib/chorda_aedificator.c:139 (cstr[CXXXII]), :152 (mensura >= capacitas -> ZEPHYRUM), :376 (buffer[CXXXII]), :385)
- chorda_aedificator_appendere_evasus_json: r=VERUM with 1 byte appended (601 bytes for the second length), reproduced: necessaria_i32=2 / 602 (lib/chorda_aedificator.c:466 (necessaria = s.mensura * VI), :177 (loop bound truncates silently))
- chorda_aedificator_appendere_chorda: r=FALSUM (reproduced) (lib/chorda_aedificator.c:328)
- chorda_aedificator_push_indentationem: gradus 1000, then 0: the 5 excess pushes are silently dropped and push/pop balance is lost (reproduced) (lib/chorda_aedificator.c:570)
- chorda_aedificator_appendere_indentationem: VERUM with 0 (resp. 2) spaces (reproduced) (lib/chorda_aedificator.c:548)

HUMILIA (4):
- chorda_aedificator_creare / all appendere_* (allocation failure): 'ALLOCATIO PISCINAE FRACTA ... (indigentia 280 / 4136)', exit 1 (reproduced) (lib/chorda_aedificator.c:46-48 (_crescere), :257-263 (creare), :474, :509)
- chorda_aedificator_appendere_f64: "3,14" (reproduced) (lib/chorda_aedificator.c:146)
- chorda_aedificator_appendere_evasus_json: VERUM with raw bytes copied. Python json.loads rejects the outputs for lone_cont, overlong, all256 and all256x4. The surrogate case only round-trips because P (lib/chorda_aedificator.c:231-234)
- The header EXEMPLUM calls chorda_aedificator_appendere_integer, which does not exist (include/chorda_aedificator.h:25)

PROBATIONES PROPOSITAE (7; casus recte se gerentes sed non probati):
- chorda_aedificator_truncare - never covered by the suite: longitudo_nova > len, == len, len-1, 0; rollback via signum = longitudo() then write then tr
- chorda_aedificator_appendere_evasus_json - input lengths 80-86 around the n*6 <= 500 stack-buffer / piscina-buffer switch, with control-dense and quote/backslash m
- chorda_aedificator_appendere_chorda / appendere_evasus_json - aliasing: appending spectare(a) to a, with and without forcing growth; overlapping suffix (datum+2)
- chorda_aedificator_appendere_f64 - NaN, +Inf, -Inf (produce 'nan'/'inf', which are not JSON numbers); rounding: 2.5@0 -> '2', 0.125@2 -> '0.12', -0.5@0 -> 
- chorda_aedificator_creare - capacitas_initialis 0 -> NIHIL; piscina NIHIL -> NIHIL; capacity 1 with 1000 appends grows byte-exactly
- chorda_aedificator_reset - after pushes and content, reset sets gradus to 0, keeps capacity, reuses the same buffer, and later appends start at off
- all appendere_* / spectare / finire / longitudo / indentatio_gradus / destruere - aedificator == NIHIL

Sondae: build/sonda/chorda_aedificator_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: rhubarb dd41b2c2e, read only, nothing re-run. Later changes
  (28189b94a in-place growth, e6d188544 appendere_character) shift
  lines but do not touch the cited behaviour: f64 still formats into
  cstr[CXXXII] / buffer[CXXXII] (lib/chorda_aedificator.c:146, 385);
  evasus_json still sizes necessaria = s.mensura * VI (line 508);
  push_indentationem still silently stops at M (1000) with no
  signal (lines 609-616), so push/pop balance is still lost;
  include/chorda_aedificator.h:25 EXEMPLUM still calls
  chorda_aedificator_appendere_integer. appendere_chorda r=FALSUM,
  appendere_indentationem, the locale (',') and raw-byte JSON items
  and the proposed tests were not checked.
suggest: keep; update line numbers
