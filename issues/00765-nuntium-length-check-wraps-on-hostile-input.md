<!-- issue 00765 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# nuntium's reader and persistentia_nuntium's log reader check lengths with a sum that wraps

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: lib/nuntium.c, lib/persistentia_nuntium.c
platforms: all
found by: inventory/out/L14.md, sections nuntium (Notes, state) and persistentia_nuntium (Notes); unit summary item 1

## What is wrong
nuntium is the house's protobuf-style binary encoding. Its reader
(`NuntiumLector`) checks that a length-delimited field fits with
`_lector_habet_bytes` ("reader has bytes"), which computes
`lector->positio + n <= lector->mensura`. `i32` in latina.h is
`insignatus integer` (unsigned 32-bit), so the sum wraps. The length
itself is read as a 64-bit varint and cast to `(i32)`, so a length
above 2^32 is also silently truncated.

A crafted length close to 2^32 makes the sum wrap to a small number,
the check passes, `nuntium_legere_bytes` returns a view whose
`mensura` (size) is that huge length, and the cursor `positio` moves
backwards (wraps). `nuntium_saltare_field` (skip field) has the same
pattern. persistentia_nuntium's log reader (the append-only event log
file behind concha and tools/sputnik) repeats it with
`positio + (i32)length > log_datum.mensura`.

No test feeds malformed or truncated bytes to either reader.

## Where
- `include/latina.h:4073` `nomen insignatus integer       i32;`
- `lib/nuntium.c:134` `redde (lector->positio + n) <= lector->mensura;`
- `lib/nuntium.c:549` `si (!_lector_habet_bytes(lector, (i32)length))` (skip field)
- `lib/nuntium.c:554` `lector->positio += (i32)length;`
- `lib/nuntium.c:708` `si (!_lector_habet_bytes(lector, (i32)length))` (read bytes)
- `lib/nuntium.c:716` `result.mensura  = (i32)length;`
- `lib/persistentia_nuntium.c:612` `si (positio + (i32)length > log_datum.mensura)`
- `lib/persistentia_nuntium.c:638` `positio += (i32)length;`

## Why it matters
For files the house wrote itself this never triggers. But a damaged
log file (a torn write, a disk fault) or any input that arrives from
outside can make the reader hand back a view far past the end of the
buffer, so the next read is out of bounds, or loop because the cursor
went backwards. A decoder should reject any length that does not fit,
whatever the input.

## Suggested fix
Compare without addition: reject when `length > (u64)(mensura -
positio)` (with `positio <= mensura` already true), before any cast to
`i32`. Do the same in persistentia_nuntium's loop. Add tests that feed
a length of 0xFFFFFFF0, a length above 2^32, and a truncated buffer,
and assert the reader reports an error and does not move backwards.

## How to verify
The new tests pass under ASan/UBSan; reading a buffer whose length
field is 0xFFFFFFFF sets the reader's error flag and returns an empty
view.
