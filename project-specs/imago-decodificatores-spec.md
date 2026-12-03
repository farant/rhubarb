# imago decodificatores — our own JPEG and PNG decoders, and stb_image retired

*2026-11-30. Born in main from the plan session's brief
`../rhubarb-plan/briefs/photo-intake-initial-spec.md` (photographs
from a phone, plan LIB 8.4.4, ARC 9.6). Reading the brief against
the code, Claude found that every unit of it stands on
`vendor/stb_image.h`. stb is one of three vendored libraries (with
sqlite and bearssl, `vendor/unitas.stml:2-5`), and the only one for
images. Its README says it is not hardened against hostile input. It also cannot
decode at reduced scale, so a 48 MP photograph costs ~400 MB to make
a 256-pixel thumbnail. Fran: "if we can replace the stb dependency
that would be great, this is probably a good time to do it. that
will give us headroom for optimizations and improvements". Real
devices for now: recent iPhones and possibly Amazon Fire tablets;
"long term we would want to support most phones … just would want
to avoid locking us into any decisions that would be hard to deal
with changing later". This is the first of two specs; the second is
`project-specs/imago-photographica-spec.md`, which stands on this one.*

**What it is.**

1. **A JPEG decoder** of our own: baseline and progressive, the
   usual chroma subsamplings and restart markers. It can **decode at
   1/2, 1/4 and 1/8 scale in the DCT domain**, and it delivers rows
   as they are made, so a reducer can consume a photograph without
   ever holding it whole.
2. **A PNG decoder** of our own on `flatura_inflare`: every colour
   type and bit depth, transparency and interlacing. It checks every
   CRC and the Adler sum, which stb never does.
3. **Format recognition** from the first bytes, naming more formats
   than we decode, so a refusal can say "this is HEIC".
4. **`imago.h` rewired** onto 1 and 2 with its signatures unchanged.
   Then `vendor/stb_image.h` is **deleted**.

**Why now.** Photographs from phones are the first time imago decodes
bytes from outside the house, over the network, on a small VPS. Both
of stb's limits bite exactly there. The rest of the house (GLB
textures, specimen goldens, pictor, briar icons) gains a decoder we
can read, fuzz and make faster.

## 0. Decisions

