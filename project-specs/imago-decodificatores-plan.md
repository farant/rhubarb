# imago decodificatores Plan — own JPEG and PNG decoders, stb_image retired

**Ledger:** parcum "imago decodificatores" filed at T1; one opus per task.

**STATUS: DRAFT 2026-11-30**, awaiting Fran's review.

> **For agentic workers:** REQUIRED SUB-SKILL: Use
> superpowers:executing-plans (inline, per house convention, no
> implementer subagents) to implement this plan task by task, ONE
> TASK PER TURN with Fran's approval. Every task OPENS with a
> measurement that may re-slice it; a re-slice is shown to Fran
> before work continues. Steps use checkbox (`- [ ]`) syntax. Each
> task ends with an "Executed" note.

**Goal:** every image the house decodes goes through a JPEG and a PNG
decoder of our own: integer-only, piscina-only, refusing by type,
scaled in the DCT domain, rows on demand. Then `vendor/stb_image.h`
is deleted.

**Spec:** `project-specs/imago-decodificatores-spec.md` (D1–D14, §I
callers and stb mentions, §II JPEG, §III PNG, §IV recognition and
`imago.h`, §V tests, §VI–VII non/anti-goals, AUDIENDA).

**Architecture.** Four modules, one job each. `imago.h` dispatches.
- `imago_forma` is the shared vocabulary, with no decoder in it:
  format recognition, status, quirk flags, segment index, options,
  band, report, decoder version. Wanting it pulls in nothing heavier
  (spec §IV layout rule).
- `flatura` (extended) gains a bounded zlib inflate into a
  caller-given buffer, with the Adler-32 checked.
- `imago_png_lector` decodes PNG on that inflate.
- `imago_jpeg` decodes sequential and progressive JPEG, at 1/1, 1/2,
  1/4 and 1/8, a band at a time.
- `imago` keeps its four signatures and adds options, a status and a
  reader. stb stays in `lib/imago.c` until T12, so up to then
  `imago_caricare_ex_memoria` **is** the stb oracle that the
  cross-check sections call.

## Global Constraints

- C89 with latina.h; Latin identifiers, comments, messages. `nomen`
  is `typedef`; latina.h macros are forbidden identifiers.
- **Roman-numeral identifiers are forbidden, and this domain invites
  them.** No identifier made only of I V X L C D M: `dc` (600), `di`,
  `cd`, `mix`, `cl`. Name the DC coefficient `continuus` or
  `coefficiens_primum`. Never `imus`/`ima`.
- `chorda` NOT NUL-terminated; `i32`/`i64` UNSIGNED. DC predictors,
  IDCT intermediates and Paeth differences are `s32`.
- **Integer arithmetic only** in both decoders (D3): no `f32`, no
  `f64`, no `<math.h>` in `lib/imago_jpeg.c`, `lib/imago_png_lector.c`
  or `lib/imago_forma.c`. T12 greps for it.
- **Every allocation from the caller's `Piscina`** (D6). No `malloc`,
  no static mutable state. Huffman and IDCT constant tables are
  `constans`.
- **Size arithmetic in `i64` and checked before any allocation**:
  w·h·4 overflows `i32` at 65535². Hard ceiling
  `IMAGO_PIXELA_LIMES_DURUS` = 2²⁹ pixels (2 GiB RGBA), applied even
  when the options give no limit.
- **Never read past `datum + mensura`**, on any input. Every
  bit-reader and chunk walk checks the remaining length, not a
  terminator.
- Refusals and flags exactly as D9's strictness line. No partial
  images (§VI).
- djpeg, cjpeg and magick are test-time tools only, never linked
  (D10). Their outputs are frozen into `probationes/fixa/imago_jpeg/`
  and `probationes/fixa/imago_png/`, so tests run without them. The
  generator scripts are committed beside the fixtures. Total fixture
  budget ≤ 2 MB, measured and stated in T4 and T6.
- No downloaded test suites. Source images are synthetic, from a
  committed generator, or the repo's own (§VIII).
- New C files through `./silva/scribe.sh`, with an aedilis tag in each
  header. `git add -N` new files (gate scripts and tests too), then
  `./tools/compile_tests_fontes_generare.sh`.
- Fixture reads go through `filum` (examen 96).
- Every test section is born red by a plant that COMPILES
  (`silva.planta`), recorded in the Executed note and the worklog.
- Commit through `silva.commissio(NUNTIUS, files, opus=ID)`. Freeze
  the tree while gates run. If a tool's source was touched, rebuild
  the tool before commissio.
- **Headers are reviewed by Fran before implementation: T1 STOPS.**

## Review Focus

These are five conditions the spec implies but does not test. Each is
pinned by a test in the named task.

1. **Tiny images.** 1×1, 1×17 and 17×1 in every subsampling: the
   chroma plane is one sample and fancy upsampling has no neighbour.
   1×1 and 3×2 Adam7 PNGs have empty passes. Each decodes exact
   against its oracle, with no read outside the planes.
   (T7 `_minimae_probare`, T5 `_adam7_minimae_probare`.)
2. **Non-interleaved sequential scans.** A baseline file with one
   scan per component (cjpeg `-scans`). There the MCU is one block,
   and blocks per row are ⌈component width/8⌉, not MCU-padded: the
   classic over-read. Restart intervals counted in blocks that do not
   divide a row (`-restart 7B`). Exact against djpeg.
   (T7 `_scansiones_separatae_probare`.)
3. **Fill bytes and restart sequence.** Extra `FF` fill bytes before
   any marker are legal and decode identical, not flagged as stray.
   RST markers out of order or missing → `SIGNUM_MALUM`, not a
   silent desync. (T6 `_impletio_probare`, `_restitutio_mala_probare`.)
4. **PNG palette edges.** A pixel index ≥ the PLTE length →
   `DATUM_MALUM`, since the pixel is unknown (D9). A tRNS longer than
   the PLTE → `CAPUT_MALUM`. A PLTE in colour type 2/6 is a
   suggestion, ignored. (T4 `_tabula_colorum_probare`.)
5. **Huge header, no limit given.** 65535×65535 with zeroed options:
   `NIMIS_MAGNA` from the hard ceiling, with the piscina high-water
   mark unchanged. No wraparound, and no 17 GB request to a dynamic
   piscina. (T10 `_limes_durus_probare`.)

---

## Task T1: Headers (STOP: Fran reviews)

**Files:** Create `include/imago_forma.h`, `include/imago_jpeg.h`,
`include/imago_png_lector.h`, `lib/imago_jpeg.worklog.md`. Modify
`include/imago.h` (additions only) and `include/flatura.h` (additions
only).

**Interfaces.** Produces the following; T2–T12 implement it. The
names are proposals for Fran's review.

