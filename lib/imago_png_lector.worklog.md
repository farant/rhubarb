# imago_png_lector worklog

## 2026-12-01 — T4: decoder, non-interlaced

**Shape.** `aperire` does every refusal:
- the chunk walk (length against what remains BEFORE the CRC)
- the bounded inflate into an exact-size buffer (`flatura_zlib_inflare_in`)
- unfiltering in place, row by row
- the palette-index scan

`fascia` only expands rows to RGBA and cannot fail. So a PNG is refused at
open or never: no band-three surprise. Memory = h·(1+rowbytes) + 16 RGBA
rows (+ the image for `decodere`). One IDAT is used in place; several are
copied once into one buffer (sum ≤ input size).

**Fixtures (probationes/fixa/imago_png/, 20,532 bytes).** `fontes.py` writes
the PNGs by hand (Python zlib + struct): every legal type × depth, tRNS for
types 0/2/3, and the hostile h_* cases. Two (m_rgba8, m_p8) come from magick
via libpng (adaptive filters, real encoder). Each row y uses filter y % 5,
so all five filters appear in every image.
- ORACLE = magick decoding each file. The golden is the HIGH byte of
  `-depth 16 -endian MSB RGBA:`.
- Measured: magick ROUNDS to 8 bits (0x01FF -> 2, 0xFE00 -> 253), and the
  spec rule is the high byte. The 16-bit fixtures carry noisy low bytes;
  50-92 samples per file would differ under rounding.
- TRAP 1: magick's 16-bit RGBA: is little-endian by default. The first run
  took the low byte, and rgb16 differed from rgb8 in 251 bytes until
  `-endian MSB`.
- TRAP 2: macOS is case-insensitive, so h_ABCD.png and h_abCD.png were one
  file. Renamed h_criticum / h_accessorium.

**Strictness as D9.**
- Refused:
  - critical-chunk CRC (bit 5 of byte 0 clear = critical)
  - Adler
  - NIMIS_DATORUM (inflate past IHDR)
  - TRUNCATUM (stream shorter, or cut mid-chunk)
  - unknown critical chunk (NON_SUSTENTATUM)
  - CAPUT_MALUM: bad IHDR, duplicate IHDR/PLTE/tRNS, PLTE bad for type 3,
    tRNS longer than PLTE, missing PLTE, non-letter chunk type
  - DATUM_MALUM: filter > 4, palette index ≥ PLTE length
- Flagged:
  - ancillary CRC (chunk skipped)
  - bytes after IEND or after the zlib stream (POST_FINEM)
  - no IEND with complete IDAT (SINE_FINE)
- Lenient (pixels unaffected): PLTE in types 0/2/4/6, tRNS in 4/6 ignored.
- Adam7 -> NON_SUSTENTATUM "intertextura Adam7" until T5, in caput too.
- Limits (caller + hard 2^29) are checked in i64 in caput and before any
  allocation. The inflated size and a band must fit i32, else NIMIS_MAGNA.

**Tests:** 11 sections, all green first run, then proven by 4 plants:
- Paeth tie `pb <= pc` -> `<` (matrix red)
- ancillary bit ignored (crc red: tEXt bad CRC refused)
- palette index unchecked (h_index decodes)
- `linea_prima + 1` (fasciae red at linea_prima; matrix too, since
  decodere copies by it)

stb comparison: all 8 repo PNGs exact, including the briar icon's private
`deBG` chunk after IDAT and pictor's eXIf/iTXt.

Lint: bpp/plte/trns/_lege32/_defiltrare renamed (octeti_pixeli, tabula_*,
perspicuitas*, _legere_quattuor, _filtrum_solvere). Glossary: `paeth`
(proper name) and `perspicuitas` (classical Latin) added.

## 2026-12-01 — T5: Adam7 + round trip

Adam7 is a constant table (x0, y0, dx, dy) plus `_octeti_transitus`, the
ONE place that says how many inflated bytes a pass carries. Zero width or
height means 0 bytes, not even a filter byte. The expected size and the
unfilter walk both go through it, so they cannot disagree. A plain image is
"one pass" with the full width and height, so unfiltering and the palette
check are per-pass functions (`_versus_solvere`, `_indices_probare`) with no
interlaced/plain fork.

Interlaced images are scattered into a whole-image RGBA buffer in aperire.
That buffer IS the single band (header: "Intertexta: fascia una, imago
tota"), and decodere hands it over with no copy. Peak memory then is
inflated + image + one RGBA row. The size check in caput now limits the band
as the whole image when interlaced.

Fixtures (fontes.py): every matrix file has an `_i` twin with the same
pixels. generare.sh has magick decode each twin and cmp it with the plain
golden (ORACULUM DISCREPAT aborts), so no twin goldens are stored. libpng's
own Adam7 comes from `magick -interlace PNG` (m_rgba8_i, m_p8_i). Tiny
images: a1x1, a3x2, a1x9 (rgba8) and a3x2_g1 (1-bit gray, sub-byte rows in
tiny passes), each with its own magick golden. The regeneration left all 13x7
T4 fixtures byte-identical (fons(lat, alt) with defaults reproduces the
old sequence). Fixtures are now 29,494 bytes.

Tests: 15/15 (adam7: 24 twins == plain golden, with interlace byte asserted
1; adam7 minimae; adam7 fasciae: one band of 7 rows, then FALSUM;
reditus: imago_png_codificare of alpha 0 / 1 / 255, 1x1, 257x3 back
exactly). T4's "Adam7 -> NON_SUSTENTATUM" check became "interlace method 2
-> CAPUT_MALUM".

Plants:
- Empty pass given a filter byte: only adam7 minimae went red. The 13x7
  twins have no empty passes, so Review Focus 1 is the only guard.
- Pass 6 starting at column 0: adam7 went red.

Glossary: `adam7` (proper name). Lint: alphae -> valores_alpha.

## 2026-12-01 — T10: hostile input

Fuzz (probatio_imago_hostilis: every prefix, every offset x 4 values, with
and without recomputed CRCs, 20,000 seeded mutations; input flush
against an unmapped page) found no crash or over-read in the reader.

One real finding, the header lie: IHDR 20000 x 20000 RGBA with an 11-byte
IDAT made aperire allocate the 1.6 GB inflate buffer before inflating 9
bytes into it. Fix: deflate cannot expand one input byte past 1032
output bytes (a length-258 match with 1-bit length and distance codes:
258 bytes per 2 bits), so `crudum > idat_summa * 1032` = TRUNCATUM
"fluxus brevior capite" before the reader struct, the IDAT copy or the
buffer is allocated. Red first in `_mendacia_probare` (apex 1.6 GB),
then apex 0.

Plant (plan): the chunk-length check in the walk removed -> the
truncation sweep faults on the guard page (red), restored (green).

Truncation of any PNG yields 12 images: the prefixes that cut inside the
IEND chunk (accepted with IMAGO_NOTA_SINE_FINE, per D9).
