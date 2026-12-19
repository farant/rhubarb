<!-- issue 00870 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# tessera's posix pons and ludus_tessera_currere have no automated test

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: tessera/fontes/tessera_pons_posix.c, ludus_tessera/fontes/ludus_tessera.c
platforms: macOS, Linux (the only platforms these run on)
found by: inventory/out/D09.md, sections "tessera" (state, Missing) and "ludus_tessera" (Missing)

## What is wrong

Two pieces of code in daily use reach a real terminal and are covered
by no automated test:

1. `tessera_pons_posix.c`, the "bridge" (pons) that puts a real
   terminal into raw mode (termios), switches to the alternate
   screen, turns on mouse and paste modes, reads the size, and
   installs SIGWINCH, SIGTSTP/SIGCONT and fatal-signal handlers that
   restore the terminal. Every tessera test goes through the memory
   pons instead; the only check of the posix pons is the manual demo
   `spectaculum`, judged by eye. No file under `tessera/probationes/`
   mentions `tessera_pons_posix`. saltuarius (the silva explorer) and
   the folium, effigies and musivum programs run on it.
2. `ludus_tessera_currere`, the real loop that runs pictor, scriba,
   terminale and vicus in a terminal (enter through lib/terminalis,
   read through rivus, repaint on change, leave on the close chord).
   Its only test is that it returns 1 when there is no tty; the four
   `apps/*/*_terminalis.c` hosts call it.

## Where

- `tessera/fontes/tessera_pons_posix.h:1` `/* tessera_pons_posix.h - Pons POSIX (Phase B)`
- `tessera/instrumenta/principalia/spectaculum.c` (the manual check)
- `ludus_tessera/probationes/probatio_ludus_tessera_glutinum.c:256-257`
  `CREDO_GRADUS ("VII. ansa vera sine terminali");`
  `CREDO_AEQUALIS_S32 (ludus_tessera_currere(lt, I), I);`
- callers: `apps/pictor/pictor_terminalis.c`, `apps/scriba/scriba_terminalis.c`,
  `apps/terminale/terminale_terminalis.c`, `apps/vicus/vicus_terminalis.c`

## Why it matters

The parts most likely to break across macOS and Linux (termios flags,
signal restore, resize, suspend and resume, leaving the terminal in a
sane state after a crash) are exactly the untested ones. A regression
leaves a user's terminal in raw mode and is found only by hand.

## Suggested fix

Add a pty-driven test (openpty/forkpty on macOS and Linux): run a
small host under a pseudo-terminal, send keys, a resize (TIOCSWINSZ +
SIGWINCH), SIGTSTP/SIGCONT and a fatal signal, and check the bytes
written and the termios state restored. Do the same for
`ludus_tessera_currere` with a fixed `quadra_maxima`. Keep spectaculum
as the human check.

## How to verify

The new test fails if the restore string or a signal handler is
removed from `tessera_pons_posix.c` or `lib/terminalis_posix.c`.
