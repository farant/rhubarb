<!-- issue 00705 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Interval arithmetic exists only as private copies, and the natural name collides with fasti.h

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/cellae.c, lib/surdus.c, include/extensio.h, include/fasti.h
platforms: all
found by: M09-math-ai.md F3

## What is wrong

The technique the plan wants as a shared library (interval arithmetic
with outward widening, since C89 has no `fesetround`) already exists
three times, each private to a research unit:

- lib/cellae.c: a private `Intervallum` of doubles (lower `infra`,
  upper `supra`) with `_iv`, `_iv_adde`, ... widening every operation by
  `CELLAE_DILATATIO 4.5e-16` (more than 2u) plus `CELLAE_MINIMUM 1e-300`,
  used as a certified filter before the exact path.
- lib/surdus.c: its own certified double filter with
  `UNITAS_ROTUNDATIONIS` 2^-53.
- include/extensio.h: exact rational interval arithmetic for signs.

No header shares them. Also, the obvious public name is taken:
include/fasti.h defines `Intervallum` as the distance between two dates,
so lifting cellae's type as it is would collide.

## Where

- `lib/cellae.c:544` `} Intervallum;` (private typedef)
- `lib/cellae.c:1777` `#define CELLAE_DILATATIO  4.5e-16      /* > 2u per operationem */`
- `lib/cellae.c:1787` `r.infra = infra - fabs(infra) * CELLAE_DILATATIO - CELLAE_MINIMUM;`
- `lib/surdus.c:35` `UNITAS_ROTUNDATIONIS 1.1102230246251565e-16 /* 2^-53 */`
- `include/extensio.h:26-27` "arithmeticam intervallorum EXACTAM"
- `include/fasti.h:155-158` `/* Intervallum - Distantia inter duas dies */ ... } Intervallum;`

## Why it matters

Each new exact module that wants a fast certified filter writes a
fourth copy, with its own widening constant and its own chance of an
unsound rounding step. The soundness argument (widen by more than the
operation's error) should be written and tested once.

## Suggested fix

Lift cellae's double intervals into a public header under a name that
does not clash with fasti.h (for example `IntervallumDuplex` /
`intervallum_duplex.h`), with add, subtract, multiply, square, sign
test and the widening rule documented and tested; move cellae and
surdus onto it. Leave extensio's exact rational intervals separate.

## How to verify

cellae and surdus suites give the same verdicts and filter statistics
before and after; the new header has its own test of the containment
property on random operands against an exact (magnus/fractio) result.
