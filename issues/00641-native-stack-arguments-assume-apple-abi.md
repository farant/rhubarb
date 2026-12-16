<!-- issue 00641 | source: audit of 2026-12-15 | written 2026-12-15 -->
# The native backend lays out stack arguments by Apple's rule on every host

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: high
confidence: likely
area: officina/fontes (native backend: officina_dorsum, officina_machinula bridge)
platforms: Linux on arm64 (and any non-Apple arm64 host); macOS arm64 is correct
found by: R02-officina.md F2

## What is wrong
When a call has more than eight integer (or eight floating) arguments,
the ones past the eighth go on the stack. Apple's variant of the arm64
calling convention (AAPCS64) packs those at their natural size and
alignment (a 1-byte char takes 1 byte). The standard AAPCS64, used by
Linux, gives every stack argument its own 8-byte slot.

officina's native backend and its bridge to host functions use
Apple's packing unconditionally; there is no `__APPLE__` test. Since
the backend is enabled on every arm64 host (see
`native-fault-uncaught-on-linux-arm64`), on Linux arm64 a native call
with more than eight arguments of narrow type would put them at the
wrong offsets. The same holds for homogeneous float aggregates that
spill to the stack (the comment at dorsum.c:500-504 says "non verbis
VIII - clang Apple").

## Where
- `officina/fontes/officina_dorsum.c:448-463`
  `/* locus argumenti integri in stiva (Apple AAPCS64: magnitudine et`
  ` * ordinatione NATURALI, non verbis VIII octetorum); ... */`
  `*cursor  = (*cursor + mag - I) & ~(mag - I);`
- `officina/fontes/officina_dorsum.c:465` `/* sedes liminis in vocatione (Apple AAPCS64, classis integra) */`
- `officina/fontes/officina_dorsum.c:500-504` (HFA members "magnitudine EXACTA (non verbis VIII - clang Apple)")
- `officina/fontes/officina_machinula.c:5250-5265` (the bridge:
  `ordinatione NATURALI (Apple AAPCS64)`, then
  `octeti_stivae = (octeti_stivae + mag - I) & ~(mag - I);`)

## Why it matters
A wrongly placed argument is silent: the callee reads garbage and the
program computes a wrong result or crashes somewhere else. The
differential test (interpreted against native, "AEQUALE") would catch
it only if a test happens to call a function with nine or more narrow
arguments on a Linux arm64 machine, and the officina tests do not
build off macOS today (`officina-test-runner-macos-only`).

## Suggested fix
Simplest: refuse native compilation off Apple (the same guard as the
Linux arm64 fault issue). Otherwise key the stack-slot rule on
`__APPLE__`: natural size and alignment on Apple, an 8-byte slot per
argument (and per spilled HFA member as the standard requires)
elsewhere, in both `_stivae_locum_capere` and the bridge in
machinula.

## How to verify
On Linux arm64, natively compile a function that calls a host
function taking ten `char` or `short` arguments and prints them;
compare with the interpreted run. Today (expected): values from the
ninth on differ. After the fix: identical output.
