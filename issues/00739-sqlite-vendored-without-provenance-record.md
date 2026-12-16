<!-- issue 00739 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Vendored sqlite has no checksum or provenance record, unlike bearssl

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: vendor/
platforms: all
found by: audits/2026-12-15/R06-knotapel-archivum-vendor.md F2

## What is wrong

The vendored BearSSL tree has vendor/bearssl/VENDOR.md with the
upstream commit, the licence and a whole-tree checksum, and a gate
(tools/bearssl_probare.sh) checks that checksum. The vendored sqlite
(vendor/sqlite3.c, vendor/sqlite3.h) has only one line in
vendor/unitas.stml (the unit description file): origin, version and
"dominium publicum" (public domain). There is no checksum of the
amalgamation, no exact download URL and no date, and nothing checks
that the two files are unmodified.

## Where

- `vendor/unitas.stml:3` `<origo via="sqlite3.c sqlite3.h" fons="https://sqlite.org" versio="3.53.3" licentia="dominium publicum"/>`
- vendor/ holds no VENDOR.md or licence file for sqlite (only vendor/bearssl/LICENSE.txt).

## Why it matters

A hand edit or a partial upgrade of the 9.5 MB amalgamation would
go unnoticed. This is a record gap, not a legal one: public-domain
code needs no licence file.

## Suggested fix

Add a short vendor/SQLITE.md (or a second block in the same form as
VENDOR.md) giving the amalgamation's download URL, date and the
SHA3-256 published on sqlite.org, plus local sha256 of both files,
and have the bearssl gate (or a sibling) recompute them.

## How to verify

Change one byte of vendor/sqlite3.c in a scratch copy and run the
gate: it should fail; restore it and the gate passes.
