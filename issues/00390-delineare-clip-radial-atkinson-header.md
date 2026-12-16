<!-- issue 00390 | source: tabularium 01M5AJEVEN0WWP4T9KF4SBWW62 | written 2026-12-15 -->
# delineare: four medium and one low finding (audit 2026-10-18)

slug: delineare-clip-radial-atkinson-header
tabularium id: 01M5AJEVEN0WWP4T9KF4SBWW62
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, delineare, media
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
delineare is the drawing library. MEDIUM (4):
- delineare_ponere_praecisionem [set the clip rectangle] raises a
  negative x or y to 0 but does not take the overhang off the width or
  height, so a clip rectangle that starts off-canvas lets too much
  through. (lib/delineare.c:170-176)
- Both radial gradient functions compute the bounding-box start in
  unsigned i32. When the disc crosses the top or the left edge the
  start wraps above the end, the loop never runs, and nothing is drawn.
  (lib/delineare.c:1489 (y_start = centrum_y - radius on i32), and the
  same in _cum_palette)
- The Atkinson path sets up the [0,2] neighbour but never applies it,
  because it keeps no row+2 buffer. It spreads 5/8 of the error instead
  of Atkinson's 6/8. (lib/delineare.c:1843 (offsets_x[V]=0,
  offsets_y[V]=II; diffusion handles only ny==0 and ny==I))
- The header says algorithmus selects the dithering method
  (Floyd-Steinberg, Bayer, etc) for
  delineare_gradientum_radialem_dithered_cum_palette, but the code only
  honours BAYER_8X8. Every other value, F [text cut off in the ticket]
  (include/delineare.h:621 vs lib/delineare.c radial _cum_palette
  else-branch)

LOW (1):
- The header's EXEMPLUM [example] passes RGB(...) to delineare_vacare,
  delineare_circulum and delineare_rectangulum_plenum. RGB() is a
  packed i32 and those parameters are Color structs, so the example
  does not co [cut off] (include/delineare.h:34-36)

Probes: build/sonda/delineare_*.c (./tools/sonda.sh VIA). Report:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: delineare: 4 media, 1 humilia (audit 2026-10-18)

corpus: MEDIA (4):
- delineare_ponere_praecisionem raises a negative x or y to 0 but does not take the overhang off the width or height, so a clip rectangle that starts off-canvas lets too much through. (lib/delineare.c:170-176)
- Both radial gradient functions compute the bounding-box start in unsigned i32. When the disc crosses the top or the left edge the start wraps above the end, the loop never runs, and nothing is drawn. (lib/delineare.c:1489 (y_start = centrum_y - radius on i32), and the same in _cum_palette)
- The Atkinson path sets up the [0,2] neighbour but never applies it, because it keeps no row+2 buffer. It spreads 5/8 of the error instead of Atkinson's 6/8. (lib/delineare.c:1843 (offsets_x[V]=0, offsets_y[V]=II; diffusion handles only ny==0 and ny==I))
- The header says algorithmus selects the dithering method (Floyd-Steinberg, Bayer, etc) for delineare_gradientum_radialem_dithered_cum_palette, but the code only honours BAYER_8X8. Every other value, F (include/delineare.h:621 vs lib/delineare.c radial _cum_palette else-branch)

HUMILIA (1):
- The header's EXEMPLUM passes RGB(...) to delineare_vacare, delineare_circulum and delineare_rectangulum_plenum. RGB() is a packed i32 and those parameters are Color structs, so the example does not co (include/delineare.h:34-36)

Sondae: build/sonda/delineare_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: rhubarb dd41b2c2e, read only, nothing re-run.
  delineare_ponere_praecisionem (lib/delineare.c:168-173) still
  raises x/y to 0 without taking the overhang off latitudo/altitudo;
  the radial gradient still computes y_start = centrum_y - radius in
  i32 (lib/delineare.c:1471-1487, loop 1525; same shape at 1905);
  the Atkinson [0,2] offset is still set (lib/delineare.c:1783) -
  whether the diffusion now applies it was not re-read;
  include/delineare.h:34-36 EXEMPLUM still passes RGB(...). The
  header's algorithmus claim (old line 621) not re-checked.
suggest: keep; update line numbers
