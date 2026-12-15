# imago_photographica worklog

## 2026-12-02 — T1 headers

Spec `project-specs/imago-photographica-spec.md`, plan
`project-specs/imago-photographica-plan.md`; parcum 01M8TTZG0AN0W0MA63DE9BK6PH.

**Road measured before the plan** (spec §I): AirDrop gives HEIC (not a
target road); Safari's file input gives full-size JPEG (5712×4284) with
EXIF whole — orientation tag (pixels not rotated), DateTimeOriginal with
offset and sub-seconds, make/model, GPS IFD — plus an MPF gain map and a
Display P3 ICC. `File.lastModified` = capture time. iOS mints a UUID in
Apple's maker note per transcode, so the same photo re-uploaded has a
different SHA-256 (D13 amended: key stays the SHA, capture identity
added as an index field).

**T1 measurements.**
- Closures (`bin/aedilis X --partes`): `lib/stml.c` 8 objects (selectio,
  chorda, chorda_aedificator, piscina, xar, internamentum,
  tabula_dispersa, friatio) — no decoder, fine for part 5;
  `lib/fasti.c` 3; `lib/imago_opus.c` pulls imago.c and both decoders
  (so orientation lives in its own module, `imago_orientatio`).
- `./compile_tools.sh NAME` builds `tools/NAME.c` → `bin/NAME`.
- `IMAGO_SCALA_AREA` under a horizontal mirror (random RGBA): 252×189 →
  200×150 differs in 63 bytes; 75×53 → 16×11 and 97×61 → 13×9 happen
  to commute. T4's "known red neighbour" uses the iPhone ratio.
- ICC: the iPhone P3 profile (536 B, from an upload) carries
  `rXYZ/gXYZ/bXYZ` and `para` type 3 curves (g 2.4, sRGB curve). macOS
  `sRGB Profile.icc` states wtpt D65 (0.9505, 1, 1.0891) while
  `Display P3.icc` states D50 — so recognition compares primaries only.
  Primaries (D50-adapted, s15Fixed16): P3 r (0.515121, 0.241196,
  −0.001053) g (0.291977, 0.692245, 0.041885) b (0.157104, 0.066574,
  0.784073); sRGB r (0.436066, 0.222488, 0.013916) g (0.385147,
  0.716873, 0.097076) b (0.143066, 0.060608, 0.714096).

**Header decisions.** Five headers, no aedilis corpus tags yet (each
added in the task that writes its .c). `imago_profilum_titulus` added
for the record's text (not in the plan's interface list).
`ImagoInstans` (UTC ms) for the receipt's sender and receive times:
those are instants, unlike EXIF's local capture time (`ImagoTempus`).
`_nuntius` is English (Fran). Byte default 64 MiB (awaiting Fran).

## 2026-12-02 — T2 EXIF reader and locator

`lib/imago_exif.c`, `probationes/probatio_imago_exif.c` (9 sections).
The test writes its own TIFF blocks (IFD0 + Exif IFD + a GPS IFD with
plainly fake rationals) in II and MM; values are the Safari upload's.
Red first (link: symbols absent), green on the first implementation;
plants P1–P5 all red: orientation default 0, loop check off, GPS
presence dropped, locator takes the first APP1 (the XMP one), sub-second
digits not right-padded.

**Rulings.**
- Partial refusal keeps what was read: an entry whose value lies outside
  the block is skipped and the status says TRUNCATUM, but the other tags
  stand (a bad Make must not cost the orientation). Structural failures
  of IFD0 (not TIFF, magic, IFD0 out of range, count over 512) leave the
  defaults. The header comment now says so (comment only).
- An Exif IFD that loops back (CIRCULUS) or exceeds the caps keeps IFD0's
  fields. The GPS IFD is never visited, so it can never loop.
- Orientation must be SHORT, count 1, value 1–8; anything else (LONG
  included) → 1 with `orientatio_mala`.
- SubSecTime: first three digits, right-padded ("09" → 90 ms, "5" →
  500 ms). Seconds ≤ 59; ":60" makes the date absent.
