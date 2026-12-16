<!-- issue 00862 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# sputnik_lexema says template strings are deferred (they are built) and sputnik_lexicare never fills its error message

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/sputnik_lexema (the sputnik scripting language's tokenizer)
platforms: all
found by: inventory/out/L19.md, sections sputnik_lexema (Notes, Missing) and sputnik_parser (Notes)

## What is wrong
Two things in the sputnik tokenizer.

1. Stale comment and doc page. The header's PHILOSOPHIA list says
   "Template strings differuntur" (template strings are deferred), and
   the doc page repeats "template strings were deferred". The lexer
   implements them in full: four token kinds (start, middle, end,
   plain) and nesting of `${...}` to any depth.
2. Empty error message. `sputnik_lexicare` (tokenize a whole source)
   returns a result with an `error_nuntius` (error message) field. It
   is set empty at the start and never filled: on an ERROR token only
   line and column are copied. The parser's one-call entry
   `sputnik_parsere_ex_fonte` papers over it with the fixed text
   "Lexer error", so a user of bin/sputnik learns only where, never
   what (an unclosed string, an unclosed template, out of memory).

A smaller point: the keyword enum names are the English `LET` and
`CONST` (`SPUTNIK_LEXEMA_LET`, `SPUTNIK_AST_DECLARATIO_LET`) while the
source keywords are Latin `sit` and `constans`; nothing in the header
says so, so a reader of the header alone guesses the wrong spelling.

## Where
- `include/sputnik_lexema.h:21` ` * - Template strings differuntur`
- `docs/bibliothecae/sputnik_lexema.html:16` "...comments are kept as
  tokens; template strings were deferred."
- `lib/sputnik_lexema.c:527` `_legere_template (` and
  `include/sputnik_lexema.h:127-131` (the four TEMPLATE token kinds)
- `include/sputnik_lexema.h:175` `chorda  error_nuntius;`
- `lib/sputnik_lexema.c:1282-1283` the field set to NIHIL / ZEPHYRUM;
  `lib/sputnik_lexema.c:1302-1307` on an ERROR token only
  `error_linea` and `error_columna` are set
- `lib/sputnik_parser.c:2388`
  `resultus.error_nuntius = chorda_ex_literis("Lexer error", piscina);`
- `include/sputnik_lexema.h:55-56` `SPUTNIK_LEXEMA_LET`,
  `SPUTNIK_LEXEMA_CONST` (no gloss; `lib/sputnik_lexema.c:19-20` map
  "sit" and "constans" to them)

## Why it matters
The comment tells a reader a feature is missing that exists. The empty
message makes every lexing failure undiagnosable from the result.
The sputnik line is dormant (only bin/sputnik and tests use it), so
the cost is small.

## Suggested fix
Drop the "differuntur" line and fix the doc page sentence. Have the
lexer record a short reason when it makes an ERROR token (for example
in the token's value) and copy it into `error_nuntius`; let
`sputnik_parsere_ex_fonte` pass it through instead of "Lexer error".
Gloss LET and CONST with the Latin keywords in the enum comments.

## How to verify
Lex `"abc` (unclosed string) and ``a${` with `sputnik_lexicare`; the
result's `error_nuntius` should name the fault. grep the header and
the doc page for "differ".
