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

## 2026-12-22 — M6 II.4: the region on Windows (commit in steps)

**Why.** Windows does not overcommit: a reservation is address space
only, and memory must be committed before it is touched. Commit is
charged against a system-wide limit, so 64 GB cannot be committed up
front.

**Measured** (probe built by `cl` 19.52 on the Alienware, Windows 11
x64, 32 GB RAM, commit limit 38.9 GB with 8.2 GB free at the time):

- `VirtualAlloc(MEM_RESERVE)` at `0x300000000000` (64 GB) and at the
  absence base (512 GB): given, 3 runs of 3, about 4 microseconds,
  no commit charge.
- `MEM_COMMIT` of 1 GB: 7 ms in 64 KB steps, 1.3 ms in 1 MB steps,
  0.9 ms in 16 MB, 64 MB or one call. About 1 microsecond per call.
- Touching a reserved page that is not committed: access violation
  (`c0000005`).
- Commit under a 512 MB process limit (job object): refused at
  448 MB with error 1455; pages committed earlier stay usable.
- Commit rounds to pages, not to the 64 KB allocation granularity.

**Design** (Fran's word on the header text).

- New rule, on every host: memory is writable once the region has
  handed it out. "The whole reservation is writable" is gone.
- Each part (globals, stack, heap) has a mark, a multiple of 1 MB
  (`REGIO_GRADUS`), that never moves back. A cursor passing the mark
  commits up to the cursor rounded up. Nothing is committed at
  creation: with 8 GB of room, the 4 GB stack part could not be.
- The marks run on every host; only the host call differs. So the
  Mac's gates test the stepping logic.
- Host work moved to variant files behind an internal header:
  `officina_regio_hospes.h`, `_posix.c` (mmap), `_windows.c`
  (VirtualAlloc). Each file guards its own body, so both compile on
  every host; aedilis picks the variant by suffix.
- New public surface: `regio_stivam_praestare` and
  `regio_stiva_praestita` (the machine's frame push calls the first
  when its cached mark is passed: one compare on the hot path),
  `regio_praestita`, `regio_limitem_praestandi_ponere` (a ceiling on
  total commit; a request that would pass it is refused whole),
  `regio_severitatem_ponere` (strict mode, below).
- A refused commit: heap and globals return NULL (so `malloc` in the
  program returns NULL), the stack call returns false and the
  machine halts with `stiva non praestita`. `regio_causa_ultima()`
  names it; on Windows it carries the error number.

**Strict mode** (`regio_severitatem_ponere(VERUM)`, test tool). On
POSIX the region is then reserved `PROT_NONE` and each commit is an
`mprotect`: the Mac behaves as Windows does, and a write outside
handed-out memory faults. With strict mode forced on by a temporary
edit (default flipped, then restored), the Mac passed officina 21/21,
the host check 81/81 and the cursor gate 229/229. So no interpreted
program in the gate list, and no officina test, writes region memory
that the region has not handed out.

**Trap.** `magnitudo` is latina's `sizeof`. I used it as a parameter
name in the new host header; the first build (the amalgam's harvest)
stopped with "invalid parameter name: 'sizeof' is a keyword".
Renamed `mensura`.

**Trap.** credo holds a section to 256 MiB of peak memory. The
Windows-only section first used a 512 MB job limit and failed on
that ceiling (437.8 MiB) with every real check green; it now uses
128 MB.

**Tests.** probatio_officina_regio.c: "partes datas gradibus" (in
strict mode: marks step by 1 MB and never move back, first and last
byte of each handed-out block written across several steps, a new
region starts at zero), "praestationem recusatam (limes)" (ceiling:
heap NULL, globals NULL, stack false, cause names the part, counts
untouched, earlier data intact, a request that fits is still given,
ceiling lifted and the same request is given), and on Windows only
"praestationem a systemate recusatam" (a real job-object limit:
NULL, cause carries 1455, first block still writable). Red first:
the new calls did not compile. The old "last byte of each part"
check is gone: on Windows the heap's last page would need 52 GB of
commit.

**Run.** Mac 123 checks green; Rosetta (x86-64 build, hand list
from `bin/aedilis --partes`) 123 green and host check 81/81;
Windows 132 green, built by `tools/windows/probationes.sh
officina/probationes/probatio_officina_regio.c` after building
`bin/aedilis.exe` in `D:\code\rhubarb-quinta` (files copied over
uncommitted, checkout restored after). Plant on Windows (commit
skipped): the test child dies with `0xC0000005`, runner says FRACTA.

**Not covered.**
- A wild pointer inside the region but past what was handed out:
  zeros on the Mac and Linux, an access violation in the interpreter
  on Windows. Left named.
- The error number Windows gives when a second region asks for the
  same base (the cause text prints it; the test checks only "basis
  aliena" and the address).
- The Windows variant inside the amalgam: the amalgamator empties a
  quoted include, so the amalgam has no `windows.h` yet. Belongs to
  the `cl` build (plan-2 Task 5), as does running the host check
  there.
- The native backend with a refused stack commit: no such host yet.
