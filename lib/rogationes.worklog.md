# rogationes worklog

## 2026-12-26 - moved out of tools/ambulator.c

Fourth slice of the walker's main-loop split. The walker's query port was
one long chain of `strcmp`; now the game hands over a table of words and
the library does the dispatch, the port and the help text.

- `auscultator` stays as it was: it carries lines and knows no words.
- The three registry words (`valores`, `valor`, `explica`) moved from
  `ambulator_constitutio` to `constitutio_rogatio`, because they only
  need a `Constitutio*`. Any game that passes its table gets them.
- Commands that change the game go through one hook that sees the whole
  line, since the walker already has a parser for them
  (`ambulator_iussum`). It runs first, as before.
- The help text is put together from the table, so a new word cannot be
  missing from it. For the walker it is byte for byte the old text.
- `rogationes_respondere` works without a socket, for tests.