| # | Decision | Whose |
|---|----------|-------|
| D1 | Two specs, in order: this one (decoders, stb retired), then imago_photographica (EXIF, orientation, upright reduced copies, intake record). | Claude; **Fran approved 2026-11-30** |
| D2 | stb is retired **entirely**, for every caller, not only for photographs. Decoded formats: **JPEG and PNG only**. The repo holds 8 PNG and 4 JPEG files and nothing else (`git ls-files`, 2026-11-30). GIF, BMP, TGA, PSD, HDR, PIC and PNM go with stb. | Fran (replace stb); format list Claude |
| D3 | **Integer arithmetic only** in both decoders (IDCT, upsampling, colour conversion). The same bytes must give the same pixels on the Mac (arm64) and the VPS (x86-64). imago_photographica's "regenerate derived copies byte-identical" depends on this, and float contraction differs by compiler and architecture. | Claude |
| D4 | **Scaled decode** at 1/1, 1/2, 1/4 and 1/8, by reduced-size IDCTs on the low-frequency (top-left) coefficients of each block. **Memory wins over matching djpeg.** libjpeg's reduced IDCTs (`jidctred.c`) also read some higher coefficients, and it handles subsampled chroma with a larger IDCT instead of upsampling (4:2:0 at 1/2 gets a full 8×8 chroma IDCT). We adopt the chroma idea, which costs little: each component's output block is (8/s)·(h_max/h) wide, capped at 8. We **do not** adopt the extra coefficients. So the scaled output is checked against djpeg only within a tolerance, measured and stated in the first JPEG task. The primary scaled oracle is our own full-scale decode reduced by an exact s×s box, within a stated tolerance. | Claude; Fran approved the headroom; refined by builder check |
| D5 | **Rows on demand.** Sequential JPEG yields rows as they are decoded, so peak memory is one strip, not one image. Progressive JPEG must hold coefficients before any row is final, and stores per component only the coefficients its reduced IDCT uses (D4). **PNG offers the same row interface, but inflates the whole stream first** (bounded, §III). The inflated buffer is ~4F for RGBA, and phone PNGs are screenshots (~3–4 MP), so a resumable streaming inflate is not worth rewriting flatura for now. The interface already fits one if it is ever wanted. | Claude; PNG part from builder check |
| D6a | **Input is a whole buffer in memory** (`datum`, `mensura`), not bytes fed in pieces. The upload endpoint (plan ARC 9.6.2) receives the whole photograph before anything reads it, and the byte limit bounds it (~5–15 MB for a phone JPEG). `ex_file` reads the file into the piscina through `filum` first, so its size counts in the peak, and is stated. A suspendable decoder is a different design. It is not needed, and it is named here so that not building it is a decision, not an accident. | Claude (builder check) |
| D6 | **Every allocation from the caller's `Piscina`.** No `malloc`, no hidden global state. Sizes come from the header and are checked against a caller-given pixel limit **before** any pixel memory is taken. | Claude |
| D7 | **`imago.h` keeps its four signatures**, so callers need no change. `imago_caricare_ex_file` reads through `filum` (examen 96). Today stb `fopen`s inside the vendor file. New calls are added beside the four (status code, scale, limit, rows); Fran reviews those headers in the plan. | Claude |
| D8 | **Recognise more than we decode.** Format recognition names JPEG, PNG, HEIC/HEIF, AVIF, WebP, GIF, BMP, TIFF and "unknown" from magic bytes. A later decoder (HEIC on a Samsung, WebP from the web) slots in behind the same dispatch, and callers already handle "recognised but not decoded". This is Fran's "don't lock us in". | Claude, from Fran 2026-11-30 |
| D9 | **Refuse rather than guess, by type.** Malformed input gets a typed status (truncated, bad marker, bad Huffman code, bad CRC, too large, unsupported variant …), never a fault and never an out-of-bounds read. Known variants phones never produce get `NON_SUSTENTATUM`, naming the variant: lossless, hierarchical, arithmetic coding, 12-bit precision, 4-component (CMYK/YCCK). **The strictness line**: refused = anything that would make the pixels wrong or unknown (bad critical-chunk CRC, bad Adler-32, a truncated entropy stream, a bad Huffman code, inflating past the header's size). **Accepted with a flag** on the result = harmless real-world quirks: stray bytes between JPEG segments (counted), complete scan data with no EOI, data after EOI (needed for MPF images), a bad CRC on an **ancillary** PNG chunk (chunk skipped, as libpng warns), data after IEND or after the zlib stream. | Claude; line drawn after builder check |
| D10 | **Oracles.** libjpeg-turbo 3.0.3 is already on this Mac (`/opt/homebrew/bin/djpeg`, `cjpeg`). It is used **only as a test-time tool, never linked**. `cjpeg` makes fixtures with chosen subsampling, progressive scripts, restart intervals, grayscale and arithmetic coding (for the refusal). `djpeg -dct int` is the reference decode, including `-scale 1/2…1/8`. Outputs are frozen into the suite as goldens, so tests do not need djpeg installed. stb stays in the tree until the last task as a **second** cross-check, with the lenient-oracle caveat: it forgives malformed streams, so it says nothing about refusals (see the image-stack memory, IEND CRC lesson). | Claude |
| D11 | **Bit-exact target at full scale.** Use the same well-published choices as libjpeg: the islow integer IDCT (Loeffler–Ligtenberg–Moschytz, 13-bit constants), "fancy" triangle upsampling for h2v1/h2v2, and JFIF fixed-point YCbCr→RGB. Then baseline full-scale output can match `djpeg -dct int` **byte for byte**, the strongest oracle available. Reimplemented from the published algorithm, not copied. If the builder finds a reason it cannot be exact, it stops at a stated tolerance (max channel delta and count) and ledgers the ruling. Scaled decodes: within a stated tolerance of `djpeg -scale`. | Claude |
| D13 | **Decoder version.** A version constant in the public header names the decoder's output. Goldens pin today's output. An optimisation that changes any output pixel bumps the version and re-blesses the goldens deliberately, after looking at the diff. imago_photographica folds the version into its recipe version (imago_photographica D9), so derived copies say which decoder made them. Optimisations that change no output are free. | Claude (builder check) |
| D14 | **Sweep before stb goes.** The last task decodes every JPEG and PNG reachable in the repo and in Fran's live volume (GLB textures, icons, previews), with both decoders, and lists every file where they disagree: refused by one, or pixels differing beyond tolerance. stb is removed only when that list is empty or each entry is ruled on. The volume is only read, never changed. | Claude (builder check) |
| D12 | Single thread, no SIMD (house rule: single core first). Speed is measured against stb on the same machine. Target: no slower than 1.5× stb at full scale on a 12 MP baseline photograph. At 1/8 scale it must be much faster, since the IDCT is DC-only. | Claude |

## I. What exists (2026-11-30, main 53ff2ab64)

- **`lib/imago.c`** (283 lines) wraps `vendor/stb_image.h` v2.30
  with no `STBI_ONLY_*` switches, so every stb format is compiled in
  (also stated in plan MAP 9.2). Decode is `stbi_load*` with 4 forced
  channels into a `malloc`ed buffer, which is then `memcpy`d into the
  piscina (`lib/imago.c:150-163`, `:218-231`). Both buffers coexist,
  so the peak is at least 8 B/px, plus stb's internal component
  planes (and coefficient buffers when progressive). Errors are stb's
  strings (`stbi_failure_reason`). Sizes come from `stbi_info*`.
- **`include/imago.h`**: `imago_caricare_ex_file`,
  `imago_caricare_ex_memoria`, `imago_mensuras_ex_file`,
  `imago_mensuras_ex_memoria`. `ImagoFructus` = successus + Imago +
  error chorda.
- **`include/imago_typus.h`**: `Imago` = RGBA8 straight (not
  premultiplied) + `i32` latitudo/altitudo. It exists so that wanting
  the type never drags in the decoder (measured with
  `bin/aedilis --partes`).
- **Callers of decode** (`grep imago_caricare|imago_mensuras`,
  completed by the builder check):
  - `lib/statua_glb.c:446,458`: GLB textures, PNG or JPEG, limit 4096
    a side
  - `lib/specimen.c:283,477`: goldens and captures, PNG
  - `lib/pictor_actiones.c:711`
  - `tools/briar.c:792,797`: icons
  - `tools/exemplaria_mensura.c:192`
  - `tools/icones_instrumentum.c:139,260,426,427`
  - `saltuarius/fontes/saltuarius_limes.c:249`: decodes **arbitrary
    file bytes** for a preview, so effectively untrusted input too
  - `tessera/instrumenta/principalia/musivum.c:450`, `effigies.c:191`
  - tests:
    - `probatio_imago`, `_icones`, `_quadrans`
    - `_dithering`, `_dithering_ordinatum:370`,
      `_dithering_exemplaria_velox:110`
    - `_adumbratio`, `_ludus_imago`, `_terminale`, `_auris_pictura`,
      `_imago_png`
    - `tessera/probationes/probatio_tessera_effigies.c:328`
  
  The builder re-runs the grep across every subsystem before the
  switch.
- **stb mentioned elsewhere**, all to be updated when stb goes:
  - `tools/briar_struere.sh:66` (says the decoder lives only in the
    binary) and `briar/compile_probationes.sh:126`
  - `tools/linux/exspectata_musl.txt:2`, `exspectata_glibc.txt`, and
    `porta_linux.sh:17` (a recorded flag decision pinning the stb
    warnings): the Linux build
  - `silva/probationes/fixa/examinis/exclusiones.txt:94`
  - `vendor/unitas.stml:4`
  - `lib/imago.interrogationes.stml:18-49`,
    `lib/imago_png.interrogationes.stml:31`
  - `MAP.txt:238`
  - `include/imago.h:4,37`: its doc comment promises BMP and TGA
  - `include/icones.h:9`, `lib/scrinium.c:5`: comments
- **`include/flatura.h`**: `flatura_inflare(datum, mensura, piscina)`
  inflates raw DEFLATE into a growing buffer
  (`lib/flatura.c:249 _flatura_scriptor_crescere`). **There is no
  output limit**, so a crafted PNG could inflate far beyond what its
  header promises. The PNG decoder needs a bounded inflate (§III).
- **`include/imago_png.h`**: the deterministic encoder. It is the
  round-trip partner for PNG decode tests.
- **Repo image files**:
  - PNG: 8.
  - JPEG: 4, all 4:2:0. `exaltation-of-the-cross.jpg` is
    **progressive** (SOF2). `assumptio.jpg`, `christus_sculptus.jpg`
    and `vindex-screenshot.jpg` are baseline with **restart
    intervals**. Three carry ICC profiles (all but `assumptio.jpg`).
- **The one phone photograph to hand**,
  `../rhubarb-plan/photos/D4-ceiling-2026-11-23.jpg` (private: the
  plan repo holds household detail, so **not** a committed fixture):
  - baseline 4:2:0, 2016×1512, restart interval 126
  - Display P3 ICC profile
  - EXIF only 128 bytes: no orientation, make, model or date
  - JFIF and Photoshop IRB segments
  
  So it had passed through something that halved it and stripped its
  metadata. That matters to imago_photographica, not here.
- **Oracles on this Mac**: libjpeg-turbo 3.0.3 (`djpeg`, `cjpeg`),
  ImageMagick (`magick`), `sips`. No PIL, no exiftool.

## II. JPEG decoder

### II.1 Accepted

- SOF0 (baseline) and SOF1 (extended sequential, 8-bit, Huffman):
  sequential decode.
- SOF2 (progressive, Huffman): spectral selection and successive
  approximation, DC and AC, first and refining scans.
- 1 component (grayscale) or 3 (YCbCr per JFIF). A 3-component
  stream with Adobe APP14 transform 0 is RGB, not YCbCr.
- Subsampling ratios (h_max/h, v_max/v) of 1 or 2 on each axis, so
  4:4:4, 4:2:2 (h2v1), 4:2:0 (h2v2) and 4:4:0 (h1v2). The factors
  themselves may be 1..4 (4x1,2x1,2x1 is 4:2:2; 3x1 on every
  component is 4:4:4): the decoder accepted them from the start and
  they decode byte for byte like djpeg, so the final review pinned
  them with fixtures instead of refusing them (Fran, 2026-12-01).
  Ratios of 3 or 4, or ones that do not divide, are refused as
  `NON_SUSTENTATUM`.
- Restart intervals (DRI, RST0–7), with the predictor reset.
- Multiple DQT/DHT segments, redefinition between scans. A
  component's quantisation table is fixed at the first scan that
  includes it, as libjpeg does (`latch_quant_tables`); a DQT between
  progressive scans changes only components not yet started.
- Progressive scans whose successive-approximation order is
  inconsistent (Ah not equal to the coefficient's previous Al) are
  decoded as libjpeg decodes them, which only warns, with the flag
  `IMAGO_NOTA_PROGRESSIO_INCONSTANS` (Fran, 2026-12-01). An AC scan
  before the component's first DC scan is still refused: the
  before-allocation data bound (1 bit per block) holds only for DC
  scans.
- Markers before the frame read into a **segment index**: the
  position and length of each APPn (APP1 `Exif`, APP1 XMP, APP2
  `ICC_PROFILE` possibly split across chunks, APP2 `MPF`, APP14
  Adobe) and COM. The decoder does not interpret them.
  imago_photographica's EXIF and ICC readers take slices from this index.
  Pixels never need them.

### II.2 Refused, by name (D9)

SOF3/7/11/15 lossless, SOF5–7 and 13–15 hierarchical, SOF9–15
arithmetic coding, precision ≠ 8, 2 or 4 components, DNL. Also
refused: zero or oversized dimensions, missing tables, a scan before
a frame, a component referenced but not defined, a Huffman table
over-subscribed or with no codes, a truncated entropy stream.

### II.3 Output and scale

- RGBA8, alpha 255, into an `Imago`. Grayscale is replicated to RGB.
- Scale 1/s for s ∈ {1, 2, 4, 8}. Output size is ⌈w/s⌉ × ⌈h/s⌉, the
  same rounding as libjpeg (`jdiv_round_up`), so `djpeg -scale`
  goldens line up.
- **Rows on demand (D5):** an opened decoder yields a band of output
  rows at a time. A whole-image call is a loop over it. The
  imago_photographica reducer feeds bands into the area filter, so its peak
  is band + accumulators + output.
- MPF secondary images (gain maps in "Ultra HDR" and newer iPhone
  JPEGs) are ignored. The first image is the photograph.

### II.4 Memory, stated

Let P = output pixels at the chosen scale and F = full-size pixels.

- **Sequential, whole image:** 4P (output) + one MCU row of component
  planes + tables. No second copy (D6).
- **Sequential, rows on demand:** two MCU rows of planes per component
  (current + next: fancy upsampling needs the row below, so the band lags
  one MCU row) + one saved row + one widened row, + one band of RGBA.
  Independent of image size apart from width. (Corrected in T10: this
  line first said one MCU row.)
- **Progressive:** coefficient store + output. Per component, the
  store is 2 B × (stored coefficients per block) × blocks, where
  stored = (side of that component's reduced IDCT)² ≤ 64 (D4). At 1/8
  luma stores only DC. At 4:2:0 and 1/2, chroma keeps all 64 (its
  IDCT is full size) but has a quarter of the blocks.
- **Plus the input** when it comes from `ex_file` (D6a). Coefficients that a refining scan names but the
  reduced IDCT will not use may be decoded and dropped. They must
  still be read, to keep the bit stream in step.

The builder states these as numbers for 8064×6048 (a 48 MP iPhone
frame) in the test that measures them (§V.4), through the piscina's
high-water mark.

**Stated (T10, measured by `_memoria_probare`).** Piscina high-water
mark in bytes. The image is a synthetic baseline/progressive 4:2:0
JPEG. In all 32 cases the measured value equals the formulas above plus
13,872 B, which is the decoder struct with its tables.

| 8064×6048 | 1/1 | 1/2 | 1/4 | 1/8 |
|---|---|---|---|---|
| sequential, whole | 196,041,648 | 49,131,696 | 12,299,376 | 3,088,272 |
| sequential, bands | 957,360 | 360,624 | 106,608 | 40,080 |
| progressive, whole | 342,354,864 | 128,384,688 | 39,733,104 | 16,805,136 |
| progressive, bands | 147,270,576 | 79,613,616 | 27,540,336 | 13,756,944 |

| 4032×3024 | 1/1 | 1/2 | 1/4 | 1/8 |
|---|---|---|---|---|
| sequential, whole | 49,256,688 | 12,380,016 | 3,108,432 | 789,024 |
| sequential, bands | 485,616 | 187,248 | 60,240 | 26,976 |
| progressive, whole | 85,834,992 | 32,193,264 | 9,966,864 | 4,218,240 |
| progressive, bands | 37,063,920 | 20,000,496 | 6,918,672 | 3,456,192 |

A header that promises more blocks than its first scan carries bits
for is refused TRUNCATUM before any plane is allocated (JPEG: at least
1 bit per block; PNG: deflate expands at most 1032:1).

## III. PNG decoder

- IHDR, PLTE, tRNS, IDAT (possibly many), IEND. Every chunk's
  **CRC-32 checked** (`flatura_crc32`). The zlib header and
  **Adler-32 checked**. Unknown ancillary chunks are skipped; an
  unknown critical chunk is refused.
- Colour types 0, 2, 3, 4, 6. Bit depths 1, 2, 4, 8, 16, each only
  where the standard allows. 16-bit → 8 by keeping the high byte, as
  stb, sips and our own fixtures do (rounding would be a stated
  departure). tRNS gives alpha for types 0, 2 and 3.
- Filters 0–4 (None, Sub, Up, Average, Paeth). Adam7 interlacing.
- **Bounded inflate.** The exact inflated size is known from IHDR:
  rows × (1 + bytes per row), summed over the seven passes when
  interlaced. Inflating past it is refused (`NIMIS_DATORUM`), and
  falling short is `TRUNCATUM`. This needs a `flatura` entry point
  with an output limit, or a streaming inflate. The builder picks one
  and states it. A streaming inflate also gives rows on demand for
  non-interlaced PNG (D5).
- **Segment index** as for JPEG: `iCCP`, `eXIf`, `gAMA`, `sRGB`,
  `cICP`, `tEXt`/`iTXt` positions, for imago_photographica. Not
  interpreted here.
- Output RGBA8 straight alpha.

## IV. Format recognition and `imago.h`

- `imago_forma_agnoscere(datum, mensura)` returns a format from the
  first bytes alone:
  - JPEG `FF D8 FF`
  - PNG signature
  - ISO-BMFF `ftyp` with brand `heic`/`heix`/`hevc`/`mif1`/`msf1` →
    HEIF, `avif`/`avis` → AVIF
  - `RIFF….WEBP`, `GIF8`, `BM`, `II*\0`/`MM\0*` TIFF
  - otherwise unknown
  
  It is pure and needs no decoder, so it goes in its own small header
  (the `imago_typus` lesson).
- `imago_caricare_*` and `imago_mensuras_*` dispatch on it. Formats
  that are recognised but not decoded fail with a status naming the
  format (the error chorda says it too, for old callers).
- **New beside the old** (D7; names are Fran's at header review):
  - a status enum on the result
  - an options form: scale, pixel limit (default: none, as today),
    and whether to fill the segment index
  - the rows-on-demand decoder open / band / close
- `imago_mensuras_*` read the header only: SOF for JPEG, IHDR for
  PNG.
- **stb removed** (last task): delete `vendor/stb_image.h` and the
  stb block in `lib/imago.c`. Update `briar_struere.sh`
  and every other file in §I's "stb mentioned elsewhere" list.
  Rebuild every caller in §I. `bin/aedilis --partes` on an app that
  loads images shows no `stb_image` in its closure. It may still show
  sqlite or bearssl, so the check is not "`vendores 0`".

Module layout is left to the builder, with one constraint: wanting
format recognition, or the `Imago` type, must not pull a decoder into
the closure. Claude's proposal: `imago_forma.h`, `imago_jpeg.h`,
`imago_png_lector.h` (the encoder `imago_png.h` stays as it is), and
`imago.h` as the dispatcher.

## V. Tests

Every test is watched failing first, and every oracle is asked what it
forgives (D10).

### V.1 JPEG correctness

- **cjpeg fixture matrix**, generated from a few committed source
  PNGs (a photograph-like gradient, hard edges, text, an odd size
  like 333×251 so MCU padding is exercised):
  - subsamplings: 4:4:4, 4:2:2, 4:2:0, 4:4:0
  - quality 50 and 95
  - with and without restart intervals
  - grayscale
  - progressive with cjpeg's default script, plus a custom scan
    script with successive approximation
  - optimised Huffman tables (`-optimize`)
  
  The JPEGs and the `djpeg -dct int` PPM outputs are frozen as
  fixtures.
- **Strictness (D9):** each accepted quirk gives an image plus its
  flag (a JPEG with no EOI, data after EOI, a bad ancillary-chunk
  CRC, bytes after IEND). Each refused case gives its named status.
- **Full scale:** our output == djpeg's, byte for byte, for every
  sequential fixture (D11), and for progressive. Any shortfall is a
  ledgered tolerance.
- **Scaled (D4):** at 1/2, 1/4 and 1/8:
  - against our full-scale decode reduced by an exact s×s box,
    within a stated tolerance (primary)
  - against `djpeg -dct int -scale 1/s`, within a looser stated
    tolerance (secondary)
  - output size exactly equal to djpeg's
- **The repo's 4 JPEGs:** decode, and match djpeg (exact) and stb
  (within tolerance, before stb is removed).
- **Refusals:** a fixture per §II.2 row (cjpeg `-arithmetic`,
  `-precision 12` if this build supports it; hand-edited SOF bytes
  otherwise; a CMYK file from `magick`). Each gives its named status.
- **Segment index:** the APPn offsets of the repo's JPEGs match a
  marker listing made independently in Python.

### V.2 PNG correctness

- **magick fixture matrix:** every colour type × every legal bit
  depth, with and without tRNS, plain and Adam7, an odd size. Each
  compared with magick's own RGBA decode, exactly.
- **Round trip** with `imago_png_codificare`: exact.
- **The repo's 8 PNGs:** exact against stb before removal.
- **Strictness:** each poisoned by one bit in a chunk CRC, the
  Adler-32 and the IEND CRC → refused, by name. The IEND CRC
  `0xAE426082` is pinned. An IDAT that inflates one byte too far →
  `NIMIS_DATORUM`.

### V.3 Hostile input (fuzz)

- **Truncation at every byte offset**, and **one-byte corruption at
  every offset** (several values each), of one small JPEG of each
  kind (baseline, progressive, restart, grayscale) and one PNG of
  each colour type.
- Plus a seeded random-mutation run of fixed length per format,
  through `sors`. The seeds are recorded so a failure replays.
- Pass = no fault (run under the house's crash guard
  `CREDO_NON_RUIT` and with the address sanitizer if the builder can
  enable it for this suite), no hang (`CREDO_NON_PENDET`), and every
  result is either a valid image or a typed refusal.
- Header lies: dimensions of 65535×65535 with no data, and a pixel
  limit below the header's size. Both must be refused **before**
  allocation (piscina high-water mark unchanged).

### V.4 Memory and speed

- The piscina high-water mark for a 12 MP and a synthetic 8064×6048
  baseline JPEG, at each scale, whole image and rows on demand.
  Compare against §II.4's formulas, which the test states as numbers.
- Time at full scale and at 1/8 for the 12 MP file, against stb on
  the same build (D12). Reported, and asserted only loosely (no
  slower than 1.5×), since timing is noisy.

### V.5 Callers

- The existing suites that load images (§I list) pass unchanged
  after the switch: `probatio_icones`, `_quadrans`, `_dithering*`,
  `_adumbratio`, `_auris_pictura`, the specimen goldens, the GLB
  loader's tests. A suite whose golden moves by a JPEG rounding
  difference (stb → ours) is re-blessed only after the diff is
  looked at (`-imago` + Read), and the move is ledgered.

### V.6 The sweep (D14)

Last task, before stb is deleted: every JPEG and PNG reachable in
the repo and in Fran's live volume, decoded by both decoders. The
disagreement list is in the ledger and ruled on line by line.

## VI. Non-goals

- Any encoder (JPEG encoding is imago_photographica's later question; the
  PNG encoder exists).
- HEIC, AVIF, WebP, GIF decode. They are recognised and named, not
  decoded (D8).
- Colour management: ICC profiles are indexed here and applied in
  imago_photographica.
- Arithmetic-coded, 12-bit, lossless, CMYK JPEG.
- SIMD, threads.
- Partial or "best effort" decode of truncated files (libjpeg fills
  grey). We refuse.

## VII. Anti-goals

- Linking libjpeg, libpng, zlib or any other outside code. djpeg is
  a test-time oracle only, and its outputs are frozen.
- A decoder that silently does something else for an unsupported
  variant. An `alioquin` that swallows a new SOF type is the
  `imago_extrahere_et_scalare` AREA bug again (image-stack memory).
- Any `malloc`, or reading past the given buffer, even on malformed
  input.
- A change of `Imago` (still RGBA8 straight), or of the four existing
  signatures.

## VIII. Left to the builder

- Module boundaries within the layout constraint of §IV. Internal
  names. How Huffman decoding is tabled (lookahead width).
- Bounded inflate: a new `flatura` entry or streaming inflate.
- How progressive coefficients are stored at reduced scale.
- Band height for rows on demand (MCU row is natural).
- Fixture source images. They must be the house's own (synthetic, or
  photographs Fran gives for the purpose), never downloaded test
  suites without asking.

## AUDIENDA (not verified when written)

- That libjpeg-turbo 3.0.3's `djpeg -dct int` uses islow with fancy
  upsampling by default, and that bit-exactness is reachable without
  reproducing turbo-specific details (its merged upsampler
  `jdmerge` is used for h2v1/h2v2 **when fancy upsampling is off**;
  with it on, the separate path). To be measured in the first JPEG
  task. D11 falls back to a tolerance if not.
- That `djpeg -scale 1/2` and smaller use reduced IDCTs (not decode
  then downsample) in this build.
- ~~That this cjpeg build supports `-arithmetic` and `-precision 12`.~~
  Checked 2026-11-30 (`cjpeg -help`): both are offered, along with
  `-sample`, `-scans`, `-restart`, `-optimize`, `-grayscale`. `djpeg
  -help` lists `-dct int` as the default and `-nosmooth` as the way to
  turn off high-quality (fancy) upsampling, so fancy is the default.
- stb's actual peak on a 12 MP and a 48 MP file (stated above as "at
  least 8 B/px", from reading the code, not measured).
- How the Linux build (`tools/linux/`) consumes `exspectata_*.txt`,
  and what changes when the vendored symbol disappears.
- ~~Whether any caller depends on a format other than JPEG and PNG
  outside `git ls-files` (Fran's live volume: GLB textures there
  could, in principle, be another format; the GLB spec allows only
  PNG and JPEG).~~ Checked 2026-12-01 (T11 sweep): the live volume's 51
  GLBs carry 270 images, all PNG. No bare images elsewhere except 3
  JPEGs in silex. No other format.
