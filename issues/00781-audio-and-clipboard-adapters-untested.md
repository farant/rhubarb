<!-- issue 00781 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# clipboard_platform and concentus_auditus are in use and have no test at all

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/clipboard_platform_macos.m, lib/concentus_auditus.c
platforms: macOS (both have real bodies only there)
found by: inventory/out/L04.md, sections clipboard_platform (Missing: any test) and concentus_auditus (state: untested directly)

## What is wrong

Two small platform adapters that apps use have no test file:
- clipboard_platform (system clipboard: test for an image, take it as
  RGBA, put UTF-8 text) is used by lib/testa.c for pictor's paste and
  scriba's copy, and by lib/schirmata.c. No probatio_ file names it.
- concentus_auditus (plugs the shared sound host into the platform
  audio output, recreating its ring arena on each open) is used by
  lib/vicus_sonus_auditus.c and tools/auditio.c. No probatio_ file
  names it; concentus's own test uses a fake output.

## Where

- `lib/testa.c:23` `redde clipboard_capere_imaginem(piscina);` and `:33` `clipboard_textum_ponere(...)`
- `lib/vicus_sonus_auditus.c:21` `exitus        = concentus_exitus_auditus(piscina, &forma);`
- `tools/auditio.c:1244` the same call
- `ls probationes | grep -i 'clipboard\|concentus_auditus'` finds nothing

## Why it matters

clipboard_textum_ponere refuses bad UTF-8 (added 2026-10-22) and the
image path converts TIFF/PNG; concentus_auditus's whole point is that
repeated open/close does not leak. Neither property is checked.

## Suggested fix

- clipboard: a macOS-guarded test that writes text and reads it back
  through NSPasteboard, and feeds bad UTF-8 expecting FALSUM; tagged
  so it is skipped where there is no window server.
- concentus_auditus: a test over a fake auditus that opens and closes
  many times and checks the arena use returns to its start.

## How to verify

Both tests exist, run in the macOS suite, and fail on a planted fault
(clipboard accepting bad UTF-8; the ring arena not destroyed on close).
