<!-- issue 00836 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# MACHO_LC_DYLD_INFO_ONLY lacks parentheses, so comparing with it is always true

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/macho.h (Mach-O parser constants)
platforms: all
found by: inventory/out/L11.md, macho, "### Notes" (third bullet)

## What is wrong
The load-command constant for LC_DYLD_INFO_ONLY is defined as a bare
expression with no parentheses. In `x == MACHO_LC_DYLD_INFO_ONLY` the
preprocessor gives `x == 0x22 | 0x80000000`, which C parses as
`(x == 0x22) | 0x80000000`: always non-zero, so always "true". In a
`switch` `casus` label it works, which is how such a bug hides. The
neighbouring `MACHO_LC_REEXPORT_DYLIB` is written correctly with
parentheses.

## Where
- `include/macho.h:134` `#define MACHO_LC_DYLD_INFO_ONLY         0x22 | 0x80000000`
- for comparison `include/macho.h:131` `#define MACHO_LC_REEXPORT_DYLIB         (0x1f | 0x80000000)`

No file in the repository uses the macro today (grep over all .c and .h
files), so the bug is latent.

## Why it matters
The first caller that tests a load command against it (sectio, symbola
or a new tool walking dyld info) will treat every load command as
LC_DYLD_INFO_ONLY and read the wrong structure from the file.

## Suggested fix
`#define MACHO_LC_DYLD_INFO_ONLY (0x22 | 0x80000000)` and a short
comment like its neighbours. A lint over include/ for `#define` bodies
that contain a binary operator without enclosing parentheses would
catch the class.

## How to verify
A one-line test: `CREDO(!((i32)0x22 == MACHO_LC_DYLD_INFO_ONLY))`
fails today (the comparison expands to `(0x22 == 0x22) | 0x80000000`,
non-zero) and passes after the fix.
