<!-- issue 00863 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# sputnik_syntaxis reference card is untested and a hand-kept copy of the language and entity API

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/sputnik_syntaxis (side-panel reference card widget)
platforms: all
found by: inventory/out/L19.md, section sputnik_syntaxis (state, Notes)

## What is wrong
sputnik_syntaxis draws a static reference card of the sputnik
language: 14 keywords with glosses, special literals, the `REPO`
object's methods and the entity methods scripts can call. It is in use
(lib/concha.c registers its command; lib/schirmata.c shows it as a
panel mode) but has no test at all, not even a render smoke test. Its
content is a second, hand-written statement of the language and of the
entity API that nothing checks against sputnik_lexema's keyword table
or sputnik_interpres's builtins, so the two can drift unnoticed.

## Where
- `lib/sputnik_syntaxis.c` (422 lines); no
  `probationes/probatio_sputnik_syntaxis.c` exists
- `lib/concha.c:11` `#include "sputnik_syntaxis.h"`, `:252`
  `sputnik_syntaxis_init(ctx);`
- `lib/schirmata.c:443` `sputnik_syntaxis_reddere(`
- keyword table it should agree with: `lib/sputnik_lexema.c:19-20`
  (`{"sit", SPUTNIK_LEXEMA_LET}`, ...)

## Why it matters
A reference card that is wrong is worse than none; a rename in the
interpreter's builtins or a new keyword leaves the card stale with no
failing test. The widget belongs to the first-generation widget system
(see also first-generation-widgets-have-no-tests), so this is low.

## Suggested fix
Add a test that renders the card into a pixel buffer (smoke), and one
that checks every keyword the card lists against the lexer's keyword
table (and, if practical, every REPO method against the interpreter's
builtin table). Better still, generate the card's keyword section from
that table.

## How to verify
The new test fails when a keyword is renamed in sputnik_lexema.c and
not on the card.
