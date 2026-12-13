# imago_photographica — a phone's photograph kept, shown upright at any size, and dated

*2026-11-30. Born in main from the plan session's brief
`../rhubarb-plan/briefs/photo-intake-initial-spec.md` (plan LIB 8.4.4,
ARC 9.6 "the photograph's road", SEQ 7.6.3 C3 the phone page, SEQ 7.7.4
E4 the ingress room). The goal, from the brief: **a photograph taken
on a phone can be stored, shown upright at any size, and dated, by a
library that knows nothing of the console.** Notebook pages, mail, a
monitor, things around the house: the phone is the camera of the
whole system. What it sends is large, rotated by a tag and full of
metadata. Fran, 2026-11-30: devices for now are recent iPhones and
possibly Amazon Fire tablets; "long term we would want to support
most phones … just would want to avoid locking us into any
decisions that would be hard to deal with changing later". This is
the second of two specs. It stands on
`project-specs/imago-decodificatores-spec.md` (our own JPEG/PNG
decoders, scaled decode, stb retired), which is built first.*

**What it is.** A pure library, `imago_photographica`, with five parts:

1. **EXIF reader**: orientation, capture time, make and model, GPS
   presence. It reads a TIFF block, whichever container it came out
   of.
2. **Eight orientations** as exact pixel operations on an `Imago`
   (in `imago_opus`).
3. **Colour**: recognise the embedded ICC profile and bring Display
   P3 to sRGB for derived copies.
4. **Upright reduced copy**: bytes + box → upright sRGB RGBA, by a
   scaled decode, the area filter, then rotation. The memory bound is
   stated.
5. **Intake record**: what a store keeps for one photograph, and
   derived copies that can always be made again.

Refusals, by type, cut across all five.

## 0. Decisions

