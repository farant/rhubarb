<!-- issue 00737 | source: audit of 2026-12-15 | written 2026-12-15 -->
# probatio_speculum_fontium asserts a Mac-only source file without a Mac guard

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: probationes/probatio_speculum_fontium.c (speculum: self-source
  debug mode)
platforms: Linux, Windows
found by: R11-lib-s-z.md F8

## What is wrong

The test checks that the capsule of sources built for a vitrea app
contains lib/vitrea_macos.m, and that the aedilis manifest inside it
names that file. vitrea_macos.m is the macOS variant, so off the Mac the
build takes another variant (or none) and the assertion fails. The test
states a Mac fact with no `__APPLE__` guard. It is one of the four known
reds in the port worklog.

## Where

- `probationes/probatio_speculum_fontium.c:78`
  `CREDO_VERUM(capsula_habet(cap, "lib/vitrea_macos.m"));`
- `probationes/probatio_speculum_fontium.c:150`
  `CREDO_VERUM(_continet(fontes.datum, "lib/vitrea_macos.m"));`
- `porta_windows.worklog.md:1149-1150` "the rest are the known four
  (apns_vivum, http2_nexus need Go; git; speculum_fontium)"

## Why it matters

A permanently red test on other systems trains people to ignore it,
and hides a real failure in the same test. That the failure is caused
by these two lines is inferred from the code; not run.

## Suggested fix

Put the two vitrea_macos.m assertions under `#ifdef __APPLE__`, or
assert on whichever vitrea variant the build selected.

## How to verify

Run probatio_speculum_fontium on Linux; it should pass, and still pass
on the Mac.
