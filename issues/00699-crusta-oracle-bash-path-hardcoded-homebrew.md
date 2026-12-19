<!-- issue 00699 | source: audit of 2026-12-15 | written 2026-12-15 -->
# crusta's bash oracle hard-codes /opt/homebrew/bin/bash

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: crusta/instrumenta/oraculum.c
platforms: Linux, Intel macOS (Homebrew in /usr/local), any non-Homebrew host
found by: R04-briar-crusta-tessera.md F9

## What is wrong

crusta (the bash parser) checks itself against real bash through an
instrument, `oraculum` (the oracle), which regenerates the golden
files. Its bash path is a fixed define pointing at Homebrew on Apple
silicon, and it refuses any bash whose version lacks "5.2". On Linux,
bash 5.2 is usually `/bin/bash`, so the instrument would refuse to run
there until the source is edited (inferred; not run). The effects
oracle (`interpositio_macos.c`, a DYLD_INSERT_LIBRARIES library) is
macOS-only by design and says so; that part is not a defect.

The gates themselves are unaffected: the goldens are committed and
"the gates spawn nothing" (crusta/CLAUDE.md:306). Only regenerating or
re-checking the goldens is tied to one machine layout.

## Where

- `crusta/instrumenta/oraculum.c:45` `#define BASH_VIA "/opt/homebrew/bin/bash"`
- `crusta/instrumenta/oraculum.c:8-9` "BASH: /opt/homebrew/bin/bash
  5.2 (versio sine '5.2' RECUSATUR ...)" (a version without '5.2' is
  refused)
- `crusta/instrumenta/oraculum.c:116, :680` the version check and
  refusal message

## Why it matters

The golden data can only be refreshed on a Mac with Homebrew at its
Apple-silicon prefix; on any other host the oracle refuses before
doing anything.

## Suggested fix

Let an environment variable (for example `CRUSTA_BASH`) override
`BASH_VIA`, keeping the 5.2 check. Nothing else.

## How to verify

On Linux with bash 5.2 at /bin/bash, run `oraculum -probare` with the
variable set; it should run and agree with the committed goldens.