- Time parse local (AUDIENDA 5): `fasti_ex_iso` refuses fractions and
  EXIF splits them into SubSecTime anyway.

Hostile sweep: 358-byte block, every truncation + 4 corruptions at
every offset, II and MM: 3582 attempts against a guard page, no fault.

## 2026-12-02 — T3 orientation (lib/imago_orientatio.c)

- One loop, no per-pixel branching: each orientation is an origin in the
  source plus two signed strides (per destination x, per destination y),
  in source pixels. The table is in the file's head comment.
- The test's oracle is independent of the library: 2×2 integer matrices
  on doubled centred coordinates (2x − (W − 1)), so even sides keep an
  integer centre. The matrices are themselves pinned against eight
  hand-written 5×3 tables, so a wrong matrix cannot vouch for a wrong
  library. Composition = M[b]·M[a], looked up by matrix equality; the
  library's constant 9×9 table is checked against it and byte for byte
  on 5×3 and 4×6 (64 pairs each).
- Out-of-range orientation (0, 9+) is 1 in both `orientare` and
  `componere`, matching the header. Zero side: dims swapped as usual,
  pixela NIHIL; allocation failure or a source with no pixels: 0×0.
- Plants: 6 acting as 8, 8 acting as 6, size swap dropped — all red.

## 2026-12-02 — T4 band-fed exact area reducer (lib/imago_deminutio.c)

- D4 holds: reduce-then-orient == orient-then-reduce byte for byte for
  all eight orientations at 75×53→16×11, 252×189→200×150 and
  97×61→13×9, first run. The red neighbour (IMAGO_SCALA_AREA, mirror,
  252×189→200×150) differs, as T1 measured.
- Σ(weight) per destination pixel is always W·H (its area in units), so
  it is a constant, not an accumulator: 4 i64 sums per destination
  pixel (premultiplied R, G, B and Σ a·p), two rows of them.
- Per source column, a table gives the first destination column and the
  part of the pixel's w units that fall in it; the rest (if any) falls
  in the next column. Vertically the same split is done per source row
  inline; a destination row is finished when a source row reaches its
  bottom edge.
- Limit: Σ(c·a·p) ≤ 255²·W·H and the rounding takes 2n + d, so
  W·H ≤ 2^46 is enforced at open (far beyond the 50 MP default).
- examen caught `px = latitudo - px; if (px > 0)` on unsigned —
  rewritten as compare-then-subtract.
- A refused band consumes nothing (all checks before the first row),
  so a caller can retry with the right band.
- Oracle: brute force over every source pixel per destination pixel,
  overlap by interval max/min, sharing no code or table with the
  library. 3×5000→1×1600 and 5000×3→1600×1 also against it.

## 2026-12-02 — T5 colour profiles and P3 → sRGB (lib/imago_profilum.c)

- Measured: the iPhone's embedded profile (536 bytes) has exactly the
  rXYZ/gXYZ/bXYZ of macOS "Display P3.icc"; macOS "sRGB Profile.icc"
  states wtpt D65 while P3 states D50 — so a wtpt comparison would have
  split the two systems' own profiles. Primaries only, ±131.
- Generator (tools/imago_profilum_tabulae.sh, Python embedded in the
  house generator wrapper with -probare and FABRICA_SCRIPTURA; fabrica
  action imago_profilum_tabulae, python3 as an instrument input):
  matrix from the published chromaticities, rows forced to sum to
  16384 by correcting the diagonal (greys exact); encode table from
  each bucket's midpoint — zero round-trip corrections were needed,
  the generator still asserts round-trip and monotonicity.
- The integer pipeline gives exactly the float references for the three
  frozen colours, so the test freezes them exactly (no ±1).
- iCCP is inflated twice: first 132 bytes (to read the declared size),
  then exactly the declared size. Memory = the profile, and a stream
  longer than its header claims is NIMIS → MALUM.
- PNG precedence cICP > iCCP > sRGB (PNG 3rd edition). cICP needs
  transfer 13 (sRGB curve) and matrix 0; P3 with PQ/HLG is IGNOTUM,
  since converting HDR as SDR would be wrong.
