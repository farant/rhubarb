<!-- issue 00882 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# vindex cannot set a breakpoint inside a test suite's section functions

status: open
evidence level: reported (from a worklog entry; found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: officina/instrumenta/principalia/vindex.c (the debugger), officina indicium (debug file)
platforms: all (the debugger runs in the interpreter)
found by: inventory/out/D04.md, section "vindex" (Notes, open question)

## What is wrong
vindex (officina's terminal debugger) resolves a breakpoint on a
suite's `main` but refuses one on a section function of the same file,
whether given by name or by line. The worklog recorded this on
2026-11-12 as a limit "NOT fixed", cause not investigated (the guess
there: static functions reached only through the `SECTIONES` table).
No later entry in the worklog or phase-log says it was fixed.

## Where
- `officina/instrumenta/principalia/vindex.worklog.md:107-112`
  "2. Breakpoints inside the suite's own section functions do not resolve:
  `-imago probationes/probatio_chorda.c:73` and `-imago _sectio_tertia`
  -> "punctum -imago non positum" (exit 2), while line 1984 (main) in
  the same file resolves. Cause not investigated (static functions
  reached only through the SECTIONES table?)."
- `probationes/probatio_chorda.c:65` `_sectio_tertia (` and `:1886`
  `{ "chorda_transcribere", _sectio_tertia, ...` (the function exists
  and is reached only through the table)
- Note: line 73 of probatio_chorda.c is a blank line, so the by-line
  attempt is not good evidence; the by-name attempt is.

## Why it matters
Test sections are where a developer most wants to stop. If function
names reached only through a table are missing from the debug file or
from vindex's lookup, the same gap would hit any static function
called through a pointer.

## Suggested fix
Reproduce with `vindex.sh -imago _sectio_tertia` on
probatio_chorda.c. Check whether `_sectio_tertia` appears in the
.indicium function section; if it does, the fault is in vindex's name
lookup (likely a static/linkage filter); if not, in what demissio or
the onerator emits for functions not called directly.

## How to verify
`-imago _sectio_tertia` and `-imago probationes/probatio_chorda.c:74`
both report the breakpoint set, and a headless run pauses there. Add
that case to probatio_officina_vindex.c.
