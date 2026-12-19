<!-- issue 00663 | source: audit of 2026-12-15 | written 2026-12-15 -->
# officina's test runner and native-output capture build only on macOS

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: officina (compile_probationes.sh, captare.sh)
platforms: Linux and Windows (cannot build); macOS works
found by: R02-officina.md F3 (stat -f instance: X1-shell-triage.md F3)

## What is wrong
`officina/compile_probationes.sh` (the runner that builds and runs
officina's own tests) names two macOS-only library sources in its
fixed list, `memoria_processus_macos` and `memoria_exsecutabilis_macos`,
with no host branch. The neighbouring generated lists
(`cursor_fontes_generata.sh` and the others) choose `_macos` or
`_posix` with a `case $(uname -s)` block; this runner does not.

`officina/captare.sh`, which captures the native stdout that the
`cursor` corpus gate compares the interpreter against, links every
program with `-ObjC` and the Cocoa, Security, WebKit and IOKit
frameworks, again with no host test.

The phase-log already records the first as known ("task 5, as
planned"), so this is a tracked gap, but it is still a build failure
off macOS today.

## Where
- `officina/compile_probationes.sh:68` `"memoria_processus_macos"   # credo memoria T2 (2026-10-19)`
- `officina/compile_probationes.sh:81` `"memoria_exsecutabilis_macos"`
- `officina/compile_probationes.sh:193,197` bare BSD `stat -f '%i %N'`
  (wrong meaning under GNU stat; see X1-shell-triage.md F3)
- `officina/captare.sh:93-96` `declare -a COMPAGES=( "-framework" "Cocoa" "-framework" "Security" "-framework" "WebKit" "-framework" "IOKit" )`
- `officina/captare.sh:120` `-ObjC "$ARCHIVUM_RADICIS" "${COMPAGES[@]}" \`
- `officina/phase-log.md:7363-7364` "`officina/compile_probationes.sh` does not build on Linux (macOS-only sources in its list) - task 5, as planned."
- for comparison, `officina/cursor_fontes_generata.sh:23-31` (the `case "${FONTES_HOSPES:-$(uname -s)}"` block)

## Why it matters
officina's M6 milestone is the interpreter on Linux x86-64. Until the
runner builds there, single tests are hand-built and the 20 officina
suites and the cursor gate cannot run on Linux, so regressions on that
host go unseen.

## Suggested fix
Use the same per-host `case` block (or the generated list) in
compile_probationes.sh, choosing `_posix` variants off Darwin; pass
the frameworks and `-ObjC` in captare.sh only under Darwin; replace the
two `stat -f` calls with the `hospes_inodi` helper the other runners
use.

## How to verify
On Ubuntu: `officina/compile_probationes.sh` builds and runs the
officina suites; `officina/cursor.sh` captures native output via
captare.sh without link errors. On macOS the results are unchanged.
