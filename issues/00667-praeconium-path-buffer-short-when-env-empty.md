<!-- issue 00667 | source: audit of 2026-12-15 | written 2026-12-15 -->
# praeconium_via sizes its buffer by an empty RHUBARB_COLLOQUIA, then writes HOME into it

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: lib/praeconium.c (the Claude Code session log)
platforms: all
found by: found while checking R10-lib-p-r.md F5 (not in the audit)

## What is wrong
`praeconium_via` (the path of the session log) sizes its buffer from
`strlen(RHUBARB_COLLOQUIA)` whenever that variable is SET, but it only
uses it when it is set AND non-empty. When `RHUBARB_COLLOQUIA` is set
to the empty string, the buffer is 0 + 64 bytes, and the code then
writes "<HOME>/.rhubarb/colloquia/eventa.jsonl" into it. The suffix
is 31 characters plus the terminator, so any HOME longer than 32
characters overflows the buffer (a heap write past the end of a
piscina (arena) allocation).

## Where
- `lib/praeconium.c:24-25` "directorium  = getenv(\"RHUBARB_COLLOQUIA\");" / "domus        = getenv(\"HOME\");"
- `lib/praeconium.c:28` "(directorium ? strlen(directorium) : (domus ? strlen(domus)"
- `lib/praeconium.c:34` "si (directorium && directorium[ZEPHYRUM])"
- `lib/praeconium.c:40` "sprintf(via, \"%s/.rhubarb/colloquia/eventa.jsonl\", domus ? domus"

## Why it matters
Setting a variable to empty to "unset" it is common in shells and
scripts. Typical HOMEs are short, so it rarely triggers, but when it
does it silently corrupts the arena.

## Suggested fix
Use the same test for sizing as for choosing: size by the directory
only when `directorium && directorium[0]`, otherwise by HOME (or "."),
or compute the length after choosing the string. Prefer a bounded
write.

## How to verify
Run a program that calls praeconium_via with RHUBARB_COLLOQUIA="" and
HOME set to a 60-character path, under AddressSanitizer or with a
canary after the allocation; it should report nothing after the fix.