- **`imago_forma.h`**
  - `ImagoForma`: `IMAGO_FORMA_IGNOTA` = 0, `_JPEG`, `_PNG`, `_HEIF`,
    `_AVIF`, `_WEBP`, `_GIF`, `_BMP`, `_TIFF`.
  - `ImagoForma imago_forma_agnoscere(constans i8* datum, i32
    mensura)`.
  - `constans character* imago_forma_titulus(ImagoForma)` returns
    "JPEG", "PNG", "HEIF", "AVIF", "WebP", "GIF", "BMP", "TIFF",
    "ignota".
  - `ImagoStatus` (D9):
    - `IMAGO_STATUS_BENE` = 0
    - `_TRUNCATUM`, `_SIGNUM_MALUM`, `_HUFFMAN_MALUM`, `_CRC_MALUM`,
      `_ADLER_MALUM`, `_NIMIS_DATORUM`
    - `_DATUM_MALUM`: broken deflate, bad filter type, palette index
      out of range
    - `_CAPUT_MALUM`: zero size, missing table, undefined component,
      bad IHDR combination
    - `_NIMIS_MAGNA`, `_NON_SUSTENTATUM`, `_FORMA_NON_DECODIFICATA`,
      `_FORMA_IGNOTA`, `_MEMORIA`, `_FILUM`
    
    Plus `constans character* imago_status_titulus(ImagoStatus)`.
  - Quirk flags (`i32` bits):
    - `IMAGO_NOTA_OCTETI_ERRANTES`
    - `IMAGO_NOTA_SINE_FINE` (no EOI / IEND)
    - `IMAGO_NOTA_POST_FINEM`: data after EOI, IEND or the zlib
      stream
    - `IMAGO_NOTA_CRC_ACCESSORII`
  - `ImagoSegmentum { i32 genus; i32 positus; i32 longitudo; }`.
    `genus` is the JPEG marker's second byte (0xE1…), or the PNG
    chunk type packed big-endian. `positus` is the payload offset in
    `datum`; the payload is never copied.
  - `ImagoOptiones { i32 scala; i32 pixela_maxima; i32
    latus_maximum; b32 segmenta; }`. All-zero means scale 1, no
    caller limit (the hard ceiling still applies) and no index. A
    `scala` outside {0,1,2,4,8} → `NON_SUSTENTATUM`. PNG accepts only
    1 (scaled PNG is not in the spec).
  - `ImagoRelatio`, filled on success and on refusal:
    - `ImagoStatus status; ImagoForma forma; constans character*
      causa;` (the variant, e.g. "JPEG arithmeticus", or "")
    - `i32 latitudo, altitudo;` (output at this scale)
    - `i32 latitudo_plena, altitudo_plena;`
    - `i32 notae; i32 octeti_errantes;`
    - `ImagoSegmentum* segmenta; i32 segmenta_numerus;`
    - `i32 versio;`
  - `ImagoFascia { constans i8* pixela; i32 linea_prima; i32 lineae;
    i32 latitudo; }`: RGBA8 straight alpha, stride latitudo·4. Valid
    until the next band call.
  - `#define IMAGO_DECODIFICATOR_VERSIO 1` (D13) and
    `#define IMAGO_PIXELA_LIMES_DURUS 536870912`.
- **`imago_jpeg.h`** (type `ImagoJpeg`, opaque)
  - `ImagoStatus imago_jpeg_caput(constans i8* datum, i32 mensura,
    constans ImagoOptiones*, ImagoRelatio*)`: up to SOF only, no
    allocation, `segmenta` left NIHIL.
  - `ImagoJpeg* imago_jpeg_aperire(constans i8* datum, i32 mensura,
    constans ImagoOptiones*, Piscina*, ImagoRelatio*)`: NIHIL on
    refusal. Progressive reads every scan here. The decoder keeps the
    `ImagoRelatio*`.
  - `b32 imago_jpeg_fascia(ImagoJpeg*, ImagoFascia*)`: VERUM while
    bands remain. FALSUM at the end (status BENE) or on refusal
    (status set).
  - `ImagoStatus imago_jpeg_decodere(constans i8* datum, i32 mensura,
    constans ImagoOptiones*, Piscina*, Imago*, ImagoRelatio*)`: a
    whole image, as a loop over bands.
- **`imago_png_lector.h`**: the same four with `imago_png_lector_`
  and type `ImagoPngLector`.
- **`imago.h`** (additions only)
  - `ImagoFructus` gains a last member `ImagoStatus status;`. Step 1
    first checks that no caller initialises it positionally.
  - `ImagoFructus imago_caricare_optionibus(constans i8* datum, i32
    mensura, constans ImagoOptiones*, Piscina*, ImagoRelatio*)`.
  - `ImagoStatus imago_caput(constans i8* datum, i32 mensura,
    ImagoRelatio*)`.
  - `ImagoLector` (opaque) — `ImagoLector* imago_lectorem_aperire(...)` (same parameters as
    `_optionibus`), and `b32 imago_lector_fascia(ImagoLector*,
    ImagoFascia*)`. No close: the piscina owns everything. This is a
    deliberate departure from the spec's "open / band / close".
  - Doc comment: no more BMP/TGA (§I).
- **`flatura.h`** (additions only)
  - `FlaturaStatus` gains, at its end, `FLATURA_STATUS_NIMIS`,
    `FLATURA_STATUS_ZLIB_FRACTA` and `FLATURA_STATUS_ADLER_FRACTA`.
  - `FlaturaStatus flatura_zlib_inflare_in(constans i8* datum, i32
    mensura, i8* destinatio, i32 capacitas, i32* scripta, i32*
    consumpta, Piscina* piscina)`:
    - writes never beyond `capacitas`
    - `NIMIS` if the stream wants more
    - `INCOMPLETUS` if it ends early
    - `consumpta` = bytes through the Adler trailer
    - `piscina` holds only tables and scratch
  - `i32 flatura_adler32(constans i8* datum, i32 mensura)`.

- [ ] **Step 1: Measure.**
  - File the parcum and opera T1–T12.
  - Close AUDIENDA 1–2 with djpeg alone. Is `djpeg` default ==
    `djpeg -dct int` byte for byte on the 4 repo JPEGs? Does
    `-scale 1/2` differ from full scale reduced by an exact 2×2 box?
    A difference shows reduced IDCTs.
  - Grep every positional initialiser of `ImagoFructus`.
  - Read `lib/git.c:265-340` (the private zlib + Adler). It stays
    as it is: moving it onto the new entry is a later desideratum.
  - Record everything in the worklog.
- [ ] **Step 2: Draft the headers.** Head comments: why integer-only
  (D3), the strictness line verbatim (D9), the band lifetime rule,
  and USUS blocks.
- [ ] **Step 3: Check.** `./silva/examen.sh`,
  `./silva/formator.sh -vitia`, and `./oratio/vocabula.sh -nova` on
  the new paths. Glossary entries for any refused word (likely
  `jpeg`, `png`, `huffman`, `adler`, `heif`, `avif`, `webp`). Each
  header compiles alone.
- [ ] **Step 4: STOP. Show Fran all five headers.** Commit them,
  with both specs and this plan, after approval.

---

## Task T2: `imago_forma`

**Files:** Create `lib/imago_forma.c`,
`probationes/probatio_imago_forma.c`.

**Interfaces:** Consumes T1. Produces the two `_agnoscere`/`_titulus`
calls and `imago_status_titulus` for every later task.

- [ ] **Step 1: Measure.** `bin/aedilis --partes` closure of the
  empty header. Note the ISO-BMFF box layout: size(4) `ftyp`(4)
  major brand(4) minor(4) compatible brands…
