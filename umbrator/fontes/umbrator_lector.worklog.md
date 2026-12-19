# umbrator_lector worklog

## 2026-12-18 — step 1: token table and tokenizer

Written on the Windows machine, modelled on toml's lexicon and lector.
No cooked tables yet: `materia/coquere.sh` cooks the NODE registry,
which arrives with the tree builder in step 2. The lexicon is a plain
hand-written table, as in toml.

Decisions made while writing (also in `umbrator/CLAUDE.md`):

- Type names and built-in functions stay IDENTIFICATOR. Making `f4` a
  keyword would put the type table in two places (lexicon and checker).
- Numbers: greedy run, classified afterwards. A sign continues the run
  only after an `e` that follows digits and points alone AND is
  followed by a digit. So `1.0-f.x` and `2e-x` split at the minus, and
  `0x1e+2` does not swallow the `+`.
- The longest-match operator table is ordered by hand, longer before
  shorter. `<<=` is `<<` then `=`: there are no shift-assignments in
  the language.
- `%`, `^`, `~`, `[`, `]` are IGNOTUM: the language has no modulo, xor,
  complement or arrays (spec III).

Test finds:

- My first count of fixed tokens in the test was 42; the table has 43.
- The first version of the test never fed a source that was not
  followed by a NUL byte, so removing the bound check in the operator
  matcher or in `_octetus` would have passed. Added the step "mensura
  fontem terminat" (source handed over one byte short).
- A tab as the FIRST byte of a blank run was not covered either.

The Windows test runner only globbed the root `probationes/`; it now
also takes a test file path, so client suites can run there.
