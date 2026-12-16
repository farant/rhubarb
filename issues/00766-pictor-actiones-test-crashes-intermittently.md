<!-- issue 00766 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# probatio_pictor_actiones segfaults intermittently (open since 2026-10-07)

status: open
evidence level: reported (from a worklog entry; found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: likely
area: probationes/probatio_pictor_actiones.c, lib/pictor_actiones.c (the drawing app's action layer)
platforms: seen on macOS (the gate machine); others unknown
found by: audits/2026-12-15/inventory/out/D14.md, section pictor (state and Notes)

## What is wrong

pictor is the house drawing app. Its worklog records an open defect:
during a merge on 2026-10-07 the aedilis gate failed twice in a row
with `probatio_pictor_actiones` (the test of pictor's actions) dying
of a segmentation fault (exit 139). It then passed 70 direct runs and
the third gate run. The worklog suspects uninitialised memory whose
contents depend on layout and history, citing the earlier lesson that
contexts holding an `InsulaRamus` (an island branch, the app's state
tree) must be zeroed. Nothing later in the worklog closes it.

## Where

- `apps/pictor/pictor.worklog.md:83` `## 2026-10-07 — open: probatio_pictor_actiones crashes INTERMITTENTLY`
- `apps/pictor/pictor.worklog.md:87` `Segmentation fault (exit 139). Since then 0 crashes in 70 direct runs`
- `apps/pictor/pictor.worklog.md:91` `uninitialised memory whose garbage depends on layout/history (cf. R3:`

## Why it matters

An intermittent crash in a gate test fails builds at random and, more
seriously, points to a read of uninitialised memory in code that ships
in the app. A crashed run also leaves
`/tmp/probatio_pictor_actiones-N.volumen` behind.

## Suggested fix

Reproduce first: run the test in the gate's exact sequence, under
MallocScribble (macOS) or valgrind / -fsanitize=address,undefined
(Linux). Check every context struct that holds an InsulaRamus is
zeroed (memset or a zero initialiser) before use.

## How to verify

Run the test a few hundred times under MallocScribble=1 and under
valgrind; no crash and no uninitialised-read report.
