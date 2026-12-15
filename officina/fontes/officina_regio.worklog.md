# officina_regio worklog

## 2026-07-10 — natus (M2a Chunk-of-one)

The owned region: one 64GB fixed-base mmap reservation at
0x300000000000 (lazy commit — reservation is free on macOS, physical
cost = touched pages). Areas: globalia 8GB | stiva 4GB | acervus
~52GB. regio_generare REFUSES a non-hint base (NIHIL, never silently
different — determinism before convenience); probatio pins the base
VALUE and same-base-across-create-cycles.

Heap allocator: first-fit free list, 16-byte headers, free-flag in
the size's low bit (sizes are 16-multiples). LIFO reuse is PINNED in
the probatio (free-then-alloc same size = same pointer — allocator
determinism). Split when remainder holds header+16. NO COALESCING
v1 — deliberate: corpus malloc callers are concentrated behind
piscina (few, large allocations — fundus-libc); named park, M2b/M2c
counters (numerus_allocationum/liberationum/apex already here)
decide if it ever matters.

malloc semantics kept INDETERMINATE (never zero-fill); custodia flag
poisons 0xAA on alloc / 0xDD on free — recognizable, not zero.
liberare VALIDATES always (in-heap, aligned, sane header, not
already free) and returns b32 — machinula turns FALSUM into an
honest halt.

Landmine log: `externus` = latina's `extern` — 8th macro firing
(probatio variable renamed `alienus`).

## 2026-11-30 — M5b II.1b: the absence range

A second mapping, PROT_NONE, at `REGIO_ABSENTIA_BASIS`
(0x301000000000, directly after the 64 GB region), 512 slots of
1 GiB. The linker places absent external data there; nothing is ever
readable. Fixed address for the same reason as the region's: a
different address is refused, not accepted silently. Constants are
public so the machinula's check costs one subtraction and compare.
Unmapped in `regio_destruere`. Full account:
officina_conexio.worklog.md, same date.

## 2026-12-14 — M6 I.1: the region on Linux

**Symptom.** On Ubuntu 24.04 (WSL2, 16 GB RAM, 4 GB swap,
`vm.overcommit_memory` 0) `regio_generare` returned NULL, and the
amalgam's host check printed nine `INFIDELIS` lines and then
crashed: indicium conexio, indicium machinula, indicium scribere,
indicium aperire, indicium quaerere, indicium numerus, regio
generare, machinula praeparatio, machinula creare.

**Cause.** The 64 GB read-write mapping. Linux counts a private
writable mapping against RAM plus swap under the default
(heuristic) overcommit mode and answers ENOMEM; macOS never
charges until a page is touched. `MAP_NORESERVE` removes the
charge, and pages are then given on touch, as on macOS. Both
mappings now carry it where the host defines it
(`REGIO_VEXILLA_MMAP`; macOS does not define the flag, so nothing
changes there). The fixed base stays: a different address is still
refused, never accepted.

**Not covered:** `vm.overcommit_memory` 2 (strict). There
`MAP_NORESERVE` is ignored and the mapping would be refused again;
the cause text would now say so (`errno 12`).

**New surface:** `regio_causa_ultima()` — why the last
`regio_generare` returned NULL (errno, or the foreign address
against the fixed base); empty after success. One static buffer,
since there is one region at a time. `interpretare`, `cursor`
(verdict `REGIO NEGATA (...)`, exit 44 like `NEXUS FRACTUS`) and
`census_nativus` now check for a missing region and print the
cause; before they went on with a NULL region.

**Host check.** `hospes.c` called `machinula_lineas_praebere` on a
NULL machine after the "machinula creare" line; the rest of that
block is now inside `if (machinula != NULL)`. Proved on Ubuntu
with the guard in and the region fix out: seven `INFIDELIS` lines,
`44/51 fideles`, clean exit 1 (seven, not nine, because an
`officina/build/hospes.indicium` from an earlier green run was
still on disk, so the three reader checks passed and the walking
pact check ran and failed).

**Tests.** Two sections in probatio_officina_regio.c: first and
last byte of each part (globals, stack, heap) written and read
back; a second region while the first lives is refused with a
cause naming "basis aliena" and the base, the first stays
writable at both ends, and after destroying it a new one is given
with an empty cause. The mmap-fails path (errno) has no automated
test: no portable way to force it.

**Measured.** Mac: officina 20/20, cursor gate 229/229, amalgam
VERIFICATUM, host check 81/81. Rosetta (x86-64 build of the Mac
amalgam, run from the repository root): host check 81/81, region
test 84/84. That settles the four `indicium` misses of the first
Rosetta run: they came from running outside the repository root
(the check writes `officina/build/hospes.indicium` by relative
path), not from the architecture. Ubuntu: host check 81/81,
amalgam VERIFICATUM (manifest regenerated there), region test
84/84 under clang 18 and under gcc 13, hand-built against
`build/probationes/libradix.a` because
`officina/compile_probationes.sh` does not build on Linux yet
(it compiles the macOS-only sources; plan task 5).
