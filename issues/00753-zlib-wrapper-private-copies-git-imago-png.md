<!-- issue 00753 | source: audit of 2026-12-15 | written 2026-12-15 -->
# git.c and imago_png.c keep private zlib/Adler-32 code that flatura now provides

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/git.c, lib/imago_png.c, lib/flatura.c (the house deflate library)
platforms: all
found by: M04-formats-archives-documents.md F1

## What is wrong

Since 2026-12-01 (commit 09387b2f4) flatura has a public zlib reader
`flatura_zlib_inflare_in` (bounded, into the caller's buffer) and a
public `flatura_adler32`. Two older units still carry their own copies:

- lib/git.c has a private `_adler32` and a private `_zlib_inflare` (the
  zlib header check, then `flatura_inflare`, then the Adler-32 tail
  check).
- lib/imago_png.c (the PNG writer) has its own `_adler32` and writes the
  zlib header itself around `flatura_deflare`.

flatura still has no zlib deflate (writer side), so imago_png has
nothing to move to yet on that side.

## Where

- `lib/git.c:276` `_adler32 (`
- `lib/git.c:303` `_zlib_inflare (` and `:324` `fructus = flatura_inflare(datum + 2, mensura - 2, piscina);`
- `lib/imago_png.c:63` `_adler32 (` (comment at :57 "_adler32 - Summa Adler-32 (RFC 1950)")
- `include/flatura.h:129` `flatura_zlib_inflare_in (`, `:211` `flatura_adler32 (`

## Why it matters

Three Adler-32s and two zlib header checks can drift apart; a fix in one
(for example the bounded mode's rejection of distances before output
start, see flatura-growing-mode-unchecked-distance) does not reach git's
copy, which uses the unbounded growing inflate. git reads untrusted pack
and loose objects, so it is the caller that most needs the checked path.

## Suggested fix

Replace git.c's `_adler32` with `flatura_adler32`, and its
`_zlib_inflare` with a flatura zlib call (add an unbounded zlib entry to
flatura if git needs growth, or use the bounded one when the inflated
size is known from the object header, which it is for loose objects).
Replace imago_png.c's `_adler32` now; add a `flatura_zlib_deflare` and
move imago_png's header writing to it.

## How to verify

git and imago_png suites still pass; `grep -n '_adler32\|_zlib_inflare'
lib/git.c lib/imago_png.c` prints nothing.
