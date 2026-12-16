<!-- issue 00749 | source: audit of 2026-12-15 | written 2026-12-15 -->
# toml reads inf and nan through strtod, which C89 does not require

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: toml/fontes
platforms: old MSVC CRTs, any strictly C89 libc
found by: R03-materia-parsers.md F8

## What is wrong

The TOML scalar reader builds infinity and NaN by calling
`strtod("inf")` and `strtod("nan")`. Parsing those strings was added
in C99; C89 does not require it, and old MSVC runtimes returned 0.
The project is C89. The oracle (toml_oraculum.c, which compares
against toml-test's expected values) uses the same strtod for the
expected side, so on such a runtime both sides would agree on 0 and
the test would not catch it; the comparison `x != e` is exact.
strtod is also locale-dependent; nothing in these folders calls
setlocale, so the C locale holds today.

## Where

- `toml/fontes/toml_scalaris.c:725-726`
  `exitus->datum.fluitans_valor = strtod(s[i] == 'i' ? "inf"`
  `    : "nan", NIHIL);`
- `toml/fontes/toml_scalaris.c:897`
  `exitus->datum.fluitans_valor  = strtod(copia, NIHIL);`
- `toml/fontes/toml_oraculum.c:270`
  `e = strtod("inf", NIHIL);` and `:275-276` `e = strtod(alveus, NIHIL);` / `si (x != e)`

## Why it matters

A TOML `inf` or `nan` could read as 0 on some runtimes, and the
oracle, sharing the same call, would not notice. Floats are not
hashed or digested, so the reach is limited.

## Suggested fix

Build inf and nan from a bit pattern (the file already reads bits in
`_signum_negativum`) or by division at run time, and in the oracle
check inf by `x > DBL_MAX` and nan by `x != x` rather than via
strtod.

## How to verify

A unit test that `toml` reads `inf`, `-inf`, `nan` with the expected
bit patterns, independent of strtod; build under MSVC once the
Windows gate includes toml (see `port-gates-skip-parser-folders`).
