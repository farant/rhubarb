# imago_photographica Plan — a phone's photograph kept, shown upright at any size, and dated

**Ledger:** parcum "imago photographica" filed at T1; one opus per task.

**STATUS: APPROVED 2026-12-02** (Fran: "that plan looks good").

> **For agentic workers:** REQUIRED SUB-SKILL: Use
> superpowers:executing-plans (inline, per house convention, no
> implementer subagents) to implement this plan task by task, ONE
> TASK PER TURN with Fran's approval. Every task OPENS with a
> measurement that may re-slice it; a re-slice is shown to Fran
> before work continues. Steps use checkbox (`- [ ]`) syntax. Each
> task ends with an "Executed" note.

**Goal:** a JPEG or PNG from the phone (Safari upload or a native
picker) becomes an upright sRGB copy of exact size, a record keyed
by the original's SHA-256 with a capture identity and sourced dates,
and receipts. All of it comes from a pure library, and a thin tool
shows it.

**Spec:** `project-specs/imago-photographica-spec.md` (D1–D16, §I
what exists and the 2026-12-02 road measurements, §II EXIF, §III
orientation, §IV colour, §V the call, memory, record, refusals, §VI
tests, §VII–VIII non/anti-goals, AUDIENDA).

**Architecture.** Five modules, one job each. Parts 1–4 are pure (no
file, network or volumen call: D2). The record (part 5) builds text
and bytes; the caller stores them.
- **`imago_exif`** reads a TIFF block and locates it in a container
  (JPEG APP1 `Exif\0\0` through the decoder's segment index, PNG
  `eXIf`). It wants only `imago_forma.h` (segment types), never a
  decoder.
- **`imago_orientatio`** holds the eight EXIF orientations as exact
  pixel copies on `imago_typus.h`. It is not in `imago_opus`, whose
  header includes `imago.h` (the decoder dispatcher; spec §III allows
  "its own module"). Moving `imago_opus` would touch 15 callers.
- **`imago_deminutio`** is the band-fed area reducer with exact
  rational coverage (D4), on `imago_typus.h` + `imago_forma.h`
  (`ImagoFascia`). `IMAGO_SCALA_AREA` and its goldens stay untouched.
- **`imago_profilum`** recognises ICC profiles (sRGB, Display P3,
  other, malformed) from JPEG APP2 chunks, PNG `iCCP` (bounded
  inflate), `sRGB` and `cICP`. It converts P3 to sRGB with integer
  tables generated once (GENERATUM).
- **`imago_photographica`** is the call (§V.1: limits → index → EXIF
  → profile → scale choice → bands into the reducer → orient →
  colour), plus the record, receipts, derived copies and STML
  (`lib/imago_photographica_recordum.c`). `bin/imago_photographica`
  sits on top (D14).

## Global Constraints

- C89 with latina.h; Latin identifiers, comments, messages. `nomen`
  is `typedef`; latina.h macros are forbidden identifiers. No
  identifier made only of I V X L C D M (`dc`, `cd`, `mix`, `di`).
  Never `imus`/`ima`.
- `chorda` NOT NUL-terminated; `i32`/`i64` UNSIGNED. Offsets,
  coverage weights and colour intermediates that can be negative
  are `s32`/`s64`. TIFF offsets are checked as `i64` sums against the
  block length before every read.
- **Pure (D2):** no `filum_*`, `lectiones_*`, `volumen_*`, socket or
  `fopen` in `lib/imago_exif.c`, `lib/imago_orientatio.c`,
  `lib/imago_deminutio.c`, `lib/imago_profilum.c`,
  `lib/imago_photographica.c`, `lib/imago_photographica_recordum.c`.
  The tool does the I/O.
- **Integer only (decoders D3, spec D8):** no `f32`/`f64`/`<math.h>`
  in those six files. The P3→sRGB tables come from a committed Python
  generator into a GENERATUM `.c` (generata gate).
- **Location never kept (D6):** no function returns GPS values; the
  reader records only `gps_praesens`. No record, receipt, derived
  copy or tool output contains a coordinate. Derived copies are
  re-encoded PNG with no EXIF.
- **The original is never modified or re-encoded (D3).** The library
  takes `constans i8*` and never writes through it.
- **Every allocation from the caller's `Piscina`**; no `malloc`, no
  static mutable state. Size arithmetic in `i64` before allocation.
- **Never read past `datum + mensura`**, on any input.
- **Limits are arguments (D11).** Defaults: 50,000,000 pixels, 8192
  a side (Fran 2026-11-30), **64 MiB of bytes** (ruling, T1). Each is
  checked from the header before any decode.
- **Derived copies:** PNG (`imago_png_codificare`), sRGB, keyed by
  original SHA-256 + box + `IMAGO_PHOTOGRAPHICA_RECEPTA_VERSIO`
  (D9/D10). Regenerating gives byte-identical bytes within a recipe
  version.
- **Fixtures are synthetic (D16)** except T9's one real-road photo,
  committed only with its GPS blanked in place and only after Fran's
  OK. Fran's uploads stay in the scratchpad (they carry GPS) and are
  never committed raw. Generators are committed beside fixtures.
  cjpeg, djpeg and magick are test-time tools only.
