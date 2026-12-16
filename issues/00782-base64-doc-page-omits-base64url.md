<!-- issue 00782 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# docs/bibliothecae/base64.html omits base64url, half the library

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae/base64.html (generated from the bibliothecae inventory ledger)
platforms: all
found by: inventory/out/L02.md, base64, Notes

## What is wrong

The doc page for base64 describes standard base64 only and names mensa
and plist as its users. Since then the library gained base64url
(RFC 4648 section 5) with strict canonical decoding and a no-arena
writer, used by admissio, tessera_es256, horreum and others. The page
says nothing of it. Its "Last change" row reads 2026-08-19 f683e78a.

## Where

- `docs/bibliothecae/base64.html:16` the one paragraph ("encode bytes
  into a chorda, decode a chorda into bytes ... used by mensa and
  plist")
- `include/base64.h` declares `base64url_codificare`,
  `base64url_scribere`, `base64url_longitudo_codificata`,
  `base64url_decodificare`

## Why it matters

A reader looking for a token-safe encoding would conclude the house
has none and write another.

## Suggested fix

The page is generated: edit the bibliothecae inventory ledger entry
for base64 to mention base64url, its strictness, and the wider list of
users, then regenerate.

## How to verify

Regenerate the page and read it against include/base64.h.
