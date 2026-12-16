<!-- issue 00875 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# entitates_html.c and quaestio.c hand-code UTF-8 encoding and decoding instead of using utf8

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/entitates_html.c, lib/quaestio.c (duplicates of lib/utf8)
platforms: all
found by: inventory/out/L21.md, section utf8 (Notes)

## What is wrong
The house has a strict UTF-8 library (utf8.h: `utf8_decodere`,
`utf8_codere`, `utf8_longitudo_byte`). Two files keep their own
copies and do not include utf8.h:

- lib/entitates_html.c has a private encoder `_utf8` (code point to
  1-4 bytes).
- lib/quaestio.c (`ad_ascii`) decodes by lead byte itself. Its decoder
  takes the length from the lead byte and then shifts in the next bytes
  without checking that they are continuation bytes, and without
  rejecting overlong forms or surrogates, which `utf8_decodere` does.
  Malformed input is therefore mapped to some code point rather than to
  '?'.

## Where
- `lib/entitates_html.c:25-52` `_utf8 (i32 punctum, character* exitus)`
  with `exitus[ZEPHYRUM] = (character)(0xC0 | (punctum >> VI));` etc.
- `lib/quaestio.c:86-88`
  `s32 longitudo = (b & 0xE0) == 0xC0 ? II : (b & 0xF0) == 0xE0 ? III : (b & 0xF8) == 0xF0 ? IV : I;`
  and `:101-105` the continuation bytes shifted in unchecked
  (`codex = (codex << VI) | (i32)(textus.datum[i + k] & 0x3F);`)
- neither file includes `utf8.h`

## Why it matters
Two more places to get UTF-8 wrong, and one of them (quaestio) is
laxer than the house rule: bad bytes in a model's answer turn into
wrong characters instead of the '?' the function otherwise uses for
what it cannot show.

## Suggested fix
Replace both with calls to `utf8_codere` and `utf8_decodere` (treating
a -1 from the decoder as one bad byte, '?').

## How to verify
Feed `ad_ascii` the bytes C3 41 (lead byte followed by ASCII): after
the change the result is "?A" rather than one substituted character;
entitates_html tests still pass.
