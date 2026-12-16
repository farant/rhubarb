<!-- issue 00637 | source: audit of 2026-12-15 | written 2026-12-15 -->
# The tabulariumd daemon is started through system() with POSIX shell syntax and polled with `sleep 0.2`

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: high
confidence: sure
area: gesta/instrumenta (fori), lib/cliens_tabularii, gesta/probationes
platforms: Windows (broken); macOS and Linux work, with the hazards below
found by: R05-gesta-oracula-oratio-musica.md F2; R07-lib-a-c.md F1; X2-outside-programs.md F6 (related)

This is a CLASS issue: every place that starts or stops tabulariumd
(the household-records TCP daemon, "tabularium daemon") with a shell
command line belongs here. Add further instances at the end.

## What is wrong

Two run-time programs start the daemon on demand when they cannot
connect to it, and both do it the same way: they build a shell command
line with `sprintf` and hand it to `system()`:

    ./gesta/tabulariumd.sh -portus N > /dev/null 2>&1 &

and then wait for it by calling `system("sleep 0.2")` up to 25 times
(5 seconds), trying a TCP connect after each.

- `fori` (gesta/instrumenta/fori_principale.c) is the stdio-to-TCP MCP
  proxy ("fori" = forum).
- `cliens_tabularii` (lib/cliens_tabularii.c) is the library client
  of the daemon ("client of the records office"), used by apps/forum,
  apps/villa and lib/villa_agens.

Every part of that line assumes /bin/sh: a `.sh` launcher (bash),
redirection to `/dev/null`, a trailing `&` to put the job in the
background, and `sleep` with a fractional argument. Under Windows
`system()` runs cmd.exe, where `/dev/null` does not exist, `&` is a
command separator (not "run in background"), `sleep` is not a command
and a `.sh` file cannot be executed. So on Windows the daemon is never
started; each caller then spends its 25 polling rounds with no real
delay (each `sleep` fails at once) and gives up.

Further hazards on every platform:

- The launcher path `./gesta/tabulariumd.sh` is relative, so start-up
  only works when the current directory is the repository root.
- Spawning by a fork of `/bin/sh` for every 200 ms of waiting costs a
  process per poll.
- The exit status of the launch is thrown away (`(vacuum)system(...)`,
  "exitus non curatur"), so a launcher that fails is seen only as
  "could not connect" five seconds later.
- In lib/cliens_tabularii.c the launcher may be set to NIHIL (NULL) by
  callers that expect the daemon to be running already
  (probationes/probatio_sententiae_horreum.c:311,
  probationes/probatio_villa_agens.c:609). If the daemon is in fact
  absent, `_conectere_aut_gignere` passes that NULL to `sprintf` with
  `%s`, which is undefined behaviour (glibc prints "(null)" and runs a
  nonsense command). There is no check for NIHIL before line 90.
- `system()` bypasses the house exec journal. cliens_tabularii notes
  "/bin/sh" by hand (line 59); fori_principale.c does not, so the
  journal (`LECTIO_EXSECUTIO` 'P' lines) misses fori's launch
  (X2 F6).

The gesta tests use the same idiom to build, start and stop the daemon
(`system("./gesta/tabulariumd.sh -struere ...")`, `system("sleep
0.2")`, `system("kill $(cat " VIA_PID ") 2>/dev/null")`). Those are
test fixtures rather than shipped behaviour, but they mean the tests
for this code cannot run on Windows either.

## Where

- `gesta/instrumenta/fori_principale.c:69` `sprintf(imperium, "./gesta/tabulariumd.sh -portus %d"`
- `gesta/instrumenta/fori_principale.c:70` `" > /dev/null 2>&1 &", (int)portus);`
- `gesta/instrumenta/fori_principale.c:71` `(vacuum)system(imperium);`
- `gesta/instrumenta/fori_principale.c:75` `(vacuum)system("sleep 0.2");`
- `lib/cliens_tabularii.c:59` `lectiones_notare(LECTIO_EXSECUTIO, "/bin/sh");   /* system() */`
- `lib/cliens_tabularii.c:60` `exitus = system(imperium);`
- `lib/cliens_tabularii.c:90` `sprintf(imperium, "%s -portus %d > /dev/null 2>&1 &",`
- `lib/cliens_tabularii.c:91` `cliens->launcher, (int)cliens->portus);`
- `lib/cliens_tabularii.c:99` `_imperium_currere("sleep 0.2");`
- `lib/cliens_tabularii.c:480` `cliens->launcher              = "./gesta/tabulariumd.sh";`
- Tests (same idiom): `gesta/probationes/probatio_fori.c:104-108, 126, 199-200, 218`;
  `gesta/probationes/probatio_tabulariumd.c:105-107, 127, 140, 201`
  (`(vacuum)system("kill $(cat " VIA_PID ") 2>/dev/null");`).