- [ ] **Step 2: Write the failing tests.**
  - `_signa_probare`, with hand-built byte arrays:
    - `FF D8 FF E0` → JPEG
    - the 8-byte PNG signature → PNG
    - `ftyp` major `heic` → HEIF, and major `mif1` with compatible
      `heic` → HEIF
    - `avif` → AVIF, `avis` → AVIF
    - `RIFF????WEBP` → WEBP
    - `GIF87a` and `GIF89a` → GIF
    - `BM` → BMP
    - `II*\0` and `MM\0*` → TIFF
    - `FF D8` alone (2 bytes) → IGNOTA
  - `_breves_probare`: mensura 0, 1, 3 and 7 never read past the
    end. The input sits at the end of a piscina block followed by a
    canary byte, and the canary's value never changes the answer.
  - `_tituli_probare`: every enum value has a non-empty title;
    status titles are distinct.
  - `_partes_probare`: the closure of `imago_forma` holds no
    `imago_jpeg`, `imago_png_lector` or `stb`. Run through
    `bin/aedilis --partes` from the test, like existing closure tests
    (Step 1 finds one, or this check moves to a gate line).
- [ ] **Step 3: Run** `./compile_tests.sh imago_forma` → FAIL (no
  lib).
- [ ] **Step 4: Implement.** Brands are checked in major and in the
  compatible list (within the box's declared size and within
  mensura). A HEIF brand wins over `mif1` alone; `mif1` alone → HEIF.
- [ ] **Step 5: Run** → PASS. Plants: `avif` mapped to HEIF
  (→ `_signa_probare` red); the length check removed on `BM`
  (→ `_breves_probare`). Restore; worklog. Commit.

---

## Task T3: Bounded zlib inflate in `flatura`

**Files:** Modify `lib/flatura.c`, `probationes/probatio_flatura.c`,
and `lib/flatura.worklog.md` (create it if absent).

**Interfaces:** Consumes T1's `flatura.h` additions. Produces
`flatura_zlib_inflare_in` and `flatura_adler32` for T4.

- [ ] **Step 1: Measure.** Read `_flatura_inflare_internus` and
  `FlaturaOutput` (`lib/flatura.c:755-900`). The plan's approach:
  - a `limes` member on `FlaturaOutput`
  - `_flatura_output_scribere` sets a sticky overflow flag instead
    of growing when `limes` is set
  - the window reads from the output itself when bounded (it is
    contiguous)
  - the zlib wrapper (CMF/FLG, FCHECK, FDICT refused) and the Adler
    trailer around it
  
  If the inflate loop cannot stop cleanly on the flag, re-slice and
  show Fran.
- [ ] **Step 2: Write the failing tests** in `probatio_flatura.c`, as
  new sections:
  - `_zlib_reditus_probare`: `flatura_deflare` output at each level,
    wrapped by hand (CMF/FLG + Adler) in the test. Exact output; `scripta` =
    length; `consumpta` = stream length; trailing bytes after the
    stream are left unconsumed.
  - `_zlib_limes_probare`: capacity one byte short → `NIMIS`, with
    no byte written past `capacitas` (canary). Capacity exact → OK.
    A truncated stream → `INCOMPLETUS`.
  - `_zlib_capitis_probare`: CM = 7, FCHECK wrong, FDICT set →
    `ZLIB_FRACTA`. One bit flipped in the Adler trailer →
    `ADLER_FRACTA`.
  - `_adler_probare`: "Wikipedia" → 0x11E60398; empty → 1; 1 MB of
    0xFF matches a direct (slow) mod-65521 sum in the test.
- [ ] **Step 3: Run** `./compile_tests.sh flatura` → FAIL (undefined
  `flatura_zlib_inflare_in`).
- [ ] **Step 4: Implement.** Adler with the 5552-byte block rule.
  `flatura_inflare` behaviour unchanged: its existing sections stay
  green untouched.
- [ ] **Step 5: Run** → PASS. Plants: limit checked after writing
  (→ `_zlib_limes_probare` red, canary); Adler not compared
  (→ `_zlib_capitis_probare`). Restore; worklog. Commit.

---

## Task T4: PNG decoder, non-interlaced

**Files:**
- Create `lib/imago_png_lector.c`,
  `probationes/probatio_imago_png_lector.c`.
- Create `probationes/fixa/imago_png/generare.sh` and its outputs.

**Interfaces:** Consumes T1–T3. Produces the four
`imago_png_lector_*` calls (Adam7 refused as `NON_SUSTENTATUM` until
T5).

- [ ] **Step 1: Measure.**
  - `magick -version`. Write `generare.sh`: it makes every legal
    (colour type × bit depth), plus tRNS variants for types 0, 2 and
    3, at 13×7 (odd, so sub-byte rows end mid-byte), from one
    synthetic source drawn by magick (gradient plus noise with a
    fixed seed).
  - For each fixture, `magick x.png -depth 8 RGBA:x.rgba` is the
    frozen golden.
  - Check what magick does to 16-bit (high byte or rounding). If it
    rounds, the 16-bit golden is made by `-depth 16 RGBA:` and taking
    the high byte in the generator. The spec's rule (high byte) wins.
  - State the fixture bytes.
- [ ] **Step 2: Write the failing tests:**
  - `_matrix_probare`: every fixture == its golden, byte for byte.
  - `_crc_probare`, each fixture poisoned by one bit:
    - IHDR CRC → `CRC_MALUM`
    - IDAT CRC → `CRC_MALUM`
    - the IEND CRC → `CRC_MALUM`, with the clean IEND CRC asserted
      to be `0xAE426082`
    - a `tEXt` CRC → image decoded + `IMAGO_NOTA_CRC_ACCESSORII`
  - `_adler_probare`: Adler bit flipped → `ADLER_MALUM`.
  - `_inflatio_probare`: an IDAT re-deflated with one extra byte →
    `NIMIS_DATORUM`; one byte short → `TRUNCATUM`.
  - `_capitis_probare`, each refused by name:
    - an unknown critical chunk `ABCD` → `NON_SUSTENTATUM`
    - an unknown ancillary `abCD` → skipped
    - bit depth 16 on palette, colour type 5, width 0, IDAT before
      IHDR → `CAPUT_MALUM`
    - filter type 5 → `DATUM_MALUM`
  - `_tabula_colorum_probare` (Review Focus 4):
    - index ≥ PLTE length → `DATUM_MALUM`
    - tRNS longer than PLTE → `CAPUT_MALUM`
    - PLTE in type 2 ignored (decodes == golden)
  - `_quirks_probare`: bytes after IEND → `POST_FINEM`; no IEND but
    complete IDAT → `SINE_FINE`.
  - `_segmenta_probare`: a fixture with `iCCP`, `eXIf`, `gAMA`,
    `sRGB`, `tEXt`, `iTXt` (magick `-set`, or hand-inserted with CRCs
    by the generator) lists each with the right `positus`/`longitudo`.
    `segmenta` = 0 in options → NIHIL.
  - `_fasciae_probare`: concatenated bands == whole decode. Bands are
    ≤ 16 rows; `linea_prima` runs 0, 16, …
  - `_caput_probare`: `imago_png_lector_caput` gives IHDR dims with
    the piscina untouched.
  - `_stb_collatio_probare` (temporary, deleted in T12): the repo's
    8 PNGs == `imago_caricare_ex_memoria` (stb today), exact.
