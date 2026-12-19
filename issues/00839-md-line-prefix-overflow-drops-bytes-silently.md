<!-- issue 00839 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# md_arbor silently drops a line's prefix tokens beyond 160, which would break the byte law

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: guess
area: md/fontes/md_arbor.c
platforms: all
found by: inventory/out/D12.md, section md_arbor, Notes (second item)

## What is wrong

Each Markdown line collects its container prefixes (indentation,
block-quote `>` markers, list-marker indentation) into a fixed array
of `MD_PRAEFIXA_MAXIMA` = 160 entries. `_praefixum` ("add a prefix")
returns without a word when the array is full, so the bytes of a 161st
prefix would belong to no token. md's central promise is that every
source byte lands in exactly one token and writing the tree back gives
the input exactly.

It is probably unreachable: container depth is capped at 64
(`MD_PROFUNDITAS_MAXIMA`), and the continuation code adds at most two
prefixes per container (indentation plus marker), 128 in all, plus a
code indentation. But the bound is not stated or checked anywhere, so a
later change to the prefix rules could cross it without any test going
red (unless the totality gate happens to hit it).

## Where

- `md/fontes/md_arbor.c:52-53` `#define MD_PROFUNDITAS_MAXIMA  ((i32)64)` /
  `#define MD_PRAEFIXA_MAXIMA     ((i32)160)`
- `md/fontes/md_arbor.c:78-81`
  `si (ad <= ab || pf->n >= MD_PRAEFIXA_MAXIMA)` / `{` / `redde;` / `}`
- callers, two per container: `md/fontes/md_arbor.c:1939-1940`,
  `:2096-2097`, `:2165-2166`

## Why it matters

If ever reached, the failure is silent: the tree would emit fewer bytes
than the source, and only the byte-coverage gate would notice, and only
for an input that reaches it.

## Suggested fix

Either derive the constant from the depth cap
(`2 * MD_PROFUNDITAS_MAXIMA + a small margin`, with a comment saying
why), or make overflow loud: mark the parse as failed or fold the
remaining bytes into the last prefix token so no byte is lost.

## How to verify

Add a totality case with 64 nested block quotes and list items mixed
on one line (the deepest prefix count the rules allow) and assert byte
round trip; with a deliberately small `MD_PRAEFIXA_MAXIMA` the case
should go red.
