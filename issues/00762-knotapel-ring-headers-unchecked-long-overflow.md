<!-- issue 00762 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# knotapel's raqiya, gauss and eisenstein headers multiply in unchecked long

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: likely
area: knotapel/raqiya/ (raqiya.h, gauss.h, eisenstein.h: exact arithmetic in cyclotomic and Gaussian integer rings)
platforms: all; worse on Windows, where long is 32 bits
found by: audits/2026-12-15/inventory/out/D17.md, sections raqiya.h, gauss.h, eisenstein.h (Missing "(core) overflow"), Unit summary item 4

## What is wrong

raqiya.h stores elements of Z[zeta_8] as four `long` coefficients and
multiplies them with plain `*`, `+` and `-`; gauss.h and
eisenstein.h do the same for Z[i] and Z[omega]. There is no overflow
check anywhere in the three headers (grep for "overflow" finds none).
Signed overflow is undefined behaviour in C and in practice wraps
silently. knotapel's own audits (claims.md) blame unchecked `long`
arithmetic for several earlier headline results that fell. raqiya.h
is used by demos 107 and 108.

## Where

- `knotapel/raqiya/raqiya.h:42` `long a, b, c, d;`
- `knotapel/raqiya/raqiya.h:71` `static Raq_Cyc8 raq_cyc8_mul(Raq_Cyc8 x, Raq_Cyc8 y) {`
- `knotapel/raqiya/raqiya.h:73` `x.a * y.a - x.b * y.d - x.c * y.c - x.d * y.b,`
- `knotapel/raqiya/gauss.h:36` `long a, b;`
- `knotapel/demo_107_algebraic_graph/main.c:16` `#include "../raqiya/raqiya.h"` (and demo_108)

## Why it matters

A result computed through these headers may be wrong without any sign,
which is the exact failure knotapel's exact-audit era (D114 onward)
was set up to remove. Demos 107-108 have not been re-run under checked
arithmetic as far as the inventory found.

## Suggested fix

Either route the arithmetic through the house's checked integer
helpers (or s64 with explicit bounds checks that abort), or freeze the
headers as legacy and re-run demos 107-108 with checked arithmetic
before any of their results is cited.

## How to verify

Add a test that multiplies values near LONG_MAX/2 and expects a
refusal; re-run demos 107-108 and compare their findings.
