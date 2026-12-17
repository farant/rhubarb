<!-- issue 00703 | source: audit of 2026-12-15 | written 2026-12-15 -->
# fenestra_macos.m imports Carbon though it says it avoids Carbon

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: lib/fenestra_macos.m (the macOS window layer)
platforms: macOS
found by: R08-lib-d-l.md F5

## What is wrong
The file includes the whole Carbon framework header but uses no Carbon
name. Its own comments say key codes are written as plain numbers on
purpose, because Apple has deprecated Carbon, so that the file survives
if Carbon goes away. The import undoes that: if the Carbon headers are
removed, this file stops compiling.

## Where
- `lib/fenestra_macos.m:4` `#import <Carbon/Carbon.h>`
- `lib/fenestra_macos.m:759-760` the comment that Carbon was dropped
  ("UCKeyTranslate -framework Carbon poscebat ...")
- `lib/fenestra_macos.m:1871`, `:1881`, `:1897` - the only places
  kVK_ names appear, all in comments (grep for kVK_, TIS*,
  UCKeyTranslate, LMGetKbd finds no code use)

## Why it matters
A dependency the file means not to have, on a framework Apple has
deprecated. Small, but it is exactly the failure the comments guard
against.

## Suggested fix
Delete line 4 and build once on macOS to confirm nothing needed it
(if something does, import only that header and say why).

## How to verify
Remove the line, build the window layer and a program that opens a
window (for example the vicus app) on macOS; it should compile and
keys should still map.
