<!-- issue 00719 | source: audit of 2026-12-15 | written 2026-12-15 -->
# officina/compile_probationes.sh calls BSD-only stat -f

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: officina/compile_probationes.sh (the officina suite runner)
platforms: Linux and Windows (GNU stat, Git-Bash)
found by: X1-shell-triage.md F3

## What is wrong

The officina suite runner reads the inode and name of each object file
before and after compiling, to count how many changed, with
`stat -f '%i %N'` and stderr thrown away. That is the BSD form. On
GNU coreutils and Git-Bash `-f` means "file-system status", so `ante`
and `post` (before and after) hold the wrong text and the count is
meaningless. Other runners use the helper `hospes_inodi` from
`tools/hospes.sh`, which picks the right form per host.

## Where

- `officina/compile_probationes.sh:193`
  `ante="$(stat -f '%i %N' "$BUILD_DIR"/*.o 2>/dev/null)"`
- `officina/compile_probationes.sh:197`
  `post="$(stat -f '%i %N' "$BUILD_DIR"/*.o 2>/dev/null)"`
- the helper: `tools/hospes.sh:88`
  `hospes_inodi () { _hospes_facta "-inodus -via" '%i %N' '%i %n' "$@"; }`

## Why it matters

Only the "mutata" (changed) count printed on line 198 is wrong; the
build itself is not affected. The worklog says officina was left alone
on purpose (porta_windows.worklog.md:966-970), so this is cleanup
before the suite is ported.

## Suggested fix

Replace both calls with `hospes_inodi "$BUILD_DIR"/*.o`, as
gesta, briar, tessera, oratio and ludus_tessera runners do.

## How to verify

On Linux, run the suite twice with no source change; the second run
should print `0 mutata`. Touch one source and it should print `1`.
