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
