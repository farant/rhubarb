<!-- issue 00808 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# filum.h says durable append and the file lock do not work on Windows; both do

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/filum.h (file I/O library header)
platforms: documentation only (the Windows statements)
found by: inventory/out/L07.md, section filum, Notes (first bullet)
  and Unit summary finding 2

## What is wrong

Two comments in filum.h say Windows is not supported where the body
now supports it:
- `filum_appendere_firmiter` (durable append: one write then fsync):
  "_WIN32: nondum (FALSUM cum errore nominato)" = "Windows: not yet
  (returns false with a named error)". lib/filum.c has a `_WIN32`
  branch using `_write` + `_commit`.
- the file lock `filum_seram_capere`: "POSIX solum (sub _WIN32 NIHIL)"
  = "POSIX only (NULL under Windows)". lib/filum.c has a `_WIN32`
  branch using CRT `_locking` polled every 10 ms.

## Where

- `include/filum.h:181-182` `fflush SOLUM est - hoc discum attingit.
  _WIN32: nondum (FALSUM` / `cum errore nominato). */`
- `include/filum.h:364-365` `processu quoque se excludunt (flock per
  aperturam fili). POSIX` / `solum (sub _WIN32 NIHIL). */`
- `lib/filum.c:912-915` `#ifdef _WIN32` / `/* _write UNUM + _commit
  (FlushFileBuffers): idem pactum ac write + fsync.`
- `lib/filum.c:1746-1749` `#ifdef _WIN32` / `/* _locking CRT: octetus
  PRIMUS plagulae serae exclusive tenetur`

## Why it matters

filum is the house's most used I/O library. A reader (or generated
documentation) taking the header at its word will add needless Windows
workarounds or refuse Windows for callers that would work. The Windows
lock is also advisory in a different way from flock (byte-range on the
first byte); the header is the place to say so.

## Suggested fix

Rewrite both comments to state the Windows behaviour (what call is
used, and any difference from POSIX, e.g. the lock's byte-range
nature). Note also that the O_APPEND atomicity claim at
`include/filum.h:178` does not hold across processes on Windows (see
the existing issue `lectiones-append-not-atomic-on-windows`).

## How to verify

Read the two comments after the change against the `_WIN32` branches
in lib/filum.c.