## Why it matters

The forum and villa apps and the MCP proxy rely on "start the daemon
if it is absent". On Windows that path silently fails after a busy
loop, and the user sees only a connection error. lib/cliens_tabularii.c
compiles cleanly under MSVC, so the Windows gate (which checks
compilation only; see windows-gate-checks-syntax-only) does not show
the fault. The NULL-launcher case is a latent crash or nonsense
command on any platform if a test's assumption ("daemon already
running") is ever false.

## Suggested fix

- Start the daemon through the house process layer
  (`processus_incipere`, as lib/colloquia_visus.c:363 already does),
  with an argv: the built binary `gesta/build/tabulariumd -portus N`
  (or the launcher run by bash on POSIX only), detached, output
  discarded by the process layer rather than by shell redirection.
  That also writes the exec journal line. Note that
  `processus_incipere` takes a time limit (colloquia_visus.c passes
  `COLLOQUIA_QUAESTIO_MS`); a daemon must outlive its starter, so the
  process layer may need a "spawn detached, no time limit" entry
  (check before relying on it).
- Wait with the house sleep, `fenestra_dormire` (include/
  fenestra_tempus.h:53, microseconds), instead of `system("sleep
  0.2")`.
- Resolve the launcher against the repository root, not the current
  directory.
- In `_conectere_aut_gignere`, return NIHIL at once when
  `cliens->launcher == NIHIL`.
- Factor the spawn-and-wait into one helper used by both fori and
  cliens_tabularii so there is one place to port.
- Until then, mark the auto-spawn path POSIX-only (`#ifndef _WIN32`)
  and name it in the Windows pins.
- Tests: stop the daemon through the house process layer (keep the
  pid from `processus_incipere`) rather than `kill $(cat ...)`.

## How to verify

- On macOS/Linux: with no daemon running, run fori or apps/forum from
  a directory other than the repository root; today the spawn fails.
  After the fix it starts.
- Set `launcher = NIHIL` with no daemon running in a small test; today
  the client runs "(null) -portus N"; after the fix it returns NIHIL
  without spawning.
- On Windows (MSVC build): with no daemon running, the client should
  start it and connect within the wait; today it gives up.
- `grep -n 'system(' lib/cliens_tabularii.c gesta/instrumenta/*.c`
  should return nothing after the fix.

## Further instances

### From R07-lib-a-c.md F1 (I-R07)  [medium] [sure]
lib/cliens_tabularii.c (the client of the tabulariumd daemon) starts the
daemon itself when it is absent, through system() with a /bin/sh line.
Confirmed at dd41b2c2e:
- `lib/cliens_tabularii.c:59` `lectiones_notare(LECTIO_EXSECUTIO, "/bin/sh");   /* system() */`
- `lib/cliens_tabularii.c:60` `exitus = system(imperium);`
- `lib/cliens_tabularii.c:90` `sprintf(imperium, "%s -portus %d > /dev/null 2>&1 &",`
- `lib/cliens_tabularii.c:99` `_imperium_currere("sleep 0.2");` (once per
  200 ms step, up to mora_excitationis_ms / 200 times: 25 by default)
- `lib/cliens_tabularii.c:480` `cliens->launcher = "./gesta/tabulariumd.sh";`
On Windows system() runs cmd.exe: `> /dev/null` fails, `&` separates
commands instead of backgrounding, `sleep` does not exist, and the
launcher is a .sh script. The file compiles under MSVC and is not
pinned, so the Windows gate (cl /Zs) does not show it (see
`windows-gate-checks-syntax-only`). The comment at :51-52 gives a reason
only for ignoring the exit code. Also, each poll step forks a shell
just to sleep, on every system.
Suggest: start the daemon through the house processus seam
(processus_incipere with an argv, as lib/colloquia_visus.c:363 does)
and sleep with fenestra_dormire from fenestra_tempus.h; or put the
auto-start path under `#ifndef _WIN32` and say so.