- New C files through `./silva/scribe.sh`, with an aedilis tag in each
  header. `git add -N` new files, then
  `./tools/compile_tests_fontes_generare.sh`. Fixture reads go
  through `filum` (examen 96).
- Every test section is born red by a plant that COMPILES
  (`silva.planta`), recorded in the Executed note and the worklog.
- Commit through `silva.commissio(NUNTIUS, files, opus=ID)`. Heal the
  speculum capsule first. Freeze the tree while gates run.
- **Headers are reviewed by Fran before implementation: T1 STOPS.**
  T9 STOPS for the real fixture.

## Review Focus

Five conditions the spec implies but does not test, most likely
first. Each is pinned by a test in the named task.

1. **XMP APP1 before the Exif APP1** (one of the four uploads has
   `APP1 http://ns.adobe.com/xap/1.0/`). The locator takes the first
   APP1 whose payload starts `Exif\0\0`, not the first APP1. (T2
   `_locator_probare`.)
2. **Blank or zero dates** ("    :  :     :  :  " and
   "0000:00:00 00:00:00" are legal EXIF for "unknown") → date absent,
   not malformed, and the fallback to DateTime is still tried.
   (T2 `_dies_vacui_probare`.)
3. **Box larger than the image** (a screenshot or a small PNG under
   1600): no upscale. The copy is the upright image at its own size,
   and the record names the real size. (T6 `_parva_probare`.)
4. **Extreme aspect** (1×N, N×1, 3×5000): the short side rounds to at
   least 1. The reducer and orientation handle one-pixel rows and
   columns. (T4 `_extrema_probare`, T6 `_extrema_probare`.)
5. **Orientation tag of the wrong type or count** (LONG instead of
   SHORT, count 2, value 0 or 9): treated as 1 with
   `orientatio_mala` set, never refused. (T2
   `_orientatio_mala_probare`.)

---

## Task T1: Headers (STOP: Fran reviews)

**Files:** Create `include/imago_exif.h`, `include/imago_orientatio.h`,
`include/imago_deminutio.h`, `include/imago_profilum.h`,
`include/imago_photographica.h`, `lib/imago_photographica.worklog.md`.

**Interfaces.** Produces the following; T2–T10 implement it. Names are
proposals for Fran's review.

- **`imago_exif.h`** (includes `imago_forma.h`, `fasti.h` for
  `DiesHora`)
  - `ImagoTempus { DiesHora dies_hora; s32 offset_minuta; b32
    zona_nota; i32 millesimae; b32 praesens; }`: offset only when
    `zona_nota`; never guessed (D7).
  - `ImagoExif`:
    - `i32 orientatio` (1–8; 1 when absent or bad)
    - `b32 orientatio_absens, orientatio_mala`
    - `ImagoTempus captio` (DateTimeOriginal + OffsetTimeOriginal +
      SubSecTimeOriginal, else DateTime + OffsetTime) and `b32
      captio_ex_subsidio` (the fallback was used)
    - `character fabricator[LXIV]`, `character exemplar[LXIV]`
      (Make, Model; NUL-trimmed, capped, NUL-terminated C strings)
    - `b32 gps_praesens` (never values, D6)
    - `i32 latitudo_exif, altitudo_exif` (0 if absent; reported only)
  - `ImagoExifStatus`: `IMAGO_EXIF_BENE` = 0, `_ABSENS` (no block),
    `_NON_TIFF`, `_MAGICUS_MALUS`, `_TRUNCATUM`, `_CIRCULUS`,
    `_NIMIS_INTROITUUM`.
  - `ImagoExifStatus imago_exif_legere(constans i8* tiff, i32
    mensura, ImagoExif* exif)`: the struct is always filled (defaults
    on refusal). Caps: 512 entries per IFD, 8 IFDs visited.
  - `ImagoExifStatus imago_exif_invenire(constans i8* datum, i32
    mensura, constans ImagoRelatio* relatio, constans i8** tiff, i32*
    longitudo)`: JPEG first APP1 with `Exif\0\0`, or PNG `eXIf`, from
    `relatio->segmenta`. `_ABSENS` when none.
  - `ImagoExifStatus imago_exif_ex_datis(constans i8* datum, i32
    mensura, constans ImagoRelatio* relatio, ImagoExif* exif)`: the
    two together.
