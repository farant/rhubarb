<!-- issue 00817 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# Gutenberg tools copy helpers between files and disagree where the mirror lives

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: tools/gutenberg_census.c, gutenberg_index.c, librarium_merge.c, librarium_collector.c
platforms: all
found by: audits/2026-12-15/inventory/out/D16.md, sections gutenberg_census, gutenberg_index, librarium_merge (Notes), Unit summary item 3

## What is wrong

- gutenberg_index.c carries copies of gutenberg_census.c's helpers
  (extrahere_numerum_libri, est_duplicatum, est_in_old); its comment says "ex gutenberg_census.c".
- `_chorda_ad_cstr` and number extraction are copied again in
  librarium_merge.c and librarium_collector.c.
- gutenberg_census defaults the mirror to `gutenberg-mirror`;
  gutenberg_index defaults to `../gutenberg-mirror`. Run from one
  directory, one of them finds nothing.
- librarium_merge hard-codes `gutenberg-data/raw`,
  `librarium.stml` and `gutenberg_index.stml`.
- None of them has a test or a build declaration beyond
  compile_tools.sh.

## Where

- `tools/gutenberg_index.c:40` ` * Functiones auxiliares (ex gutenberg_census.c)`
- `tools/gutenberg_census.c:29`, `:81`, `:109` and `tools/gutenberg_index.c:44`, `:92`, `:117`
- `tools/gutenberg_census.c:198` `via = "gutenberg-mirror";`
- `tools/gutenberg_index.c:517` `via_input = "../gutenberg-mirror";`
- `tools/librarium_merge.c:23`-`:25` (VIA_RAW, VIA_OUTPUT, VIA_INDEX)
- `tools/librarium_merge.c:48` and `tools/librarium_collector.c:116` `_chorda_ad_cstr (`

## Why it matters

A fix to one copy misses the others; the pipeline only works from the
directory its author used.

## Suggested fix

Decide whether the pipeline is still in use. If so, move the shared
helpers into one library file and take the mirror path from one
default (or a required flag). If not, archive the four tools.

## How to verify

grep finds one definition of each helper; both census and index find
the mirror from the repository root.
