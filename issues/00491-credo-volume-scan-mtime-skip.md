<!-- issue 00491 | source: tabularium 01M5KRE7JF1FSR6TGHWEKCKDDB | written 2026-12-15 -->
# credo: per-section leaked-volume scan keyed on the directory's mtime (stat ~1 us versus opendir ~35 us) - deferred optimization

slug: credo-volume-scan-mtime-skip
tabularium id: 01M5KRE7JF1FSR6TGHWEKCKDDB
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-23   last event: 2026-10-23
tags: credo, mensura, optimizatio
within: none
blocked by / blocks / follows / relates to: none

## Description
The credo [house test framework] leaked-volume scan (2026-10-23)
costs ~30-40 us per section (opendir/readdir of the suite area after
every section; measured on chorda, 50 sections: 37.6 -> 45.9 M
instructions, +22%; xar +0.6%).

Optimization offered and DEFERRED by Fran ("we can commit, that looks
good"): remember the area directory's mtime after each scan and skip
readdir when it is unchanged (sections that create no file pay one
stat). Trade-off: filesystems with 1 s timestamps could miss a leak
created within the same second; APFS and ext4 have ns timestamps. Take
up if suite overhead ever matters.

## Notes
(none)

## Original (Latin)
titulus: credo: inspectio voluminum per sectionem sub mtime directorii (stat ~1 us pro opendir ~35 us) - optimizatio dilata

corpus: The credo leaked-volume scan (2026-10-23) costs ~30-40 us per section (opendir/readdir of the suite area after every section; measured chorda 50 sections 37.6 -> 45.9 M instructions, +22%; xar +0.6%). Optimization offered and DEFERRED by Fran ("we can commit, that looks good"): remember the area directory's mtime after each scan and skip readdir when unchanged (sections that create no file pay one stat). Trade-off: filesystems with 1 s timestamps could miss a leak created within the same second; APFS and ext4 have ns timestamps. Take up if suite overhead ever matters.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/credo.c still opens the suite area with opendir/readdir
  (lines 2652, 2683; also 2378); no mtime / st_mtim use found in
  lib/credo.c. The optimization has not been made.
suggest: keep