- [ ] **Step 3: Run** `./compile_tests.sh imago_png_lector` → FAIL.
- [ ] **Step 4: Implement.**
  - The chunk walk checks length ≤ remaining before the CRC.
  - IDAT payloads are concatenated into one piscina buffer (≤ input
    size).
  - The expected size is h·(1 + ⌈w·channels·depth/8⌉), computed in
    i64.
  - Inflate with `flatura_zlib_inflare_in`. Unfilter in place,
    expanding into RGBA rows a band at a time.
  - Low bit depths for gray are scaled (1→×255, 2→×85, 4→×17).
    16 → high byte.
- [ ] **Step 5: Run** → PASS. Plants:
  - Paeth tie order changed (→ `_matrix_probare`)
  - ancillary bit ignored (→ `_crc_probare`)
  - palette index unchecked (→ `_tabula_colorum_probare`, canary)
  - band `linea_prima` off by one (→ `_fasciae_probare`)
  
  Restore; worklog. Commit.

---

## Task T5: PNG Adam7, round trip

**Files:** Modify `lib/imago_png_lector.c`,
`probationes/probatio_imago_png_lector.c`, `generare.sh` (Adam7 set).

**Interfaces:** Consumes T4. Produces nothing new: Adam7 is no longer
refused.

- [ ] **Step 1: Measure.** The Adam7 pass geometry (start and step
  per pass). Expected size summed over the 7 passes, empty passes
  contributing 0 bytes (no filter byte). `magick -interlace PNG` for
  the whole matrix.
- [ ] **Step 2: Write the failing tests:**
  - `_adam7_probare`: every interlaced fixture == the golden of its
    non-interlaced twin.
  - `_adam7_minimae_probare` (Review Focus 1): 1×1, 3×2 and 1×9
    interlaced (passes with no pixels) decode == golden.
  - `_reditus_probare`: `imago_png_codificare` of 5 synthetic images
    (alpha 0, 1 and 255; 1×1; 257×3) decodes back exactly.
  - `_adam7_fasciae_probare`: an interlaced file yields one band, the
    whole image.
- [ ] **Step 3: Run** → FAIL (`NON_SUSTENTATUM` on interlaced).
- [ ] **Step 4: Implement.** Unfilter each pass with its own row
  width, then scatter into the RGBA image.
- [ ] **Step 5: Run** → PASS. Plants: empty pass given a filter byte
  (→ `_adam7_minimae_probare`); pass 6 start column 0
  (→ `_adam7_probare`). Restore; worklog. Commit.

---

## Task T6: JPEG markers, Huffman, baseline 4:4:4 and grayscale, bit exact

**Files:**
- Create `lib/imago_jpeg.c`, `probationes/probatio_imago_jpeg.c`.
- Create `probationes/fixa/imago_jpeg/fontes.py`, `generare.sh`, the
  scan scripts and the outputs.

**Interfaces:** Consumes T1, T2. Produces the four `imago_jpeg_*`
calls for 1-component and 3-component 1×1-sampled frames. Other
samplings are refused as `NON_SUSTENTATUM` until T7.

- [ ] **Step 1: Measure.**
  - `fontes.py` (stdlib, run `python3 -I`, deterministic) writes two
    PPMs and their PGM twins:
    - `gradus` 96×64: smooth gradients plus seeded noise, so
      photograph-like Huffman load
    - `margines` 75×53: hard edges, 1-px lines and glyph-like blocks;
      odd size, so MCU padding on both axes
  - `generare.sh` runs `cjpeg` over the matrix of spec §V.1:
    - subsampling `-sample` 1x1, 2x1, 2x2, 1x2
    - `-quality` 50 and 95
    - with and without `-restart 1`
    - `-grayscale`
    - `-optimize`
    - progressive default and `progressivus_sa.txt`
    - `sequentialis_separatus.txt` (one scan per component)
    - `-restart 7B`
    - 1×1, 1×17 and 17×1 sources in every subsampling
    
    Plus the refusal files (`-arithmetic`, `-precision 12`, a CMYK
    from `magick -colorspace CMYK`). Goldens are `djpeg -dct int -ppm`
    and `-scale 1/2, 1/4, 1/8`.
  - Also a Python marker listing (independent of our code) of the 4
    repo JPEGs, frozen as `segmenta.tsv`.
  - State the fixture bytes. This task's tests use only the 1x1 and
    grayscale subset; later tasks turn on the rest.
  - If bit-exactness turns out to need libjpeg-turbo's source (not
    only the published islow algorithm and JFIF tables), STOP and ask
    Fran for a read-only clone (see the handoff question).
- [ ] **Step 2: Write the failing tests:**
  - `_plena_444_probare`: every 4:4:4 and grayscale sequential
    fixture (q50/q95, restart or not, `-optimize`) == the djpeg PPM,
    byte for byte (D11). Gray is compared against the PGM, replicated.
  - `_recusationes_probare`, each with its status and `causa`:
    - arithmetic → `NON_SUSTENTATUM` "arithmeticus"
    - 12-bit → "praecisio"
    - CMYK (4 components) → "componentes"
    - SOF3 and SOF5 (hand-edited marker byte) → "sine damno" /
      "hierarchicus"
    - scan before frame, undefined component in SOS → `CAPUT_MALUM`
    - DHT with 300 codes (over-subscribed) → `HUFFMAN_MALUM`
    - a code absent from the table (hand-poisoned entropy byte)
      → `HUFFMAN_MALUM`
  - `_impletio_probare` (Review Focus 3): 5 extra `FF` before every
    marker → identical pixels, `notae` = 0.
  - `_restitutio_mala_probare` (Review Focus 3): RST2/RST3 swapped →
    `SIGNUM_MALUM`; one RST removed → `SIGNUM_MALUM`.
  - `_quirks_probare`:
    - EOI removed → image + `SINE_FINE`
    - 100 bytes after EOI → `POST_FINEM`
    - 3 stray bytes between two APPn → `OCTETI_ERRANTES`,
      `octeti_errantes` = 3
    - entropy data cut mid-scan → `TRUNCATUM`
  - `_segmenta_probare`: the repo JPEGs' APPn/COM list == `segmenta.tsv`.
  - `_caput_probare`: `imago_jpeg_caput` dims, components and
    progressive flag for all fixtures, with the piscina untouched.
- [ ] **Step 3: Run** `./compile_tests.sh imago_jpeg` → FAIL.
- [ ] **Step 4: Implement.**
  - The marker walk records segments.
  - DQT 8/16-bit, multiple DHT, DRI, SOF0/1, SOS.
  - Bit reader with byte unstuffing that stops at a marker (it feeds
    zeros past it, but a block that consumes them is `TRUNCATUM`).
  - Huffman: canonical codes with a 9-bit lookahead table plus a
    slow path.
  - Dequantise in natural order.
  - islow IDCT (CONST_BITS 13, PASS1_BITS 2, the published
    Loeffler–Ligtenberg–Moschytz factorisation, range limit).
  - JFIF YCbCr→RGB with SCALEBITS 16 tables.
  - Each band is one MCU row.
