# ordo (tools/ordo.c, tools/ordo.sh) - worklog

Rules and tickets: lib/ordo_cursuum.worklog.md.

## 2026-12-30 - timing runs and builds (`-mensura`, `-quies`)

Builds on the Alienware do not go through the queue, so two of them ran
beside a timing run and nobody noticed. A timing run can now say what it is,
and a build can ask first.

- **`-mensura` is a mark on the ticket (`mensura=1`), not a new weight.** It
  is heavy, even with `-levis`. Older copies ignore the line and see a plain
  heavy run, which is all they need to keep order.
- **`-quies [S]` waits only for a marked run that is running**, 600 s at most.
  No ticket: a build has no place in the line. If a second marked run starts
  right after the first, it waits for that one too, inside the same limit.
- **It never stops a build.** Missing or unreadable folder, gate not free
  within 3 s, program that does not compile: exit 0. Only a malformed number
  (2) or an interruption (130, 143) is passed on.
- **Inside a run it returns at once.** Otherwise a timing run that builds its
  own program would wait ten minutes for itself.
- **A dead run is noticed as everywhere else**, by `ordo_vivas_legere` and the
  lock.
- Not covered: a build that is already going when a timing run starts, and
  copies older than this, which refuse `-quies` with exit 2.

## 2026-12-30: build slots (tools/aedifica.sh)

Builds left the test queue today (Fran: they need not wait in line). Within
hours seven or eight walker builds ran at once and the game Fran was playing
froze for moments. So: a second, separate line for builds only.

- Same program, second home: `~/.rhubarb/aedificatio/ordo`. Every build is a
  LIGHT job there, so the existing rules give "two at once, never two in one
  tree", slots freed by the kernel when the holder dies, and the printed
  reason for waiting. Nothing new had to be locked.
- One new rule in the program: `ORDO_LUDUS=2`. A visible game does not stop
  everything (as 1 does), it only lets nothing start NEXT TO a running job.
- Builds never wait for tests. The one exception existed before: a running
  `-mensura` job (`ordo.sh -quies`), and only before the slot is taken.
- The caller is watched (`tail --pid`): a stopped session does not leave a
  build behind that holds a slot. The queue itself does the opposite on
  purpose, a test run outlives its caller.
- Do not put a TEST run inside a slot: it would hold the slot while waiting
  in the test queue. Allowed technically, so the header says it.
- Installed copy: `-institue` makes `versio-<digest>` and then renames one
  small file, `~/.rhubarb/aedifica.sh`. Older versions stay, a waiting build
  keeps the scripts it started with (bash reads a script while running it).
- Two faults the gate (group XIII) caught: `env` takes `-u` only before the
  first `NAME=value`; and the inner step exported ORDO_BINARIUM again, so a
  test queue called from a build would have used the installed program.

Same evening, seen in use: a drawing test from the test queue has a visible
window, and the slots took it for a game (the "is it one of ours" question
only knew the jobs of its own line). `ORDO_LUDUS_SEDES` names the other
line; the windows of its running jobs no longer count.

## 2026-12-31: a slot held by nobody working

The build line stood still for 25 minutes in the night with two jobs in it:
one build script polled every 5 s for a moment without timing runs, inside
its slot; the other was a cl.exe that computed at full load without end
(windows.h after latina.h). Changes:

- A build yields to a timing run WHILE IN LINE, not before the line. The old
  way (`ordo.sh -quies`, then the ticket) had a hole: a timing run that began
  while the build stood in line was not seen. `ORDO_QUIES_SEDES` names the
  test line, at most `ORDO_QUIES_S` (600) in all, as before.
- `ordo.sh -quies` inside a slot returns at once (`AEDIFICATIO_INTUS`).
- MONITUM in `-quis` and for those waiting, in three cases. Nothing is ever
  killed. Processor time of the whole job is asked from the job object once
  per minute; less than 20 % of one core counts as not working. Not zero: the
  polling script (bash, ordo -quis, tasklist every 5 s) uses about 10 %.
- "No processor time" alone would have missed the endless compiler, so a
  build that writes nothing for 10 minutes is shown too, with "processor
  laborat, fortasse in circulo". Test runs keep their 30 minutes.
- POSIX has no job object: `ordo_hospes_labor` gives -1, only silence counts.
- A starved but healthy build can get the notice on a full machine. That is
  why it is only a notice.
- The seven groups of the gate, run together next to a full test run, failed in
  13 timing checks. Fake jobs now hold until the gate opens a file (`TENE`),
  and upper limits are far below what a real wait would take (600 s). 96 of
  96 beside a full run. Planted: three light jobs at once, no yielding to a
  timing run, `-quies` that never waits: all three turn the gate red.
