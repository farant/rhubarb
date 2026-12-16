<!-- issue 00730 | source: audit of 2026-12-15 | written 2026-12-15 -->
# reactor.h says it uses poll(); it goes through fossa_exspectare

status: open
verified: no (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/reactor (include/reactor.h)
platforms: all (documentation only)
found by: R10-lib-p-r.md F6

## What is wrong
The header of the event loop still says it uses poll(). Since the
2026-12-11 Windows port step, `reactor.c` waits through
`fossa_exspectare` (fossa.h: poll() under POSIX, WSAPoll under
Windows).

## Where
- `include/reactor.h:3` " * Single-threaded event loop usando poll() pro I/O multiplexing."
- `lib/reactor.c:3-4` " * Utitur fossa_exspectare (fossa.h: poll() sub POSIX, WSAPoll sub / * Windows) pro I/O multiplexing."

## Why it matters
Readers of the header will think the reactor is POSIX-only.

## Suggested fix
Say "fossa_exspectare (poll sub POSIX, WSAPoll sub Windows)" on line 3
(and line 6 if it should match).

## How to verify
Header and .c head say the same thing.
