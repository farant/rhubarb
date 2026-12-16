<!-- issue 00816 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# lib/git.c keeps its own SHA-1 instead of using friatio's

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/git.c (read-only git repository reader)
platforms: all
found by: inventory/out/L08.md, sections friatio and git, Notes; Unit
  summary finding 2

## What is wrong

git.c carries a private SHA-1 (`_sha1_massam`, the block function, and
`_sha1`, the one-shot wrapper) and uses it to verify every object it
reads. friatio, the house hash library, already provides SHA-1 with
one-shot and incremental forms (`sha1_initiare`, `sha1_addere`,
`sha1_finire`, `sha1_friare`). git.c does not include friatio.h. The
git worklog explains why every read is verified but not why friatio is
not reused.

## Where

- `lib/git.c:138-143` `_sha1_massam (`
- `lib/git.c:205-211` `_sha1 (`
- `lib/git.c:1192` and `:2641` the two calls of `_sha1`
- `lib/git.c:12-23` includes: no friatio.h
- `include/friatio.h:78-103` `sha1_initiare`, `sha1_addere`,
  `sha1_finire`, `sha1_friare`, `sha1_friare_chorda`

## Why it matters

Two SHA-1s must both be right; a fix or a speed-up in one does not
reach the other, and friatio's audit oracles test only friatio's. The
same pattern is already filed for zlib/Adler-32
(`zlib-wrapper-private-copies-git-imago-png`) and constant-time
compares (`constant-time-compare-private-copies`).

## Suggested fix

Replace `_sha1` with `sha1_friare` (or the incremental form over the
"type size\0" header plus body, which would also avoid building the
`totum` buffer at :1192). Delete the private functions. If there was
a reason (for example a dependency-closure rule for git), record it in
git.worklog.md instead.

## How to verify

The git test (which compares against the real repository and `git` as
oracle) still passes; `grep -n _sha1 lib/git.c` is empty.
