<!-- issue 00725 | source: audit of 2026-12-15 | written 2026-12-15 -->
# pinacotheca_visus: the d key reports handled and does nothing (undated TODO)

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/pinacotheca_visus.c (gallery widget)
platforms: all
found by: R10-lib-p-r.md F8

## What is wrong
Pressing d or D in the gallery view returns VERUM (true, "key
handled") and does nothing. The only note is an undated TODO with no
plan reference. The unit also has no test (R10 F9).

## Where
- `lib/pinacotheca_visus.c:862-866` "/* d = delete (with confirmation in next phase) */" ... "/* TODO: Implement delete with confirmation dialog */" / "redde VERUM;"

## Why it matters
The key is swallowed silently, so the user gets no feedback, and
nothing else can bind it.

## Suggested fix
Either implement delete with confirmation, or return FALSUM until it
exists and give the TODO a date or plan reference.

## How to verify
Pressing d either deletes after confirmation or is passed on unhandled.

## Further instances

From J05 (inventory/out/L15.md, section pinacotheca_visus, Notes and
state; confirmed at dd41b2c2e):
- The header's key help and the doc page both promise delete and
  rename; neither exists. `include/pinacotheca_visus.h:23-24`
  ` * - d: delere cum confirmatione` / ` * - r: renominare`; the code
  binds r to refresh: `lib/pinacotheca_visus.c:868-871`
  `/* r = refresh */` ... `pinacotheca_visus_reficere(visus);`. The
  rename state (`renominare_activum`, set FALSUM at
  `lib/pinacotheca_visus.c:630`) is never used for anything else.
  `docs/bibliothecae/pinacotheca_visus.html`: "a full view, with
  delete (after confirmation) and rename."
- `include/pinacotheca_visus.h:77` calls the cache "Palette indices
  (decompressed)"; the body copies the stored blob as is
  (`lib/pinacotheca_visus.c:113-117`, `entitas_proprietas_capere_blobum`),
  no decompression seen.
- The widget writes to stderr on every start and refresh:
  `lib/pinacotheca_visus.c:1051`
  `fprintf(stderr, "Pinacotheca: commandi registrati\n");` and `:992`
  `fprintf(stderr, "Pinacotheca: %d imagines reficatae\n", ...)`.
Fix with the rest: correct header help and the inventory description
(then regenerate the page) to what the code does, and drop or gate the
stderr lines.