- iPhone JPEGs carry an APP2 "MPF" segment; the reassembler skips any
  APP2 not starting "ICC_PROFILE\0" (the test includes one).
- Lint: abbreviations renamed to Latin rather than glossed (cICP →
  codices, APP2 → GENUS_APPLICATIO_SECUNDA, icc → profilum), because an
  English-looking glossary lemma can move the oracle's EWT pin (the
  'sos' lesson). Only 'oneratio' (real Latin) added to the glossary.

## 2026-12-02 — T6 the call (lib/imago_photographica.c)

- The scale can be chosen before EXIF is read: the exact-size formula
  is symmetric in long/short, so the box in *stored* orientation is the
  upright box with sides swapped, and the scale test on stored sides
  gives the same s whatever the orientation. Order: bytes (piscina
  untouched) → imago_caput (allocates nothing) → side, pixels → box →
  scale → lector with segment index → EXIF, profile → bands → orient
  (skipped for 1: no second copy) → P3.
- No reduction (box ≥ image, or latus 0) forces s = 1 and copies bands
  straight into the output — no accumulators, and no DC-only pixel for
  a 1×1 JPEG that a scale-8 decode would give.
- inspicere opens the lector at scale 8 (JPEG) and asks for no band:
  33 KB on a 24 MP sequential plane. Progressive inspicere still reads
  every scan (coefficient store) — stated in the header.
- Memory, measured (piscina apex) vs stated bound: sequential 89–94% at
  1600, 26–27% at 256 (fixed decoder allowance dominates); progressive
  91–98%. The spec's §V.2 progressive estimate omitted the decoder's
  8-byte per-block mask (`larva`, kept when < 64 coefficients are
  stored): 24 MP→1600 progressive at scale 2 is 55.5 MB with
  orientation 6, MORE than 48 MP→1600 progressive at scale 4 (43 MB).
  Spec §V.2 amended with a dated note.
- Plant "orient before reducing" gives identical bytes (D4) — only the
  memory test can catch it, and it does (24 MP sequential bound). A
  first version of the plant reset de->exif.orientatio and went red on
  the wrong assertion; rewritten to span the region and leave `de`
  alone.
- Fixture fons.jpg (400×300, cjpeg q85 4:2:0) from fontes.py: sky,
  ground, sun top-right, post left, slanted line — asymmetric under all
  eight. The test inserts APP1/APP2 itself.

## 2026-12-02 — T7 record and receipts (lib/imago_photographica_recordum.c)

- **STML does not escape attribute values.** `stml_attributum_addere`
  with a value containing `"` produces `<a b="x "q" ...">`, which
  `stml_legere` then rejects (status 3, TAG_NON_CLAUSUM). EXIF Make /
  Model and the receipt's sender / note are free text, so the record
  percent-encodes `%`, `"`, `&`, `<`, `>`, bytes < 0x20 and ≥ 0x7F,
  and decodes on read. Ordinary names stay readable; a hostile model
  string `x "q" & <y> 100% é` round-trips byte for byte (test).
  Filed in the tabularium as a stml writer gap.
- Record shape as fixed in the plan, plus `notae`, `mala` on
  orientatio, `fons="subsidium"` when the date came from DateTime,
  and `<dimensiones>` when EXIF states a size — every ImagoRecordum
  field round-trips, so scribere(legere(t)) == t.
- Identity = make|model|DateTimeOriginal|millesimae (3 digits)|offset
  (empty when unknown). Empty when the date is absent OR came from the
  DateTime fallback: D13 names DateTimeOriginal, never guess.
- recordum_facere does one erigere per requested side, in the caller's
  piscina (memory sums); count above EXEMPLARIA_MAXIMA is truncated;
  0 sides = inspection only.
- D6 check: the record, receipt and both PNGs contain none of the fake
  GPS rationals as decimal text, hex text or 4-byte big-endian values
  (the original does — asserted, so the test can see them), and no
  eXIf chunk.

## 2026-12-02 — T7 record: %XX escaping removed