| # | Decision | Whose |
|---|----------|-------|
| D1 | Built after the decoders (decoders spec D1). | Claude; **Fran approved 2026-11-30** |
| D2 | **Pure over memory.** Parts 1–4 make no file, network or volumen calls, so the same code runs on the VPS, the Mac and a phone (brief §III). Part 5 builds the record and the derived bytes. **Storing** them (volumen massa today, the S3 buckets of ARC 9.6.3 later) is the consumer's job, so the choice of store is not locked in here. | brief; storage split Claude |
| D3 | **The original is never modified and never re-encoded**, and is kept under its SHA-256. Everything shown is derived from it (brief §III). | brief |
| D4 | **Reduce, then rotate.** Rotating a full 48 MP image by 90° needs a second full buffer. Rotating the reduced copy costs almost nothing. For that to give the same pixels as rotate-then-reduce, the reducer must be **mirror-symmetric**. The existing `IMAGO_SCALA_AREA` is **not**: it truncates interval bounds in 16.16 fixed point (`lib/imago_opus.c:188-204`). The builder check computed that for 2016→1600 every mirrored interval differs, so only orientations 1 and 5 commute. So imago_photographica uses a **new band-fed area reducer with exact rational coverage**. One source pixel = `dest` units and one output pixel = `fons` units, so every boundary and weight is an exact integer, and the only rounding is the final division, which is the same under any of the eight symmetries. It is needed anyway, because rows on demand require a band-fed reducer. `_scalare_area` and every golden that depends on it stay untouched. A test proves the commutation (§VI.2). An upright **full-size** image is available, but on request, not as the path to a derived copy. | Claude (builder check) |
| D5 | **The EXIF reader takes a TIFF block, not a JPEG.** Locating the block is per container: JPEG APP1 `Exif\0\0` (from the decoder's segment index) and PNG `eXIf` now. HEIF/AVIF `Exif` item and WebP `EXIF` chunk later, each a small locator, with no change to the reader. This is Fran's "don't lock us in". | Claude, from Fran 2026-11-30 |
| D6 | **Location is never kept.** The reader reports only *whether* a GPS block is present. It has no call that returns coordinates, and no record, receipt or derived copy carries them. Derived copies are re-encoded PNG and carry no EXIF at all. The original still holds the GPS block as the camera wrote it (D3), so anything shared outside the house must be a derived copy. | **Fran, 2026-11-30** ("best to not keep location data") |
| D7 | **Dates carry where they came from.** The record keeps (a) the EXIF capture time when present, with its offset if present, else marked "zone unknown", never guessed; (b) a time supplied by the sender (the phone page's `File.lastModified`, when C3 sends it); (c) the receive time. Each is stored with its source, and nothing is collapsed into one "date" field. Why: the one phone photograph to hand (§I) arrived with **no EXIF date at all**. | Claude, from §I |
| D8 | **Derived copies are sRGB.** iPhone photographs carry a Display P3 profile, and every surface we draw on (fenestra, vicus, a browser without colour management) treats pixels as sRGB. P3 is converted in linear light with integer LUTs (determinism, decoders D3), clipping out-of-gamut colours. sRGB, or no profile: untouched. Any other profile: untouched, and the record says "profile not recognised". A general ICC engine is not built. | Claude |
| D9 | **Derived copies are keyed by original SHA-256 + box + recipe version.** The recipe version is a constant in imago_photographica, raised whenever decoder, filter, colour or encoder output can change. "Delete every derived copy and regenerate: byte-identical" holds **within** a recipe version. A new version makes new copies beside the old, so a filter improvement never breaks a store. | Claude |
| D10 | Derived copies are **PNG** for now (the in-house deterministic encoder). The record names each copy's format, so a later JPEG or WebP encoder adds a format without migrating records. | brief; format field Claude |
| D11 | **The limits are arguments**: bytes, pixels, long side. They are not constants, so the VPS, the Mac and a later phone app can set their own. Each is checked from the header before any decode. Defaults are in §IX. | Claude |
| D13 | **One record per original; receipts are separate.** The record is keyed by the original's SHA-256 and holds only what the bytes determine (format, size, EXIF, profile, derived copies). Each **receipt** (who sent it, when, the note, the sender's time of D7) is its own entry pointing at that hash. The same photograph sent twice is one record and two receipts. This is the volumen rule: "a massa is content, not an event; the truth of its use lives in the acta" (`include/volumen.h:248-250`). imago_photographica defines both shapes; the consumer stores them. **Amended 2026-12-02 (Fran: "a+b"), after the Safari measurement (§I):** iOS mints a fresh UUID in Apple's maker note on every upload transcode, so the same photograph sent twice arrives as different bytes. The key stays the SHA-256 of the bytes as received (exact resends are one record; D3 untouched). The record also carries a **capture identity** (make, model, DateTimeOriginal, SubSecTimeOriginal, OffsetTimeOriginal), absent when EXIF lacks them and never guessed, so a store can find "the same shot" across uploads. It is an index field, not a key: two records may share it. | Claude (builder check); amended Fran 2026-12-02 |
| D14 | **A thin tool, `bin/imago_photographica`**, over the library: run on a file, it prints the metadata and the record and writes the upright derived copies (and with `-imago`, a PNG to Read). It is how Fran and Claude look at §VI.1's photographs and at every derived copy, the feedback-loop rule. The library stays pure; the tool does the file I/O. | Claude (builder check) |
| D15 | **The pixel limit is a flat policy on header size**, the same for every scale, so the phone page can explain a refusal simply. **Memory** is stated per input class (§V.2): sequential JPEG, progressive JPEG and interlaced PNG each get their own stated bound, all within the default limit. | Claude (builder check) |
| D16 | **Coding does not wait for the real-road photographs.** Parts 1–4 are built on synthetic fixtures. The §VI.1 measurement runs alongside and feeds only D7's sender-time field and the C3 contract. | Claude (builder check) |
| D12 | **HEIC/HEIF, AVIF and WebP are refused by name** (decoders D8), so the phone page can say why ("set the camera to Most Compatible" or "send as JPEG"). Decoding them is a later, separate project. | brief |

## I. What exists (2026-11-30, main 53ff2ab64)

- **After the decoders spec** (assumed built):
  - JPEG/PNG decode at 1/1–1/8 scale, with rows on demand
  - a segment index (APP1 Exif, APP2 ICC_PROFILE chunks, MPF; PNG
    `eXIf`, `iCCP`, `sRGB`, `cICP`)
  - format recognition naming HEIF/AVIF/WebP
  - typed statuses
- **`include/imago_opus.h`**: `imago_scalare`,
  `imago_scalare_ad_limites` and `imago_extrahere_et_scalare`, with
  `IMAGO_SCALA_AREA` (alpha-weighted box filter, `s64` accumulators);
  also `imago_excidere`, `imago_transcribere`, `imago_creare`. **No
  rotation or flip.** Known traps (image-stack memory):
  - `_ad_limites` truncates sizes twice (1600 can come out 1599), so
    imago_photographica computes exact output sizes itself.
  - Index math wraps in `s32` near a 23170² source, far above
    8064×6048, but the pixel limit must stay below it.
- **`include/imago_png.h`**: the deterministic PNG encoder
  (`imago_png_codificare`, pure).
- **`include/volumen.h:252-297`**: `volumen_massam_condere` (SHA-256
  content addressing, dedup), streaming read/write of a massa. The
  likely first store (D2).
- **`include/fasti.h`**: `Dies`, `Hora`, `DiesHora`; `fasti_ex_iso`
  parses an instant with `Z` or `±HH:MM`, and **refuses fractional
  seconds** (v1). EXIF capture times are "YYYY:MM:DD HH:MM:SS" with
  separate offset and sub-second tags, so imago_photographica parses them
  itself into `DiesHora` + offset minutes + a "zone known" flag +
  milliseconds.
- **`lib/mimen.c`**: MIME and multipart (plan MAP 6.9), for the phone
  page's upload. Not touched here.
- **The one phone photograph to hand**
  (`../rhubarb-plan/photos/D4-ceiling-2026-11-23.jpg`, private,
  never a committed fixture):
  - 2016×1512 baseline 4:2:0, Display P3 profile
  - JFIF + Photoshop IRB segments
  - EXIF of 128 bytes with no orientation, make, model or date
    (`sips`: all `<nil>`)
  
  2016×1512 is exactly half an iPhone 12 MP frame, so something
  between camera and file halved it, applied the rotation and
  stripped the metadata. **It travelled through the Claude mobile
  app and was then committed to git** (Fran, 2026-11-30), so the app
  is what re-encoded it. It shows the metadata the brief counts on may not
  survive the road. Hence D7, and why the fixtures must come through
  the real road (§VI.1).

- **AirDrop, measured 2026-12-02** (four photographs, iPhone 15 Pro
  Max, iOS 26.4, one per holding; Fran's, never committed: they
  carry GPS):
  - HEIC, 5712×4284 (24.5 MP: the default frame is 24 MP, not the 12
    or 48 assumed above), ~2.1 MB, Display P3, an HDR gain map
    (`tmap` item)
  - EXIF intact: Orientation 1, 6, 8, 3; DateTimeOriginal with
    OffsetTimeOriginal (−05:00) and SubSecTimeOriginal; make, model;
    a GPS IFD present
  - pixels **not** rotated: the rotation is in both EXIF and the HEIF
    `irot` property, and they agree. For a future HEIF path MIAF makes
    `irot`/`imir` authoritative; EXIF is the cross-check.
  - `sips` reports orientation `<nil>` for all four: do not use it as
    an oracle on HEIC.
- **The roads (Fran, 2026-12-02, decision 01M8TRDYS2H11JWYWKXCAP64VF):**
  AirDrop is not a target. Photographs arrive by the phone page's
  file input or by a native app (photo picker, share target). On each
  of those the sending side can ask for JPEG: `accept="image/*"`
  without `image/heic`; PHPicker's or the share extension's
  "compatible" representation. So HEIC stays a named refusal (D12)
  and no HEIC decoder is planned.
- **Safari upload, measured 2026-12-02** (same four photographs, iOS
  26.4 Safari, throwaway page and listener on the LAN; three inputs:
  `accept="image/*"`, `accept="image/*,image/heic,.heic"`, no accept):
  - **All three inputs** got JPEG: the name becomes `IMG_2318.jpeg`,
    `type` `image/jpeg`. Even an explicit HEIC accept does not get
    HEIC.
  - **Full size**: 5712×4284, baseline 4:2:0, ~3.9–4.4 MB. No size
    option was offered or applied.
  - **EXIF kept whole**: Orientation tag (1, 6, 8, 3; pixels **not**
    rotated), DateTimeOriginal + OffsetTimeOriginal + SubSec, make,
    model, **and the GPS IFD**. So D6 is the library's job, not
    the road's: the original as received carries location.
  - Segments: JFIF, Exif, XMP (one photo), **MPF + ISO 21496-1 gain
    map** (the HDR secondary image after the primary's EOI: our decoder
    reports `IMAGO_NOTA_POST_FINEM`), Display P3 ICC, APP10 `AROT`.
  - `File.lastModified` = the capture time to the second (equals
    DateTimeOriginal in −05:00). The sender time of D7 is the capture
    time on this road, not the share time.
  - Our decoder: all four `bene` at 1/1–1/8 (O2 build: 182–196 ms at
    1/1 with a 94 MB peak, 56–78 ms at 1/4 with 5.9 MB, 1.5 MB at 1/8).
  - **The bytes differ per upload.** The three uploads of one photo are
    the same length but not byte-identical: 31 bytes differ, a UUID in
    Apple's maker note that iOS mints on each transcode. **The SHA-256
    of the received bytes is not stable across uploads of the same
    photograph**, so D13's "the same photograph sent twice is one
    record" does not follow from keying by SHA-256 on this road.
    Answered (Fran, decision 01M8TT8CBW6V7NBQ34NVXWNWDK): keep the
    SHA-256 of the bytes as received as the key, and add a capture
    identity as an index field (D13 amended).

## II. EXIF reader

- **Input:** a TIFF block (bytes after `Exif\0\0`) + length.
  **Output:** a struct, or a typed refusal.
  - **Orientation** (0x0112), values 1–8. Absent → 1, and the struct
    says it was absent. Out of range → treated as 1, and recorded as
    malformed, not refused, since one bad tag must not lose a
    photograph.
  - **DateTimeOriginal** (0x9003), **OffsetTimeOriginal** (0x9011),
    **SubSecTimeOriginal** (0x9291). Fall back to DateTime (0x0132) +
    OffsetTime (0x9010), marked as the fallback.
  - **Make** (0x010F), **Model** (0x0110), copied, NUL-trimmed,
    length-capped.
  - **GPS IFD** presence only (D6). Its entries are never decoded.
  - **PixelXDimension/PixelYDimension** (0xA002/0xA003), reported
    only. **True size comes from the frame header**; EXIF sizes can
    disagree after an edit.
- **Both byte orders** (`II`/`MM`), magic 42. IFD0 holds the
  orientation, make, model and DateTime, plus **two pointers side by
  side**: the Exif IFD (0x8769: dates, offsets, sub-seconds, pixel
  sizes) and the GPS IFD (0x8825). The GPS IFD is reached from IFD0,
  not through the Exif IFD. IFD1 (the thumbnail) is ignored.
- **Never out of bounds.** Every offset and count is checked against
  the block length, with overflow-safe arithmetic. **IFD loops**
  (an offset pointing back to a visited IFD) are refused. There is a
  cap on entries per IFD and on total IFDs visited.
- Typed refusals: not TIFF, bad magic, truncated, loop, entry count
  over cap.

## III. Orientation

- `imago_orientare(Imago, orientatio, piscina)` (name at header
  review) → a new `Imago` in upright form. It lives where wanting
  it does not pull in a decoder. Today `include/imago_opus.h:11`
  includes `imago.h`, which becomes the decoder dispatcher, so either
  `imago_opus` is moved onto `imago_typus.h` (builder checks what it
  uses) or orientation goes in its own module. 5–8 swap width and height.
  Exact copies of pixels, no resampling.
- The eight values are the dihedral group of the rectangle:
  - 1 identity
  - 2 mirror horizontally
  - 3 rotate 180°
  - 4 mirror vertically
  - 5 transpose
  - 6 rotate 90° clockwise to view
  - 7 transverse
  - 8 rotate 90° counter-clockwise to view
  
  The test (§VI.2) checks composition, not only each case.

## IV. Colour

- From the segment index: the ICC profile (JPEG APP2 chunks
  reassembled in sequence order, refusing gaps; PNG `iCCP` inflated
  with a bound), or PNG `sRGB`/`cICP`.
- **Recognition**, not a general ICC engine. Read the header's colour
  space and the `rXYZ/gXYZ/bXYZ` primaries and `wtpt`, and compare
  with Display P3 and sRGB within a tolerance. The profile's
  description text is reported but not trusted.
- **P3 → sRGB** for derived copies:
  - decode the P3 transfer curve (the same curve as sRGB) to linear
    with a LUT
  - apply a 3×3 integer matrix (P3 D65 → sRGB D65)
  - clip, and re-encode with a LUT
  
  Done after reduction, because there are fewer pixels. The
  transform is nonlinear (curve, matrix, clip), so averaging encoded
  values first does **not** give the same result. It differs
  systematically, most at the edges of saturated, out-of-gamut
  areas. That is acceptable at derived-copy sizes, and the order is
  fixed once as part of the recipe (D9). Reducing in linear light is
  the better-quality option, left for a later recipe version.
- Fixture: a P3 image whose pure P3 green maps to a known
  out-of-gamut-clipped sRGB value, and a P3 grey that maps to the
  same grey.

## V. Upright reduced copy and the record

### V.1 The call

One call, with the name decided at header review: bytes + box (long
side, or w×h) + options (limits) → upright sRGB `Imago`
of exact size + metadata + status. Inside:

1. Recognise the format and check limits from the header (D11, D12).
2. Read the segment index → EXIF, profile.
3. Choose the largest decoder scale 1/s that still leaves the output
   at least as large as the box (oriented sizes considered).
4. Decode with rows on demand into the area filter, which reduces to
   the exact box size computed here (§I trap). Peak = band + filter
   accumulators + output.
5. Orient (D4).
6. Colour (D8).

### V.2 Memory, stated

For 8064×6048 → 1600 long side:

- scale 1/4 → 2016×1512 decoded in bands
- output 1600×1200 RGBA = 7.7 MB
- the oriented copy, another 7.7 MB

For → 256: scale 1/8, about 0.25 MB output. Those are **sequential
JPEG** figures. **Progressive JPEG** also holds a coefficient store:
per component, only the coefficients its reduced IDCT uses (decoders
D4/D5). At 4:2:0 and scale 1/s, luma keeps (8/s)² per block (one
block per 64 full-size pixels). Chroma's IDCT side is (8/s)·2, capped
at 8, kept per chroma block (one per 256 full-size pixels, two
components). Per full-size pixel, at 2 B a coefficient:
- 1/4: luma 4 → 0.125 B, chroma 16 → 0.25 B; total 0.375 B/px, ~18 MB
  at 48.8 MP
- 1/8: luma 1 → 0.031 B, chroma 4 → 0.063 B; total ~0.09 B/px, ~4.6 MB
- *Measured in T6 (2026-12-02): the decoder also keeps an 8-byte mask
  per block whenever it stores fewer than all 64 coefficients, which
  the figures above leave out. Real stores: 48 MP at 1/4 ~27 MB, at
  1/8 ~13 MB; 24 MP at 1/2 ~40 MB. Stated bounds and measurements:
  `include/imago_photographica.h`, MEMORIA.*

**Interlaced PNG** holds the whole image (4F + the inflated stream).
Phones do not produce it, so the builder either gives it its own
lower pixel limit or states the 4F bound. The test (§VI.4) measures
the piscina high-water mark and asserts the stated bound. The
**full-size upright** path is stated separately: decode 4F + orient
4F = 8 B/px, ~390 MB at 48 MP. That is why it is on request.

### V.3 The record

What a store keeps for one photograph:

- SHA-256 of the original and its byte length
- recognised format
- true pixel size (frame header)
- EXIF summary (orientation, the dates per D7 with sources, make,
  model, GPS *present* yes/no; never coordinates, D6)
- colour profile recognised (sRGB / Display P3 / none / other)
- recipe version
- for each derived copy: box, exact size, format, SHA-256 of the
  derived bytes

It is serialised to STML, the house's sheet language (Fran,
2026-11-30), so a store and a person
can read it. Its derived-copy list is a cache: deleting it loses
nothing.

