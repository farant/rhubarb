# fossa worklog

## 2026-12-11 - created (Windows port of the reactor)

A thin layer between the reactor and the operating system: wait on
descriptors, a connected pair to wake the loop, and signal handlers.
Two variants: fossa_posix.c (poll, pipe, POSIX signal actions) and
fossa_windows.c (WSAPoll, a socket pair on 127.0.0.1, the signal
function of the C runtime). reactor.c now has no system calls of its own and no platform
branches.

Decisions:
- Readiness model kept, WSAPoll chosen over completion ports (which
  would force a different I/O interface on every platform) and over
  a plain handle wait (64 handles per wait). Fran agreed 12-11.
- Consequence: on Windows only SOCKETS can be waited on. Child
  pipes, a pseudo-terminal and file watches cannot enter the reactor
  there. A windowed app will need a second wait path later
  (a message-loop handle wait plus an event object per socket); the only app that
  hits it, vicus, holds a handful of sockets.
- Event bits are the same values as REACTOR_*, so the reactor passes
  them through.
- The wait takes a fixed table on the stack
  (FOSSA_EXSPECTATAE_MAXIMAE = 1024, above REACTOR_FD_MAXIMA 1000),
  converted per call. No allocation.
- A socket is `integer` (64-bit handle on Windows whose values fit
  in 32 bits; the header says so).

Windows traps handled in the variant:
- WSAPoll with an empty list is an error; the variant sleeps
  instead. Empty list with an infinite wait returns ERROR, because
  nothing could wake it.
- The "normal data" read and write bits are requested, not the
  plain POSIX pair (see the comment in the file).
- No socketpair(): listener on 127.0.0.1 port 0, connect, accept,
  and the accepted peer is checked against the client's own name so
  another local process cannot slip in.
- signal() REMOVES the handler after each delivery and KILLS the
  process when asked about a signal it does not know. Hence a table
  of known signals (INT, BREAK, TERM, ABRT) and a trampoline that
  re-installs itself. The handler runs on a system thread.
- The Winsock 2 header must come before the main Windows header:
  systema_windows.h now includes it first.
- The Winsock library is linked by a pragma in the file itself.

Not covered yet: the historical WSAPoll bug (a failed non-blocking
connect not reported, fixed in Windows 10 2004) has no test here -
it needs tcp_windows.c first.

The Windows file sits inside a Windows-only guard, with a dummy
typedef otherwise (as memoria_processus_windows.c), so the Linux and Mac
sweeps compile it as empty. The formatter reports one finding there
(house include after a system one, in the #else branch).

## 2026-12-11 - socket pairs were exhausting the ephemeral ports

probatio_reactor's churn section creates and closes 1200 pairs. Run
alone it passed; run a few times in a row it failed at a random
cycle (487, 614, 1124, then 0). Instrumented: the failing step was
bind / connect, with Winsock errors 10055 (no buffer space) and
then 10048 (address in use).

Cause: a pair is two TCP sockets on 127.0.0.1 and uses two ephemeral
ports (the listener's and the client's). After a normal close the
connection sits in TIME_WAIT (about 30 s here) and both ports stay
taken. The range is 16384 ports for the WHOLE machine, so about
eight thousand pairs in half a minute exhaust it - for every
program, not only ours. The system's connection list showed 15055
connections in that state after my reruns.

Fix: SO_LINGER {on, 0} on the READ end, so closing it resets the
connection instead of lingering. Either closing order then frees the
ports at once. The writer closing first still gives the reader an
ordinary end (read returns 0, data intact); the reader closing first
discards what was unread and the writer gets an error, which is what
a pipe does. After the fix: probatio_reactor 20 of 20 in a row
(48000 ports' worth), TIME_WAIT count falling, not rising.

Still true: a pair costs two ports while it is OPEN. One pair per
reactor is nothing; do not use pairs as a general pipe substitute on
Windows.

How it was found: the full Windows run passed; the failure only
showed when I reran the reactor tests several times in a few
minutes. A single green run would have hidden it.

## 2026-12-11 - a one millisecond wait takes about fifteen on Windows

Measured: twenty waits of one millisecond took 0.31 s, with a
descriptor in the list and without. Windows wakes sleepers on its
timer tick, about 15.6 ms by default, so every short wait is rounded
up to it. probatio_admissio_fluxus, which builds on Windows since
machina got its variant, steps its server with one millisecond waits
and misses its "answer within 100 ms" guard at a steady 121 ms. Not
fixed. The usual cure is to ask Windows for a one millisecond tick
for the life of the process, at some cost in power; Fran's call.

## 2026-12-11 - one millisecond timer tick turned on

Fran approved the cure for the note above. The first wait in a
process asks Windows for a one millisecond tick and keeps it for the
life of the process. It affects every sleep in the process, not only
the waits here. The cost is power while a house program runs.
