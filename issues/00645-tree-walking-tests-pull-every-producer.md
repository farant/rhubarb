<!-- issue 00645 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Two silva tests that walk the tree make every producer script a test prerequisite

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: high
confidence: sure
area: silva tests, fabrica (bin/fabrica, the house build tool), the 11 *aedificatio.stml files
platforms: all non-Mac hosts (Windows and Linux); Mac pays the time cost too
found by: X1-shell-triage.md F1

## What is wrong

The subsystem suite runners hand over to `bin/fabrica probare <suite>`.
Two silva tests, `exemplaria_inutilia` and `exemplaria_obsoleta`
(checks for unused and outdated sample files), enumerate the whole
tree. Fabrica then makes the producer of every file they enumerate a
prerequisite of the test. So 75 builder and generator scripts are on
the test path only because they are fabrica actions, and Python, git
and openssl users come with them.

## Where

- `silva/compile_probationes.sh:53`
  `bin/fabrica probare probationes_silva "$@"`
- `porta_windows.worklog.md:1040-1044`
  "two tests (exemplaria_inutilia, exemplaria_obsoleta) walk the whole
  tree, so fabrica makes every producer of every file they enumerate a
  prerequisite."
- the 11 `*aedificatio.stml` files: 136 actions, 109 distinct non-Mac
  action scripts.

## Why it matters

Of the 135 scripts that would run at parity with the Mac, 75 are there
only for this reason. A test that only reads names of files should not
have to build every tool in the repository first; on Windows it means
porting 75 builder scripts before the silva suite can pass. The
worklog shows it already stopped the silva gate on Ubuntu at 52/57
until windowed tools were taken out by host.

## Suggested fix

Decide whether these two tests need the produced files at all. If they
only need the list of tracked files, give them an input that does not
name producers (for example a `git ls-files` snapshot or a declared
input that fabrica does not expand into producers). Then the Windows
path shrinks to the suite runners and their helpers.

## How to verify

Run `bin/fabrica probare probationes_silva` on a clean checkout with
fabrica's plan printed, and count the actions it schedules before and
after the change; the 75 producer actions should drop out while both
tests still pass.
