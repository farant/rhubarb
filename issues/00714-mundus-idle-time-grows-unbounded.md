<!-- issue 00714 | source: audit of 2026-12-15 | written 2026-12-15 -->
# mundus idle time grows without bound as f32 and is cast to int for the frame key

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: guess
area: lib/mundus.c, lib/mundus_latus.c (bodies on ground; side view)
platforms: all
found by: R09-lib-m-o.md F12

## What is wrong
tempus_quietis (seconds the body has stood still) is an f32 that adds
dt every step for as long as the body is idle, and tempus_motus does
the same while it moves. The side view's redraw key prints them as
`(integer)(t * 1000.0f)`. Two inferences, neither tested: as an f32
sum of 1/60 s steps the value advances only in coarse steps from about
three days (2^18 s) and stops increasing at about six days (2^19 s,
where the spacing of f32 values exceeds twice dt), freezing the idle
animation; and the cast to int is undefined behaviour once t * 1000
passes 2^31, about 24.8 days. The key buffer is 160 bytes (CLX); the
worst-case width of the format is about 196, reachable only with
extreme values, and sprintf is not bounded.

## Where
- `lib/mundus.c:93` `c->tempus_quietis  = motum ? 0.0f : c->tempus_quietis + dt;`
- `lib/mundus.c:92` the same for tempus_motus
- `lib/mundus_latus.c:833` `character  clavis[CLX];`
- `lib/mundus_latus.c:849-862` the sprintf of the key, including
  `? (integer)(m->corpus.tempus_quietis * 1000.0f) : ZEPHYRUM,`
- `include/mundus_latus.h:198` `character  quadri_clavis[CLX];`

## Why it matters
A program left open for days (a kiosk, a pinned window) would freeze
its idle animation and then reach undefined behaviour. The key is in
memory only, so this does not affect anything stored or shared.

## Suggested fix
Wrap tempus_quietis (and tempus_motus) modulo the cycle length before
storing or keying them, or keep them in s64 milliseconds. Size the key
buffer for the worst case (snprintf is not C89).

## How to verify
A test that steps a still body for 2^20 seconds of dt = 1/60 and checks
that the idle frame still changes and the key stays within bounds.
