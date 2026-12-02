
## 2026-10-27 - truncated input is INCOMPLETUS, not corruption

`flatura_inflare` never returned FLATURA_STATUS_INCOMPLETUS (the name
existed only in the message table). On running out of input the bit
reader returns -1 and the Huffman decoder fails; the failure surfaced as
whatever the caller was decoding - FRACTA_DATUM or FRACTA_DISTANTIA.
lib/git reads pack objects through a 64 KB window it quadruples ONLY on
INCOMPLETUS, so any packed object whose compressed form exceeds 64 KB
was unreadable. Invisible until a `git gc` packed a 537 KB blob as the
delta base of lib/piscina.c: pythonica's differre_git test went red.
(The audit swarm had seen it on 10-19: probe
probationes/fixa/sondae_auditus/flatura_r2.c.)

Fix: `FlaturaLector.exhaustus`, set where the reader runs dry
(`_flatura_legere_bits` past the end; Huffman with no bits left or a code
longer than the real bits that remain); `flatura_inflare` maps any
failure after exhaustion to INCOMPLETUS. Genuine corruption (reserved
block type) is still corruption. Only lib/git branches on INCOMPLETUS;
every other caller tests == OK. gzip path untouched.

Tests: probatio_flatura 'truncatio = INCOMPLETUS' (200 KB, deflated and
stored, eight cut points each -> INCOMPLETUS; full -> OK; BTYPE 11 ->
not INCOMPLETUS); probatio_git 'sarcinam magnam' builds a hermetic
one-object pack + idx v2 (300 KB blob, > 64 KB compressed) and reads it.
Plant (mapping disabled): both red.

## 2026-12-01 — flatura_zlib_inflare_in + flatura_adler32 (imago decodificatores T3)

New: `flatura_zlib_inflare_in` inflates a zlib stream into a buffer the
caller owns and never writes past `capacitas`, so a hostile PNG cannot
inflate beyond what its IHDR declares. `flatura_adler32` uses the 5552-byte
block rule. `flatura_status_nuntium` now covers NIMIS, ZLIB_FRACTA and
ADLER_FRACTA.

Shape:
- `FlaturaOutput` gains `limitatum` + `nimis`. In bounded mode
  `_flatura_output_scribere` checks the limit BEFORE writing and sets the
  sticky flag instead of growing.
- The inflate core is now `_flatura_inflare_nucleus(lector, output,
  piscina)` returning a status. The old `_flatura_inflare_internus` is a
  thin wrapper that builds a growing output, so `flatura_inflare` and gzip
  keep their exact path.
- The core returns NIMIS right after any literal, copy or stored byte that
  hit the flag, so a stream that wants gigabytes stops at the first byte
  over.
- Bounded mode allocates no 32 KB window. Copies read straight from the
  caller's buffer (it is contiguous), and a distance of 0 or beyond the
  output start is FRACTA_DISTANTIA. Growing mode still reads its own
  window without that check (unchanged behaviour; a hostile distance there
  reads uninitialised window bytes; out of scope).
- Growing happens only in unbounded mode (`!limitatum &&`). The first plant
  showed why: with `>` in the bounded check, the grow branch ran on the
  caller's buffer with piscina NIHIL and memmoved to address 0.

Stream end: the Huffman reader pushes bits back, so `lector.positus`
runs ahead. The deflate end is `positus - bits_in_buffer/8` (whole bytes
still buffered); the leftover partial bits are the last byte's padding.
The tests prove `consumpta` with 3 junk bytes after the trailer.

INCOMPLETUS: any failure after the reader ran dry, except NIMIS (that is
the caller's limit, not truncation). Also a trailer shorter than 4 bytes,
or input under 2 bytes.

Tests (probatio_flatura, 5 new sections, 19/19):
- zlib reditus: levels 0/1/6/9, wrapped by hand with a slow per-byte
  Adler in the test.
- zlib alienum: a Python zlib stream (compressobj(9) + Z_SYNC_FLUSH mid
  stream), i.e. a DYNAMIC Huffman block and then a stored block after a
  Huffman block, which flatura_deflare never emits. Also through
  flatura_inflare.
- zlib limes: one short -> NIMIS with canary intact; exact -> OK with
  canary after the end intact; four truncations -> INCOMPLETUS.
- zlib caput et cauda: CM 7, CINFO 8, bad FCHECK, FDICT -> ZLIB_FRACTA;
  one Adler bit -> ADLER_FRACTA; the new messages are not "Error ignotus".
- adler-32: "Wikipedia" 0x11E60398, empty 1, 1 MiB of 0xFF and 5553 bytes
  against the slow sum.

Plants: `>=` -> `>` in the bounded check went red at status, canary and
scripta (zlib limes); Adler not compared went red at ADLER_FRACTA.

LATENT BUG FOUND, NOT FIXED (park 01M8SEVRT62D): `_flatura_saltare_ad_byte`
throws away the whole bit buffer before a stored block, and after a
Huffman block the buffer can hold more than 7 bits. A byte is lost only if
(longest code - EOB code length) >= 4. Real encoders give EOB one of the
longest codes, so the Python sync-flush stream decodes fine; a valid
hand-made table would break it. Fix = drop only `bits_in_buffer & 7`, but it
needs a red test first (hand-written dynamic block).

## 2026-12-01 — inflate: tables once per stream, byte alignment (imago final review)

- **C3: Huffman tables were allocated per block from the caller's piscina, with `piscina_allocare` (exits on failure).** Every fixed block rebuilt both fixed tables, every dynamic block allocated three tables (up to ~200 KB at 15-bit codes). A 125 KB PNG of 100,000 empty fixed blocks reached a 176 MB apex; on a fixed-size piscina the process exited instead of returning. Now: fixed tables built once per inflation; dynamic tables kept in stores that grow only when a longer code arrives (`HuffmanTabula.capacitas`, `_flatura_tabulam_parare`, `piscina_conari_allocare`); `codices` on the stack; builders return FlaturaStatus and an allocation failure is `FRACTA_ALLOCATIO`. Apex no longer depends on block count (test: 1 vs 10,000 fixed blocks, 1 vs 200 dynamic blocks; PNG 1 vs 100,000 blocks in the hostile suite).
- **M5 / park 01M8SEVRT62D: `_flatura_saltare_ad_byte` dropped whole bytes.** The Huffman reader pushes unused bits back, so after an EOB code at least 4 bits shorter than the table's longest code the buffer holds whole unread bytes; the stored-block alignment threw them away. Now it drops only `bits_in_buffer & 7`. zlib never produced the shape (the reviewer's 150 streams), so the red test is a hand-built dynamic block (EOB 1 bit, longest code 15) followed by a stored block; Python's zlib decodes the same stream to "AXYZ".
