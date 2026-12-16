<!-- issue 00657 | source: audit of 2026-12-15 | written 2026-12-15 -->
# The frozen snapshots of knotapel demos 125 and 127 compile only on macOS

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: knotapel/ demo snapshots, knotapel/archive.sh
platforms: Linux, Windows (anything but macOS)
found by: audits/2026-12-15/R06-knotapel-archivum-vendor.md F6

## What is wrong

A demo-snapshot.c is a single generated file made by knotapel/
archive.sh: the demo plus every house library it uses, pasted
together so the finding can be rebuilt alone, later, as evidence.
The snapshots of D125 and D127 paste in lib/fenestra_tempus_macos.c
(the macOS implementation of the house timer, which includes
`<mach/mach_time.h>`) and lib/processus_posix.c, because those demos
include fenestra_tempus.h and processus.h. So both snapshots compile
only on a Mac. archive.sh refuses vendor/ code and Objective-C in the
closure but does not refuse or flag a single-platform variant
(a `_macos` or `_windows` source).

## Where

- `knotapel/demo_125_exact_crossing_depth/demo-snapshot.c` and
  `knotapel/demo_127_matched_nulls/demo-snapshot.c` (the only two
  that `grep -l fenestra_tempus_macos.c knotapel/*/demo-snapshot.c`
  finds)
- `lib/fenestra_tempus_macos.c:5` `#include <mach/mach_time.h>`
- `knotapel/archive.sh:23` `#   - vendor/ or Objective-C in the closure, or a closure file outside`
- the banners (line 8 of each snapshot) give a clang command line but name no host system.

## Why it matters

The point of a snapshot is that anyone can rebuild the evidence for a
finding from one file. For these two, that holds only on macOS, and
nothing in the file or in findings.md says so.

## Suggested fix

Have archive.sh refuse a platform-variant source (names ending
`_macos`, `_windows`, `_posix` where a sibling exists) unless asked,
or at least write the host platform into the banner. For these two,
either replace the timer with a portable clock() in the demo, or note
"macOS arm64" beside their citations in findings.md.

## How to verify

Compile both snapshots with the banner's command line on Linux: today
they fail at `mach/mach_time.h`; after the fix they build, or the
banner states the host and archive.sh warns on the variant.
