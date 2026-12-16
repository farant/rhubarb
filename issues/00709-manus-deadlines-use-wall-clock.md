<!-- issue 00709 | source: audit of 2026-12-15 | written 2026-12-15 -->
# manus measures its waits on the wall clock, which can jump

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: lib/manus.c (test "hand" that drives a live app)
platforms: all
found by: R09-lib-m-o.md F3

## What is wrong
Every deadline in manus is `terminus = _nunc() + mora`, and _nunc reads
fenestra_tempus_parietis_ms, the civil (wall) clock. The house header
says that clock "SALIRE potest (NTP, usor)" (can jump, through NTP or
the user) and that fenestra_tempus_ms is the monotonic clock meant for
intervals. No comment in manus says why the wall clock was chosen.

## Where
- `lib/manus.c:126-131` `_nunc` returning `(Momentum)fenestra_tempus_parietis_ms();`
- deadlines at `lib/manus.c:405, 448, 1119-1120, 1500, 2957, 2968`
- `include/fenestra_tempus.h:57-61` the comment distinguishing the two clocks

## Why it matters
A clock step during a test run (NTP correction, sleep and wake) would
stretch a wait, or cut it short and fail a test spuriously.

## Suggested fix
Use fenestra_tempus_ms for deadlines, or add a comment saying why wall
time is wanted (for instance if Momentum values are compared with
timestamps from the app under test).

## How to verify
Read: after the change no deadline in manus.c is computed from
fenestra_tempus_parietis_ms. The manus tests should pass unchanged.