- The STML builder now writes values containing `"` as `<@titulus=>`
  itself (lib/stml.worklog.md, same day), so the record writes Make,
  Model, identity, sender and note as they are, and reads them with
  `stml_attributum_capere` (both forms). A quoted model string reads
  `<@exemplar=>x "q" &amp; &lt;y&gt; 100% é</>`; an unquoted hostile
  one (tab, `\x01`, Latin-1 byte, `& <c> %`) stays inline. Both round
  trip byte for byte (tests). No record had been stored yet, so the
  format change costs nothing; recipe stays I.

## 2026-12-03 — T8 bin/imago_photographica

- Tool = argument parsing + filum only (tools/imago_photographica.c);
  built the house way (tools/imago_photographica_struere.sh + actio
  `imago_photographica` in aedificatio.stml, provenance via
  provenientia_scribere) rather than the plan's compile_tools.sh.
- stdout is the record STML only, even on refusal (whatever is known:
  hash, size, format), so it can be piped; file notices and the
  English refusal sentence go to stderr. Exit 0 / 1 refused or file /
  2 usage.
- The 64 MiB byte limit is checked from filum_mensura BEFORE reading:
  the library would refuse too, but only after the read. The fumus
  pins this through the tool's own message ("limes 67108864").
- -exire names each copy by the SHA-256 of its own PNG bytes (content
  addressed; the record maps latus -> friatio). -imago writes the
  largest side's copy (latus 0 = full size counts as largest).
