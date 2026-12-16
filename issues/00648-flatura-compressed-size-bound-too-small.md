<!-- issue 00648 | source: audit of 2026-12-15 | written 2026-12-15 -->
# flatura_maxima_magnitudo_compressa can be smaller than the real compressed output

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: likely
area: lib/flatura.c
platforms: all
found by: M04-formats-archives-documents.md F2 (audit park r4)

## What is wrong

`flatura_maxima_magnitudo_compressa` (the worst-case compressed size
for a given input size) uses the stored-block formula: input plus 5
bytes per 65535-byte block plus 18 for a gzip header and trailer. The
audit probe r4 says the bound is exceeded by fixed-Huffman output on
incompressible data and by empty input. The deflater may choose a fixed
Huffman block, which for bytes 144-255 costs 9 bits each, so output can
exceed the stored-block size. Empty input still needs one block.
The function is unchanged since the audit of 2026-10; the audit M04
infers the park is still open; the probe was not run.

## Where

- `lib/flatura.c:2253-2264`:
  `numerus_blocks = (mensura_originalis + 65534) / 65535;`
  `redde mensura_originalis + (numerus_blocks * V) + XVIII;  /* +18 pro gzip header/trailer */`
- `probationes/fixa/sondae_auditus/flatura_r4.c:1` "sonda flatura r4: flatura_maxima_magnitudo_compressa non est maxima - nivellus fixus et datum vacuum superant"
  (the probe fills 1000 bytes with values 144..255 and compares)

## Why it matters

A caller that sizes a buffer from this bound and compresses into it can
overflow or be refused. For n = 0 the formula gives 0 + 0 + 18, with no
room for the empty final block.

## Suggested fix

Either make the deflater fall back to a stored block whenever a block's
coded size would exceed its stored size (then the stored formula is a
true bound, with numerus_blocks at least 1), or use a looser bound such
as zlib's `n + n/8 + n/64 + 11` plus header and trailer. Turn flatura_r4.c
into a test section and delete the probe.

## How to verify

Run the r4 probe: before the fix it prints a raw output larger than
"limes"; after, never. Add a test over random bytes 144..255 and over
empty input at each compression level.
