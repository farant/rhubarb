# ordo_cursuum - worklog

## 2026-12-28 - why a new queue, and what surprised us

`tools/sera_machinae.sh` (Python + `flock`) never worked on Windows: no
Python there, so it exits 49 and the command is not run at all. It also has
no order (whoever wins the `flock` race goes next) and no idea of light runs.
The queue replaces it in front of the usual command; the old lock keeps
working and the two exclude each other (heavy takes it exclusive, light
shared).

Decisions:

- **Weight is declared or derived from the command, never measured.** On
  Windows `LoadPercentage` said 81% while the real use was 15-30%.
- **Life = a lock the kernel holds**, not a pid and not an age. A dead runner
  releases it, a long run is never "stale", a reused pid means nothing.
- **The runner is detached.** The caller only follows files. If the caller
  dies, the ticket keeps its place and the run finishes.
- **POSIX has no job objects**, so a small second process ("vigil") waits on a
  pipe; if the runner dies it kills the run's session and holds the locks
  until that is done.

Traps found on Windows:

- An append-only handle (`FILE_APPEND_DATA` alone) given as stdout looks
  read-only to MSYS programs: empty output, no error. Use
  `GENERIC_WRITE | FILE_READ_ATTRIBUTES`.
- `IsProcessInJob` is always true inside the Claude app. What matters is
  whether breakaway is denied and the job has `KILL_ON_JOB_CLOSE`.
- MSYS rewrites `TEMP`/`TMP` to `/tmp` and any argument that looks like a
  POSIX path when it starts a native program. Arguments therefore travel in a
  NUL-separated file, and `ordo_intus.sh` puts the variables back.
- A nested run recognises its queue by comparing `ORDO_SEDES`; both sides must
  use the same path form. `ordo_intus.sh` once unset it, and with a queue
  folder other than the default the nested run waited behind its own parent.

Known limits: stdin is empty; processes left behind when the command ends are
killed; on POSIX a process that calls `setsid` itself escapes; killing runner
and vigil together leaves the run alive without a lock.

Tests that need real processes are in `tools/ordo_fumus.sh`; the unit suite
covers rule, weight and table.

## 2026-12-28 - light runs may pass a waiting heavy one

Strict arrival order made nine light runs (seven minutes of work in all) wait
behind an hour of heavy ones. Now a light run may start before an older heavy
one that is still waiting, at most `ORDO_TRANSITUS_MAXIMI` (3) times per heavy
run. What may run at once has not changed.

- **The count comes from the table, not from a counter.** A pass is a run with
  a higher number that has started. No new shared state, so copies of the
  program from different trees agree, and an older copy cannot forget to
  count.
- **The heavy run yields for up to `ORDO_CESSIO_S` (5 s).** Between two runs
  the heavy one and the light one are both admissible and it would be a race.
  The heavy one waits while a passing light run could start now, but never
  longer than that, so a light run that never starts cannot hold it.
- **Mixed copies.** Every runner decides for itself with the program it was
  started with. A ticket says `transit=1` if its runner knows the rule; older
  runners ignore the field and keep strict order. Both take the same gate and
  look at the same running tickets, so exclusivity does not depend on the
  version. An older heavy run does not yield, so there it is a race.
- **A light run stuck behind a heavy one does not hold the others.** That is
  an old copy, or a run from the heavy one's own tree (runs of one tree keep
  their order). Without this, one old ticket would have blocked every new
  light run. The heavy run's limit still bounds it.
- **Runners far back ask less often** (0.3 s times the tickets ahead, up to
  3 s). Twenty runners asking three times a second used about 0.4 of a core.

`tools/ordo_mixtus_fumus.sh OLD_TREE [seed]` runs an older copy and this one
in one private queue with dummy commands and checks: each run once, heavy
alone, two light at most, no heavy run passed more than three times.

### What a run tested

A waiting run tests whatever is in the tree when it *starts*. So `ordo.sh`
notes the commit when the run is queued (`petitum=` in the ticket) and
`ordo_intus.sh` notes it again just before the command (`cursus/N/coeptum`);
`-quis` and the last line of the caller show it, and both if they differ.
`abc+N` means uncommitted changes, N is a checksum of them. It is kept out of
the runner on purpose: git is only called from the two scripts, never under
the gate, and a failure leaves the field empty. Runners started by an older
copy but using a replaced `ordo_intus.sh` write `coeptum` too; they ignore it.

### Silence

A full Windows run printed nothing for 48 minutes and was taken for hung (it
was not: suites were finishing all the time). `probationes.sh` now prints a
line per finished suite. `-quis` and waiting callers warn after
`ORDO_SILENTIUM_S` (30 min), which is that script's limit for one suite.
Nothing is ever stopped because of silence.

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
