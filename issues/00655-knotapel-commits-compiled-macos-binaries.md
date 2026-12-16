<!-- issue 00655 | source: audit of 2026-12-15 | written 2026-12-15 -->
# 159 compiled macOS arm64 binaries are committed inside knotapel

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: knotapel/ (the knot-theory research unit)
platforms: all (the binaries run only on arm64 macOS)
found by: audits/2026-12-15/R06-knotapel-archivum-vendor.md F5

## What is wrong

159 git-tracked files under knotapel/ are compiled executables:
Mach-O arm64 programs for most of the older standalone demos,
raqiya's test programs (raqiya is knotapel's own small number-type
library), the spatial_euclidean_construction demos, and two .dSYM
debug-symbol bundles. About 9.4 MB. knotapel has no .gitignore, and
the root .gitignore covers only bin/, build/, *.o and *.a.

## Where

- `knotapel/demo_01_kauffman_bracket/demo01` (file: "Mach-O 64-bit arm64 executable")
- `knotapel/raqiya/probatio_raqiya` (file: "Mach-O 64-bit arm64 executable")
- `knotapel/demo_85_indecomposability/demo_85.dSYM/...`
- `git ls-files -z knotapel | xargs -0 file | grep -cE 'Mach-O|ELF'` gives 159.

## Why it matters

The binaries are useless off an arm64 Mac, go stale against their
sources without any sign, bloat every clone, and churn the history
each time a demo is rebuilt and committed.

## Suggested fix

`git rm --cached` the 159 files and add knotapel/.gitignore covering
the demo executables (demoNN, demo_NN, main), probatio_* binaries
and *.dSYM. A pattern that matches "no extension" binaries safely
may need to be per-folder.

## How to verify

Rerun the `git ls-files ... | file` count above: it should be 0, and
rebuilding a demo should leave `git status` clean.
