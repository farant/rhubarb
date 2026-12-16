<!-- issue 00748 | source: audit of 2026-12-15 | written 2026-12-15 -->
# tls13.h does not say it rests on BearSSL, and it seeds from a second entropy source

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/tls13 (house TLS 1.3 machine)
platforms: all
found by: R11-lib-s-z.md F6

## What is wrong

tls13 is presented as the house TLS 1.3 machine, and its header lists
what it is without ("sine fossis, sine platforma, sine horologio, sine
globalibus": no sockets, no platform, no clock, no globals). It does not
say that all its cryptography comes from the vendored BearSSL: record
protection, key schedule, X.509 decoding, elliptic curves, hashes, and
the random generator. BearSSL appears in the header only as a comparison
("as tls_bearssl.c does with BearSSL"). When no random source is passed
in, it seeds BearSSL's HMAC-DRBG from BearSSL's own system seeder, while
the rest of the house (for example uuid.c) uses fortuita_systematis from
fortuita.h. So there are two paths to system entropy.

## Where

- `include/tls13.h:1-4` `/* tls13.h - MACHINA clientis TLS 1.3 ... -
  sine fossis, sine platforma, sine horologio,` / ` * sine
  globalibus. ... ut tls_bearssl.c cum BearSSL facit.`
- `include/tls13.h:13` `datum in ligat); fors per reditum (NIHIL =
  HMAC-DRBG semine systematis).`
- `lib/tls13.c:1356` `br_prng_seeder semen = br_prng_seeder_system(NIHIL);`
- lib/tls13_clavis.c and lib/tls13_recordum.c include
  "../vendor/bearssl_amalgama.h"
- `lib/uuid.c:49` `si (!fortuita_systematis(bytes, XVI))` (the other path)

## Why it matters

A reader of the header would think tls13 is self-contained; its real
dependency (and its trust in a vendored library) is not stated. Two
entropy sources mean two places to audit and port (each has its own
Windows and platform handling).

## Suggested fix

Add a line to tls13.h naming BearSSL as the provider of the primitives.
Consider seeding the DRBG from fortuita_systematis so there is one
entropy source in the house.

## How to verify

Read tls13.h; and `grep -rn br_prng_seeder_system lib` should list no
house file once seeding goes through fortuita.
