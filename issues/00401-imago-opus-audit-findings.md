<!-- issue 00401 | source: tabularium 01M5AJK5AT91M557Z8CY28FK9B | written 2026-12-15 -->
# imago_opus: two medium findings (library audit of 2026-10-18)

slug: imago-opus-audit-findings
tabularium id: 01M5AJK5AT91M557Z8CY28FK9B
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, imago_opus, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
imago_opus is the image operations library.

MEDIUM (2):
- imago_rectangulum [draw rectangle] paints outside [x,x+w) x [y,y+h)
  when crassitudo [line thickness] is larger than the shorter side; the
  bands are not clamped to w/h. The secondary 'odd-side gap' sub-claim
  is refuted: h=5, c=2 is below (cut off in the original).
  (lib/imago_opus.c:885-889)
- imago_scalare_ad_limites [scale to limits] and
  imago_extrahere_et_scalare [extract and scale] come out one pixel
  short in the dimension that should fill the limit, because the 16.16
  fixed-point scale is truncated. The header says the resu[lt] (cut off
  in the original). (lib/imago_opus.c:402-410, 488-492)

Probes [sondae]: build/sonda/imago_opus_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: imago_opus: 2 media (audit 2026-10-18)

corpus: MEDIA (2):
- imago_rectangulum paints outside [x,x+w)x[y,y+h) when crassitudo is larger than the shorter side; the bands are not clamped to w/h. The secondary 'odd-side gap' sub-claim is refuted: h=5,c=2 is below  (lib/imago_opus.c:885-889)
- imago_scalare_ad_limites and imago_extrahere_et_scalare come out one pixel short in the dimension that should fill the limit, because the 16.16 fixed-point scale is truncated. The header says the resu (lib/imago_opus.c:402-410, 488-492)

Sondae: build/sonda/imago_opus_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: no commit to lib/imago_opus.c since 2026-10-19, so the code
  the audit described is unchanged; the cited lines were not re-read.
  Not run.
suggest: keep
