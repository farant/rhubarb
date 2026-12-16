<!-- issue 00717 | source: audit of 2026-12-15 | written 2026-12-15 -->
# nomina.h promises non-blocking resolution and omits the Windows body, which blocks

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/nomina.h (name resolution over the reactor)
platforms: Windows (documentation for all)
found by: R09-lib-m-o.md F10

## What is wrong
Stale documentation. The header's title is "resolutio nominum
NON-OBSTRUENS" (non-blocking name resolution), and its list of
implementations names only nomina_macos.m and nomina_posix.c.
nomina_windows.c exists and says plainly that for a real name it calls
getaddrinfo inside nomina_quaerere_incipere and blocks the caller's
reactor ("OBSTAT donec resolutor systematis respondeat"), because
Windows has no fork and the house uses no threads; its second,
non-blocking step (GetAddrInfoExW with OVERLAPPED) is "non factus"
(not done).

## Where
- `include/nomina.h:1` `/* nomina.h - resolutio nominum NON-OBSTRUENS super reactorem`
- `include/nomina.h:4-14` the list of implementations (macos, posix only)
- `lib/nomina_windows.c:4-9` `GRADUS PRIMUS: getaddrinfo IN PROCESSU IPSO ... OBSTAT ...`
- `lib/nomina_windows.c:14-16` `Gradus alter (non factus): GetAddrInfoExW cum OVERLAPPED`

## Why it matters
A reader of the header would assume a Windows caller's reactor never
stalls on DNS, when it can stall for the resolver's full timeout.

## Suggested fix
Add a third bullet to the header naming nomina_windows.c and its
blocking first step, pointing to the planned second step.

## How to verify
grep -i windows include/nomina.h finds the new bullet.
