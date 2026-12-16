<!-- issue 00829 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# Legacy tools still built: eventus_inspector defaults to an absent log; fons_merge overwrites its own input

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: tools/eventus_inspector.c, tools/fons_merge.c, tools/bitsyfont_ad_fons.c
platforms: all
found by: audits/2026-12-15/inventory/out/D15.md, sections eventus_inspector, fons_merge, bitsyfont_ad_fons (Notes), Unit summary item 5

## What is wrong

Three historical tools stay in tools/, are compiled by the generic
tool build, and are listed on the instrumenta page:

- eventus_inspector (first-generation event-log reader) defaults to
  `data/combinado.log`, which does not exist in the tree; it appears
  superseded by tools/lector_eventuum.c.
- fons_merge (fills empty glyphs of the 6x8 font from Alcuin) includes
  `include/fons_6x8.h` and is used as `./fons_merge > include/fons_6x8.h`:
  it overwrites the file it was compiled from. It works once because
  compiling comes first; the shell truncates the header before the
  program runs, so a failed run leaves an empty header behind.
- bitsyfont_ad_fons (Bitsy font to fons_6x8) is likewise historical,
  superseded by fon_ad_fons.
- fons_merge and bitsyfont_ad_fons are plain C, not the house dialect.

## Where

- `tools/eventus_inspector.c:12` ` * Default: data/combinado.log`; `:86` `via_log = "data/combinado.log";`
- `tools/fons_merge.c:8` ` * Usus: ./fons_merge > include/fons_6x8.h`
- `tools/fons_merge.c:18` `#include "../include/fons_6x8.h"`
- `docs/bibliothecae/instrumenta.html:196`, `:197`, `:228`

## Why it matters

Dead tools cost build time and mislead readers; fons_merge's usage can
destroy a committed header.

## Suggested fix

Move the three to an archive folder (or delete them), and drop them
from the instrumenta page and the build. If fons_merge is kept, have
it write to a temporary file and rename.

## How to verify

`ls tools/` no longer shows them; the tool build still passes.
