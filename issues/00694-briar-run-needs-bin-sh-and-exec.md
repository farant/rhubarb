<!-- issue 00694 | source: audit of 2026-12-15 | written 2026-12-15 -->
# briar builds through /bin/sh and becomes the program through exec, which does nothing on Windows

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: briar, tools/briar.c, lib/processus
platforms: Windows; Linux inferred to work for plain (non-window) programs
found by: R04-briar-crusta-tessera.md F2

## What is wrong

briar (the literate-C `.thistle` project tool) runs a program by
writing a generated project, running `/bin/sh aedificare.sh` (the build
script) through `processus_exsequi` (run a child process), and then
replacing itself with the built program through
`processus_transformare` (exec). On Windows `processus_transformare` is
a stub that always returns FALSUM, and `/bin/sh` is hard-coded. The
generated project is shell scripts (`aedificare.sh`, `probare.sh`, made
executable with mode 0755), and window ("vitrea") builds link Cocoa,
Security and WebKit frameworks. briar is therefore POSIX-only (and
macOS-only for window programs), and this is nowhere stated.

## Where

- `lib/processus_windows.c:1500-1505`
  `processus_transformare (...) { (vacuum)argumenta; redde FALSUM; }`
  (comment above: Windows cannot replace a process in place)
- `tools/briar.c:1437` `ordo[0] = "/bin/sh";` (run aedificare.sh)
- `tools/briar.c:1488` `ordo[0] = "/bin/sh";` (run probare.sh)
- `tools/briar.c:894, :978, :1330, :1493` calls to
  `processus_transformare`
- `briar/fontes/briar_fabrica.c:1889` generates `aedificare.sh`

## Why it matters

On Windows every `briar` run would fail after building with "briar:
exec defecit" (exec failed), and the build step would fail first for
want of `/bin/sh`. A reader of briar's documents is not told that briar
cannot work there.

## Suggested fix

No code change needed now. State in briar/CLAUDE.md (and the plan's
MAP) that briar is POSIX-only and emits sh scripts. If Windows is ever
wanted, run the built program as a child (processus_exsequi with
inherited stdio) and pass its exit code on, and emit a .bat or a
C-driven build in place of the sh script.

## How to verify

On Windows, `briar some.thistle` should print "exec defecit" today.
After a doc fix, check briar/CLAUDE.md names the restriction.
