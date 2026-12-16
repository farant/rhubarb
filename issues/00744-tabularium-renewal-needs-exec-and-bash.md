<!-- issue 00744 | source: audit of 2026-12-15 | written 2026-12-15 -->
# tabularium's self-renewal needs exec and a bash launcher; on Windows it silently does not renew

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: gesta/fontes (tabularium.c), lib/processus_windows.c
platforms: Windows (behaviour differs); macOS and Linux fine
found by: R05-gesta-oracula-oratio-musica.md F3

## What is wrong

The records server has a 'renovare' (renew) tool. It rebuilds itself
by running its launcher script (gesta/tabularium.sh or
gesta/tabulariumd.sh) with `-struere` (build) through
`processus_exsequi`, and then replaces the running process with the
fresh binary through `processus_transformare` (an exec).

On Windows both steps fail: a `.sh` script cannot be spawned without
bash, and `processus_transformare` is a stub that returns FALSUM
(false). The code handles this: it prints "transformatio fracta ...
" and carries on running the old binary ("vivere pergimus, stali",
we go on living, stale). So nothing crashes, but on Windows 'renovare'
never renews, and the caller gets a failure message rather than a
documented "not supported here".

## Where

- `gesta/fontes/tabularium.c:10178` onward: chooses the launcher,
  `constans character* cauda = t->renovatio_exitus ? "/gesta/tabulariumd.sh" : "/gesta/tabularium.sh";`
- `gesta/fontes/tabularium.c:10203` `r                    = processus_exsequi(argumenta, 120000, pn);`
- `gesta/fontes/tabularium.c:14864` `(vacuum)processus_transformare(argumenta);`
- `lib/processus_windows.c:1500-1505` `processus_transformare` body: `(vacuum)argumenta; redde FALSUM;`

## Why it matters

A known, graceful difference, but undocumented: someone running the
server on Windows would see 'renovare' fail after a two-minute build
attempt and not know it can never succeed there.

## Suggested fix

Record it as a known Windows difference (in tabularium.h and the
Windows pins). If renewal on Windows is ever wanted: build through
the house fabrica binary rather than a .sh, and on Windows start the
new binary as a child and hand over (exec is not available).
Optionally make 'renovare' answer "not supported on this system" at
once on Windows instead of attempting the build.

## How to verify

On a Windows build, call the 'renovare' tool: today it fails with
"transformatio fracta" (or a spawn failure) and the server keeps
running. After the change, it either answers "not supported" at once
or renews.
