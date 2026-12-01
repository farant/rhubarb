# imago_jpeg worklog

## 2026-11-30 — T1 measurements (plan project-specs/imago-decodificatores-plan.md)

**Reference source.** `../libjpeg-turbo`, tag 3.0.3 (7fa4b5b): the same
version as Homebrew's djpeg/cjpeg. Shallow clone made with Fran's OK and
chmod'd read-only. Read it to reimplement; never copy, build or link it.

**AUDIENDA 1 closed: djpeg's default is islow + fancy upsampling.** On all
4 repo JPEGs, `djpeg -ppm` == `djpeg -dct int -ppm` byte for byte (SHA-1
prefixes 943ff23a5d32, aa5156d617a5, a23693ded79e, 7b7855afd47c for
exaltation, assumptio, christus_sculptus, vindex). `-nosmooth` differs on
every file, so fancy upsampling is on by default. The NEON paths in the
Homebrew build are meant to be bit-exact with the C islow / fancy code. If
our C reimplementation of the C code ever differs, suspect SIMD before
our own arithmetic.

**AUDIENDA 2 closed: `-scale 1/2` uses reduced IDCTs.** `jddctmgr.c:128`
selects `jpeg_idct_4x4` when DCT_scaled_size is 4 (2x2 → `_jpeg_idct_2x2`,
1 → `_jpeg_idct_1x1`). Measured on christus_sculptus (800x729 → 400x365):
djpeg 1/2 vs the full decode reduced by an exact 2x2 box (rounded mean) gives
max channel delta 11, mean 0.360, 72.2% of samples exact. That is the
scale of difference T9's secondary tolerance will sit in. The primary
oracle, our own full decode boxed, should be much tighter, since we read
only the top-left coefficients (spec D4).

**ImagoFructus.** No caller initialises it positionally (the grep for
`ImagoFructus … = {` found nothing). lib/imago.c builds it field by field,
so the new last member `status` is safe. T1 sets it in both stb paths (BENE
on success, DATUM_MALUM on failure; stb gives no typed cause) so it is
never uninitialised before T12.

**lib/git.c zlib (265-340).** It has a private `_adler32`, byte at a time
with `%` per byte, and `_zlib_inflare`, which reads the Adler trailer from
the END of the whole buffer: flatura does not say where the stream ended.
The new `flatura_zlib_inflare_in` returns `consumpta`, which would let
git check the true trailer. Moving git onto it is a later desideratum,
not part of this plan.

**Lint.** jpeg/heif/avif/webp/gif/bmp/tiff go in the glossary as
ignotum-permissum (format abbreviations). `decodificator` is a latina
lemma (the counterpart of codificator). My first coinages
`IMAGO_DECODITOR_VERSIO` / `FORMA_NON_DECODITUR` were renamed to
`IMAGO_DECODIFICATOR_VERSIO` / `IMAGO_STATUS_FORMA_NON_DECODIFICATA`
(the house verb is decodificare).

## 2026-12-01 — T2 imago_forma

- `lib/imago_forma.c` + `probationes/probatio_imago_forma.c`, 4 sections
  (signa, breves, tituli, partes). The aedilis corpus tag is back on
  `include/imago_forma.h`; all 6 imago suites green, caller closures derive.
- **Closure test.** No C test checked a lib's closure before, and per-test
  manifests under build/aedilis/ are only fresh after the aedilis gate
  (compile_tests.sh links its own object list). So `_partes_probare` runs
  `./bin/aedilis lib/imago_forma.c --partes` through processus_exsequi
  (TSV on stdout) and declares `<aedilis instrumentum="bin/aedilis"/>`
  (the probatio_generare pattern). Today's closure is just imago_forma.h
  + latina.h.
  TRAP: the first version used `--exitus <dir>` and read the manifest.
  fabrica's radix gate refused it, "scripsit extra vestigium":
  aedilis writes build/aedilis/commissum.<pid>.tmp to get HEAD for the
  manifest comments. `--partes` writes nothing.
- **Stricter than the plan in two places**, both to cut false positives:
  BMP needs "BM" plus a whole 14-byte file header (a bare "BM" is common
  in text); JPEG needs FF D8 FF (3 bytes), so FF D8 alone is unknown.
  ftyp box: declared size 0 = to the end; 1 (largesize) or under 16 =
  unknown. Brand order: AVIF anywhere > HEIF-specific > mif1/msf1 alone.
  isom/mp41 (video) stay unknown.
- Plants (silva.planta, porta radix, filtrum imago_forma): major `avif` ->
  HEIF went red at `FORMA(avif)`; dropping the BM length check went red at
  `constans_manet` (canary 'M' after a 1-byte "B"). Both restored green.
- Lint: renamed brand->signum, _iso_bmff->_capsa_typi, and the test's
  format-named arrays (heic, mif1_*, gif87, tiff_mm...) to Latin
  rather than add 10 glossary entries.
