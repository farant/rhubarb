<!-- issue 00723 | source: audit of 2026-12-15 | written 2026-12-15 -->
# The oratio library reads 25 ORATIO_* environment variables; 12 are undocumented and the test runner does not clear them

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: oratio/fontes (oratio_partes.c, oratio_resolutio.c, oratio_vocabularium_la.c), oratio/compile_probationes.sh
platforms: all
found by: R05-gesta-oracula-oratio-musica.md F11

## What is wrong

Experiment switches in the Latin parser are read with raw `getenv`
inside the library and cached in statics on first read. They change
parse results (for example ORATIO_DECRETOR, ORATIO_PONDERA_SINE "without
weights", ORATIO_ORTHOGRAPHIA_SINE "without spelling normalisation").
There are 25 distinct names. Twelve of them are not mentioned anywhere
in oratio/CLAUDE.md: ORATIO_CAPUT_UNUM, ORATIO_IUDEX_LIMEN,
ORATIO_IUDEX_MINIMUM, ORATIO_LEX_CAPITIS,
ORATIO_OBIECTUM_CARRIER_PRIMUS, ORATIO_OBIECTUM_SOCIUS,
ORATIO_OBIECTUM_X, ORATIO_ORDO_RARITATIS, ORATIO_ORTHOGRAPHIA_NOTAE,
ORATIO_ORTHOGRAPHIA_NOTAE_CLASSIS, ORATIO_ORTHOGRAPHIA_SINE,
ORATIO_PRIOR_CASUUM_SOLA. oratio/compile_probationes.sh does not
unset any of them before running the tests.

## Where

- `oratio/fontes/oratio_partes.c:334-907` (6 getenv calls)
- `oratio/fontes/oratio_resolutio.c:470-5522` (16)
- `oratio/fontes/oratio_vocabularium_la.c:1026-1059` (3)
- check: `grep -ohE 'getenv\("ORATIO_[A-Z_]+"' oratio/fontes/*.c | sort -u` gives 25 names

## Why it matters

A variable left set in a shell (from an earlier experiment) silently
changes parser output and test results, and nothing in the output
says so. Results then cannot be reproduced by someone else.

## Suggested fix

- List every switch, with its effect, in one place (oratio/CLAUDE.md
  or a header).
- Have oratio/compile_probationes.sh unset all `ORATIO_*` except its
  own (ORATIO_PROBATIONES_EFFUSIO) before running tests, or have the
  tests report any set switch.
- Longer term, pass such options explicitly rather than reading the
  environment inside the library.

## How to verify

`ORATIO_PONDERA_SINE=1 oratio/compile_probationes.sh`: today results
can differ from a clean run; after the fix the runner clears it (or
reports it) and the results match.
