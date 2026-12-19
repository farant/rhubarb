# umbrator_arbor worklog

## 2026-12-18 - tree builder written (build step 2)

Written on the Windows machine. toml's builder was the model for the
materia calls (node creation, slot species from the cooked table, the
trivia binder), not for the control flow.

**Recursive descent, not toml's frame stack.** toml and crusta are
iterative because their sources come from strangers. Ours are small
and our own, and an expression grammar with eleven precedence levels
reads far better as recursive functions. The price is a depth cap
(`UMBRATOR_ARBOR_LIMES`, 128). Everything that recurses asks
`_descendere` first; over the cap the piece is not built (empty slot or
one-token `malum`) and `relatio->limites` counts it.

**Two passes.** The tokenizer runs to the end first; trivia are bound
to the substantive tokens (toml's rule) and the substantive ones go
into a flat array. The parser then has free lookahead (`_genus(p, k)`),
which the top level needs: `f32 f(`, `f32 f {` and `f32 x :` differ
only at the third token.

**Progress rule.** Every loop that reads a list either consumes a token
or leaves. A function that returns NIHIL consumed nothing. `_malum`
always takes at least one token. This is what the truncation and
garbage tests lean on.

**Absences are counted in one place each** (`_exspectare`,
`_nodum_aut_absentiam`, `_absentia`), and only for slots that carry an
`absentia` message in the declaration. The tests then hold
`derived diagnostics == mala + absentiae` for every input, which caught
nothing at first run but would catch a slot whose message is forgotten
or an absence counted twice.

### Found while testing

- **Left chains overflowed materia.** `a + a + ...` with 20,000 terms
  parses in a loop (no recursion on my side) but builds a tree 20,000
  deep, and a walker inside materia then overflowed the C stack
  (0xC00000FD). 1,000 terms were fine. Fix on our side: every operator
  in a left chain (binary levels, postfix) also calls `_descendere`,
  and the count is given back when the chain ends. The tree's height
  is now bounded by the same cap. Consequence: more than about 120
  terms in one sum is refused (one empty `;` slot and one `malum` for
  the rest).
- **`materia_diagnostica_derivare` is quadratic** in source size, even
  for a source with no errors: 140,010 tokens 3.4 s, 280,010 tokens
  13.8 s, 520,010 tokens 52 s. Tokenizer 33 ms, builder 67 ms, writer
  10 ms for the largest. Not touched (substrate; a change owes every
  client's suites). The garbage test derives diagnostics only up to
  20,000 bytes of source.
- `--` is one token, so a chain of unary minus needs spaces (`- - a`);
  the first version of the limit test wrote `----a` and got decrements.
- A test struct field named `casus` does not compile: it is `case`.

### Choices that could have gone the other way

- A lexer-level bad token (`1.0f`, a string in an expression, `%`)
  becomes a one-token `malum` that STANDS IN for an operand, so
  `1.0f + a` keeps its `binarium`. `%` is not an operator at all, so
  `a % b;` becomes three statements with two missing semicolons; ugly
  but total, and the first diagnostic points at the `%`.
- `redde` has no "missing value" message: `redde;` is legal in a
  `vacuum` function, and only the checker knows the return type.
- A top-level `;` or `}` is a `malum` of its own, so a stray closer
  after a finished function costs one diagnostic and nothing after it.
- `si`, `alioquin`, `per` and function bodies demand `{ }`. A bare
  statement after `si (a)` leaves the body slot empty and is then
  parsed as the next statement.