- [ ] **Step 5: Run** → PASS. Plants:
  - IDCT descale off by one bit (→ `_plena_444_probare`)
  - predictor not reset at RST (→ restart fixtures red)
  - RST order unchecked (→ `_restitutio_mala_probare`)
  - SOF9 falls through to baseline (→ `_recusationes_probare`): this
    is the anti-goal `alioquin`
  
  Restore; worklog. Commit.

---

## Task T7: JPEG subsampling, fancy upsampling, bands, repo files

**Files:** Modify `lib/imago_jpeg.c`, `probationes/probatio_imago_jpeg.c`.

**Interfaces:** Consumes T6. Produces sequential decode for all four
samplings; this is what T9 scales.

**Added 2026-12-01 (Fran: "if we can reasonably decode the jpeg file its
probably better to do so"):** default Huffman tables. A scan that needs a
DC/AC table slot never defined by DHT gets the JPEG standard's Annex K
tables (typed in from the standard), as libjpeg does for Motion JPEG
(`std_huff_tables`). This replaces T6's "tabula Huffman absens"
CAPUT_MALUM refusal, and sets the new flag `IMAGO_NOTA_TABULAE_PRAEFINITAE`
(0x10, `imago_forma.h`; Fran approved the header addition 2026-12-01). A
missing **quantisation** table stays CAPUT_MALUM:
there is no convention for that. Test `_tabulae_praefinitae_probare`:
every DHT stripped from a 4:4:4 q75 fixture (cjpeg without `-optimize`
writes exactly the Annex K tables) decodes == the djpeg golden of the
unstripped file, with `notae & IMAGO_NOTA_TABULAE_PRAEFINITAE` set; the
unstripped file has notae 0.

- [ ] **Step 1: Measure.**
  - Which upsampler djpeg 3.0.3 uses for h1v2 (4:4:0): fancy or
    replicate. Compare a 1x2 fixture's chroma against both by a quick
    Python model.
  - h2v2 fancy needs the chroma rows above and below: decide the
    band lag (one MCU row) and state the peak.
- [ ] **Step 2: Write the failing tests:**
  - `_plena_subsampling_probare`: every 2x1, 2x2 and 1x2 sequential
    fixture == djpeg, byte for byte (or the ledgered tolerance, D11).
  - `_minimae_probare` (Review Focus 1): 1×1, 1×17 and 17×1 in every
    subsampling == djpeg.
  - `_scansiones_separatae_probare` (Review Focus 2): the
    one-scan-per-component file and the `-restart 7B` file == djpeg.
  - `_adobe_rgb_probare`: a 3-component file with APP14 transform 0
    (cjpeg `-rgb`) == djpeg.
  - `_fasciae_probare`: concatenated bands == whole decode. The band
    height is 8·v_max, and the last band is short.
  - `_reposita_probare`: `assumptio.jpg`, `christus_sculptus.jpg` and
    `vindex-screenshot.jpg` == djpeg. The PPMs would be ~27 MB
    (`vindex` alone 24 MB), so the frozen golden is the SHA-256 of
    the djpeg pixel bytes (`generare.sh` writes `reposita.tsv`),
    compared through `sha256_friare` (`include/friatio.h`).
  - `_stb_collatio_probare` (temporary, deleted in T12): the same
    files against stb. The max channel delta and the count of
    differing samples are printed and stated in the worklog. Asserted
    ≤ the measured value + 0, frozen.
- [ ] **Step 3: Run** → FAIL (`NON_SUSTENTATUM` on 2x2).
- [ ] **Step 4: Implement.**
  - h2v1 and h2v2 fancy (triangle weights 3:1, with libjpeg's
    alternating bias for h2v2), h1v2 per Step 1.
  - Edge columns and rows replicate.
  - Non-interleaved scans walk ⌈cw/8⌉ × ⌈ch/8⌉ blocks.
- [ ] **Step 5: Run** → PASS. Plants:
  - h2v2 bias constant (→ `_plena_subsampling_probare`)
  - non-interleaved scans use MCU-padded counts
    (→ `_scansiones_separatae_probare`)
  - last-column replication off (→ `_minimae_probare`)
  
  Restore; worklog. Commit.

---

## Task T8: Progressive JPEG

**Files:** Modify `lib/imago_jpeg.c`, `probationes/probatio_imago_jpeg.c`.

**Interfaces:** Consumes T7. Produces SOF2 at full scale. The
coefficient store is shaped so T9 can shrink it.

- [ ] **Step 1: Measure.** The scan script of
  `exaltation-of-the-cross.jpg` (count the scans and Ss/Se/Ah/Al via
  the marker listing), and cjpeg's default progressive script.
  Decide the store layout: a per-component `s16` array of `k`
  coefficients per block, with k = 64 at full scale.
- [ ] **Step 2: Write the failing tests:**
  - `_progressivus_probare`: the default-script and
    `progressivus_sa.txt` fixtures, all subsamplings and restart
    variants, == djpeg byte for byte.
  - `_exaltatio_probare`: `exaltation-of-the-cross.jpg` == the djpeg
    SHA-256, plus a stb collation inside `_stb_collatio_probare`.
  - `_progressivus_mali_probare`:
    - a DC refinement scan before the first DC scan, and Ss > Se →
      `CAPUT_MALUM`
    - an AC scan with two components → `CAPUT_MALUM` (the standard
      forbids it)
    - an EOB run crossing a restart → `HUFFMAN_MALUM` or
      `SIGNUM_MALUM`, whichever is the honest name (ruled in the
      ledger)
  - `_progressivus_fasciae_probare`: bands == whole. The piscina
    high-water mark after `aperire` = store + tables, stated.
- [ ] **Step 3: Run** → FAIL (`NON_SUSTENTATUM` on SOF2).
- [ ] **Step 4: Implement.**
  - DC first and refine, AC first (EOBRUN) and refine (correction
    bits, ZRL, EOBRUN).
  - Coefficients outside a component's kept set (T9) are decoded and
    dropped; at full scale none are dropped.
- [ ] **Step 5: Run** → PASS. Plants: AC refinement skips the
  correction bit on zero history (→ `_progressivus_probare`); EOBRUN
  not reset at RST (→ restart variants). Restore; worklog. Commit.

---

## Task T9: Scaled decode 1/2, 1/4, 1/8

**Files:** Modify `lib/imago_jpeg.c`, `probationes/probatio_imago_jpeg.c`.

**Interfaces:** Consumes T7, T8. Produces `ImagoOptiones.scala` for
JPEG.

- [ ] **Step 1: Measure.**
  - Write the reduced IDCTs, each taking the top-left n×n
    coefficients (D4: no extra coefficients):
    - 4×4
    - 2×2
    - 1×1 (DC/8 + 128, descaled)
  - Per component, output side = min(8, (8/s)·(h_max/h)), so 4:2:0
    chroma at 1/2 is a full 8×8 IDCT and no upsampling is needed.
    Upsampling applies only where the chroma side is still smaller
    than luma's.
  - State, per sampling × scale, which IDCT each component uses.
  - Progressive store: k = side², per component.
- [ ] **Step 2: Write the failing tests:**
  - `_scala_dimensiones_probare`: every fixture at 1/2, 1/4 and 1/8
    gives ⌈w/s⌉ × ⌈h/s⌉ == the djpeg golden's size.
  - `_scala_arca_probare` (primary oracle): our scaled output vs our
    full-scale output reduced by an exact s×s box (partial edge boxes
    average their pixels). Max channel delta and mean are measured,
    then frozen as constants with a ledgered ruling.
  - `_scala_djpeg_probare` (secondary): vs `djpeg -scale 1/s` within
    a looser measured, frozen tolerance.
  - `_scala_progressivus_probare`: the same three on progressive
    fixtures. The store high-water mark at 1/8 ≈ 2 B × blocks (DC
    only), stated.
  - `_scala_reposita_probare`: `vindex-screenshot.jpg` at 1/8 =
    475×272 and within the primary tolerance.
- [ ] **Step 3: Run** → FAIL (`NON_SUSTENTATUM` on scala 2).
- [ ] **Step 4: Implement.** The reduced IDCTs are integer, built
  from the islow constants restricted to n points. Their derivation
  goes in the worklog (and in a head comment, since it is our own and
  not libjpeg's).
- [ ] **Step 5: Run** → PASS. Plants: 1/8 DC without the +128 level
  shift (→ `_scala_arca_probare`); chroma side not capped at 8
  (→ `_scala_dimensiones_probare` or a crash caught by
  `CREDO_NON_RUIT`). Restore; worklog. Commit.

---

## Task T10: Hostile input, memory, speed

**Files:** Create `probationes/probatio_imago_hostilis.c` and
`probationes/probatio_imago_velocitas.c`. Benchmark-class: Step 1
checks how `probatio_flatura_benchmark.c` is kept out of the gates,
and does the same.

**Interfaces:** Consumes T5, T9. Produces nothing new; fixes found
go into the decoders, each with its own red→green section.

- [ ] **Step 1: Measure.**
  - Can this suite build with `-fsanitize=address` through
    `vexilla` / the test runner? If not, rule it out in the ledger
    and lean on canaries plus `CREDO_NON_RUIT`.
  - A test helper `_jpeg_planum_scribere(latitudo, altitudo,
    subsampling, Piscina*)` emits a valid baseline JPEG of any size
    with Annex K tables and all-zero AC (DC steps per MCU). That is
    how the 8064×6048 memory fixture exists without a 48 MP file in
    the repo.
- [ ] **Step 2: Write the failing tests:**
  - `_truncatio_probare`: for one small JPEG of each kind (baseline,
    progressive, restart, gray) and one PNG of each colour type, every
    prefix length 0…mensura−1 gives either an image or a typed status.
    Never a fault (`CREDO_NON_RUIT`), never a hang
    (`CREDO_NON_PENDET`, 2 s). The input is placed at the end of its
    allocation with a canary after it.
  - `_corruptio_probare`: the same files, every offset × {0x00, 0xFF,
    byte^0x01, byte^0x80}.
  - `_mutatio_probare`: 20 000 seeded random mutations per format
    (`sors`, seeds printed and listed in the test so a failure
    replays).
  - `_mendacia_probare`: a header of 65535×65535 with no data, and a
    real fixture with `pixela_maxima` below its size → refused before
    allocation (high-water mark unchanged).
  - `_limes_durus_probare` (Review Focus 5): 65535×65535 with zeroed
    options → `NIMIS_MAGNA`, high-water mark unchanged.
  - `_memoria_probare`: high-water marks for 4032×3024 and 8064×6048
    planum JPEGs at each scale, whole image and bands. Asserted
    against §II.4's formulas computed in the test (within 5% + the
    table overhead). The numbers are printed and copied into the
    worklog and into spec §II.4 as stated values.
  - In `probatio_imago_velocitas.c`: a 4032×3024 textured JPEG is
    made at run time with cjpeg into the credo area. If cjpeg is
    absent: "omissum", exit 0. Time ours vs stb at full scale and
    ours at 1/8; assert ours ≤ 1.5 × stb (D12). Numbers go in the
    worklog.
- [ ] **Step 3: Run.** The fuzz sections are expected to find
  something. Each finding gets a minimal reproducer section in the
  owning suite (born red), then a fix.
- [ ] **Step 4: Fix.** Report each fix in the Executed note.
- [ ] **Step 5: Run** → PASS. Plant: the length check removed from
  the PNG chunk walk (→ `_truncatio_probare`, canary or fault caught).
  Restore; worklog. Commit.

---

## Task T11: The sweep (D14)

**Files:** Create `build/adiutoria/imago_collatio.c`, a one-off that
is not committed. Its output goes in `lib/imago_jpeg.worklog.md` and
the ledger.

**Interfaces:** Consumes everything so far, plus stb through
`imago_caricare_ex_memoria`. Produces the disagreement list that T12
needs.

- [ ] **Step 1: Measure.** List the sources:
  - every `*.png`, `*.jpg` and `*.jpeg` in `git ls-files`, including
    the fixa
  - every massa in `~/.rhubarb/*.volumen` whose bytes
    `imago_forma_agnoscere` names JPEG or PNG
  - every image embedded in a GLB massa (through `statua_glb`'s own
    buffer-view walk: Step 1 finds the call)
  
  **The volumes are copied to the scratchpad first and only the
  copies are opened.**
- [ ] **Step 2: Run** the one-off. For each image, both decoders: (a)
  refused by one only; (b) size differs; (c) pixels differ beyond
  the T7 stb tolerance. Formats other than JPEG/PNG found inside a
  GLB are listed separately (AUDIENDA 6).
- [ ] **Step 3: Rule** on every line in the ledger. "Ours refuses, stb
  accepts" is expected for malformed files: each one is named and
  shown to Fran, because a refused GLB texture means a model
  stops loading.
- [ ] **Step 4: STOP if any line needs Fran** (a model that would stop
  loading). Otherwise, Executed note. No commit beyond the worklog.

---

## Task T12: `imago.h` rewired, stb deleted

**Files:**
- Modify `lib/imago.c`. It becomes dispatch only:
  `imago_forma_agnoscere` → `imago_jpeg_*` / `imago_png_lector_*`,
  and `ex_file` reads through `filum`.
- Delete `vendor/stb_image.h`.
- Update every file in spec §I "stb mentioned elsewhere".
- Remove the `_stb_collatio_probare` sections.
- Create `probationes/probatio_imago_caricare.c`.

**Interfaces:** Consumes everything. Produces the four old calls on
the new decoders, plus `imago_caricare_optionibus`, `imago_caput`
and `imago_lectorem_aperire` / `imago_lector_fascia`.

- [ ] **Step 1: Measure.**
  - Re-run the caller grep across every subsystem (`lib`, `tools`,
    `saltuarius`, `tessera`, `briar`, `apps`, `probationes`). Record
    it, and diff it against spec §I.
  - Read `tools/linux/porta_linux.sh` and the `exspectata_*.txt`
    files (AUDIENDA 5) to see what the stb symbol lines pin.
  - Record each caller suite's status today.
- [ ] **Step 2: Write the failing tests** in
  `probatio_imago_caricare.c`:
  - `_dispatch_probare`: a PNG fixture and a JPEG fixture through
    `imago_caricare_ex_memoria` == their decoder's own output.
    `status` BENE; `relatio.versio` == `IMAGO_DECODIFICATOR_VERSIO` (D13).
  - `_heif_probare`: a hand-built `ftyp heic` buffer →
    `successus` FALSUM, `status` `FORMA_NON_DECODIFICATA`, and the error
    chorda contains "HEIF".
  - `_ignota_probare`: 16 random bytes → `FORMA_IGNOTA`.
  - `_ex_file_probare`: the file path == the memory path. A missing
    path → `FILUM`, with the path in the error.
  - `_mensuras_probare`: `imago_mensuras_ex_memoria` on a JPEG and a
    PNG == the header dims, with no allocation.
  - `_lector_probare`: `imago_lectorem_aperire` with scala 4 on a
    JPEG yields bands that concatenate to `imago_caricare_optionibus`
    with scala 4.
  - `_partes_probare`: `bin/aedilis --partes` on a test that loads
    images shows no `stb_image` (sqlite/bearssl may remain).
  - `_integra_probare`: no `f32`, `f64`, `float`, `double` or
    `math.h` in the three decoder `.c` files (read through `filum` in
    the test; D3).
- [ ] **Step 3: Run** → FAIL (status member absent from old path /
  HEIF says "stb" reason).
- [ ] **Step 4: Implement the rewire.** Then:
  - delete stb and update the §I mention list (`briar_struere.sh`,
    `briar/compile_probationes.sh`, linux files, `exclusiones.txt`,
    `vendor/unitas.stml`, both `.interrogationes.stml`, `MAP.txt:238`,
    `icones.h`, `scrinium.c`)
  - rebuild every caller tool (`statua_glb` users, briar, icones,
    saltuarius, tessera musivum/effigies, pictor)
- [ ] **Step 5: Run every caller suite** of §I and spec §V.5. A golden
  that moves (a stb→ours JPEG rounding difference, predicted by
  T11) is re-blessed only after `-imago` + Read of the diff, and each
  move is ledgered. Plants: dispatch sends PNG to the JPEG decoder
  (→ `_dispatch_probare`). Restore; worklog. MAP.txt 9.2 updated
  (decoders in-house). Commit; `./tools/portae_debitae.sh` clean.

---

## Executed

(One note per task, appended as each task closes.)
- **T1 (42c246d2c):** five headers, Fran approved as drafted. AUDIENDA 1–2
  closed by measurement (djpeg default == `-dct int`; `-scale 1/2` uses
  `jpeg_idct_4x4`, max delta 11 / mean 0.36 against a 2×2 box). Renamed
  coinages: `IMAGO_DECODIFICATOR_VERSIO`, `IMAGO_STATUS_FORMA_NON_DECODIFICATA`.
  Glossary: `decodificator` and 7 format abbreviations. `lib/imago.c` sets
  `ImagoFructus.status` on its stb paths. Rulings:
  - **T2 must restore `<aedilis corpus="lib/imago_forma.c"/>`.** It was
    removed because `imago.h` includes `imago_forma.h`, so every image
    caller's closure hit "corpus absens" in `generata`.
  - **Before each commissio, heal the speculum capsule**
    (`bin/fabrica sanare build/speculum/hospes/capsula_speculi_hospes.c`).
  
  `../libjpeg-turbo` 3.0.3 is cloned read-only.
- **T2:** `imago_forma` agnitio + tituli; corpus tag restored on
  `imago_forma.h`. Rulings:
  - `_partes_probare` runs `bin/aedilis lib/imago_forma.c --partes`
    itself and reads the TSV on stdout. No closure test existed, and
    build/aedilis manifests are gate-fresh only.
  - `--exitus` failed the footprint check (commissum tmp file).
  - BMP requires the 14-byte file header, not bare `BM`.
  - ftyp size 1/<16 = IGNOTA.

  Plants: avif->HEIF (signa red), BM length check removed (breves red).
- **T3:** `flatura_zlib_inflare_in` (bounded, no window: copies read the
  caller's buffer) + `flatura_adler32`; nuntium cases. Inflate core split
  into `_flatura_inflare_nucleus` (status) + the old wrapper, so
  `flatura_inflare` is unchanged. Rulings:
  - Grow only when not bounded (plant 1 exposed a NULL-piscina grow).
  - An extra real-zlib section (Python, dynamic + sync flush), since
    `flatura_deflare` emits fixed Huffman only and T4 meets libpng
    streams.
  - CINFO > 7 is refused too.

  Plants: limit `>=`->`>` (limes red: status/canary/scripta), Adler not
  compared (caput red). Found and parked, not fixed: `saltare_ad_byte`
  drops the whole bit buffer (park 01M8SEVRT62D).
- **T4:** `imago_png_lector` (aperire refuses everything, fascia only
  expands). Fixtures: 20,532 bytes (24 decodable + 13 hostile), 11
  sections green, 4 plants red. Rulings:
  - **Fixtures are written by Python (`fontes.py`), not drawn by magick.**
    magick is the oracle decoder only. The plan's magick-drawn source
    could not control type × depth × tRNS or hostile chunks; a hand
    writer plus an independent decoder keeps writer and oracle separate.
    m_rgba8 / m_p8 are still real libpng output.
  - The 16-bit golden is the high byte of `-depth 16 -endian MSB`
    (magick rounds; RGBA: 16 is little-endian by default).
  - Adam7 is also NON_SUSTENTATUM in caput until T5.
  - PLTE in types 0/4 and tRNS in 4/6 are ignored (pixels unaffected).
- **T5:** Adam7 (one geometry helper drives both size and walk; interlaced
  images are scattered at open into the single whole-image band, and
  decodere hands it over with no copy) + round trip. Fixtures: 29,494 bytes.
  15/15. Rulings:
  - Twins have no golden of their own: magick must decode each `_i` to
    the plain golden, or generation aborts.
  - Added a3x2_g1 (1-bit, sub-byte) to the tiny images.
  - T4's Adam7 refusal check became interlace 2 -> CAPUT_MALUM.

  Plants: empty pass + filter byte (only minimae red, as Review Focus 1
  predicts), pass 6 column 0 (adam7 red).
- **T6:** `imago_jpeg` markers + Huffman + islow + JFIF colour, 4:4:4 and
  gray bit exact vs djpeg on the first full run. Fixtures 1,295,816 bytes
  (whole V.1 matrix generated now; total with PNG 1.33 MB <= 2 MB). 7/7,
  4 plants red. Rulings:
  - Goldens stay plain PNM (fits the budget, diffable).
  - Missing DHT -> CAPUT_MALUM. libjpeg would install the Annex K tables
    (motion JPEG); phones never omit DHT.
  - Unsupported variants and limits are deferred to SOS, so the segment
    index and causa are complete on refusal; a deferred refusal wins
    over SOS validation (CMYK).
  - `_caput_probare` checks dims + status + causa. Component count and
    the progressive flag are not ImagoRelatio fields (T1 header).
  - 16-bit DQT > 32767 is not wrapped as libjpeg's SIMD build does.
- **T7:** subsampling + fancy upsampling (exact djpeg model: clamp
  neighbours to the real component size, fancy only when chroma width
  > 2 except h1v2), streaming vs full planes, separate scans, Annex K
  default tables + IMAGO_NOTA_TABULAE_PRAEFINITAE, repo JPEGs by SHA-256.
  15/15 on the first run. stb frozen at max delta 3. Rulings:
  - h1v2 = fancy (read from jdsample.c, not modelled in Python).
  - The last-column plant is not caught by minimae (cjpeg edge-replicated
    padding) but is caught by 4 other sections; no change.
  - The band lags one MCU row in streaming mode.
- **T8:** progressive (coefficient store s16 x 64, all scans at open, bands
  IDCT from the store, no full planes), strict scan-order history, EOB run
  across a restart -> HUFFMAN_MALUM. 18/18 bit exact incl. exaltation.
  Rulings:
  - progressivus_sa.txt rewritten (it equalled cjpeg's default script).
  - Added _prog_r1 fixtures.
  - exaltation joins `_reposita_probare` (no separate section).
  - No Annex K for progressive (libjpeg doesn't either).
  - Plant "EOBRUN not reset" replaced by "check removed" (equivalent).
  - DC-refine restart read-ahead bug found and fixed.
- **T9:** reduced IDCTs, our own (box-weighted n-point IDCT of the corner
  coefficients), mixed sides per axis, progressive store side² + a nonzero
  mask, tolerances frozen. 22/22.
  - Rulings:
    - The progressive store needs a 64-bit nonzero mask per block (AC
      refinement depends on it): 10 B per block at 1/8, not 2.
    - `_scala_djpeg_probare` is folded into `_scalas_probare`, which
      checks both oracles.
    - The 1/8 box tolerance includes vindex (49).
    - Box weights added after the oracle check showed the unweighted
      projection over-weighted AC.
  - Findings:
    - We beat djpeg on 4:2:2 / 4:4:0 at scale, because libjpeg's DCT
      scaling is square-only.
    - We equal djpeg exactly at 1/8 for 4:4:4 and gray.
  - TDD slip: implementation came before the tests; red was recovered
    against the pre-T9 decoder.
- **T10:** `probatio_imago_hostilis.c` (7 sections) +
  `probatio_imago_velocitas_benchmark.c` (outside the gates by suffix).
  The fuzz sweeps (every prefix, every offset x 4 values, PNG also with
  CRCs recomputed, 20,000 seeded mutations per format) found no crash
  and no over-read. They are also clean under a hand-built ASan + UBSan
  run of all three suites. Four real bugs found, each red first:
  - header lies allocated 1.6 GB (JPEG fixed by a 1 bit per block
    bound in the first scan, PNG by deflate's 1032:1 bound);
  - limit refusals allocated the decoder struct (fixed by a stack walk
    to SOF first);
  - a 65535² header with no data said TRUNCATUM (fixed: a deferred
    refusal wins at end of data);
  - a progressive file cut between scans decoded as an image (fixed:
    without EOI the image must be complete).

  Memory equals spec §II.4 + 13,872 B in all 32 cases; the numbers are
  in the spec. Speed: 1.47x stb at first, 1.34x after the bit-refill
  fix, with no pixel changed. 6 plants red. Rulings:
  - Guard page instead of a canary: the danger is reads, and a canary
    sees only writes.
  - One fork per sweep, not per input; the timeout covers the whole
    sweep.
  - The fuzz runs with `pixela_maxima` 2^24 so the suite's memory stays
    bounded; the hard ceiling has its own sections.
  - With a segment index requested, limit refusals still wait for SOS.
  - Progressive without EOI must be complete; with EOI, few scans are
    accepted.
  - Spec §II.4 corrected: streaming keeps two MCU rows, not one.
  - The benchmark depends on stb, so T12 must freeze stb's 96 ms or drop
    the comparison.

  Parked: entropy decoder speed (01M8T23GXZ3P).
- **T11 (sweep, worklog only):** 449 images. Sources:
  - the repo: 162 files + 14 GLB textures;
  - silex: 3;
  - the live volume: 270 GLB textures, out of 10,577 blobs in 51 GLBs.

  All volumes were copied (with -wal/-shm) and only the copies opened.
  Results:
  - Live volume: 270/270 byte-identical to stb.
  - silex: 3/3.
  - Repo: 153 agree, 10 both refuse, 3 refused by ours only (the CMYK,
    bad palette index and over-long inflate fixtures, all deliberate per
    D9/II.2), 10 differ beyond 3. Those 10 are 4:2:2 or tiny 2x1/2x2
    fixtures where ours equals djpeg exactly, so stb is the one that
    departs.

  No GLB image in another format (AUDIENDA 6 closed). Nothing needed
  Fran. Rulings: the 10 pixel lines stand (oracle is djpeg, not stb);
  the 3 refusals stand (D9/II.2).
- **T12:** `lib/imago.c` is dispatch only and the four new calls are
  implemented; `vendor/stb_image.h` is deleted.
  `probatio_imago_caricare` (8 sections) was red at link first. Plant:
  PNG sent to the JPEG decoder (red). The caller grep matched spec §I.
  Every caller suite was green before and after: 65 root suites,
  tessera 15, saltuarius 13, briar 20. One golden moved:
  probatio_quadrans's error ratchet, by 4 on christus_sculptus (stb
  rounding gone; diff looked at x40 first, then re-blessed). Rulings:
  - The hand-kept link lists of tessera, ludus_tessera and briar gain
    the decoder objects.
  - The Linux pins for the stb warnings are removed (AUDIENDA 5); the
    gate is Docker, debt at merge.
  - The benchmark freezes stb's 96 ms.
  - docs/bibliothecae pages come from tabularium cells in main:
    regenerated at merge, not here.
  - natura/census stb records kept as history.
  - The round-trip test loses its foreign oracle (Python zlib numbers
    remain).
  - imago_mensuras_ex_file reads through a temporary piscina.
- **Final review (2026-12-01).** A fresh reviewer (Fable) read
  53ff2ab64..1f6e2bff1: not ready, with fixes. One fix pass, each fix
  with a test red first:
  - C1 over-subscribed DHT wrote past the lookahead table (check moved
    before the fill); C2 SOS with more components than the frame or a
    repeated one (refused); C3 inflate tables per block from the
    caller's piscina, 176 MB for a 125 KB PNG (tables once, stores
    reused, FRACTA_ALLOCATIO instead of exit).
  - I1 DQT between progressive scans (table latched at the
    component's first scan); I2 AC-first progressive header lie
    allocated 48-96 MB (first scan judged before allocation); I3
    structure-aware hostile sections and a one-off strict-bounds
    sanitizer run.
  - Promoted by effect: M2 cut trailing segment after a complete scan
    (SINE_FINE), M4 DC-shortcut overflow (libjpeg LEFT_SHIFT), M5
    `_flatura_saltare_ad_byte` (park 01M8SEVRT62D).
  - Fran's decisions: inconsistent progression accepted with
    IMAGO_NOTA_PROGRESSIO_INCONSTANS (AC before DC still refused);
    sampling factors 3/4 kept and pinned (spec II.1 amended).
  - Minors deferred in the ledger. Root 532/532, tessera 15, ludus
    tessera 8, saltuarius 13, briar 20.
