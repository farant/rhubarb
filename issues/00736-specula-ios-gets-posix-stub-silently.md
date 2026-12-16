<!-- issue 00736 | source: audit of 2026-12-15 | written 2026-12-15 -->
# specula_macos.c says it serves iOS, but iOS builds take specula_posix.c, a stub there

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: lib/specula_macos.c, lib/specula_posix.c (file watching), tools/ios/app.sh
platforms: iOS
found by: M10-platform-games.md F9

## What is wrong

The head of specula_macos.c (the kqueue file watcher) says
"varians aedilis macos - etiam iOS" (aedilis variant macos, also iOS).
But the iOS app build asks aedilis (the dependency-closure tool) for
`--varians ios,posix`, which does not include `macos`, so an iOS build
that needs specula gets specula_posix.c. That file has a real body only
under `#ifdef __linux__` (inotify); on any other POSIX system
`specula_creare` returns NIHIL (null). So either the comment is stale,
or file watching on iOS is silently off. The same build rule leaves
energia, auditus and moderamen_fons as stubs on iOS (M10 F9).

## Where

- `lib/specula_macos.c:1-2` "specula plagulae per kqueue ... varians aedilis macos - etiam iOS"
- `tools/ios/app.sh:140` `PARTES=$(bin/aedilis "$FONS" --varians ios,posix --partes 2>&1)`
- `lib/specula_posix.c:2` "posix: Linux, Android); systema posix aliud: specula_creare NIHIL"
- `lib/specula_posix.c:22` `#ifdef __linux__`

## Why it matters

A reader trusts the comment and assumes the iOS app watches files; any
feature on iOS built on specula would quietly never fire.

## Suggested fix

Decide which is meant. If iOS should watch files, add `ios` to the
variant rule that selects specula_macos.c (kqueue works on iOS), or add a
specula_ios.c. If not, change the comment to say iOS gets the stub, and
note in specula.h that `specula_creare` returns NIHIL on iOS.

## How to verify

`bin/aedilis <an iOS source that includes specula.h> --varians ios,posix --partes`
names the intended file; an iOS build calling `specula_creare` gets a
non-null watcher (or the documented null).
