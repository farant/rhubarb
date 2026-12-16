<!-- issue 00318 | source: tabularium 01M4V2CSCXH3FNV0HGKGNJT8QM | written 2026-12-15 -->
# Pattern dithering: MacPaint texture (colour pair + 8x8 pattern) as a virtual palette, with a thresholded Atkinson residual

slug: macpaint-pattern-dithering-virtual-palette
tabularium id: 01M4V2CSCXH3FNV0HGKGNJT8QM
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-13   last event: 2026-10-13
tags: dithering, imago, aquinas, pictor
within: 16 color macpaint type painting app (a regio [region], no status)
answered by (respondet-ad, this ticket is side b), all dated 2026-10-13:
  - note: "pattern trial I: Bayer by 2x2 good on flat areas; structured
    patterns chosen by the optimiser bad"
  - note: "pattern trial II: structure-tensor classifier + per-pixel
    threshold"
  - note: "pattern trial III: forced hatching - visible only when
    'strong', but in blotches with hard edges"
  - note: "pattern trial IV: curved hatching (iterated Gabor) follows
    form; pictograms by region strong, but the optimiser's choice
    absurd"
  - note: "pattern trial V-VI: presets (pictographic 30% quietest first,
    hatching 15% strongest first), light bands, subdued shadows"
  - note: "pattern trial VII: colour fidelity heals the golden robe;
    spray (variable pressure) renders subtle shadow"
  - note: "pattern trial VIII: spray pressure 1-3, coverage 25-75%, new
    images 5-7"
  - note: "pattern trial IX: sparkles - an isoluminant third colour
    (Fran's example fox-glitter.jpg)"
  - note: "pattern trial X: sparkles only in pictographic regions, pink
    excluded; black dots in shadows come from the Atkinson residual,
    not from the sparkles"
  - decretum [decision]: "pattern dithering: generation form VIII is
    best (Fran 2026-10-13); sparkles dropped"

## Description
(Written in English in the original.) Fran's idea (2026-10-13). Map
each 8x8 block to (colour A, colour B, pattern), using a dictionary of
shaped 1-bit patterns (densities plus structure: lines, bricks, dots,
half-edges) as virtual colours beyond the 16 Aquinas colours [the
house palette]. Then a 'spray can' residual pass: Atkinson-weighted
error diffusion of the leftover error, where a pixel flips only when
its accumulated error passes a threshold T (T=0 is roughly plain
Atkinson, a large T is pure patterns).

GOAL FOR NOW: the look only; the output is an indexed bitmap.
Encoding/video possibly later. Keep the block decision structured
internally so the encoding (4+4+~6 bits per block + sparse exceptions)
is almost free. For video, patterns anchored to the global grid are
temporally stable, while the residual will shimmer unless it gets
hysteresis.

Gotchas: mix colours in LINEAR light and compare in OKLab (a b/w
checker is sRGB ~188, not 128); penalise far-apart pairs (they read as
texture, not colour). Prior art: Yliluoma's arbitrary-palette ordered
dithering, ZX Spectrum attribute cells, BTC/DXT1. Use a home-made
pattern dictionary, not Apple's bitmaps. Home: lib/dithering.c
(Atkinson on Aquinas exists), a third mode next to
dithering_atkinson_colorum. It fills palette holes (no dark
blue/purple).

## Notes
(none)

## Original (Latin)
titulus: dithering exemplaribus: textura MacPaint (par colorum + exemplar 8x8) ut palette virtualis, cum residuo Atkinson liminato

corpus: Fran's idea (2026-10-13). Map each 8x8 block to (color A, color B, pattern), using a dictionary of shaped 1-bit patterns (densities plus structure: lines, bricks, dots, half-edges) as virtual colors beyond the 16 Aquinas colors. Then a 'spray can' residual pass: Atkinson-weighted error diffusion of the leftover error, where a pixel flips only when its accumulated error passes a threshold T (T=0 is roughly plain Atkinson, large T is pure patterns). GOAL FOR NOW: the look only; the output is an indexed bitmap. Encoding/video possibly later. Keep the block decision structured internally so the encoding (4+4+~6 bits per block + sparse exceptions) is almost free. For video, patterns anchored to the global grid are temporally stable, while the residual will shimmer unless it gets hysteresis. Gotchas: mix colors in LINEAR light and compare in OKLab (a b/w checker is sRGB ~188, not 128); penalize far-apart pairs (they read as texture, not color). Prior art: Yliluoma's arbitrary-palette ordered dithering, ZX Spectrum attribute cells, BTC/DXT1. Use a home-made pattern dictionary, not Apple's bitmaps. Home: lib/dithering.c (Atkinson on Aquinas exists), a third mode next to dithering_atkinson_colorum. Fills palette holes (no dark blue/purple).

## Audit (2026-12-15)
verdict: already done
evidence: the mode exists: include/dithering_exemplaria.h (header:
  'Modus tertius iuxta dithering_atkinson_colorum' - Bayer 8x8 base per
  2x2 anchored to the global grid, curved hatching, pictographic
  regions, spray, Atkinson residual above a threshold),
  lib/dithering_exemplaria.c (dithering_exemplaria_colorum, line 1246),
  probationes/probatio_dithering_exemplaria.c, and a worklog from
  2026-10-13 'origin: from scratchpad experiments to library'. The
  decision 'dithering exemplaribus: forma generationis VIII est optima
  (Fran 2026-10-13); scintillae omissae' (decreta.json) settles the
  form. Read at dd41b2c2e, not run.
suggest: close (encoding/video, which the ticket put off, would be a
  new ticket)
