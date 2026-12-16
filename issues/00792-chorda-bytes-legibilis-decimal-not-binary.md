<!-- issue 00792 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# chorda_ex_bytes_legibilis divides by 1000 though its header examples are 1024-based

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/chorda.c (the house string library)
platforms: all
found by: inventory/out/L03.md, chorda, Notes; unit summary finding 2

## What is wrong

`chorda_ex_bytes_legibilis` (turn a byte count into "1.5 KB" and the
like) is documented in chorda.h with binary examples: 1024 gives
"1.0 KB", 1048576 gives "1.0 MB", 1073741824 gives "1.0 GB". The body
divides by `M`, which latina.h defines as 1000 (the Roman numeral),
so the units are decimal. The first two examples happen to round to
the documented text; the third prints "1.1 GB", and 1000 bytes prints
"1.0 KB". The two formatting branches for values under 10 and under
100 are identical. No test checks the output (the only callers are
probatio_capsula_caudae.c, which prints it, and an audit probe).

## Where

- `include/chorda.h:412-418` the examples, ending ` *   1073741824 →
  "1.0 GB"`
- `include/latina.h:1058` `#define M                1000`
- `lib/chorda.c:2191-2212` `si (bytes < M * M)` ...
  `valor = (f64)bytes / (f64)((i64)M * (i64)M * (i64)M);`
- `lib/chorda.c:2216-2223` two branches with the same `"%.1f%s"`

## Why it matters

Sizes shown to Fran will disagree with every other tool by 2.4% at MB
and 7.4% at GB, and the header cannot be trusted as the contract.

## Suggested fix

Decide the unit. Either divide by 1024 (and say KiB/MiB/GiB, or keep
KB with a note that it means 1024), or keep 1000 and correct the
header examples. Merge the two identical branches. Add a test with
1023, 1024, 1536, 1048576 and 1073741824.

## How to verify

The new test pins each of those values to the decided text.
