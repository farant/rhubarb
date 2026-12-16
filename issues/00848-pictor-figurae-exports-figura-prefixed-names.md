<!-- issue 00848 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# pictor_figurae exports figura_* functions into the figura library's prefix

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/pictor_figurae.h, lib/pictor_figurae.c
platforms: all
found by: inventory/out/L15.md, section pictor_figurae (Notes)

## What is wrong
pictor_figurae holds the drawing functions ("figures") of pictor, the
paint program. Five of them are public, external functions named with
the bare `figura_` prefix: `figura_prospectus`, `figura_tabulae`,
`figura_tituli`, `figura_quadrati`, `figura_palettae`. That prefix
belongs to the figura library itself (`figura_registrare`,
`figura_invenire`, `figura_finium`). Other apps registering figures of
the same name (a "tabula" or "titulus" figure is likely) would collide
at link time in any program that links both, such as vicus, which
mounts pictor.

## Where
- `include/pictor_figurae.h:47` `figura_prospectus (` (and the four others declared after it)
- `lib/pictor_figurae.c:163` `figura_prospectus (`; `:213` `figura_tabulae (`; `:362` `figura_tituli (`; `:566` `figura_quadrati (`; `:1050` `figura_palettae (`
- `lib/figura.c:81` `figura_registrare (` (the library that owns the prefix)

## Why it matters
The house has no namespaces; the prefix is the only guard. A clash
shows up as a duplicate-symbol link error in whichever program first
links both, or worse, in an amalgam, as a redefinition.

## Suggested fix
Rename to `pictor_figura_prospectus` etc. (or make them `interior`
and register them through one public function), and update the tests
that call them.

## How to verify
`grep -n '^figura_' lib/pictor_figurae.c` finds nothing; the
pictor_figurae and related suites pass.
