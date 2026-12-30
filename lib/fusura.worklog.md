# fusura, lineamenta, atramentum: worklog

## 2026-12-30: first step of the text library on screen

Design: `project-specs/text-stack-visio.md`. Layers so far: `fusura`
(font file, read in place, checked once), `lineamenta` (glyph to path),
`atramentum` (path to coverage). `pagina_exemplaris` puts them on one
page and `tools/specimen_litterarum.c` shows it. Names are provisional.

- Integers only, from file to pixel, so the page digest in
  `probatio_atramentum` must be the same on every machine. Checked with
  gcc and clang on x86-64 Linux at -O0, -O3 and -ffast-math.
- Compared with FreeType 2 (unhinted) on 14 fonts, about 44,000 glyphs:
  no glyph refused, advances and character maps equal, points equal.
- Pixels: FreeType rounds points to 1/64 pixel, we keep 1/256. Against
  FreeType drawn 16 times larger and averaged, our summed error is 0.18
  to 0.48 of FreeType's own.
- Known limit: where two overlapping contours have edges in the same
  pixel, signed area counts that pixel twice. Variable fonts are built
  from overlapping parts, so it shows there (66/255 worst, one Hebrew
  letter). FreeType has the same limit (65/255). If it ever matters,
  render those glyphs at a larger size and average.
- Damaged files: 24,000 mutated fonts under ASan and UBSan, no report.

Not here yet: `gvar` (weights of variable fonts), colour, hinting (not
planned), shaping, bidi, line breaking. The page reverses a whole
right-to-left line, one character per glyph.

## 2026-12-30: same picture on the Mac

Apple M2, clang 21: both suites pass, page digest 6737C842, and the PNG is
byte for byte the one from x86-64 Linux. The strict flags give no warning.

A new module needs `./tools/compile_tests_fontes_generare.sh` run on a
Mac. Run on Linux it lists new files under Linux and Windows only, and the
Mac suites then fail to link. A new tool needs its action in
`aedificatio.stml`, or its build script stops at the provenance step.
