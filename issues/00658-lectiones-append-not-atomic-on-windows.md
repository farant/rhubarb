<!-- issue 00658 | source: audit of 2026-12-15 | written 2026-12-15 -->
# lectiones relies on atomic O_APPEND, which Windows does not give across processes

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: lib/lectiones.c (the read ledger used by fabrica)
platforms: Windows
found by: R08-lib-d-l.md F7

## What is wrong
lectiones keeps one append descriptor per process and lets child
processes inherit it; its head comment says that O_APPEND keeps whole
lines intact, which is a POSIX guarantee. Under _WIN32 the POSIX names
are mapped onto the Microsoft C runtime, and the file itself notes that
there O_APPEND seeks and then writes, not atomically between processes.
So when several processes write to the same ledger at once (fabrica's
read-ledger, per porta_windows.worklog.md), lines can interleave or
overwrite one another. The header's promise is not qualified for
Windows.

## Where
- `lib/lectiones.c:5-6` "filius post fork descriptorem patris heredat -
  O_APPEND lineas integras servat."
- `lib/lectiones.c:18-20` "NB: O_APPEND hic quaerit-tum-scribit, non
  atomice inter processus ut in POSIX."
- `lib/lectiones.c:24-26` `#define open _open`, `#define close _close`,
  `#define write(d, b, m) _write(...)`
- porta_windows.worklog.md: "the fabrica read-ledger's shared-descriptor
  assumption does not hold"

## Why it matters
fabrica judges builds from what the ledger says was read. A torn or
lost line on Windows means a wrong input seal, so a build could be
judged fresh when it is not.

## Suggested fix
If fabrica is to run on Windows: take a lock around each write
(LockFileEx on the handle from _get_osfhandle), or give each process
its own ledger file and merge them. Either way, say in lectiones.h that
whole-line appends are guaranteed only on POSIX until then.

## How to verify
On Windows, start several processes that each append many long lines
to one ledger at once; every line in the result should be whole and
present. Today expect torn or missing lines.
