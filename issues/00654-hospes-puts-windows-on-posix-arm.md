<!-- issue 00654 | source: audit of 2026-12-15 | written 2026-12-15 -->
# tools/hospes.sh detects Windows but gives it the POSIX variant and -lm

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: tools/hospes.sh (host detection sourced by the test runners)
platforms: Windows (Git-Bash, MSYS, Cygwin)
found by: X1-shell-triage.md F2

## What is wrong

`tools/hospes.sh` ("host") sets `HOSPES=windows` for MINGW, MSYS and
CYGWIN, but its second `case` has only a `macos)` arm and a catch-all
`*)`. So on Windows `HOSPES_VARIANS` (the file-variant suffix) is
`posix` and `HOSPES_NEXUS` (link flags) is `-lm`. A hand-written list
built with `_$HOSPES_VARIANS` names the `_posix.c` variants, not the
`_windows.c` ones that aedilis (the house dependency tool) chooses with
`--varians windows`. `lib/memoria_processus_windows.c` exists and
would be skipped.

## Where

- `tools/hospes.sh:32`
  `MINGW*|MSYS*|CYGWIN*) HOSPES="windows" ;;`
- `tools/hospes.sh:36-53`, the `*)` arm:
  `HOSPES_NEXUS="-lm"` ... `HOSPES_VARIANS="posix"`
- users of the variant: `tools/diagnostica.sh:34`
  `"memoria_processus_$HOSPES_VARIANS"`, and `tools/credo_fumus.sh:50`
- users of the link flags: `compile_tests.sh:337,350,385,477,545,551,754`

## Why it matters

Any suite runner tried under Git-Bash would compile the POSIX variants
(which use Unix calls Windows lacks) and pass `-lm`, which MSVC's `cl`
does not take. The failure would look like a code fault rather than a
host-detection fault.

## Suggested fix

Add a `windows)` arm with `HOSPES_VARIANS="windows"`, an empty
`HOSPES_NEXUS` and `HOSPES_MATHEMATICA` for MSVC (or the MinGW
equivalents), or make the script refuse with a clear message on
Windows until the runners support it.

## How to verify

Under Git-Bash: `source tools/hospes.sh; echo "$HOSPES $HOSPES_VARIANS
$HOSPES_NEXUS"` should print `windows windows` and no `-lm`.
