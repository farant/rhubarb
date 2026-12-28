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
