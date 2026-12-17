<!-- issue 00649 | source: audit of 2026-12-15 | written 2026-12-15 -->
# flatura's growing inflate does not reject a distance before output start and reads uninitialised window bytes

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: likely
area: lib/flatura.c (house deflate/inflate)
platforms: all
found by: M04-formats-archives-documents.md F2 (audit park r3)

## What is wrong

In a deflate stream, a back-reference copies `longitudo` bytes from
`distantia` bytes back. A distance larger than the output produced so
far is invalid and must be refused. flatura checks this only in the
bounded mode added on 2026-12-01 (output into the caller's buffer). In
the growing mode (`flatura_inflare`, output grown in an arena), the copy
reads from flatura's own 32 KB window with no such check, so a hostile
stream gets bytes of the window that were never written.

flatura's own worklog says so: "Growing mode still reads its own window
without that check (unchanged behaviour; a hostile distance there reads
uninitialised window bytes; out of scope)." The audit probe
`probationes/fixa/sondae_auditus/flatura_r3.c` reproduces it with a
three-byte fixed block (length 3, distance 1 at output start).

## Where

- `lib/flatura.c:904` bounded branch: `si (distantia == 0 || distantia > output->positus) { redde FALSUM; }`
- `lib/flatura.c:917` growing branch: `valor = _flatura_fenestra_legere(fenestra, distantia);` with no check
- `lib/flatura.worklog.md:49-51` (quoted above)
- `probationes/fixa/sondae_auditus/flatura_r3.c:1` "sonda flatura r3: distantia ante initium output non reicitur"

## Why it matters

flatura_inflare reads untrusted input: gzip, PNG through older paths,
and git objects through git.c's private wrapper. Uninitialised stack or
arena bytes can leak into decoded output, and output then depends on
whatever memory held, so results differ by run and platform.

## Suggested fix

Track the total bytes produced in growing mode and refuse
`distantia == 0 || distantia > produced` with `FLATURA_STATUS_FRACTA_DISTANTIA`,
as the bounded branch does. Turn flatura_r3.c into a test section in
probatio_flatura.c (red before, green after) and delete the probe.

## How to verify

`./tools/sonda.sh -domus probationes/fixa/sondae_auditus/flatura_r3.c`
before the fix shows status OK with output; after it, the distance
status. The new test section fails without the fix.
