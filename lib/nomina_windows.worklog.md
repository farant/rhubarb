# nomina_windows worklog

## 2026-12-11 - first step: the lookup runs in the process itself

Windows has no fork, so the child process that nomina_posix.c uses is
not available, and the house has no threads. For now the Windows
variant calls the system resolver directly inside
nomina_quaerere_incipere. A literal address never waits. A real name
makes the caller wait until the system answers, and the reactor
stands still for that time. Everything else in the contract holds:
the finish callback comes once, through a zero timer, never inside
the start call; abort removes the timer and the callback never
comes; nothing is registered as a descriptor.

Fran agreed to this as the starting point (numeric addresses are
what the tests use). The second step, not done: the system's own
asynchronous lookup, whose answer arrives on a system thread that
would write one byte into a fossa pair, as the signal handler does.

Tests: probatio_nomina runs on Windows with the two child-process
assertions under POSIX only. probatio_tcp_incipere was moved off raw
system calls onto fossa and fenestra_tempus; "really closed" is asked
of the system per platform; the pipe in the last section is a fossa
pair. Its wait for a refused connection was two seconds, which is
about how long Windows holds a refused connection on the local
address before it reports the error, so the section failed six runs
of eight. The ceiling is five seconds now; ten of ten after.