- **`imago_orientatio.h`** (includes `imago_typus.h`)
  - `Imago imago_orientare(constans Imago* fons, i32 orientatio,
    Piscina* piscina)`: a new upright image. 5–8 swap width and
    height; 1 copies. Outside 1–8 → copy as 1.
  - `i32 imago_orientationes_componere(i32 prima, i32 secunda)`:
    the orientation equal to applying `prima`, then `secunda` (the
    D4 table; the 64-pair test's oracle is built independently).
- **`imago_deminutio.h`** (includes `imago_typus.h`, `imago_forma.h`)
  - `ImagoDeminutor` (opaque).
  - `ImagoDeminutor* imago_deminutorem_aperire(i32 latitudo_fontis,
    i32 altitudo_fontis, i32 latitudo, i32 altitudo, Piscina*)`:
    NIHIL if a target side is 0 or larger than the source side (no
    upscale).
  - `b32 imago_deminutori_fasciam_dare(ImagoDeminutor*, constans
    ImagoFascia*)`: rows must arrive in order. FALSUM on a gap or
    after the last row.
  - `b32 imago_deminutoris_imago(ImagoDeminutor*, Imago* ex)`: VERUM
    once every source row has arrived.
  - `Imago imago_deminuere(constans Imago*, i32 latitudo, i32
    altitudo, Piscina*)`: whole-image convenience, one band.
- **`imago_profilum.h`** (includes `imago_forma.h`, `imago_typus.h`)
  - `ImagoProfilum`: `IMAGO_PROFILUM_NULLUM` = 0, `_SRGB`,
    `_DISPLAY_P3`, `_IGNOTUM`, `_MALUM`.
  - `ImagoProfilum imago_profilum_agnoscere(constans i8* icc, i32
    mensura)`: header `RGB `/`XYZ `, `rXYZ/gXYZ/bXYZ` within ±0.002
    of the D50-adapted primaries. **Not `wtpt`**: macOS's sRGB
    profile states D65 (0.9505, 1, 1.0891), Display P3 states D50
    (measured 2026-12-02).
  - `ImagoProfilum imago_profilum_ex_datis(constans i8* datum, i32
    mensura, constans ImagoRelatio*, Piscina*)`: JPEG APP2
    `ICC_PROFILE` reassembled in sequence order (a gap, duplicate or
    count mismatch → `_MALUM`). PNG: `iCCP` inflated through
    `flatura_zlib_inflare_in`, capped at 1 MiB; `sRGB` → `_SRGB`;
    `cICP` primaries 1 → `_SRGB`, 12 → `_DISPLAY_P3`, else
    `_IGNOTUM`.
  - `vacuum imago_p3_ad_srgb(Imago* imago)`: in place, alpha
    untouched.
- **`imago_photographica.h`**
  - `#define IMAGO_PHOTOGRAPHICA_RECEPTA_VERSIO 1` (D9; raised with
    `IMAGO_DECODIFICATOR_VERSIO` or any filter/colour/encoder change).
  - `#define IMAGO_PHOTOGRAPHICA_PIXELA_ORDINARIA 50000000`,
    `_LATUS_ORDINARIUM 8192`, `_OCTETI_ORDINARII 67108864`.
  - `ImagoPhotographicaOptiones { i32 octeti_maximi; i32
    pixela_maxima; i32 latus_maximum; }`: 0 means the default.
  - `ImagoPhotographicaStatus`: `IMAGO_PHOTOGRAPHICA_BENE` = 0,
    `_NIMIS_OCTETORUM`, `_NIMIS_PIXELORUM`, `_LATUS_NIMIUM`,
    `_NON_IMAGO`, `_FORMA_NON_DECODIFICATA` (format named), `_MALA`
    (decoder status passed through), `_MEMORIA`.
  - `constans character* imago_photographica_nuntius(
    ImagoPhotographicaStatus, ImagoForma)`: one sentence the phone
    page can show, **in English** (Fran, 2026-12-02: user-facing text
    is English; identifiers, comments and internal messages stay
    Latin).
  - `ImagoPhotographiae { ImagoForma forma; i32 latitudo, altitudo;
    (frame) ImagoExif exif; ImagoProfilum profilum; i32 notae; }`.
    `notae` bits: `IMAGO_PHOTOGRAPHICA_NOTA_DIMENSIONES_EXIF`
    (EXIF size ≠ frame), `_PROFILUM_MALUM`.
  - `ImagoPhotographicaStatus imago_photographiam_inspicere(constans
    i8* datum, i32 mensura, constans ImagoPhotographicaOptiones*,
    Piscina*, ImagoPhotographiae*)`: header, index, EXIF, profile;
    no pixel decode.
  - `ImagoPhotographicaStatus imago_photographiam_erigere(constans
    i8* datum, i32 mensura, i32 latus_longum, constans
    ImagoPhotographicaOptiones*, Piscina*, Imago* ex,
    ImagoPhotographiae*)`: §V.1, upright sRGB of exact size.
    `latus_longum` 0 = full size upright (on request, §V.2).
  - **Record and receipts** (`lib/imago_photographica_recordum.c`):
    - `ImagoExemplar { i32 latus_longum; i32 latitudo, altitudo;
      character forma[VIII]; i8 friatio[XXXII]; }`
    - `ImagoRecordum`:
      - `i8 friatio[XXXII]; i64 octeti; ImagoForma forma;`
      - `i32 latitudo, altitudo;` (frame)
      - `ImagoExif exif;` (no GPS beyond `gps_praesens`)
      - `ImagoProfilum profilum; i32 recepta_versio;`
      - `chorda identitas_captionis;` (D13: make + model +
        DateTimeOriginal + SubSec + offset, empty when absent)
      - `ImagoExemplar exemplaria[IV]; i32 exemplaria_numerus;`
    - `ImagoReceptio { i8 friatio_originalis[XXXII]; chorda mittens,
      nota; ImagoTempus tempus_mittentis; ImagoTempus
      tempus_receptionis; }` (D7/D13)
    - `ImagoPhotographicaStatus imago_recordum_facere(constans i8*
      datum, i32 mensura, constans i32* latera, i32 numerus,
      constans ImagoPhotographicaOptiones*, Piscina*, ImagoRecordum*
      recordum, chorda* exemplaria)`: SHA-256, inspection, and one PNG
      per side in `latera` (spec sizes 256, 1600).
    - `chorda imago_recordum_scribere(constans ImagoRecordum*,
      Piscina*)` / `b32 imago_recordum_legere(chorda, Piscina*,
      ImagoRecordum*)`; the same pair for `ImagoReceptio`. Text is
      STML.

- [ ] **Step 1: Measure.**
  - File the parcum and opera T1–T10.
  - Closed already (2026-12-02, recorded in the spec):
    - the iPhone P3 profile carries `rXYZ/gXYZ/bXYZ` and parametric
      `para` type 3 curves (AUDIENDA 4)
    - Safari sends full-size JPEG with EXIF intact
  - Measure now:
    - the closure of `stml.h` (aedilis `--partes`): part 5 may pull
      it; parts 1–4 must not.
    - `fasti.h` pulls no decoder.
    - how `./compile_tools.sh` builds a new `tools/X.c` (precedent:
      `icones_instrumentum`).
    - `IMAGO_SCALA_AREA` on 75×53 → 16×11: confirm it does not
      commute under mirror (the spec D4 claim), so T4's test has a
      known-red neighbour.
  - Record everything in the worklog.
- [ ] **Step 2: Draft the headers.** Head comments: pure (D2), no
  location (D6) verbatim, reduce-then-rotate and why (D4), dates and
  sources (D7), recipe version (D9), USUS blocks.
- [ ] **Step 3: Check.**
  - `./silva/examen.sh`, `./silva/formator.sh -vitia` and
    `./oratio/vocabula.sh -nova` on the new paths. Glossary for refused
    words (likely `exif`, `tiff`, `icc`, `srgb`, `gps`). Don't add an
    entry whose lemma is an English word (the 'sos' lesson, merge #13).
  - Each header compiles alone.
- [ ] **Step 4: STOP. Show Fran the five headers** and the 64 MiB
  byte default (`_nuntius` language decided: English).
  Commit the headers, the amended spec and this plan after approval.

---

## Task T2: EXIF reader and locator

**Files:** Create `lib/imago_exif.c`, `probationes/probatio_imago_exif.c`.

**Interfaces:** Consumes T1 `imago_exif.h`. Produces the reader for
T6–T7.

- [ ] **Step 1: Test-side EXIF writer** in the test:
  `_tiff_scribere(ScriptorTiff*, b32 magnus_finis, ...)` builds IFD0
  (Orientation, Make, Model, DateTime, pointers 0x8769/0x8825), the
  Exif IFD (0x9003, 0x9011, 0x9291, 0xA002/0xA003) and a GPS IFD with
  distinctive, plainly fake rationals (latitude 12/1 34/1 5678/100,
  longitude 98/1 76/1 5432/100). Both byte orders.
- [ ] **Step 2: Write the failing tests.**
  - `_tituli_probare`: every §II tag, II and MM; Make "Apple",
    Model "iPhone 15 Pro Max", captio 2026:12:02 01:33:27.461
    −05:00 `zona_nota`, `latitudo_exif` 5712 (the measured upload
    values).
  - `_orientationes_probare`: 1–8 read back; absent → 1 +
    `orientatio_absens`.
  - `_orientatio_mala_probare` (Review Focus 5): LONG, count 2, 0,
    9 → 1 + `orientatio_mala`, status BENE.
  - `_dies_probare`: with and without offset and sub-seconds;
    "+05:30"; fallback DateTime + OffsetTime sets
    `captio_ex_subsidio`.
  - `_dies_vacui_probare` (Review Focus 2): blanks and zeros →
    absent; then the fallback is tried.
  - `_gps_probare`: `gps_praesens` VERUM; the struct's bytes contain
    none of the GPS rationals' encodings (scan for the 8-byte
    numerator/denominator pairs).
  - `_locator_probare` (Review Focus 1): JPEG with XMP APP1 first,
    then Exif → the Exif block; PNG `eXIf`; JPEG without APP1 →
    `_ABSENS`.
  - `_hostilis_probare`: truncation at every length and four
    corruptions at every offset of a 300-byte block, II and MM, in a
    child with the guard page (pattern from
    `probatio_imago_hostilis.c`); IFD loop → `_CIRCULUS`; count
    65535 → `_NIMIS_INTROITUUM`; an offset to the last byte; a string
    count past the end → `_TRUNCATUM`, never a fault.
- [ ] **Step 3: Run and see them fail** (link: symbols absent).
- [ ] **Step 4: Implement `lib/imago_exif.c`.** Values of 4 bytes or
  fewer are inline, the rest by offset. Every read is checked as an
  `i64` sum against `mensura`. Visited IFD offsets are kept in a
  small array of 8. The time parse is local (the "YYYY:MM:DD
  HH:MM:SS" shape), not `fasti_ex_iso`, which refuses fractions
  (AUDIENDA 5 → ruling).
- [ ] **Step 5: Green, then plants** (the orientation default; the
  loop check; the 0x8825 presence test) → red. Worklog, commit.

---

## Task T3: Orientation

**Files:** Create `lib/imago_orientatio.c`,
`probationes/probatio_imago_orientatio.c`.

**Interfaces:** Consumes T1. Produces `imago_orientare`,
`imago_orientationes_componere` for T4 (commutation test) and T6.

- [ ] **Step 1: Write the failing tests.**
  - `_singulae_probare`: a 5×3 image with distinct pixels. For each
    of 1–8, compare with a hand-written expected array taken from the
    EXIF definition (row 0 / column 0 positions per §III, e.g. 6 =
    rotate 90° clockwise → 3×5, top-left becomes top-right).
  - `_compositio_probare`: for all 64 pairs, `orientare(orientare(I,
    a), b)` == `orientare(I, componere(a, b))`, byte for byte. The
    expected table is computed in the test by composing explicit 2×2
    integer matrices, not by the library.
  - `_extrema_probare` (Review Focus 4): 1×1, 1×7, 7×1 under all 8.
- [ ] **Step 2: Red** (link).
- [ ] **Step 3: Implement.** One loop: for each destination pixel,
  the source (x, y) from the orientation's mapping; 4-byte copies.
  `componere` is a constant 9×9 table.
- [ ] **Step 4: Green, plants** (swap 6 and 8; drop the size swap)
  → red. Commit.

---

## Task T4: Band-fed exact area reducer (D4)

**Files:** Create `lib/imago_deminutio.c`,
`probationes/probatio_imago_deminutio.c`.

**Interfaces:** Consumes T1 and `ImagoFascia` (decoders). Produces the
reducer for T6.

**The rule, fixed here (part of recipe 1):** source pixel i spans
units [i·w, (i+1)·w); destination pixel j spans [j·W, (j+1)·W) (W, w
= source, destination widths; the same vertically). Weight =
overlap_x · overlap_y, an exact integer. Accumulate premultiplied:
Σ(c·a·weight), Σ(a·weight), Σ(weight) in `i64`. Output alpha =
round(Σ(a·weight)/Σweight). Colour = round(Σ(c·a·weight) /
Σ(a·weight)), or 0 when Σ(a·weight) = 0. round(n/d) =
(2n + d) / (2d). All sums are taken over the same set under any of
the eight symmetries, so the result is symmetric. Memory: two
accumulator rows (a source row straddles at most two destination
rows when reducing) + the output.

- [ ] **Step 1: Write the failing tests.**
  - `_oraculum_probare`: random RGBA (fixed sors seed) at 75×53 →
    16×11, 33×7, 75×53 (identity), 1×1. Compare with a brute-force
    test-side oracle that intersects rectangles per output pixel in
    rational arithmetic, written independently of the library.
  - `_fasciae_probare`: the same images fed in bands of 1, 7 and 16
    rows == whole-image `imago_deminuere`, byte for byte.
  - `_commutatio_probare` (spec §VI.2, D4): for each orientation k
    and each of 75×53 → 16×11, 2016×1512 → 1600×1200 (a small
    stand-in: 252×189 → 200×150, same ratio), 97×61 → 13×9:
    `deminuere(orientare(I, k))` == `orientare(deminuere(I), k)`
    byte for byte, with the box's sides swapped for 5–8. **If it is
    not exact, stop: the spec's D4 is wrong; ledger and ask.**
  - `_vicinum_rubrum_probare`: the same check through
    `imago_scalare(..., IMAGO_SCALA_AREA)` FAILS at 252×189 →
    200×150 (T1 measured: orientation 2 differs in 63 bytes; at
    75×53 → 16×11 and 97×61 → 13×9 the old filter happens to
    commute, so the red neighbour must use the iPhone ratio).
  - `_extrema_probare` (Review Focus 4): 3×5000 → 1×1600, 5000×3 →
    1600×1, a transparent half (alpha 0) does not darken the edge.
  - `_recusationes_probare`: target larger than the source on either
    axis, or 0 → NIHIL; a band gap → FALSUM.
- [ ] **Step 2: Red** (link).
- [ ] **Step 3: Implement.** Per source row: its vertical overlap with
  the one or two destination rows; per pixel, the horizontal
  overlaps (precomputed per column: first destination column and
  split). When a destination row completes, finish it into the
  output and clear its accumulators.
- [ ] **Step 4: Green; plants** (truncate the rounding; drop the
  second accumulator row; weight by coverage without alpha) → red.
  Commit.

---

## Task T5: Colour profiles and P3 → sRGB

**Files:** Create `lib/imago_profilum.c`,
`tools/imago_profilum_tabulae.py`, `lib/imago_profilum_tabulae.c`
(GENERATUM), `probationes/probatio_imago_profilum.c`.

**Interfaces:** Consumes T1, the segment index, `flatura`. Produces
recognition and `imago_p3_ad_srgb` for T6.

**Tables (recipe 1):**
- decode: 256 entries, encoded → linear `i32` in 0..65535 (sRGB
  curve, which P3 shares: para type 3, g 2.4, a 0.94786, b 0.05214,
  c 0.07739, d 0.04045, measured)
- matrix: P3 D65 → sRGB D65 as integers ×2¹⁴, rows (from the
  primaries, computed by the generator)
- encode: 4096 entries indexed by linear >> 4 → 8-bit sRGB, clipped
  to [0, 65535] before indexing

The generator uses Python floats; the C file holds integers only.
The generata gate checks it.

- [ ] **Step 1: Write the failing tests.**
  - `_agnitio_probare`: profiles built in the test (header + tag
    table + `rXYZ/gXYZ/bXYZ/wtpt`) with the measured P3 primaries
    and the measured macOS sRGB primaries → `_DISPLAY_P3`, `_SRGB`.
    A white point of D65 or D50 changes nothing. AdobeRGB primaries
    → `_IGNOTUM`. A tag offset past the end → `_MALUM`.
  - `_jpeg_probare`: APP2 chunks 1/2 and 2/2 in order; out of order
    (reassembled); a gap (1/3, 3/3) → `_MALUM`; a duplicate →
    `_MALUM`; no APP2 → `_NULLUM`.
  - `_png_probare`: `iCCP` (profile deflated by `flatura_deflare`);
    an `iCCP` inflating past 1 MiB → `_MALUM`; `sRGB` → `_SRGB`;
    `cICP` 12 → `_DISPLAY_P3`, 1 → `_SRGB`, 9 → `_IGNOTUM`.
  - `_conversio_probare`:
    - P3 (0, 255, 0) → the generator's frozen expected value, out of
      gamut and clipped. Compute it once in Python (float, from the
      published matrix) and freeze it in the test with its
      derivation.
    - P3 greys (0, 128, 255) unchanged.
    - alpha untouched.
    - a whole 16×16 image equals per-pixel conversion.
- [ ] **Step 2: Red** (link).
- [ ] **Step 3: Implement**, with the generator writing the tables.
  Recognition reads only `rXYZ/gXYZ/bXYZ` (s15Fixed16), compared in
  fixed point within ±131 (0.002 × 65536).
- [ ] **Step 4: Green; plants** (compare `wtpt`; accept a gap;
  skip the clip) → red. Commit.

---

## Task T6: The call — upright reduced copy (§V.1)

**Files:** Create `lib/imago_photographica.c`,
`probationes/probatio_imago_photographica.c`,
`probationes/fixa/imago_photographica/generare.sh`, `fontes.py`, and
the fixtures it writes.

**Interfaces:** Consumes T2–T5, `imago_lectorem_aperire` /
`imago_lector_fascia`, `imago_caput`. Produces
`imago_photographiam_inspicere` and `imago_photographiam_erigere`
for T7–T9.

**Exact sizes (§I trap: never `imago_scalare_ad_limites`):**
- Upright size W×H (sides swapped for orientations 5–8).
- If max(W, H) ≤ L: no reduction (Review Focus 3).
- Otherwise long side = L, short side = (2·short·L + long) /
  (2·long), at least 1.
- The reducer runs in stored orientation (box sides swapped back for
  5–8), and the decoder scale is the largest s ∈ {1, 2, 4, 8} with
  ⌈w/s⌉ ≥ target w and ⌈h/s⌉ ≥ target h (PNG: s = 1).
- Measured case: 5712×4284 → 1600×1200 at s = 2 (2856×2142 in bands).

- [ ] **Step 1: Fixtures** (`generare.sh`):
  - `fons.jpg`, 400×300, baseline 4:2:0, cjpeg from `fontes.py`;
    the test inserts APP1 Exif for each orientation (tag-only
    fixtures).
  - `planum` 24 MP (5712×4284) and 48 MP (8064×6048), sequential and
    progressive, written **in the test** by the plane writer copied
    from `probatio_imago_hostilis.c` (`_jpeg_planum_scribere`: tiny
    files, exact known pixels; noted as a copy).
  - Lossless: 8 PNGs whose stored pixels are the inverse
    orientation of one 300×200 reference, each with `eXIf`, built in
    the test by `imago_orientare` + `imago_png_codificare` + a chunk
    splice (CRC by `flatura_crc32`).
- [ ] **Step 2: Write the failing tests.**
  - `_inspicere_probare`: forma, frame size, EXIF, profile, no
    pixel decode (piscina apex < 64 KiB on a 24 MP plane).
  - `_signum_tantum_probare`: for k = 1–8,
    erigere(fons + tag k, 256) == orientare(deminuere(decode(fons),
    box), k) byte for byte.
  - `_sine_damno_probare`: the 8 lossless PNGs → identical reduced
    images.
  - `_magnitudines_probare`: 24 MP → 1600×1200 and 256×192; 48 MP →
    1600×1200; orientation 6 → 1200×1600; `latus_longum` 0 → full
    upright size.
  - `_parva_probare` (Review Focus 3): 300×200 with box 1600 →
    300×200.
  - `_extrema_probare` (Review Focus 4): 3×5000 PNG, box 256 → 1×256.
  - `_colores_probare`: a P3-tagged plane converts; sRGB-tagged and
    untagged pass bit-identical.
  - `_recusationes_probare`:
    - bytes over the limit → `_NIMIS_OCTETORUM` before any decode
    - 50,000,001 pixels → `_NIMIS_PIXELORUM`
    - side 8193 → `_LATUS_NIMIUM`
    - a HEIC header → `_FORMA_NON_DECODIFICATA` with "HEIF" in
      `_nuntius`
    - random bytes → `_NON_IMAGO`
    - a truncated JPEG → `_MALA`
    - a malformed ICC → BENE, untouched,
      `IMAGO_PHOTOGRAPHICA_NOTA_PROFILUM_MALUM`
  - `_dimensiones_exif_probare`: EXIF says 5712×4284, frame says
    400×300 → `_NOTA_DIMENSIONES_EXIF`, the tag still applied.
  - `_memoria_probare` (§V.2, "gravis lentus"): the piscina
    high-water mark ≤ the stated bound for 24 MP and 48 MP
    sequential/progressive → 1600 and 256, and an Adam7 PNG (holds
    4F + the inflated stream, §V.2: stated as its own bound; phones
    never send it). The bound formulas go in the header comment and
    the worklog.
- [ ] **Step 3: Red** (link).
- [ ] **Step 4: Implement:** limits → `imago_caput` with segments →
  EXIF → profile → sizes → lector + deminutor fed band by band →
  orientare → `imago_p3_ad_srgb` if P3.
- [ ] **Step 5: Green; plants** (orient before reducing; s one
  step too large; skip the P3 step) → red. Commit.

---

## Task T7: Record, receipts, derived copies (part 5)

**Files:** Create `lib/imago_photographica_recordum.c`; extend
`probationes/probatio_imago_photographica.c` (new sections).

**Interfaces:** Consumes T6. Produces the record API for T8–T9.

**STML shape (fixed here):**
- `<photographia friatio="hex" octeti="" forma="JPEG"
  latitudo="" altitudo="" profilum="P3" recepta="1">`, with children:
  - `<orientatio valor="6" absens="non"/>`
  - `<captio dies="2026-12-02" hora="01:33:32" millesimae="281"
    offset="-05:00" fons="exif"/>`, or `zona="ignota"`
  - `<instrumentum fabricator="Apple" exemplar="iPhone 15 Pro Max"/>`
  - `<gps praesens="ita"/>`
  - `<identitas captionis="Apple|iPhone 15 Pro Max|2026:12:02
    01:33:32|281|-05:00"/>`
  - `<exemplar latus="1600" latitudo="1200" altitudo="1600"
    forma="PNG" friatio="hex"/>`…
- Receipt: `<receptio originalis="hex" mittens="" nota="">` with
  `<tempus fons="mittens" .../>` and `<tempus fons="receptio"
  .../>`.

- [ ] **Step 1: Write the failing tests.**
  - `_recordum_probare`: the fields from a tag-6 fixture with a GPS
    block; round trip scribere → legere → scribere byte-identical.
  - `_sine_loco_probare` (D6): the record text, the receipt text and
    every derived PNG contain none of the GPS rationals' decimal or
    hex forms; the PNGs contain no `eXIf`.
  - `_regeneratio_probare` (D9): make, drop the copies, make again
    → identical SHA-256 for every copy.
  - `_receptiones_probare` (D13): the same bytes received twice → one
    record (same key) and two receipts.
  - `_identitas_probare` (D13 as amended): two JPEGs identical except
    one maker-note byte → two keys, one `identitas_captionis`. No
    EXIF date → empty identity, never guessed.
  - `_tempora_probare` (D7): the capture time, sender time and
    receive time are kept separately with their sources; a missing
    offset is written `zona="ignota"`.
- [ ] **Step 2: Red. Step 3: Implement** (STML via
  `stml_elementum_creare`/`stml_attributum_addere`/`stml_scribere`,
  read via `stml_legere`). **Step 4: Green; plants** (drop
  `zona="ignota"`; key by the copy's hash) → red. Commit.

---

## Task T8: `bin/imago_photographica` (D14)

**Files:** Create `tools/imago_photographica.c`,
`tools/imago_photographica_fumus.sh`.

**Interfaces:** Consumes T6–T7. CLI:
`imago_photographica VIA [-latera 256,1600] [-exire DIR] [-imago
VIA.png]`. It prints the inspection and the record (STML). With
`-exire` it writes the derived copies named by their hash; with
`-imago`, the 1600 upright PNG to Read (the feedback-loop rule). It
never prints coordinates.

- [ ] **Step 1: Fumus script** (born red: the tool is absent): run
  the tool on a T6 tag-6 fixture into a temp area. Expect exit 0, the
  record contains `valor="6"`, the copy's size is 1200×… upright,
  and `grep` finds no GPS rational in stdout.
- [ ] **Step 2: Implement** (the file I/O is here, through `filum`;
  build with `./compile_tools.sh imago_photographica`).
- [ ] **Step 3: Green; run the tool on Fran's scratchpad uploads**
  (never committed). `-imago` on IMG_2316 (tag 6): look at the PNG.
  It must be upright. Executed note with the four records' dates,
  identity and timings. Commit.

---

## Task T9: The real-road fixture (§VI.1; STOP: Fran's OK)

**Files:** Create
`probationes/fixa/imago_photographica/gps_delere.py` and, after OK,
`probationes/fixa/imago_photographica/iphone_safari_6.jpg`.

- [ ] **Step 1: Measure:** pick the upload with orientation 6
  (3,883,032 bytes). `gps_delere.py` zeroes the GPS IFD's value
  bytes in place (length and every other offset unchanged). Check
  that our reader, `sips -g all` and `magick identify -verbose` find
  no coordinates.
- [ ] **Step 2: STOP. Show Fran** the size (~3.9 MB, against the
  fixture budget), the blanked check, and the `-imago` upright view.
  Fran decides whether it is committed.
- [ ] **Step 3: If yes:** `_via_vera_probare` checks:
  - erigere(…, 1600) → 1200×1600
  - the SHA-256 of the output pinned (our own golden, after Fran's
    look)
  - captio 2026-12-02 01:33:32.281 −05:00
  - identity "Apple|iPhone 15 Pro Max|…"
  - `gps_praesens` VERUM, and the record free of coordinates

  Commit.

---

## Task T10: Hostile sweep, docs, close

**Files:** Extend `probationes/probatio_imago_photographica.c`;
modify `lib/imago_photographica.worklog.md`, `MAP.txt`, a new
`lib/imago_photographica.interrogationes.stml`, the spec's AUDIENDA.

- [ ] **Step 1:** `_hostilis_probare`: truncation at every length and
  corruption at every offset of the tag-6 400×300 fixture and a
  lossless PNG, through `erigere`, in a child with the guard page.
  The result is a typed status, never a fault, a hang or a partial
  image.
- [ ] **Step 2:** One-off ASan + UBSan `-fstrict-flex-arrays=3` run
  over the five new suites (the merge #13 lesson). Record it.
- [ ] **Step 3: Docs.**
  - interrogationes: "how do I show a phone photo upright at 1600?",
    "how do I tell whether two uploads are the same shot?", "why is
    there no location in the record?".
  - MAP graphics box.
  - Close the spec's AUDIENDA.
- [ ] **Step 4:** All five suites + `./compile_tests.sh imago` (no
  regression in the decoders) + the fumus. Final whole-branch review
  per superpowers:executing-plans. Commit.

## Executed

(Notes per task, appended as they finish.)

**T8 (2026-12-03).** `bin/imago_photographica` +
`tools/imago_photographica_struere.sh` + actio + fumus (born red:
tool absent; plants P1–P4 red). Ruling: house struere/actio pattern
instead of `compile_tools.sh`. Ruling: the fixture is 400×300, so the
fumus expects 300×400 (no upscale) and 192×256, not "1200×…". Four
uploads, all upright when viewed:

| upload | tag | captio | identity | time / peak |
|---|---|---|---|---|
| IMG_2315 | 1 | 2026-12-02 01:33:27.461 −05:00 | Apple\|iPhone 15 Pro Max\|2026:12:02 01:33:27\|461\|-05:00 | 0.90 s / 35 MB |
| IMG_2316 | 6 | 01:33:32.281 −05:00 | …01:33:32\|281\|-05:00 | 0.88 s / 43 MB |
| IMG_2317 | 8 | 01:33:38.837 −05:00 | …01:33:38\|837\|-05:00 | 0.88 s / 43 MB |
| IMG_2318 | 3 | 01:33:48.090 −05:00 | …01:33:48\|090\|-05:00 | 0.92 s / 44 MB |

All Display P3, `gps praesens="ita"`, no coordinate in any output.
IMG_2316 vs ImageMagick colour-managed: PSNR 47.1 dB.

**T9 (2026-12-03).** Fran: "yes, i think those are okay to commit".
`gps_delere.py` (15 GPS entries zeroed in place, 3,883,032 bytes
unchanged); ImageMagick / mdimport / whole-file search find no
coordinates. `iphone_safari_6.jpg` + test `via vera` (fixture guard,
1200×1600, captio 2026-12-02 01:33:32.281 −05:00, identity, PNG
goldens `1ba7cbaa…` 256 and `5d28c18a…` 1600). Plants: orientation
skipped (red on dims and goldens), unblanked original over the fixture
(red on the guard alone).

**T10 (2026-12-03).** `hostilis`: 212,946 calls (every truncation,
4 corruptions × every offset, PNG also with CRC refreshed) against a
guard page, each checked for typed status / exact size / empty on
failure AND a record round trip. Found and fixed two bugs: the record
reader capped `i32` at 0x7FFFFFFF (T7; refused header with a huge
width), and signed overflow in `_primariae_congruunt` (T5; found by
the one-off ASan+UBSan run, which is now clean over all five suites).
Plant (EXIF value bound dropped) red. Docs: interrogationes, MAP,
AUDIENDA (Fire tablets still open). Suite cost: ~199 s.

