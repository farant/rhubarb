<!-- issue 00750 | source: audit of 2026-12-15 | written 2026-12-15 -->
# tessera's POSIX bridge and lib/terminalis each implement raw mode and signal handling separately

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: tessera/fontes/tessera_pons_posix.c, lib/terminalis_posix.c
platforms: macOS, Linux
found by: R04-briar-crusta-tessera.md F4

## What is wrong

There are two raw-mode terminal implementations. tessera's bridge
(`tessera_pons_posix.c`, used by saltuarius) and `lib/terminalis`
(used by ludus_tessera) each keep their own static termios state, their
own SIGWINCH/SIGTSTP/SIGCONT and fatal-signal handlers, their own
atexit restore and their own Ctrl-Z policy. One waits with `select`,
the other with `poll`. terminalis.h says it copies tessera's policy
("Modus crudus ut pons tesserae: ISIG solum pro SUSP", raw mode like
tessera's bridge, ISIG only for SUSP) and that it is the one terminal
per process ("Status STATICUS: terminalis unus per processum").

## Where

- `tessera/fontes/tessera_pons_posix.c:31-35` static state
  (`modus_pristinus`, `modus_crudus`, `vexillum_intratum`, ...)
- `tessera/fontes/tessera_pons_posix.c:95-121` handler installation and
  `atexit(_ad_exitum)`
- `tessera/fontes/tessera_pons_posix.c:253-257` the ISIG/SUSP fix
- `lib/terminalis_posix.c:12-19` its own termios, ioctl, poll, signal
  includes
- `include/terminalis.h:5,14` the quoted lines

## Why it matters

A fix to one (such as the Ctrl-Z fix Fran found by eye at
tessera_pons_posix.c:253-257) has to be made again in the other, and a
port to a new system has to write both. A process that entered both
would install handlers twice and restore from whichever ran last
(inferred; no code found that does this today).

## Suggested fix

Not urgent. Either have tessera's POSIX bridge sit on lib/terminalis
(as ludus_tessera's bridge already does), or note the duplication in
both headers so a change to one is made in the other.

## How to verify

After unifying, grep for `tcsetattr` and `sigaction`/`signal(SIGTSTP`
outside lib/terminalis_posix.c: there should be none in tessera/fontes.
Run spectaculum and a ludus_tessera demo and check Ctrl-Z suspends and
resumes cleanly in both.
