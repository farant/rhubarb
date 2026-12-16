<!-- issue 00687 | source: audit of 2026-12-15 | written 2026-12-15 -->
# The arena aligns the offset inside a block, not the address, so alignments above malloc's are not honoured

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/piscina.c, include/piscina.h
platforms: 32-bit targets (none in use today); any caller asking for
  more than 16
found by: X4-libc-crt-assumptions-arena.md F6

## What is wrong

`piscina` is the house's arena allocator. When a caller asks for an
alignment ("ordinatio"), the arena rounds up the OFFSET within the
current block, not the actual address. The result is aligned only if
the block's start address is itself aligned to at least that much.
Blocks come from malloc, which guarantees 16 on 64-bit macOS, glibc
and MSVC, but only 8 on 32-bit targets. So any request above malloc's
guarantee silently gets a less-aligned pointer. One caller already asks
for 16 (XVI), which a 32-bit target would not honour. The header does
not state the limit.

## Where

- `lib/piscina.c:350` `promotus = (alveus->offset + (ordinatio - I))
  & ~(ordinatio` (fast path: offset rounded, "promotus" = the new offset)
- `lib/piscina.c:81-82` `promotus = offset + (ordinatio - I);` /
  `promotus -= promotus % ordinatio;` (slow path, any alignment)
- `lib/piscina.c:364` `redde (character*)(alveus->buffer) + promotus;`
- `lib/piscina.c:117` `alveus->buffer = memoriae_allocare(capacitas);`
  (memoriae_allocare is malloc)
- `include/piscina.h:45-53` documents the default alignment of 8
  (`#define PISCINA_ORDINATIO_ORDINARIA VIII`) but not the upper limit.
- `lib/xar.c:1410-1414` two calls of
  `piscina_conari_allocare_ordinatum(xar->piscina, totum, XVI)`.

## Why it matters

Today nothing breaks: every target is 64-bit and malloc gives 16. On a
32-bit target, or for any later caller asking for 32 or 64 (SIMD, cache
lines, GPU upload buffers), the pointer would be misaligned without any
error: a fault on strict-alignment CPUs, a slowdown or wrong result
for aligned SIMD loads elsewhere.

## Suggested fix

Either align the address, not the offset: compute the padding from
`((memoriae_index)alveus->buffer + alveus->offset)` and make sure the
block has room for the worst-case padding; or state in piscina.h that
an ordinatio above malloc's alignment is not honoured, and reject
(return NIHIL, or assert) such a request.

## How to verify

Add a test in probationes/ that asks the arena for alignments 1, 2, 4,
8, 16, 32 and 64 repeatedly after odd-sized allocations, and checks
`((memoriae_index)p % ordinatio) == 0` for each. With the present code
the 32 and 64 cases should fail on some runs; after the fix all pass.
