<!-- issue 00683 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Windows builds take the C runtime linkage from cl's default; no script decides it

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: likely
area: tools/windows/, porta_windows.sh
platforms: Windows (MSVC cl)
found by: X4-libc-crt-assumptions-arena.md F4

## What is wrong

MSVC must be told whether to link the C runtime statically (`/MT`,
LIBCMT) or as a DLL (`/MD`, the UCRT DLLs). No Windows build script
says either. The scripts that link pass `/nologo /W3 /we4013 /O2
/D_CRT_SECURE_NO_WARNINGS` and nothing about the runtime, so they get
cl's default, which (per MSVC documentation, not observed on a run
here) is `/MT`, the static runtime. The choice is made by accident,
not by decision, and recorded nowhere.

Each of four scripts also spells its own flag line, unlike the clang
side where `tools/vexilla.sh` is the one flag table.

The Windows gate (porta_windows) cannot catch a fault here: it runs
`cl /Zs`, which checks syntax and types only and links nothing (see
the class issue `windows-gate-checks-syntax-only`).

## Where

- `tools/windows/percursus.bat:14` `cl /nologo /Zs /MP
  @build\porta_windows\responsum.rsp > ...` (the gate: no link)
- `tools/windows/probationes.sh:109` `VEXILLA_COMMUNIA="/nologo /W3
  /we4013 /O2 /D_CRT_SECURE_NO_WARNINGS $RADICES"`
- `tools/windows/probationes.sh:112` `VEXILLA_VENDITA="/nologo /TC /W0
  /O2 /D_CRT_SECURE_NO_WARNINGS ...`
- `tools/windows/aedilis_struere.sh:35` `VEXILLA="/nologo /TC /W3
  /we4013 /D_CRT_SECURE_NO_WARNINGS /Iinclude /Isilva/amalgama"`
- `tools/windows/moderamen_struere.sh:42` `VEXILLA="/nologo /TC /W3
  /we4013 /O2 /D_CRT_SECURE_NO_WARNINGS $RADICES"`
- grep for `/MT` or `/MD` across tools/ and porta_windows.sh: none.

## Why it matters

Nothing fails today. But the moment one object is built with the
other setting (a vendored library shipped as a DLL, a GUI build, a
build from Visual Studio project defaults, which are /MD), the link
fails with LNK2038 "mismatch detected for 'RuntimeLibrary'", or, worse
with mixed DLLs, memory allocated by one runtime is freed by another.
It also decides whether the shipped executables need the VC++
redistributable on a user's machine, which is a deployment decision
that should be written down.

## Suggested fix

Write `/MT` (or `/MD`) explicitly into the Windows flag lines with a
one-line comment giving the reason (static: one self-contained .exe,
no redistributable). Better, hold the Windows flags in one shared file
sourced by all four scripts, as vexilla.sh does for clang.

## How to verify

- `grep -n '/MT\|/MD' tools/windows/*` shows the flag in every line
  that compiles objects to be linked.
- On Windows, `dumpbin /dependents bin\<program>.exe` lists no
  VCRUNTIME*/ucrtbase DLL if /MT was chosen (or lists them if /MD).
