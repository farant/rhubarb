<!-- issue 00716 | source: audit of 2026-12-15 | written 2026-12-15 -->
# The musl lane's pin list is empty though the glibc list pins six Mac/Android-only files

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: tools/linux (Linux port gate)
platforms: Linux (musl lane)
found by: R11-lib-s-z.md F4

## What is wrong

The Linux port gate runs two lanes, glibc and musl, each compared
against its own list of expected failures ("pins"). The glibc list pins
six files that can only compile on macOS or Android. The musl list holds
only its comment line and pins nothing, although the same files fail
there for the same reasons. The audit noted two of them (specula_macos.c
and testa_android.c, pinned for glibc on 2026-12-09 in commit
289aa64fa); on reading, all six glibc pins are missing from musl.

## Where

- `tools/linux/exspectata_musl.txt:1` `# exspectata_musl.txt - fracturae
  EXSPECTATAE portae Linux (musl)` (the whole file)
- `tools/linux/exspectata_glibc.txt:4-9` pins lib/clonatio_macos.c,
  lib/fenestra_tempus_macos.c, lib/memoria_exsecutabilis_macos.c,
  lib/memoria_processus_macos.c, lib/specula_macos.c ("solum macOS:
  kqueue <sys/event.h>") and lib/testa_android.c ("solum Android:
  <android/native_activity.h>")
- `porta_linux.sh:79` and `:83` run the two lanes against their lists

## Why it matters

Unless the musl lane does something different with these files (not
seen), `./porta_linux.sh -musl` should report every one of them as a new
fracture (FRACTURA NOVA) and exit 1, so the musl lane is red for known,
accepted reasons and a real new break would be hidden among them.
Inferred from the scripts; not run.

## Suggested fix

Copy the six pins (with their reasons) into exspectata_musl.txt, or run
the musl lane once and take its pin output. Consider one shared list
for failures that do not depend on the C library.

## How to verify

Run `./porta_linux.sh -musl` before and after; before, expect the six
files reported as new fractures; after, a clean pass with no VANA
(unused pin) notes.
