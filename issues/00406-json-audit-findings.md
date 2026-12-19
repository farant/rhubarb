<!-- issue 00406 | source: tabularium 01M5AJKEGB17NPA59SEECZXPAD | written 2026-12-15 -->
# json: four medium and two low findings, eleven proposed tests (library audit of 2026-10-18)

slug: json-audit-findings
tabularium id: 01M5AJKEGB17NPA59SEECZXPAD
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, json, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
MEDIUM (4):
- json_via [look up by path]: returns "zero" (element 0). A re-run
  reproduces it exactly. Traced at lib/json.c:2451: the guard index >
  (numerus - digit)/X [X = 10] is computed in unsigned i32, so when
  digit > numerus, numerus - dig[it] (wraps; cut off in the original).
  (lib/json.c:2451-2457)
- json_objectum_capere / json_objectum_capere_chorda / json_legere
  [object get / parse]: re-run: +5000 in each of the three cases, and
  +0 for json_via, which compares bytes. In the credo [test framework]
  draft, 100 absent lookups through bo[th] (cut off in the original).
  (lib/json.c:1546: capere -> _clavem_internare_literis -> :96; :1580
  capere_chorda; :1014 parse)
- json_legere: re-run under sonda's default flags, which are -O1 + ASan
  (not -O0 as the prober wrote): 1.16 / 4.62 / 17.4 / 70.9 s. With
  -domus (the house -O2, no sanitizers): 0.18 / 0.71 / 2.77 / 10.9 s.
  T... (cut off in the original; the times grow about fourfold per
  step, that is quadratically). (lib/json.c:1027-1041)
- json_objectum_habet [object has key]: FALSUM. habet is implemented
  as capere != NIHIL (lib/json.c:1609), so a key that is present with
  a NIHIL value reads as absent. (lib/json.c:1609)

LOW (2):
- json_scribere (_fluitantem_scribere) [write a float]:
  4.94065645841247e-324, 9.88131291682493e-324,
  4.94065645841247e-323, 4.94065645841247e-321,
  1.50897478170006e-315. All round-trip bitwise. I simulated the
  XV..XVI [15..16] (cut off in the original). (lib/json.c:2044: per
  praecisio [precision] = XV..XVII [15..17])
- json_genus [kind]: json_genus(NIHIL) = JSON_NULLUM (0), but
  json_est_nullum(NIHIL) = FALSUM (a re-run confirms).
  (lib/json.c:1355-1358)

