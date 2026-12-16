<!-- issue 00754 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# base64_decodificare accepts '=' inside the input and decodes it as zero bits

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: lib/base64.c (standard base64 decoding)
platforms: all
found by: inventory/out/L02.md, base64, Notes

## What is wrong

The standard (padded) decoder skips any '=' in the third or fourth
place of every quad, not only the last quad, and it accepts a quad
whose third place is '=' while the fourth is a letter. The output
length is computed only from '=' at the very end of the input, so a
'=' in the middle is decoded as six zero bits and the call reports
success. For example "QQ==QUJD" should be refused but decodes to the
six bytes 'A', 0, 0, 'A', 'B', 'C'; "QQ=B" is also accepted.

(The base64url decoder in the same file is strict and refuses '='
entirely; this concerns only the standard alphabet. The arena
allocation at line 180 is not a fault: piscina_allocare aborts on
failure.)

## Where

- `lib/base64.c:212` `si (c != '=')` and `:226` `si (d != '=')`
  inside the loop over every quad (`:183`)
- `lib/base64.c:66-77` the decoded length counts '=' only at the end
  of the input

## Why it matters

Callers (mensa, plist, horreum, custodia, admissio, argon2id's PHC
reader among others) take a successful decode as proof the input was
well formed. Malformed input silently becoming different bytes can
pass a check it should fail (for example two spellings of one value),
and garbage in a plist <data> element is accepted without complaint.

## Suggested fix

Allow '=' only in the final quad; within it, allow "x==" or "xy=" and
refuse '=' in the third place followed by a non-'=' fourth. Optionally
also refuse non-zero leftover bits before the padding, as the
base64url decoder does, so every byte string has one spelling.

## How to verify

Add to probatio_base64.c: "QQ==QUJD", "QQ=B" and "Q===" must return
datum NIHIL; "QQ==" and "QUI=" must still decode to "A" and "AB".
