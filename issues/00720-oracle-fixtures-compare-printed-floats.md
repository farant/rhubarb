<!-- issue 00720 | source: audit of 2026-12-15 | written 2026-12-15 -->
# The Clay layout oracle compares float results printed with %g as exact text

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: oracula/clay, tools/dispositio_oraculum.sh
platforms: any compiler or optimisation other than the one that wrote the fixtures
found by: R05-gesta-oracula-oratio-musica.md F9

## What is wrong

oracula/clay is the reference ("oracle") for the house layout library
lib/dispositio: it lays out an STML tree with the outside library Clay
and prints each node's box. Clay computes in float. The driver prints
x, y, width and height with `%g`, and the test script compares that
text exactly (`diff -u`) with the stored `.exspectata` (expected)
files. Most expected values are whole numbers or halves, which are
exact in float, but at least one is not (`5.28` in d1_pars). A
different compiler, a different optimisation level for Clay (built
-O1 -w), or fused multiply-add could change the last digit and fail
the fixture with no real layout difference.

## Where

- `oracula/clay/dispositio_oraculum.c:314` `printf("nodus %d %g %g %g %g\n", (int)k, (double)x, (double)y,`
- `oracula/clay/probationes/d1_pars.exspectata:3` `nodus 2 70 2 30 5.28`
- `tools/dispositio_oraculum.sh` (exact diff against .exspectata)

## Why it matters

Low today: the oracle runs only on the Mac where its fixtures were
written. If it is ever run elsewhere, failures would be noise rather
than findings, which wears down trust in the oracle.

## Suggested fix

Either round printed values to a fixed small precision (for example
`%.3f`, then trim zeros) in the driver and regenerate the fixtures, or
compare numerically with a tolerance in the script. Nothing needed
while it runs on one machine.

## How to verify

Build Clay with -O0 and with -O2 (or with gcc) and run
`tools/dispositio_oraculum.sh -probare`; all 17 fixtures should pass
under both after the change.
