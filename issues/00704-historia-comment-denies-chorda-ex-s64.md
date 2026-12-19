<!-- issue 00704 | source: audit of 2026-12-15 | written 2026-12-15 -->
# historia says the house has no chorda_ex_s64 and loses exactness through f64

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/historia.c
platforms: all
found by: R08-lib-d-l.md F14

## What is wrong
historia prints an s64 sequence number by converting it to f64 and
printing that, with the reason "nullum chorda_ex_s64 in domo" (there is
no chorda_ex_s64 in the house). There is one now: include/chorda.h:320
and lib/chorda.c:1820 (added in 1efc58b23, 2026-10-08). The comment is
stale and the detour is exact only below 2^53, as the comment itself
says.

## Where
- `lib/historia.c:14-15` `/* nullum chorda_ex_s64 in domo: per f64 sine
  decimalibus (exactum infra 2^53), ut eventus_stml tempus scribit */`
- `lib/historia.c:21` `redde chorda_ex_f64((f64)seq, ZEPHYRUM, piscina);`
- `include/chorda.h:320` `/* chorda_ex_s64 - Convertere integrum LXIV
  bitorum ad chordam`
- The comment says eventus_stml writes times the same way; that copy
  was not checked here.

## Why it matters
Misleading documentation, and a needless limit on the values printed.
The same function is the fix for long-is-32-bit-on-windows.

## Suggested fix
Call chorda_ex_s64(seq, piscina) and drop the comment; look at
eventus_stml for the same pattern.

## How to verify
probatio for historia (if any) still passes; a sequence of
9007199254740993 (2^53 + 1) prints exactly.