### V.4 Refusals

Typed statuses, with a text the phone page can show:

- too many bytes
- too many pixels, or a side too long (checked from the header)
- not an image
- recognised but not decoded, **naming HEIC/AVIF/WebP/GIF/…**
- malformed (the decoder's status passed through)
- profile malformed: **not** a refusal; the copy is made untouched
  and the record says so

## VI. Tests

### VI.1 Fixtures from the real road

- First task, before any code: **Fran takes a few photographs per
  device**, in all four holdings of the phone and with the camera
  setting as used. Brief §V.1: iPhone "Most Compatible" vs "High
  Efficiency"; the Fire's camera app.
- **Each through each road it will travel:**
  - the original (AirDrop/cable, kept as the camera wrote it)
  - a throwaway upload page (`<input type=file accept=image/*>` in
    Safari/Silk, POSTed to a scratch listener on the Mac). This is a
    spike, not the phone page.
- Record what each road keeps:
  - EXIF present?
  - orientation tag, or rotation already applied?
  - date, GPS?
  - size halved? HEIC transcoded?
  
  That tells us what C3 must send beside the picture (D7). This
  replaces the brief's "I believe a web page that asks for JPEG gets
  JPEG" with a measurement.
- These photographs are Fran's. Fran agreed (2026-11-30) that some
  may become **committed** fixtures, **with location removed**. The
  committed copy has its GPS block blanked **in place**: the IFD's
  values are zeroed and its length is kept, so every other offset and
  tag stays valid and the fixture still exercises the real layout.
  Check that our reader and `sips`/`magick` both find no
  coordinates before committing. Only the committed copy is changed;
  Fran's original stays as it is.
- **Synthetic fixtures** (D16) carry the correctness tests:
  - **Tag-only:** one base image carrying each of the eight tags
    (written by a small EXIF writer in the test, in both byte
    orders). Its stored pixels are the same for all eight, so
    upright(fixture k) must equal `orient_k(decode(base))`. That
    check is exact.
  - **Lossless:** for "every orientation loads to the same image",
    PNG with an `eXIf` chunk whose stored pixels are the inverse
    transform of one reference, made by our own exact orientation
    op. Re-encoding JPEG is lossy, the MCU grid is anchored top-left,
    and the IDCT/upsampling round differently along rows than
    columns, so pre-rotated **JPEG** fixtures can only match within a
    tolerance.
  - **Size:** a synthetic 12 MP (4032×3024) and a 48 MP (8064×6048)
    JPEG made by `cjpeg` from a generated source.

### VI.2 Correctness

- **EXIF:**
  - every tag of §II from fixtures in II and MM order
  - the eight orientations
  - absent orientation → 1 + "absent"
  - date with and without offset and sub-seconds
  - GPS presence reported; no API, record or derived copy carries
    coordinates (a fixture with a GPS block proves that the record's
    text contains none of its values)
  - a photograph with no EXIF at all
- **Orientation:**
  - each of the 8 applied to its fixture == the upright reference,
    byte for byte
  - composition table: o(a) then o(b) == o(a∘b), for all 64 pairs
- **D4 (rotation commutes with area reduction):** for each
  orientation, reduce-then-orient == orient-then-reduce, byte for
  byte, at several boxes including non-integer ratios. If it is not
  exact, the spec's D4 is wrong and the builder stops to ledger it.
- **Upright reduced:** the eight lossless PNG fixtures give the same
  reduced image, byte for byte. The tag-only JPEG fixtures satisfy
  reduce(upright(k)) == orient_k(reduce(base)). The synthetic 12 MP
  and 48 MP JPEGs reduce to 1600 and 256 and match goldens.
- **Colour:** §IV fixtures; an sRGB-tagged and an untagged image
  pass through bit-identical.
- **Record:** delete every derived copy, regenerate, byte-identical
  (D9); the record and a receipt each round-trip through the text
  form; the same bytes received twice give one record and two
  receipts (D13).

### VI.3 Hostile input

Truncation and corruption at every offset of a small EXIF block in
both byte orders. IFD loop, entry count 65535, offset to the last
byte, string count past end. The ICC chunk sequence with a gap or a
duplicate. Pass = no fault, no hang, typed result.

### VI.4 Memory

The piscina high-water mark for the §V.2 cases, asserted against the
stated bounds.

## VII. Non-goals

- JPEG, WebP or HEIC encoders; HEIC/AVIF/WebP decode.
- Finding the page in the picture, deskew, perspective; OCR and the
  reader agent (SEQ 7.7.5).
- The phone page (SEQ 7.6.3). Only a throwaway upload spike for
  fixtures (§VI.1).
- Storage: volumen vs buckets is the consumer's (D2).
- Video; Live Photo motion; MPF gain maps (the original keeps them).
- A general ICC engine; wide-gamut or HDR derived copies.

## VIII. Anti-goals

- Writing anything into the original, or keeping a re-encoded
  "original".
- Location anywhere outside the original (D6).
- Guessing a time zone, or one collapsed "date" that hides where it
  came from.
- A derived copy that cannot be regenerated byte-identical within its
  recipe version.
- Any file, network or volumen call in parts 1–4.

## IX. For Fran

1. ~~**How did `D4-ceiling-2026-11-23.jpg` reach the Mac?**~~
   **Answered:** through the Claude mobile app, then git. It says
   nothing about the browser road C3 will use, which §VI.1 still
   measures. (AirDrop,
   Messages, a mail, a web page?)
2. **Pixel limit default.** A 48 MP iPhone frame is 8064×6048 =
   48.77 MP, **over** "48 megapixels", so a limit of exactly 48 MP
   would refuse it. Proposed default: 50 MP and 8192 a side, an
   argument anyway (D11). Some Samsungs shoot 200 MP; refused by
   name until wanted. **Fran approved 50 MP and 8192 a side,
   2026-11-30.**
Answered by Fran 2026-11-30: **location never kept** (D6);
**record in STML** (§V.3); **sizes 256 and 1600** kept; **fixtures**
as in §VI.1, with location removed from any that are committed.

7. **The library's name.** Answered: **`imago_photographica`**
   (Fran, 2026-11-30). It is the modern Latin for "photograph" (*imago
   photographica*, Lexicon Recentis Latinitatis), it sits in the
   `imago_*` family, and it cannot be confused with the house's
   existing `photographia_*`, which means a snapshot of a tree (about
   400 uses in gesta, fabrica and pythonica). Rejected because they
   are already used: `oculus`, `tabella`, `testis`, `effigies`.

## X. Left to the builder

- Module layout. Wanting the EXIF reader must not pull in a decoder
  (the `imago_typus` lesson).
- The P3→sRGB LUT sizes and matrix precision. Fix them once as part
  of the recipe.
- Area filter feeding from bands: extend `imago_opus` with a
  band-fed reducer, or a new one.
- The throwaway upload page and listener for §VI.1 (a spike; scratch
  only, never committed).

## AUDIENDA (not verified when written)

*Closed 2026-12-03 at T10, each with what settled it; one stays open.*

- ~~That iOS Safari's file input transcodes HEIC to JPEG, applies the
  orientation and/or strips EXIF/GPS.~~ **Measured 2026-12-02 (§I):**
  it transcodes to JPEG (even with an explicit HEIC accept), keeps
  full size, does **not** rotate the pixels (tags 1, 6, 8, 3 arrive),
  and keeps EXIF whole **including GPS**. Hence D6 is the library's
  job. Re-confirmed on the same four uploads by
  `bin/imago_photographica` at T8 (all upright after our rotation).
- **STILL OPEN:** what the Fire tablets' camera app writes
  (orientation tag vs rotated pixels; EXIF date; resolution) and how
  Silk uploads. No device run yet; the library handles every case the
  spec names (tag, no tag, no date), so this is a measurement, not a
  design question.
- ~~That reduce-then-orient is byte-identical for
  `IMAGO_SCALA_AREA`.~~ **False**, found by the builder check (D4
  now specifies an exact-rational reducer instead). ~~That the new
  reducer commutes is argued, not yet tested.~~ **Tested:** T4
  `commutatio` (all 8 orientations at three sizes, exact) and T6
  `sine damno` (eight PNGs, one reduced image, through the whole
  call).
- ~~That Display P3 profiles from iPhones carry `rXYZ/gXYZ/bXYZ`
  tags.~~ **Measured T5:** they do; recognition by primaries within
  ±131 of the measured iPhone values (test `imago_profilum`), and all
  four real uploads read as Display P3 (T8).
- ~~Whether `fasti` should own the EXIF time parse.~~ **Decided T2:**
  kept local in `imago_exif` - `fasti_ex_iso` refuses fractional
  seconds and EXIF carries them separately (SubSecTime) anyway.
