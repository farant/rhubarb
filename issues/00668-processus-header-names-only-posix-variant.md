<!-- issue 00668 | source: audit of 2026-12-15 | written 2026-12-15 -->
# processus.h states POSIX behaviour as the contract; the Windows variant differs on four points

status: open
verified: no (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: lib/processus (include/processus.h, lib/processus_windows.c)
platforms: Windows (the header is wrong about it); all (readers of the header)
found by: R10-lib-p-r.md F1

## What is wrong
`include/processus.h` (the header for running child processes) is
implemented by two files, `processus_posix.c` and the real, 1645-line
`processus_windows.c`. The header names only the POSIX one and
describes POSIX behaviour as the contract. The Windows file differs
on four points the header does not mention:

1. With no input given (`introitus` = NIHIL, i.e. NULL), the POSIX
   child reads the parent's stdin; the Windows child reads NUL.
2. `resultus.signum` (the signal that killed the child) is always 0
   on Windows.
3. `processus_transformare` (replace this process with another
   program, execvp in the same PID) always returns FALSUM (false) on
   Windows.
4. `processus_vivus` (is this pid alive, and when did it start) uses
   OpenProcess/GetProcessTimes on Windows; the header says it runs
   `/bin/ps`.

## Where
- `include/processus.h:13` " * Implementatio: processus_posix.c (macOS, Linux)"
- `include/processus.h:71` "i32 signum;         /* WTERMSIG, aut 0 */"
- `include/processus.h:142` "restituitur). datum NIHIL = stdin parentis, ut semper."
- `include/processus.h:177-189` (processus_transformare: "Redde: numquam si felix; FALSUM si exec fefellit")
- `include/processus.h:191` " * Per '/bin/ps -o etime= -p PID' (praecisio secundae; nullum sysctl -"
- `lib/processus_windows.c:26` " * (Sub POSIX infans introitum parentis hereditat; hic NUL legit.)"
- `lib/processus_windows.c:33-34` " * SIGNA non sunt: resultus.signum semper ZEPHYRUM. processus_ / transformare (exec in eodem PID) in Windows non exsistit: FALSUM."
- `lib/processus_windows.c:1585-1623` (processus_vivus through OpenProcess)

## Why it matters
A caller written from the header (for example one relying on the
child reading the parent's stdin, or on `signum` to tell a crash from
an exit, or on `processus_transformare` to hand over to a new
binary) will behave differently on Windows with no warning. The
difference is documented only inside the Windows .c file.

## Suggested fix
Name `processus_windows.c` beside the POSIX file on line 13, and add
one paragraph to the header listing the four Windows differences
(or note each at its function). Alternatively give a NULL input the
same meaning on both systems.

## How to verify
Read the header after the change and check each of the four points
against `processus_windows.c`. On Windows, run a child with NULL input
that reads stdin and confirm it sees end-of-file at once.
