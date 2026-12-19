<!-- issue 00674 | source: audit of 2026-12-15 | written 2026-12-15 -->
# css and toml pin a macOS stack-overflow crash on every platform

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: likely
area: css/probationes, toml/probationes (debt 01M1FAD8 in materia)
platforms: Linux (css likely fails), Windows (all three uncertain)
found by: R03-materia-parsers.md F3

## What is wrong

`materia_scribere_nodum` (materia's tree writer) recurses, and a very
deep input overflows the stack. Three test suites pin this known
crash with `CREDO_RUIT_CUM(..., SIGSEGV)` ("asserts the call dies
with SIGSEGV") until the debt named 01M1FAD8 is fixed.

html wraps its pin in `#ifdef __APPLE__` and says why: the macOS
stack is small, "elsewhere the larger stack sustains the recursion
(Linux does not crash)". css pins the same depth (50,000) with no
guard, so on Linux the expected crash will not happen and the test
should fail. toml pins 100,000 (twice), deeper, so it may still crash
on Linux; not run. On Windows a stack overflow is an SEH exception,
not SIGSEGV; whether the test framework (lib/credo.c) maps it was not
checked.

## Where

- `html/probationes/probatio_html_totalitas.c:553-561`
  `#ifdef __APPLE__` / `CREDO_RUIT_CUM (_totum(fons, mensura), SIGSEGV);` / `#else ... Linux non ruit`
- `css/probationes/probatio_css_totalitas.c:457`
  `CREDO_RUIT_CUM (_totum(fons, mensura), SIGSEGV);` (no guard)
- `toml/probationes/probatio_toml_totalitas.c:756` and `:775`
  `CREDO_RUIT_CUM (_totum(fons, mensura), SIGSEGV);` /
  `CREDO_RUIT_CUM (_proiectio(fons, mensura), SIGSEGV);` (no guard)

## Why it matters

A pin that depends on the stack size of the machine makes the suite
red on Linux for no fault of the code, and the outcome on Windows is
unknown. The real defect underneath is the unbounded recursion.

## Suggested fix

Give css and toml the same `#ifdef __APPLE__` guard as html, or
better, make `materia_scribere_nodum` iterative (fix 01M1FAD8) and
turn all three pins into `CREDO_NON_RUIT`.

## How to verify

Run `probationes_css` and `probationes_toml` on Linux; with the guard
they pass, and the html, css and toml pins behave alike.
