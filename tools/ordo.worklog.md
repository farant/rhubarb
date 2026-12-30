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
