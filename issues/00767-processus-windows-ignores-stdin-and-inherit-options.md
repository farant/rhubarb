<!-- issue 00767 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# processus on Windows silently ignores the introitus (stdin data) and effusio_hereditata options

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: lib/processus_windows.c (running child processes)
platforms: Windows
found by: inventory/out/L16.md, processus Notes and Unit summary finding 1

## What is wrong
`ProcessusOptiones` (the options for running a child) has two fields,
`introitus` (bytes to write to the child's stdin, then close) and
`effusio_hereditata` (let the child write straight to the parent's
stdout and stderr). The POSIX body implements both. The Windows body
never reads either field: the child always gets the NUL device as
stdin and its output is always captured. The call succeeds, so a
caller cannot tell its input was dropped. The library's own worklog
records this as debt and proposes refusing instead.

This is distinct from processus-header-names-only-posix-variant point
1, which is about `introitus` left NIHIL (NULL).

## Where
- `include/processus.h:159-160` `                 chorda introitus;` / `                    b32 effusio_hereditata;`
- `include/processus.h:132` ` * introitus:   si datum non NIHIL: stdin infantis fistula est, hi` (the promise)
- `lib/processus_windows.c:1261` `    introitus = CreateFileA("NUL", GENERIC_READ,` (a local of the same name; `optiones->introitus` and `optiones->effusio_hereditata` appear nowhere in the file)
- `lib/processus.worklog.md:425-427` "Debt: processus_windows.c does not implement introitus or effusio_hereditata ... the options are silently ignored there."
- `lib/aerarium_instrumentum.c:567-569` `    optiones.introitus.datum     = secretum;` ... `    optiones.effusio_hereditata  = VERUM;` (the user today: passes a secret on stdin)

## Why it matters
A child that expects data on stdin sees end-of-file at once and may
act on empty input (for aerarium, an empty secret) while the parent
believes the data was delivered. The only caller is POSIX-only today,
but the header states the options without a platform caveat, so the
next caller on Windows will fail silently.

## Suggested fix
As the worklog proposes: until implemented, return
`PROCESSUS_ERROR_ARGUMENTA` on Windows when `introitus.datum` is not
NIHIL or `effusio_hereditata` is set; then implement with an
inheritable pipe for stdin (writer thread-free: write in the pulsare
loop) and the parent's standard handles in the handle list. State the
Windows behaviour in processus.h.

## How to verify
On Windows, run a child that echoes stdin with `introitus` set: today
it prints nothing and reports success; after the fix it refuses or
echoes the bytes. Convert the `#ifndef _WIN32` sections XXX-XXXV of
probatio_processus.c to self-child modes so they run on Windows.
