<!-- issue 00755 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# crusta's effectus tool formats census rows and paths with unbounded sprintf into fixed stack buffers

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: crusta/instrumenta/effectus.c (also crusta/instrumenta/mandata_census.c)
platforms: all
found by: inventory/out/D07.md, section "effectus tool and scripts", Notes

## What is wrong

`effectus` is the command-line tool over crusta's static effects
analyser (what a shell script reads, writes, runs). fabrica calls its
`-clavis` mode to key test verdicts, so it runs inside the build.

It builds strings with plain `sprintf` into fixed 4,096-byte
(`VIA_MAXIMA` = `IV * MXXIV`) stack buffers, with no length check:

1. `_censum_lineam_scribere` (one census TSV row) joins eleven
   strings into `clavis[VIA_MAXIMA]`. Only `via` and `causa` are first
   cut to 255 bytes by `_cellam_purgare`; `linea` (the script path),
   `sedes`, `el`, `per`, `mandatum` (the command word), `resolutio`,
   `classis`, `scripta_in_ambitu` and `inventa` are copied whole.
2. Paths are made with `sprintf("%s/%s", c->radix, x)` into 4,096
   bytes in at least four places (radix = the repository root given
   by `-radix` or the environment; x = a line from the index read on
   stdin, a script path, or a summary's `plagula`).
3. `_modus_clavis` and its helpers write `"%s@%ld"` and `"%s:%s"`
   keys from `pl` and a cell into 4,096-byte buffers.

A second, smaller fault in (1): the TSV cells other than `via` and
`causa` are not cleaned of tab and newline, so a command word or
`per` value holding a tab would split the row.

By contrast `_lineam_addere` (line ~620) does check its length before
its `sprintf`, so the house already has the pattern.

## Where

- `crusta/instrumenta/effectus.c:41` `#define VIA_MAXIMA (IV * MXXIV)`
- `crusta/instrumenta/effectus.c:345` `character clavis[VIA_MAXIMA];`
- `crusta/instrumenta/effectus.c:361` `sprintf(clavis, "%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n",`
- `crusta/instrumenta/effectus.c:134` `sprintf(directorium, "%s/effectus", ambitus);` (ambitus from `getenv(CRUSTA_LINTRUM_AMBITUS)`)
- `crusta/instrumenta/effectus.c:198` `sprintf(absoluta, "%s/%s", c->radix, via);`
- `crusta/instrumenta/effectus.c:423` `sprintf(absoluta, "%s/%s", c->radix, linea);`
- `crusta/instrumenta/effectus.c:700` `sprintf(absoluta, "%s/%s", c->radix, pl);`
- `crusta/instrumenta/effectus.c:726` `sprintf(clavis, "%s@%ld", pl, (longus)x->tractus.initium);`
- `crusta/instrumenta/effectus.c:805`, `:820` `sprintf(sedes, "%s:%s", pl,`
- same pattern: `crusta/instrumenta/mandata_census.c:318` `sprintf(via, "%s/%s", radix, linea);`

## Why it matters

A long path, a long environment value, or a script whose summary
carries a long command or `per` text writes past the stack buffer:
undefined behaviour in a tool the build runs to decide whether tests
must re-run. Inputs are house files today, so it is a hazard rather
than an observed crash.

## Suggested fix

Measure before writing (as `_lineam_addere` does) and refuse with a
cause, or build the row with `chorda_aedificator` (already used for
the TSV) instead of a stack buffer. Pass every TSV cell through
`_cellam_purgare` or an equivalent tab/newline cleaner. Apply the same
to `mandata_census.c`.

## How to verify

Run `effectus -census` with a `-radix` of about 4,000 characters, or a
fixture script whose command word is 5,000 bytes, under ASan; it
should refuse cleanly, not report a stack-buffer-overflow.
