<!-- issue 00759 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# exemplar's NFA compiler writes past its 256-entry static tail buffer when a pattern has many '?' atoms

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: likely
area: lib/exemplar.c (exemplar: the small regular-expression library)
platforms: all
found by: inventory/out/L06.md, section exemplar, Notes (static tail buffer); the overflow itself found while confirming it

## What is wrong

exemplar compiles a pattern into a Thompson NFA. The dangling-edge lists
("caudae", tails) of the fragments are carved out of one file-static
array, `_caudae_buffer[256]`, by `_allocare_caudas`, which advances an
index and never checks it against 256. The only limit the compiler
enforces is on NFA states (`EXEMPLAR_STATUS_MAXIMUS`, 256); the
64-entry fragment stack never holds more than two fragments, because
each atom is concatenated onto the previous one at once.

An atom takes one state and one tail; a `?` after it takes one more
state and `1 + frag.caudae_num` (two) more tails. So `x?` costs two
states and three tails. With n such pairs the state limit allows
n <= 127, but the tail buffer is exceeded once 3n > 256, that is from
86 pairs (a 172-byte pattern such as `a?` repeated 86 times). The
compiler then writes past the end of `_caudae_buffer` into whatever
static data follows it. (Worked out from the code; not run.)

The same static buffer and index also make `exemplar_compilare`
unsafe to call from two threads at once, and the library has no
caller outside its own test (`tools/gutenberg_census.c` includes
exemplar.h but uses none of it). Its `exemplar_` and `EXEMPLAR_`
prefixes are also used by exemplaria.h (the Mac fill patterns), an
unrelated library.

## Where

- `lib/exemplar.c:327` `hic_manens s32 _caudae_buffer[256];`
- `lib/exemplar.c:334-335` `s32* result    = &_caudae_buffer[_caudae_index];` / `_caudae_index  += numerus;` (no bound check)
- `lib/exemplar.c:489` `novum.caudae     = _allocare_caudas(1 + frag.caudae_num);` (the '?' case)
- `lib/exemplar.c:180` the only limit: `si (ctx->status_numerus >= EXEMPLAR_STATUS_MAXIMUS)`
- `lib/exemplar.c:573` `si (stack_depth >= 64)`, with concatenation at once below it, so the depth stays at most 2
- `tools/gutenberg_census.c:8` `#include "exemplar.h"` (no exemplar_ call in the file)

## Why it matters

A pattern of ordinary length silently corrupts static memory; in the
test binary it may pass or crash depending on what the linker placed
after the buffer. The library is unused today, which keeps the harm
latent, but it is offered as a public house library.

## Suggested fix

- Allocate the tail lists from the compile arena (`ctx.piscina`), sized
  from the state count, or bound-check `_allocare_caudas` and fail with
  a status (for example a new "pattern too long") when it would pass
  the end. Allocating per compile also removes the thread hazard.
- Add a test with `a?` repeated 120 times: it must either compile and
  match or be refused with a status, never write out of bounds.
- Drop the unused include from tools/gutenberg_census.c, and decide
  (Fran) whether exemplar is kept, used or retired.

## How to verify

Build probatio_exemplar with `-fsanitize=address` and add the long
`a?` pattern; before the fix ASan reports a global-buffer-overflow in
`_allocare_caudas`, after it the test passes.
