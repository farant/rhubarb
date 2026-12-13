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

## 2026-12-01 — T6: markers, Huffman, baseline 4:4:4 + gray, bit exact

**Bit exact against `djpeg -dct int` on the first full run** (24 fixtures:
gradus/margines 4:4:4 q50/q95 with and without restart, optimize, gray,
tiny 1x1/1x17/17x1). What exactness rests on, read from libjpeg-turbo
3.0.3 (not copied):
- islow (jidctint.c): CONST_BITS 13, PASS1_BITS 2, the 12 FIX constants
  as libjpeg's literal integers. Intermediates are 64-bit (JLONG = long
  on LP64 arm64); the workspace between passes is 32-bit (`int`). The
  zero-AC column/row shortcuts equal the full path (checked
  algebraically), so they are only speed.
- The post-IDCT range limit (prepare_range_limit_table + RANGE_MASK
  1023) in closed form: wrap the descaled value to signed 10 bits, +128,
  clamp to 0..255.
- Coefficients truncated to 16 bits (JCOEF short). The DC predictor uses
  unsigned arithmetic (libjpeg's int overflow is UB they suppress).
- YCbCr->RGB (jdcolor.c) inline with SCALEBITS 16 integer constants:
  91881, 116130, 46802, 22554 (the FIX() floats libjpeg folds at compile
  time). It equals the table form exactly (Cb_g carries ONE_HALF).
- Colour space as default_decompress_parms: JFIF -> YCbCr; Adobe
  transform 0 -> RGB; else component ids R,G,B -> RGB.
- NOT mimicked: with SIMD, libjpeg casts quant values to `short`, so 16-bit
  DQT values > 32767 wrap there. We keep the true value (pathological).

**Strict where libjpeg is lenient (D9):**
- A block that consumes the zero bits fed past a marker or the end of
  data -> TRUNCATUM. libjpeg warns and pads.
- RST must be the next RSTn exactly; anything else, or no marker at the
  interval end, -> SIGNUM_MALUM. libjpeg resyncs.
- A run past coefficient 63 -> HUFFMAN_MALUM. libjpeg writes into the
  extra natural-order slots.
- Missing Huffman tables -> CAPUT_MALUM. libjpeg installs the Annex K
  tables (jstdhuff.c, for motion JPEG). Phones never omit DHT. Ruling;
  T11's sweep would show any real file that needs it.

**Header walk:** one function serves caput (stop at SOF), aperire (stop
after the first SOS) and the post-scan walk (to EOI: notes, trailing
segments). Unsupported variants and limits are DEFERRED to SOS, so the
segment index and causa are complete even when refused. The four repo
JPEGs (all 4:2:0, one progressive) are refused in T6 yet their APPn index
already matches segmenta.tsv (an independent Python walker). The deferred
refusal also wins over SOS validation: CMYK's SOS names a 4th component
that would otherwise be "unknown component" CAPUT_MALUM. That was the one
failure on the first run.

**Fixtures (probationes/fixa/imago_jpeg/, 1,295,816 bytes, budget 2 MB with
PNG's 29,494):** fontes.py (gradus 96x64 gradients+noise, margines 75x53
edges/lines/glyph blocks, minima 1x1/1x17/17x1) -> cjpeg over the whole
spec V.1 matrix now (78 JPEGs: 4 samplings x q50/q95 x restart, gray,
optimize, progressive, SA script, separate scans, separate + -restart 7B,
tiny in every sampling, 3 refusals) -> djpeg goldens at 1, 1/2, 1/4, 1/8
(300 PNM). T6 tests use only the 4:4:4 + gray subset; T7-T9 turn on the
rest.

**Plants (all red):** IDCT pass-1 descale +1 bit (plena); predictor not
reset at RST (only the _r1 fixtures); RST order unchecked (restitutio
mala); SOF9 into baseline, the anti-goal `alioquin` (recusationes:
causa).

Lint: libjpeg names renamed (tmpN -> tN, pq/tq/th/tc, islow ->
_idct_integra, LOOKAHEAD -> PROSPECTUS, DESCALE -> REDUCERE). Glossary:
JPEG acronyms (idct dqt dht sof sos soi dnl dri rst mcu) + pnm as
abbreviations; sequentialis / progressivus as Latin adjectives.

## 2026-12-01 — T7: subsampling, fancy upsampling, separate scans, Annex K, repo files

**Bit exact again on the first full run** (15/15): every 2x1/2x2/1x2
fixture (q50/q95 x restart, optimize), tiny 1x1/1x17/17x1 in every
sampling, separate scans with and without `-restart 7B`, Adobe RGB, the
three sequential repo JPEGs by SHA-256 of djpeg's RGB bytes
(reposita.tsv; vindex's PPM would be 24 MB).

**Upsampling as djpeg 3.0.3 actually runs it** (read from jdsample.c,
jdmainct.c, jdmaster.c):
- Fancy is the default, so the merged upsampler (jdmerge) is never used.
- h2v1/h2v2 fancy only when the chroma's real width is > 2
  (`downsampled_width > 2`); otherwise plain replication. h1v2 (4:4:0) is
  always fancy.
- Biases: h2v1 +1/+2 (left/right output), h1v2 +1 (row above)/+2 (row
  below), h2v2 column sums 3*near+far, then +8/+7.
- Edges: libjpeg's first/last-column special cases are exactly the general
  formula with the neighbour clamped (checked algebraically). Context rows
  duplicate row 0 at the top and the last REAL row (downsampled_height) at
  the bottom (set_bottom_pointers), never the block padding. So one model:
  neighbour = clamp(r +/- 1, 0, real - 1), the same for columns.
- Real component size = ceil(W*h/hmax) x ceil(H*v/vmax)
  (jdinput.c jdiv_round_up).

**Two plane modes.**
- Streaming (one interleaved scan): current + next MCU row per component,
  swapped by pointer, plus one saved row above. Band k is emitted after
  MCU row k+1 is decoded (one row of lag, because fancy needs the chroma
  row below). Peak for 12 MP 4:2:0 ~0.5 MB.
- Full (separate scans): every scan decoded at open into whole-image
  planes, IDCT applied at once, walking DHT/DQT/DRI between scans
  (AMBULATIO_INTER). A component in two scans -> CAPUT_MALUM; one never
  scanned -> TRUNCATUM. ~1.5 bytes per pixel for 4:2:0.
- Non-interleaved scans walk ceil(cw/8) x ceil(ch/8) blocks, with restart
  counted in blocks (Review Focus 2).

**Annex K default Huffman tables** (Fran 2026-12-01, reversing T6's
refusal): a scan using an undefined DC/AC slot 0 or 1 gets the standard's
table, as libjpeg's std_huff_tables does for motion JPEG, and sets
IMAGO_NOTA_TABULAE_PRAEFINITAE (0x10, new in imago_forma.h, header
approved by Fran). Slots 2/3 or a missing DQT stay CAPUT_MALUM. The 4
tables were extracted from a plain-cjpeg fixture's DHT and checked against
the standard's bit counts; the test strips every DHT and gets djpeg's
golden of the original exactly.

**stb comparison** (temporary, T12 deletes it), measured and frozen at
measured + 0. Max channel delta 3 on all three. Differing samples (of
RGBA samples):
- assumptio: 75,684 of 1,827,200
- christus_sculptus: 45,706 of 2,332,800
- vindex: 98,385 of 32,931,920

**Plants:**
- h2v2 bias +7 -> +8: red in plena / minimae / separatae / reposita.
- Separate-scan rows MCU-padded: red in separatae only.
- Last column not replicated (`<` -> `<=` in `_columna_dextra`): red in
  plena / separatae / reposita / stb, but NOT in minimae. cjpeg pads blocks
  by repeating edge pixels, so in the tiny images the padding column next
  to the last real chroma column holds ~the same value. The defect is
  caught; minimae alone does not pin it. Ruling, no change.

Fixtures: + gradus_rgb (cjpeg -rgb: Adobe transform 0, ids R/G/B, no JFIF)
+ reposita.tsv; directory now 1,316,769 bytes (old fixtures byte-identical
on regeneration). Lint: LUMA -> LUCIS, subsampling -> deminuta; glossary
adobe (proper name) and scansio's forms.

## 2026-12-01 — T8: progressive

**Bit exact against djpeg** on all progressive fixtures (4 samplings + gray,
the default script, a NEW SA script, restart variants) and on
exaltation-of-the-cross.jpg (SHA-256 in reposita.tsv; stb max delta 3,
121,462 differing samples, frozen). 18/18.

**Scan scripts measured.** exaltation and cjpeg's default use the same
10 scans:
`DC all 0,1 | Y 1-5 0,2 | Cr 1-63 0,1 | Cb 1-63 0,1 | Y 6-63 0,2 |
Y 1-63 2,1 | DC all 1,0 | Cr/Cb/Y 1-63 1,0`.
The plan's progressivus_sa.txt was IDENTICAL to that default (no extra
coverage), so it was rewritten (11 scans):
- DC luma alone with Al 2 -> 1 -> 0
- 2-component chroma DC interleaved
- AC bands 1-9 refined twice
- a merged 1-63 refinement

The _sa goldens did not change (complete scans give the same image
whatever the script). Added _prog_r1 for 1x1 / 2x2 / gray.

**Semantics from jdphuff.c** (read, not copied):
- DC first: pred << Al, truncated to JCOEF.
- DC refine: OR the bit at 1 << Al.
- AC first: ZRL, EOBr = 2^r + r bits, then -1 for this block.
- AC refine: new coefficient is +/-(1 << Al). A correction bit applies
  only if `(coef & p1) == 0` (not already set), adding p1 or m1 by sign.
  The EOB tail corrects the remaining nonzero coefficients, then EOBRUN--.
- Stricter than libjpeg:
  - Scan-order inconsistencies (Ah != the history of each coefficient, AC
    before DC, refinement before first) are only WARNINGS in libjpeg ->
    CAPUT_MALUM here (D9: the pixels would be unknown).
  - A run past Se, or a new refinement coefficient past Se ->
    HUFFMAN_MALUM (libjpeg writes into the spare natural-order slots).
- Annex K defaults are installed only by jdhuff.c (sequential), never by
  jdphuff.c, so a progressive file without DHT stays CAPUT_MALUM, as in
  djpeg.

**Store:** per component s16 x 64 per block over the MCU-padded grid,
zeroed, plus per-coefficient history (-1 = never sent). All scans decoded
at open; bands then IDCT each MCU row from the store into T7's streaming
planes (one-row lag kept for fancy upsampling). No full image planes.
- Measured after open: gradus_2x2_prog store 18,432 B, apex 43,456 B;
  margines_gray_prog store 8,960 B, apex 26,596 B.
- Overhead ~25 KB = 8 Huffman tables in the struct + planes + band.
- Stated for 8064x6048 4:2:0 at full scale (spec II.4): luma 1008x756
  blocks x 128 B = 97.5 MB, chroma 2 x 504x378 x 128 B = 48.8 MB, so the
  store is 146.3 MB. T9 shrinks it (D4).

**Bug found by the restart fixtures (root cause confirmed with a temporary
print):** a DC refinement scan reads ONE bit per block, and a 1-bit read
refills one byte, never looking ahead. At the end of a restart interval
the reader can stand just before the RST without having fetched it
(signum_pendens 0), and the strict check said SIGNUM_MALUM. Sequential and
the other scan types always look 16 bits ahead, so T6/T7 never showed it.
Fix: `_restituere` reads forward to the marker, counting any data bytes on
the way as stray; the RSTn order check is unchanged.

**EOB run across a restart -> HUFFMAN_MALUM** (ruled the honest name: the
entropy data promises more blocks than the interval has). Test: a DRI of
3 blocks inserted before the 6-63 AC scan of gradus_gray_prog. The plan's
plant "EOBRUN not reset at RST" is equivalent under this check (EOBRUN is
always 0 at a restart that passes), so the plant used is "check removed"
(-> SIGNUM_MALUM, red).

**Plants (red):** correction bits skipped in the AC-refine EOB tail
(progressive files and exaltation); EOB-at-restart check removed
(progressivus malus).

## 2026-12-01 — T9: scaled decode 1/2, 1/4, 1/8

**Reduced IDCTs are ours (D4: top-left coefficients only).** Derivation
(also in the head comment above `_nucleus_reductus`):
- A box average over s x s samples of the 8-point cosine
  cos((2x+1) u pi/16) lands, at the box centre, on the n-point cosine
  cos((2i+1) u pi/(2n)) (n = 8/s), WEIGHTED:
  - mean of 2 = cos(u pi/16)
  - mean of 4 = (cos(u pi/16) + cos(3u pi/16)) / 2
  - mean of 8 = 0 for u >= 1
- So the output = n-point IDCT of the first n coefficients, each times its
  weight, with JPEG's C(u)/2 normalisation. That is EXACTLY the box
  average of the low-frequency part. The only error against a true box
  is the dropped high frequencies.
- Every side gives outputs 2*sqrt(2) times larger, as islow, so the +3
  final descale is shared and sides mix (8 x 4 for 4:2:2 chroma at 1/2).
- Constants at CONST_BITS 13:
  - 4-point: 7568 (w2); O0 = 10498 F1 + 3686 F3; O1 = 4348 F1 - 8900 F3
  - 2-point: 7423
  - 1x1 = (DC q + 4) >> 3 + 128, which is libjpeg's jpeg_idct_1x1
- My first version had no weights (pure "sqrt(n/8) projection"): mean
  5.5 at 1/2 against the box. With the weights, 5.15 (1/4: 3.17 -> 2.60).
  Kept: it is the exact low-pass box.

**Oracle sanity check (Python, djpeg's own outputs):** on gradus djpeg's
scaled output is mean ~0.5 / max 5 from a box of djpeg full, closer than
ours at 1/2 (2.4). That is D4's chosen trade: djpeg's jidctred reads
extra odd coefficients, we read only the corner. Two findings:
- On 4:4:4 and gray at 1/8 we equal djpeg EXACTLY (32 fixtures, delta 0).
- On 4:2:2 / 4:4:0 we are MORE accurate than djpeg. libjpeg-turbo picks
  one SQUARE DCT size per component, so with an odd ratio it decodes chroma
  smaller and box-upsamples. gradus_1x2 at 1/8: ours 0.57 vs box, djpeg
  10.6.

**Geometry.**
- Side per axis = min(8, 8 (vmax/v) / s).
- Remaining upsampling ratio = output px per MCU / component samples per
  MCU (1 at every scale > 1 for our ratios; 2 only at full scale).
- Real component size at scale = ceil(W h side / (hmax 8)) (jdmaster.c).
- Block counts always from the FULL component size (latitudo_plena).
- Band height 8 vmax / s; output ceil(W/s) x ceil(H/s).

**Progressive store at scale:** side_h x side_v coefficients per block,
PLUS a 64-bit nonzero mask per block whenever not all 64 are kept. AC
refinement reads a correction bit only for coefficients that are already
nonzero, so dropping them without the mask desyncs the stream (the plan's
"~2 B per block at 1/8" missed this). Per block and scan: rebuild a
64-entry temp (kept values + mask bits as 1s), run the unchanged
progressive decoder, write back. gradus_2x2_prog at 1/8: store 1,728 B
(vs 18,432 at full), apex after open 15,937 B. 48 MP 4:2:0 at 1/8:
luma 762,048 blocks x 10 B + chroma 2 x 190,512 x 16 B = 13.7 MB (vs
146 MB at full).

**Tolerances (frozen at measured + 0, max over sequential and
progressive):**

| scale | box: max / mean x 1000 | djpeg: max / mean x 1000 |
|---|---|---|
| 1/2 | 79 / 5165 | 105 / 5339 |
| 1/4 | 46 / 2599 | 97 / 3357 |
| 1/8 | 49 / 787 | 27 / 1937 |

The 1/8 box max is vindex's 49 (sharp screenshot text, saturated pixels);
the fixtures alone gave 26. vindex 1/8 = 475 x 272, mean 0.06.
Sizes: all 82 fixtures x 3 scales == djpeg's golden size (984 checks).

**Process slip:** I implemented before writing the T9 tests. The red was
recovered by running the new tests against the pre-T9 decoder (copy kept
in build/): 4 sections red on NON_SUSTENTATUM, then green on the new one.

**Plants:**
- 1/8 DC without +128 -> red (box max delta).
- Chroma side cap removed -> the suite crashed (exit 134: 4:2:0 chroma
  asked for a 16-wide IDCT at full scale).

Lint: DJPEG_* -> ALTERIUS_* (second oracle), yy/xx -> y_plena/x_plena (xx
is a Roman numeral), glossary + sequentialia.

## 2026-12-01 — T10: hostile input, memory, speed

New suite `probationes/probatio_imago_hostilis.c` (7 sections) and the
benchmark `probationes/probatio_imago_velocitas_benchmark.c` (outside the
gates by its `_benchmark` suffix, like flatura's; run lines in its head).

**Guard region, not a canary.** Each fuzzed input sits flush against an
unmapped page (mmap 2 x 64 KiB, munmap the upper half: the TLS sweep's
recipe). One byte read past `datum + mensura` faults, and
CREDO_NON_PENDET sees the abnormal exit. A canary after the input only
catches writes, and the decoders take `constans i8*`. The danger is
reads. One fork per sweep (not per prefix); the child abort()s on an
illegal result after printing offset and value. Children end with
`_exit`, so the child must `fflush(stdout)` or its lines vanish (first
run printed nothing).

**Fuzz found no crash.** Sweeps: 7 JPEGs (baseline, progressive, RST,
gray, SA, separate scans + RST-in-blocks, progressive + RST), 5 PNGs
(one per colour type: g2, rgb16, p8_trns, ga8, rgba8_i), every prefix and
every offset x {00, FF, ^01, ^80}. For PNG also with every CRC recomputed
after the corruption, or nearly all corruptions stop at CRC_MALUM and
never reach inflate/unfilter. 20,000 seeded mutations per format (1-8
byte hits, 1/4 also truncated, JPEG at a random scale, PNG CRC repaired
half the time). Seeds: JPEG 0x4A504547, PNG 0x504E4720; mutation n =
sors_derivare(radix, n), printed on failure. Also clean under
ASan + UBSan (hand build in the scratchpad, all three imago suites). ASan
sees only malloc boundaries, since the piscina carves big blocks, so an
over-read inside the arena (a plane row) is caught by neither tool. The
guard page covers the input.

**What it did find (4 bugs, each red first, then fixed):**
1. *Header lies allocate.* A 2 KB JPEG whose SOF says 20000 x 20000
   (inside the 2^29 ceiling) made decodere ask for 1.6 GB before
   learning the data was 16 bytes. Progressive asked 1.2 GB (store
   memset, so real pages). Fix `_data_sufficiunt`: in the first scan
   every block carries at least one Huffman symbol (>= 1 bit):
   sequential always, progressive because the first scan must be DC
   (no EOB runs in DC). So entropy bytes * 8 < blocks = TRUNCATUM before
   any plane, store or output. RST bytes, fill, trailing data only add
   bytes: the bound stays safe. Same lie in PNG (1.6 GB crudum for an
   11-byte IDAT) is in the PNG worklog.
2. *Limit refusals allocated the decoder.* NIMIS_MAGNA was right but the
   ImagoJpeg (13,872 B with tables) was already allocated; spec V.3 says
   high-water unchanged. aperire now walks to SOF on the stack
   (imago_jpeg_caput) first, when no segment index is asked, and returns
   on NIMIS_MAGNA with nothing allocated. With segmenta asked the
   refusal still waits for SOS so the index is complete (T6 ruling); the
   index is itself a requested allocation, planes never.
3. *65535^2 header-only gave TRUNCATUM.* Data ending before SOS returned
   TRUNCATUM and lost the pending NIMIS_MAGNA. `_truncatum(j)`: a pending
   deferred refusal wins, the same one SOS would have returned.
4. *Progressive cut at a scan boundary was an image.* 36 prefixes of
   gradus_2x2_prog decoded BENE + SINE_FINE (cut exactly between scans).
   Those pixels are false (missing refinement), so D9 refuses them. Rule:
   without EOI a progressive image must be complete, every coefficient
   of every component brought to Al 0 (the scan history already tracks
   it); else TRUNCATUM "progressivus sine EOI imperfectus". With EOI, few
   scans are the encoder's intent and are accepted (libjpeg decodes
   them too). Reproducer: `_progressivus_truncatus_probare` in the JPEG
   suite (red: 0 of 9 refused). After: every JPEG truncation sweep has
   exactly 2 images (the two EOI bytes missing).

Fuzz time fell with fix 1: corruption 10.5 s -> 1.6 s, mutation 24 s ->
0.6 s (the cost was decoding 16 MP lies). Whole suite ~6 s.

**Memory, measured (piscina high-water, planum JPEG 4:2:0, apex = spec
II.4 formula + 13,872 B exactly in all 32 cases).** The planum
generator (Annex K tables, q = 8 everywhere, AC all EOB, DC per block)
is itself checked: decodes to 128 + block value exactly at every scale
in gray, 4:4:4, 4:2:2, 4:2:0, baseline and progressive.

| 8064 x 6048 | 1/1 | 1/2 | 1/4 | 1/8 |
|---|---|---|---|---|
| seq whole | 196,041,648 | 49,131,696 | 12,299,376 | 3,088,272 |
| seq bands | 957,360 | 360,624 | 106,608 | 40,080 |
| prog whole | 342,354,864 | 128,384,688 | 39,733,104 | 16,805,136 |
| prog bands | 147,270,576 | 79,613,616 | 27,540,336 | 13,756,944 |

| 4032 x 3024 | 1/1 | 1/2 | 1/4 | 1/8 |
|---|---|---|---|---|
| seq whole | 49,256,688 | 12,380,016 | 3,108,432 | 789,024 |
| seq bands | 485,616 | 187,248 | 60,240 | 26,976 |
| prog whole | 85,834,992 | 32,193,264 | 9,966,864 | 4,218,240 |
| prog bands | 37,063,920 | 20,000,496 | 6,918,672 | 3,456,192 |

Spec II.4 said "one MCU row of planes" for streaming; the real cost is
two MCU rows (current + next: fancy upsampling needs the row below, the
band lags one MCU row) + one saved row + one widened row per component.
Spec corrected. The memory section carries `gravis` (342 MB > credo's
256 MiB default ceiling).

**Speed (12 MP textured, cjpeg -quality 90, 3.87 MB, best of 3, CPU
time, M-series):** first run ours 141 ms vs stb 96 ms = 1.47 (D12 limit
1.50), 1/8 73 ms. `sample` put 35-46% in `_implere`, the bit refill: a
32-bit buffer refilled a byte at a time through the full marker path.
Now a 64-bit buffer refilled greedily to 57-64 bits, plain bytes on a
fast path, the loop on locals (`datum` is `i8*`, which may alias every
field of j, so each byte forced reloads). After: ours 128 ms, stb 96 ms,
ratio 1.34 (three runs identical), 1/8 61 ms. No pixel changed (JPEG
suite bit-exact 23/23, so no D13 version bump). The rest of the gap is
the entropy decoder proper (`_symbolum`, `_quadrum_tractare`): parked as
a follow-up (local bit state per block, combined fast-AC table with the
extend value, as stb and libjpeg do).

T12 note: the benchmark compares with stb through imago.h; when stb is
deleted it must freeze stb's 96 ms here or drop the comparison.

## 2026-12-01 — T11: the sweep (D14)

One-off `build/adiutoria/imago_collatio.c` (git-ignored, not committed).
Each input is sorted by `imago_forma_agnoscere`. A GLB is walked as
statua_glb walks it (images[] -> bufferView -> byteOffset/byteLength in
the BIN chunk). Every JPEG/PNG is decoded by ours (zero options) and by
stb (`imago_caricare_ex_memoria`). Verdict per image:
- CONCORS
- A (refused by one only)
- B (size)
- C (pixels beyond the T7 tolerance: JPEG 3, PNG 0)

Volumes were copied into the scratchpad with their -wal/-shm first, and
only the copies were opened (sqlite3 -readonly, blobs written out with
writefile).

**Sources and counts:**
- repo (`git ls-files` *.png *.jpg *.jpeg *.glb): 89 JPEG, 73 PNG, 3
  GLB (14 embedded PNGs); 176 images in all.
- `~/.rhubarb/*.volumen` (8 volumes): six hold no blobs at all
  (mensurae is all acts). silex: 3 blobs, all JPEG. paginae-proba (the
  live volume): 10,577 blobs, of which 51 are GLB and the rest raw RGBA,
  STML and so on. No bare JPEG/PNG.
- GLB textures in the live volume: 270 images, all PNG; 11 models have
  no images (built by plastica, flat colour).

**Result:**
- Live volume, 270/270 textures: CONCORS, byte-identical to stb. No model
  changes when stb goes.
- silex, 3/3: CONCORS.
- Repo, 176 images: 153 CONCORS, 10 both refuse (the h_* and recusatio_*
  hostile fixtures), 3 refused by ours only, 10 C_PIXELA.
- No GLB image in another format (AUDIENDA 6 closed: none).

**The 13 disagreements, ruled:**
- C_PIXELA x 10, all 4:2:2 (h2v1) or tiny 2x1/2x2 fixtures:
  gradus_2x1_{prog,q95,q95_r1} (max 5-20), margines_2x1_{prog,q50,
  q50_r1,q95,q95_r1} (37-113, at sharp edges), minima_17x1_2x1 (21),
  minima_1x17_2x2 (17). Ours equals djpeg byte for byte on every one
  (`_plena_deminuta_probare`, `_minimae_probare`, `_progressivus_probare`
  compare against the djpeg goldens). So stb is the one that departs
  from libjpeg on 4:2:2 chroma and one-pixel-wide images. Ruling: ours
  stands, no change. The 4:2:0 fixtures and the 4 real photos (vindex,
  exaltation, pictor) are within 3.
- A_NOSTRA_RECUSAT x 3, each a deliberate refusal fixture:
  - recusatio_cmyk.jpg: NON_SUSTENTATUM (spec II.2 names CMYK/YCCK; stb
    converts it).
  - h_index.png: palette index past PLTE, DATUM_MALUM (D9, Review Focus 4;
    stb shows an unknown colour).
  - h_nimis.png: inflate past the header size, NIMIS_DATORUM (D9; stb
    ignores the excess).

  Expected, and none is a GLB texture or a file a caller loads.

Nothing needs Fran: no model stops loading.

## 2026-12-01 — final whole-branch review: fix pass

A fresh reviewer read 53ff2ab64..1f6e2bff1 and built crafted files. Fixed here, each with a test that failed first:

- **C1 over-subscribed DHT wrote past `rapida`.** `_huffman_construere` filled the lookahead table for all `n` codes of a length before checking `codex >= 2^l`. 255 one-bit codes wrote ~130 KB past the table. Before SOF the table is in `imago_jpeg_caput`'s stack struct (SIGSEGV through `imago_caput`, so even a size query crashed); after SOF it is in the piscina and the write was silent. The check now runs before the fill (`codex + n >= 2^l`, same condition as libjpeg's, earlier).
- **C2 SOS with more components than SOF, or a repeated one.** `ns` up to 4 indexed `scansio_ordo[3]` (reads `mcu_latitudo`); `1,2,2` returned BENE with the third plane never written (piscina leftovers as pixels). `_sos_legere` refuses both, CAPUT_MALUM.
- **I1 DQT redefined between progressive scans.** The IDCT read `j->quant[...]` at band time. Each component now copies its table at its first scan (`quant_ligata`, `quant[64]`), like libjpeg's `latch_quant_tables`. Fixture `gradus_1x1_prog_dqt` (mutata.py): djpeg gives the unpatched pixels, so do we.
- **I2 AC-first progressive header lie.** `_data_sufficiunt` waved AC-first scans through on the grounds that `_progressionem_probare` would refuse them, but that runs after the coefficient store is allocated (258-byte file, 4000x4000 header: 48-96 MB). Scan parameters and "first scan must be DC" are now checked in `aperire` before any allocation.
- **D1 (Fran): inconsistent progression accepted.** Ah != previous Al is a libjpeg warning (JWRN_BOGUS_PROGRESSION), not an error; we now decode the same way with `IMAGO_NOTA_PROGRESSIO_INCONSTANS`. AC before DC stays refused (ruling: the 1-bit-per-block bound only holds for DC scans, and an EOB run covers 32767 blocks in a few bits). Fixtures `gradus_sa_iterata` (DC refinement sent twice — idempotent, same pixels) and `gradus_gray_prog_ah` (refinement first), djpeg goldens.
- **D2 (Fran): factors 3 and 4 kept.** The SOF check always accepted factors 1..4 when the ratio is 1 or 2; five cjpeg fixtures `margines_f*` pin them byte for byte at 1/1 and within the frozen max-delta at 1/2..1/8. The frozen *mean* tolerance is a property of the frozen set, so these fixtures are checked separately (TOLERANTIAE_DELTA).
- **M2 trailing segment cut after a complete scan** was TRUNCATUM. In FINIS/INTER walks a cut segment is now SINE_FINE (D9: complete scan without EOI). INTER covers progressive and separate scans; later checks (perfectus, componens sine scansione) still decide.
- **M4 DC shortcut overflowed s32** (`dc * q * 4`, UB). Now `(s32)((i32)(dc * q) << 2)`, libjpeg's LEFT_SHIFT. Product fits in s32 (|coef| <= 32768, q <= 65535).

**djpeg SIMD vs C.** On the M4 file (16-bit DQT, q0 = 32767, DC up to 18423) Homebrew djpeg gives different pixels in blocks 3-6 than `JSIMD_FORCENONE=1 djpeg`: the NEON islow multiplies in 16-bit lanes. Our output equals the C path, which is the reference (jidctint.c); all normal-range goldens agree on both paths. If a future golden from extreme quant values disagrees, check with JSIMD_FORCENONE=1 first.

**Old test offsets were wrong.** `_progressivus_mali_probare` patched `sos + 8` thinking it was Ah/Al and `sos + 6` thinking it was Ss; for Ns = 1 the bytes are FF DA L L Ns Cs TdTa Ss Se AhAl, so they changed Se and TdTa. Both still refused, for the wrong reasons. Fixed (Ss at +7).

**Why the T10 suite missed C1/C2.** Byte-level truncation/corruption/mutation never rewrites a segment length together with its content, and ASan cannot see inside the piscina while UBSan treats `rapida` (last member) as a flexible array. New hostile sections: `segmenta hostilia` (hand-built cases) and `segmenta mutata` (3000 structure-aware mutations per fixture: DHT with random BITS, SOS with random Ns/components, SOF factors, DQT, DRI, duplicated segments, inserted before SOF or before a scan). One-off run: ASan + UBSan with `-fstrict-flex-arrays=3` on the old code catches all six DHT cases (including the in-arena ones), both SOS indexes and the M4 overflow; the fixed code is clean on flatura, jpeg, png_lector and hostilis.
