<!-- issue 00698 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Five private constant-time compares exist beside the public sigillum_aequale

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/custodia.c, lib/admissio.c, lib/communio_servus.c, lib/tls13.c, lib/aead.c; include/sigillum.h
platforms: all
found by: M07-networking-security.md F8

## What is wrong

Comparing secrets (tags, tokens, password hashes) must take the same
time whatever the bytes, so an attacker cannot learn how many leading
bytes matched. rhubarb has a public routine for this,
`sigillum_aequale` (include/sigillum.h:88), and custodia itself calls
it at lib/custodia.c:583. Yet private copies remain:

- `lib/custodia.c:83` `_aequale_constans`
- `lib/admissio.c:149` `_aequale_constans` (over chorda)
- lib/communio_servus.c (the third copy the plan's map already names)
- `lib/tls13.c:326` `_aequalia_tempore_constanti`
- `lib/aead.c:42-46` an inline XOR-accumulate over the tag:
  `differentia = (i8)(differentia | (computatum[k] ^ signum[k]));`

## Where

As listed above; `include/sigillum.h:88` `sigillum_aequale (`.

## Why it matters

Constant-time code is easy to break by a well-meant edit (an early
`return` on length mismatch, a compiler turning the loop into an early
exit). With five copies, each must be reviewed and kept right
separately, and a fix to one does not reach the others.

## Suggested fix

Make each caller use `sigillum_aequale` (or move it to a tiny
dependency-free header if tls13/aead must not depend on sigillum), and
delete the private copies. Keep one test that the routine reads every
byte regardless of where the first difference is.

## How to verify

`grep -rn '_aequale_constans\|_aequalia_tempore_constanti' lib` prints
nothing; aead, tls13, custodia, admissio and communio suites pass.
