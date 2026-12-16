<!-- issue 00730 | source: audit of 2026-12-15 | written 2026-12-15 -->
# reactor.h says it uses poll(); it goes through fossa_exspectare

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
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

## Further instances (J06, from inventory/out/L17.md, reactor Notes)
- `include/reactor.h:153` " * Redde: Timer ID (>= 0) vel -1 si error" - but `ReactorTimerId` is `i32`, which in this house is unsigned (`include/latina.h:4073` "nomen insignatus integer       i32;"), and the error value is `include/reactor.h:54` "#define REACTOR_TIMER_ERROR  0xFFFFFFFFu". Same bits, but the comment invites `< 0` checks that can never be true. Say "REACTOR_TIMER_ERROR si error".
- `docs/bibliothecae/reactor.html:16` "A single-threaded event loop over poll(): ..." - the doc page also still says poll() and says nothing of the 2026-12-11 Windows port (WSAPoll through fossa), tasks (labores) or signals. The page is generated from the ledger inventory paragraph; fix it there with the header.
