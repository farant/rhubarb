<!-- issue 00877 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# gesta's verificatio_sigilli is built and run by nothing

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: gesta/instrumenta/verificatio_sigilli.c
platforms: all
found by: inventory/out/D08.md, section "verificatio_sigilli"

## What is wrong

`verificatio_sigilli.c` (seal verification, 138 lines) checks, on a
copy of the live store, that the JSONL journal equals the events and
that a full replay equals the standing tables byte for byte. It was a
one-off milestone tool. No script, build manifest, gate or Python
runner names it: a search of `*.sh`, `*.stml`, `*.py` and `*.c` in the
repository finds only the file itself. Nothing compiles it, so it can
rot silently as gesta's API changes.

## Where

- `gesta/instrumenta/verificatio_sigilli.c` (whole file)
- `grep -rln verificatio_sigilli --include=*.sh --include=*.stml --include=*.py --include=*.c .`
  returns only `./gesta/instrumenta/verificatio_sigilli.c`

## Why it matters

Either it is worth keeping, in which case the check it makes (journal
= events, replay = tables) is valuable and should run in a gate; or it
is dead code that misleads a reader into thinking the seal is checked.

## Suggested fix

Decide (Fran): wire it into `gesta/compile_probationes.sh` or
`annales_fumus.sh` as a check on a scratch copy, or delete it and let
`gesta_annales_verificare` / `gesta_replicare` tests carry the
guarantee.

## How to verify

After the change, either a gate builds and runs it, or the file is gone
and grep finds no reference.
