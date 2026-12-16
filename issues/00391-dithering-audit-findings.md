<!-- issue 00391 | source: tabularium 01M5AJEY3HK02RH4NNAQ1Y1AE8 | written 2026-12-15 -->
# dithering: two medium and one low finding (library audit of 2026-10-18)

slug: dithering-audit-findings
tabularium id: 01M5AJEY3HK02RH4NNAQ1Y1AE8
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, dithering, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
MEDIUM (2):
- dithering_atkinson_griseum can reach at most four active colours:
  three thresholds plus a default that jumps to the brightest colour.
  Its error target is an evenly spaced value, not the chosen colour's
  r. (lib/dithering.c:386: the bucket loop runs `j < III && j <
  num_activi - 1` [III = 3], and the default is `color_bucket =
  num_activi - 1`; lib/dithering.c:400: `new_lum =
  color_bucket*255/(num_activi-1)`)
- importatio_visus re-dithers into piscina_scratch [piscina = memory
  pool] on every change and never empties it, so the scratch pool
  grows without bound. The main pool grows too, because
  _praeparare_imaginem allocates again. (lib/importatio_visus.c:146-161:
  dither into visus->piscina_scratch; lib/importatio_visus.c:199: the
  scratch pool is created once and never emptied)

LOW (1):
- The header says puncta [thresholds] has a default {64, 128, 192},
  but the function has no default and no NIHIL [null] check. Passing
  NIHIL with two or more active colours dereferences a null pointer.
  (include/dithering.h:87 against lib/dithering.c:388)

Probes [sondae]: build/sonda/dithering_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: dithering: 2 media, 1 humilia (audit 2026-10-18)

corpus: MEDIA (2):
- dithering_atkinson_griseum can reach at most four active colors: three thresholds plus a default that jumps to the brightest color. Its error target is an evenly spaced value, not the chosen color's r (lib/dithering.c:386 (bucket loop j < III && j < num_activi - 1, default color_bucket = num_activi - 1) and lib/dithering.c:400 (new_lum = color_bucket*255/(num_activi-1)))
- importatio_visus re-dithers into piscina_scratch on every change and never vacates it, so the scratch piscina grows without bound. The main piscina grows too, because _praeparare_imaginem re-allocates (lib/importatio_visus.c:146-161 (dither into visus->piscina_scratch) plus lib/importatio_visus.c:199 (scratch created once, never vacated))

HUMILIA (1):
- The header says puncta has a default {64, 128, 192}, but the function has no default and no NIHIL check. Passing NIHIL with two or more active colors dereferences a null pointer. (include/dithering.h:87 vs lib/dithering.c:388)

Sondae: build/sonda/dithering_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: rhubarb at dd41b2c2e; no commit to lib/dithering.c or
  lib/importatio_visus.c since 2026-10-19. lib/dithering.c:386 still
  `per (j = 0; j < III && j < num_activi - 1; j++)`, :400 still
  `new_lum = (color_bucket * 255) / (num_activi > 1 ? num_activi - 1 :
  1)`; include/dithering.h:87 still says "(default: {64, 128, 192})"
  and :388 indexes puncta[j] with no NIHIL check. importatio_visus.c
  dithers into piscina_scratch (:151, :161); no piscina_vacare of it
  found by grep. Not run.
suggest: keep
