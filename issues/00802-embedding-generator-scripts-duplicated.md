<!-- issue 00802 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# Three near-identical scripts embed a file as a C byte array (norma_canon, organum_canon, organa_infixa)

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: tools/norma_canon_infigere.sh, tools/organum_canon_infigere.sh, tools/organa_infigere.sh
platforms: all
found by: inventory/out/L14.md, sections organa_infixa and organum_canon (Notes); unit summary item 5; also L13.md norma_canon (Notes)

## What is wrong
Three generator scripts do the same job, turning text files into a
generated C source holding them as byte arrays so a library never
reads the file at run time: `norma_canon_infigere.sh` (29 lines) for
norma.canon, `organum_canon_infigere.sh` (29 lines, the same script
with names changed) for organum.canon, and `organa_infigere.sh` (68
lines) for every app's widget manifest. organum_canon's own doc page
says "with two users a single generic embedding script is due"; a
third has since been added.

The checks also differ: norma_canon has a test asserting the embedded
bytes equal the file on disk (in probatio_norma_stml.c); organum_canon
has none of its own and relies on the fabrica "generata" gate.

## Where
- `tools/norma_canon_infigere.sh` (29 lines)
- `tools/organum_canon_infigere.sh` (29 lines)
- `tools/organa_infigere.sh` (68 lines)
- `docs/bibliothecae/organum_canon.html` "The pattern is norma_canon's, and the worklog notes that with two users a single generic embedding script is due."

## Why it matters
A fix to quoting, line length or byte formatting must be made three
times, and the next embedded file will likely get a fourth copy.

## Suggested fix
One generic script (or a small C tool) taking input files, an output
path and a function name; make the three generator actions in
aedificatio.stml call it, and give every embedded file the same
bytes-equal-disk check.

## How to verify
The three generated files are byte-identical before and after the
switch; one script remains.