- aedilis refuses an annotation split over two lines ("annotatio
  malformata"), so the provenance tag stays one 76-column line — the
  only formator divergence in the file; the binary name fixes the
  path.
- Fumus: fons.jpg + an APP1 Exif inserted by an inline Python
  (orientation 6, capture date, fake GPS rationals); greps the
  flattened record (pretty-printed attributes span lines). Plants
  P1 -imago smallest side, P2 limit after the read, P3 copies named by
  the original's hash, P4 record only on success: all red, green after
  revert.
- Fran's four uploads (scratchpad, never committed): tags 3, 8, 6, 1;
  all four 1600 copies viewed upright. IMG_2316 against ImageMagick
  `-auto-orient -profile sRGB -filter Box`: PSNR 47.1 dB (36.8 dB
  without the P3 conversion). 0.9 s and ~43 MB peak per photo for
  256 + 1600 (two erections summed in one piscina; 4 MB file held).
  The preview's banding on the walls is the viewer's palette — the
  PNG has 387k colours.

## 2026-12-03 — T9 the real-road fixture

- gps_delere.py walks every APP1 Exif block in the file (iPhone embeds
  MPF secondary images; here only the primary had a GPS IFD) and
  zeroes each GPS entry's value bytes in place: 15 entries, 147 value
  bytes, 56 actually changed; length, offsets and pixels unchanged.
- Checked: ImageMagick lists 16 GPS fields, all zero except GPSInfo
  (the IFD pointer); mdimport finds no location keys; no original
  coordinate triple, decimal form or GPS/latitude text anywhere in the
  file. `sips -g all` lists no GPS fields even for the original, so it
  proves nothing. One raw 8-byte hit was a coincidence with the 72/1
  X/YResolution fields (IFD0 and IFD1).
- LESSON: locating that hit printed which tag matched, which leaked a
  whole-degree coordinate to the terminal. Checks on real location
  data report counts and zero/non-zero only, never where or what.
- Test `via vera` (gravis lentus): a fixture guard (_gps_nullum: GPS
  IFD present, every value byte zero), erigere 1600 -> 1200x1600,
  record (hash, identity, captio, gps praesens), both PNG copies
  pinned by SHA-256 after Fran's look. Born red (fixture absent);
  P1 skip orientation (library plant) red on dims + goldens; P2 the
  unblanked original over the fixture red on the guard ALONE (pixels
  identical, so only the guard can catch it) - restored by finally,
  hash verified.
- Fran approved committing the fixture with its non-location personal
  content (room, capture time, maker note) on 2026-12-03.

## 2026-12-03 — T10 hostile sweep, sanitizers, docs

- `hostilis` section: the T7 JPEG (full Exif with fake GPS, maker note,
  text) + one-chunk APP2 P3 profile (24,357 bytes), and a 60x40
  lossless PNG with eXIf (10,129 bytes). Every truncation length and
  four corruptions (0x00, 0xFF, ^0x01, ^0x80) at every offset, PNG
  also with CRCs refreshed so corruption reaches eXIf/IDAT: 212,946
  calls of erigere(…, 256), data at the end of a guard region, one
  forked child per sweep (abort on the first bad result). Each result
  must be a typed status; BENE = the exact size implied by header,
  orientation and box; otherwise ex empty. AND the record of the same
  bytes must survive write -> read -> write (hostile EXIF text).
- FOUND (T7 bug): a refused PNG whose IHDR claims width 0xFF00003C
  gives a record with latitudo="4278190140", and `_i32_legere` capped
  at 0x7FFFFFFF (a signed habit; house i32 is unsigned) so the record
  could not be read back. Cap now 0xFFFFFFFF. Regression gradus
  "recordum capitis mendacis" with the exact input, red before.
- FOUND by the one-off ASan+UBSan -fstrict-flex-arrays=3 run over the
  five suites (T5 bug): `_primariae_congruunt` subtracted s32 - s32;
  a corrupted primary near 2^31 minus the P3 reference -69 is signed
  overflow (UB). No well-defined input changes the verdict, so no
  plain test can go red; the UBSan run is the red. Now s64. Gradus
  "primariae extremae" in probatio_imago_profilum (red under UBSan,
  green after). After the fix all five suites are sanitizer-clean,
  including the full sweep. Harness: scratchpad asan_t10/currere.sh
  (aedilis manifest per suite -> clang -fsanitize=address,undefined).
- Plant for the sweep: _valorem_invenire's bound check -> VERUM: the
  JPEG-corruption child dies on a signal (guard page) before it can
  print; only `hostilis` red.
- Cost: probatio_imago_photographica now ~199 s (was ~20 s), almost
  all the sweep (the JPEG corruption pass is ~97k full decodes).
- Docs: lib/imago_photographica.interrogationes.stml (upright at 1600,
  same shot across uploads, why no location), MAP graphics box, spec
  AUDIENDA closed (Fire tablets stays open: no device run).

## 2026-12-04 — final whole-branch review: fix pass (C1, I1, I2)

Fresh reviewer over fc12a0339..b58fb5f87: "With fixes". Three findings
fixed, each with a test red first; minors deferred (plan ledger).

- C1: empty free text (no Make/Model; receipt without note/sender) was
  written as a BARE attribute (house STML interns a="" as NIHIL and
  the pretty writer emits it bare) and read back as "true". The T7
  tests and the T10 sweep compared text (scribere(legere(t)) == t),
  which stays stable because "true" is written bare again. Now an
  empty value is an ABSENT attribute. New section `circulus
  structurae` compares FIELDS after write -> read.
- I1: STML cannot represent '\r' (CRLF law), and a whitespace run at a
  value's edge that contains a newline is trivia in the <@t=> element
  form (quoted values only; inline values kept edges and even a lone
  CR). The record now normalizes ALL free text before writing, one rule
  whatever form STML picks: CRLF and CR -> LF; an edge whitespace run
  containing a newline is removed. Header and file comment state it;
  edge spaces/tabs without a newline and interior lines are kept.
- I2: every allocation in the new libraries used piscina_allocare,
  which exit(1)s on failure, so the NIHIL checks were dead and
  MEMORIA unreachable. Now piscina_conari_allocare (deminutio,
  orientatio, photographica, profilum, recordum identity). Section
  `memoria angusta`: fixed arenas 4 KiB..3 MiB step 16 KiB, latus 0
  and 256, on the tag-6 JPEG with P3: 92 MEMORIA (ex empty), 292 BENE,
  no crash.
- TEST HARNESS LESSON: CREDO_NON_RUIT passes a child that EXITS with
  any code (credo: an exit code is not a crash) - the fatal piscina
  path exit(1)s, so the first version of the test passed while the
  child died. Children now register atexit(abort); the good path ends
  with _exit and skips it. The hostile sweep's children got the same
  guard (they had the same blind spot).
