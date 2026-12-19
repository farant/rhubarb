<!-- issue 00385 | source: tabularium 01M5AJCZR9DMCEA7553PF1QZFY | written 2026-12-15 -->
# chorda: five medium and one low finding, ten proposed tests (audit 2026-10-18)

slug: chorda-medium-findings-proposed-tests
tabularium id: 01M5AJCZR9DMCEA7553PF1QZFY
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, chorda, media
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
chorda is the string library. (Body written in English in the store;
text cut off mid-sentence in the ticket is marked [cut off].)

MEDIUM (5):
- chorda_fissio [split by a byte]: Reproduced: numerus = 1.
  `s.datum[i] == delim` compares an i8 (unsigned char, promoted to 255)
  with a `character` (signed on arm64 macOS, so -1). A delimiter byte
  >= 0x80 can never matc [cut off] (lib/chorda.c:263)
- chorda_ut_i32 [string to i32]: Reproduced: VERUM v=1, VERUM
  v=4294967295, VERUM v=0. The '-' guard checks only s.datum[0], but
  leading whitespace is tolerated (the header borrows ut_s32's 'ut
  strtol'). strtoul then a [cut off] (lib/chorda.c:1084)
- chorda_ex_bytes_legibilis [human-readable byte size]: Reproduced:
  "1.1 GB" and "2.1 GB". The divisors are the Roman macro M = 1000, so
  the code uses decimal units, while the header's examples (1024 -> 1.0
  KB, 1048576 -> 1.0 MB, [cut off] (lib/chorda.c:2189)
- chorda_invenire / chorda_continet / chorda_incipit /
  chorda_terminatur / chorda_invenire_index [find / contains / starts
  with / ends with / index of]: Reproduced. With {0,NIHIL}: invenire ->
  {0,NIHIL}, index -1, continet/incipit/terminatur 0. With {0,ptr}
  [cut off] (lib/chorda.c:490)
- chorda_serpens / chorda_pascalis / chorda_camelus / chorda_kebab /
  chorda_pascalis_serpens [snake/Pascal/camel/kebab case]: Reproduced:
  "caf_au_lait", "CafAuLait", "caf-au-lait". _extrahere_verba
  (lib/chorda.c:1143) states 'non-alph [cut off] (lib/chorda.c:1200)

LOW (1):
- chorda_invenire_ultimum / chorda_invenire_ultimum_index [find last]:
  Reproduced: invenire_ultimum returns fenum totum (offset 0, len 3)
  but invenire_ultimum_index returns 3. invenire and invenire_index do
  agree ( [cut off] (lib/chorda.c:566)

PROPOSED TESTS (10; cases that behave correctly but are not tested):
- chorda_fissio_chorda - overlapping delim ("aaa" by "aa" ->
  ["","a"]), delim == s (-> ["",""]), more than 16 and more than 32
  fields (growth pat [cut off]
- chorda_praecidere / _sinistram / _dextram / chorda_praecidi_laterale
  [trim] - all-whitespace and length-1 whitespace inputs; the trimmed
  byte set (space \t \n \r \v \f trimmed; NUL, 0xA0, C2 A0 kept [cut
  off]
- chorda_ut_s32 / chorda_ut_s64 - lone sign, whitespace-only, "- 1",
  "+-1", "0x10", "007", trailing space or newline, S32/S64 extremes,
  leading zeros befo [cut off]
- chorda_ex_f64_exacta / chorda_ut_f64 - round trip of NaN, +/-Inf,
  -0.0 (sign kept), DBL_TRUE_MIN, DBL_MAX; ut_f64 policy pins for
  "1e999", "1e-400", "nan", "0x [cut off]
- chorda_friare [hash] - FNV-1a-32 oracle values ("" = 2166136261,
  "hello" = 1335831723, {41 C3 89 00 FF 7A} = 569153521); {0,NIHIL} and
  {0,ptr}
- chorda_comparare / chorda_aequalis /
  chorda_aequalis_case_insensitivus - unsigned byte order (0x80 >
  0x7F), prefix order ("ab" < "abc"), empty-vs-empty in both forms,
  embedded NUL, high bytes
- chorda_ut_cstr [to C string] - embedded NUL ("a\0b" -> strlen 1,
  silent truncation), {0,NIHIL} -> NIHIL against {0,ptr} -> ""
- chorda_substituere [replace] - overlapping antiquum (aaa, aa -> b =
  "ba"), novum contains antiquum (aXa, a -> aa = "aaXaa", no rescan),
  deletion to emp [cut off]
- chorda_pascalis / camelus / serpens / kebab / pascalis_serpens -
  acronyms (HTTPServer, XMLHttpRequest), digit transitions
  (utf8Decode, v2Api), repeated or leading separators, all-separa [cut
  off]
- ctype callers (chorda_praecidere*, chorda_aequalis_case_insensitivus,
  _extrahere_verba) - bytes 0x80..0xFF passed as a negative `character`
  to isspace/isalpha/tolower

Probes: build/sonda/chorda_*.c (./tools/sonda.sh VIA). Report:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: chorda: 5 media, 1 humilia, 10 probationes propositae (audit 2026-10-18)

corpus: MEDIA (5):
- chorda_fissio: Reproduced: numerus = 1. `s.datum[i] == delim` compares an i8 (unsigned char, promoted to 255) with a `character` (signed on arm64 macOS, so -1). A delimiter byte >= 0x80 can never matc (lib/chorda.c:263)
- chorda_ut_i32: Reproduced: VERUM v=1, VERUM v=4294967295, VERUM v=0. The '-' guard checks only s.datum[0], but leading whitespace is tolerated (the header borrows ut_s32's 'ut strtol'). strtoul then a (lib/chorda.c:1084)
- chorda_ex_bytes_legibilis: Reproduced: "1.1 GB" and "2.1 GB". The divisors are the Roman macro M = 1000, so the code uses decimal units, while the header's examples (1024 -> 1.0 KB, 1048576 -> 1.0 MB, (lib/chorda.c:2189)
- chorda_invenire / chorda_continet / chorda_incipit / chorda_terminatur / chorda_invenire_index: Reproduced. With {0,NIHIL}: invenire -> {0,NIHIL}, index -1, continet/incipit/terminatur 0. With {0,ptr} (lib/chorda.c:490)
- chorda_serpens / chorda_pascalis / chorda_camelus / chorda_kebab / chorda_pascalis_serpens: Reproduced: "caf_au_lait", "CafAuLait", "caf-au-lait". _extrahere_verba (lib/chorda.c:1143) states 'non-alph (lib/chorda.c:1200)

HUMILIA (1):
- chorda_invenire_ultimum / chorda_invenire_ultimum_index: Reproduced: invenire_ultimum returns fenum totum (offset 0, len 3) but invenire_ultimum_index returns 3. invenire and invenire_index do agree ( (lib/chorda.c:566)

PROBATIONES PROPOSITAE (10; casus recte se gerentes sed non probati):
- chorda_fissio_chorda - overlapping delim ("aaa" by "aa" -> ["","a"]), delim == s (-> ["",""]), more than 16 and more than 32 fields (growth pat
- chorda_praecidere / _sinistram / _dextram / chorda_praecidi_laterale - all-whitespace and length-1 whitespace inputs; the trimmed byte set (space \t \n \r \v \f trimmed; NUL, 0xA0, C2 A0 kept
- chorda_ut_s32 / chorda_ut_s64 - lone sign, whitespace-only, "- 1", "+-1", "0x10", "007", trailing space or newline, S32/S64 extremes, leading zeros befo
- chorda_ex_f64_exacta / chorda_ut_f64 - round trip of NaN, +/-Inf, -0.0 (sign kept), DBL_TRUE_MIN, DBL_MAX; ut_f64 policy pins for "1e999", "1e-400", "nan", "0x
- chorda_friare - FNV-1a-32 oracle values ("" = 2166136261, "hello" = 1335831723, {41 C3 89 00 FF 7A} = 569153521); {0,NIHIL} and {0,ptr} 
- chorda_comparare / chorda_aequalis / chorda_aequalis_case_insensitivus - unsigned byte order (0x80 > 0x7F), prefix order ("ab" < "abc"), empty-vs-empty in both forms, embedded NUL, high bytes
- chorda_ut_cstr - embedded NUL ("a\0b" -> strlen 1, silent truncation), {0,NIHIL} -> NIHIL against {0,ptr} -> ""
- chorda_substituere - overlapping antiquum (aaa, aa -> b = "ba"), novum contains antiquum (aXa, a -> aa = "aaXaa", no rescan), deletion to emp
- chorda_pascalis / camelus / serpens / kebab / pascalis_serpens - acronyms (HTTPServer, XMLHttpRequest), digit transitions (utf8Decode, v2Api), repeated or leading separators, all-separa
- ctype callers (chorda_praecidere*, chorda_aequalis_case_insensitivus, _extrahere_verba) - bytes 0x80..0xFF passed as a negative `character` to isspace/isalpha/tolower

Sondae: build/sonda/chorda_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: rhubarb dd41b2c2e, read only, nothing re-run. Changes since
  the audit (3f011d2a0, 01029a69f: ERANGE check in ut_s32/ut_i32) do
  not touch these items. chorda_fissio still compares s.datum[i] ==
  delim (lib/chorda.c:264); chorda_ut_i32 (lib/chorda.c:1075) still
  guards '-' only at s.datum[0] before strtoul; chorda_ex_bytes_
  legibilis (lib/chorda.c:2171) still divides by M (1000), M * M.
  The invenire/empty-chorda, case-conversion and invenire_ultimum
  items and the ten proposed tests were not checked.
suggest: keep; update line numbers