PROPOSED TESTS (11; cases that behave correctly but are not tested):
- json_legere: truncated tokens at end of input in exact-size
  (malloc'd, no NUL, no slack) buffers: tru, nul, fals, '-', '1e',
  '1e+', ' (cut off in the original)
- json_legere: duplicate keys equal only after unescaping: 'a' against
  '\\u0061', '/' against '\\/', an escaped surrogate pair against the
  raw UTF-8 e[ncoding] (cut off in the original)
- json_legere: mixed [ / {"a": nesting at exactly
  JSON_PROFUNDITAS_MAXIMA [maximum depth] (256 accepted) and 257
  (refused at the 257th opener, L1 C769)
- json_legere: error position rules: a lone CR is not a line break,
  CRLF counts once, a multibyte character = 1 column, '-' / '1.' /
  '1e' point aft[er] (cut off in the original)
- json_legere: float boundaries: 1.7976931348623158e308 accepted
  (rounds to DBL_MAX), 1.7976931348623159e308 refused 'Numerus extra
  f64 (cut off in the original; 'number outside f64 ...')
- json_legere: number genus [kind]: -0 -> INTEGER 0 (sign lost), -0.0
  -> FLUITANS [float] -0.0 that writes back as '-0.0', 1e2 -> FLUITANS
  100.0, '-00 (cut off in the original)
- json_via: index segment forms: leading zeros ('b.01', 'b.001' ->
  element 1), '-1', '+1', ' 1', '0x1' -> NIHIL; digit segment on an
  (cut off in the original)
- json_chorda_creare [create string]: alias against copy: mutating the
  caller's buffer after creare changes the written output;
  json_chorda_creare_literis copies
- json_legere / json_legere_literis: input NIHIL or piscina [memory
  pool] NIHIL
- json_scribere: invalid UTF-8 bytes (80 FF) in a built chorda pass
  through unvalidated and the output then fails to re-parse; NUL ->
  \\u (cut off in the original)
- json_objectum_iterator_proxima [object iterator: next]: pairs
  appended during iteration (visited), JsonPar* stable across Xar
  [growable array] growth, FALSUM after exhaustion, empty key returne[d]
  (cut off in the original)

Probes [sondae]: build/sonda/json_*.c (run with ./tools/sonda.sh VIA).
Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: json: 4 media, 2 humilia, 11 probationes propositae (audit 2026-10-18)

corpus: MEDIA (4):
- json_via: Returns "zero" (element 0). Re-run reproduces it exactly. Traced at lib/json.c:2451: the guard index > (numerus - digit)/X is computed in unsigned i32, so when digit > numerus, numerus - dig (lib/json.c:2451-2457)
- json_objectum_capere / json_objectum_capere_chorda / json_legere: Re-run: +5000 in each of the three cases, and +0 for json_via, which compares bytes. In the credo draft, 100 absent lookups through bo (lib/json.c:1546 (capere -> _clavem_internare_literis -> :96), :1580 (capere_chorda), :1014 (parse))
- json_legere: Re-run under sonda's default flags, which are -O1 + ASan (not -O0 as the prober wrote): 1.16 / 4.62 / 17.4 / 70.9 s. With -domus (house -O2, no sanitizers): 0.18 / 0.71 / 2.77 / 10.9 s. T (lib/json.c:1027-1041)
- json_objectum_habet: FALSUM. habet is implemented as capere != NIHIL (lib/json.c:1609), so a key that is present with a NIHIL value reads as absent. (lib/json.c:1609)

HUMILIA (2):
- json_scribere (_fluitantem_scribere): 4.94065645841247e-324, 9.88131291682493e-324, 4.94065645841247e-323, 4.94065645841247e-321, 1.50897478170006e-315. All round-trip bitwise. I simulated the XV..XVI (lib/json.c:2044 (per praecisio = XV..XVII))
- json_genus: json_genus(NIHIL) = JSON_NULLUM (0), but json_est_nullum(NIHIL) = FALSUM (re-run confirms). (lib/json.c:1355-1358)

PROBATIONES PROPOSITAE (11; casus recte se gerentes sed non probati):
- json_legere - truncated tokens at end of input in exact-size (malloc'd, no NUL, no slack) buffers: tru, nul, fals, '-', '1e', '1e+', '
- json_legere - duplicate keys equal only after unescaping: 'a' vs '\\u0061', '/' vs '\\/', an escaped surrogate pair vs the raw UTF-8 e
- json_legere - mixed [ / {"a": nesting at exactly JSON_PROFUNDITAS_MAXIMA (256 accepted) and 257 (refused at the 257th opener, L1 C769)
- json_legere - error position rules: a lone CR is not a line break, CRLF counts once, multibyte = 1 column, '-' / '1.' / '1e' point aft
- json_legere - float boundaries: 1.7976931348623158e308 accepted (rounds to DBL_MAX), 1.7976931348623159e308 refused 'Numerus extra f64
- json_legere - number genus: -0 -> INTEGER 0 (sign lost), -0.0 -> FLUITANS -0.0 that writes back as '-0.0', 1e2 -> FLUITANS 100.0, '-00
- json_via - index segment forms: leading zeros ('b.01', 'b.001' -> element 1), '-1', '+1', ' 1', '0x1' -> NIHIL; digit segment on an
- json_chorda_creare - alias vs copy: mutating the caller's buffer after creare changes the written output; json_chorda_creare_literis copies
- json_legere / json_legere_literis - input NIHIL or piscina NIHIL
- json_scribere - invalid UTF-8 bytes (80 FF) in a built chorda pass through unvalidated and the output then fails to re-parse; NUL -> \\u
- json_objectum_iterator_proxima - pairs appended during iteration (visited), JsonPar* stable across Xar growth, FALSUM after exhaustion, empty key returne

Sondae: build/sonda/json_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: no commit to lib/json.c or probationes/probatio_json.c since
  2026-10-19. :2451-2453 still guards `index > (json_tabulatum_numerus
  (nunc) - (i32)(c - '0')) / X`; :1609 still `redde
  json_objectum_capere(valor, clavis) != NIHIL;`. Other items not
  re-read; the file is unchanged. Not run.
suggest: keep
