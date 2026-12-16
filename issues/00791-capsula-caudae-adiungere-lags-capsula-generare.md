<!-- issue 00791 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# capsula_caudae_adiungere silently ignores sections outside a fixed list and globs one level only

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: tools/capsula_caudae_adiungere.c (appends a file capsule to a built binary)
platforms: all
found by: audits/2026-12-15/inventory/out/D15.md, sections capsula_generare and capsula_caudae_adiungere (Notes), Unit summary item 2

## What is wrong

capsula_caudae_adiungere ("append a capsule to the tail") is the
sibling of capsula_generare (embed files as C data). Two bugs that
capsula_generare has fixed remain in it:

1. It looks only for ten hard-coded section names (libri, fontes,
   assets, templates, data, books, fonts, images, sounds, scripts).
   Any other `x_files` key in the TOML is silently ignored.
   capsula_generare now takes every key ending in `_files`.
2. Its glob expands only the last path segment (it splits at the
   last '/'), so `assets/*/x.png` finds nothing; capsula_generare's
   expansion is segment-aware.

Its `_glob_congruit` (wildcard match) is a separate copy of
capsula_generare's. It also appends a fresh blob and footer per
section to the target with mode "ab" and never checks whether the
binary already carries a capsule or a code signature (appending to a
signed macOS binary breaks the signature). Whether the run-time reader
walks back through several footers was not checked.

Today nothing but compile_tests.sh builds it and no script calls it,
so the defect is latent.

## Where

- `tools/capsula_caudae_adiungere.c:631` `"libri", "fontes", "assets", "templates", "data",`
- `tools/capsula_caudae_adiungere.c:632` `"books", "fonts", "images", "sounds", "scripts",`
- `tools/capsula_caudae_adiungere.c:124` `slash = strrchr(pattern, '/');`
- `tools/capsula_caudae_adiungere.c:497` `target_file = lectiones_fopen(target_path, "ab");`
- `tools/capsula_generare.c:788`-`:817` (any key ending `_files` names a section)
- `tools/capsula_generare.c:111` (segment-aware expansion; comment records the old one-segment form)

## Why it matters

A config that works with capsula_generare silently embeds less (or
nothing) through this tool, with exit 0.

## Suggested fix

Move section discovery, glob expansion and matching into a shared
library used by both tools (or delete this tool if it has no future
use). Refuse when the target already ends in a capsule footer or is
code-signed.

## How to verify

A config with a section `extra_files = ["a/*/b.txt"]` embeds the
same files through both tools; running the tool twice on one binary
is refused.
