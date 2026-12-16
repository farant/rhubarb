<!-- issue 00763 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# materia's byte writer and STML projection recurse and crash (SIGSEGV) on deep trees

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run here; the depths below are the house's own measurements)
severity: medium
confidence: sure
area: materia/fontes (materia_scribere.c, materia_arbor.c); pinned in html, crusta and toml tests
platforms: all (the crash point depends on stack size: lower on Windows' 1 MB default stack and on threads)
found by: inventory/out/D10.md, sections "materia", "materia_scribere", "materia_arbor" and "materia test suite and build"; inventory/out/D07.md, section "crusta_arbor", Notes

## What is wrong

materia is the shared syntax-tree substrate under every parser in the
house (silva/C89, css, md, oratio, html, crusta, toml, xml, briar).
Its byte writer `materia_scribere_nodum` (tree back to exact source
bytes) walks the tree by mutual recursion: `_nodum_scribere` calls
`_valorem_scribere` for each slot, which calls `_nodum_scribere` for a
node value. The STML projection in `materia_arbor.c` is also
recursive, and its pretty form's indentation makes output grow
quadratically with depth.

The parsers above it were made iterative so that they survive any
depth; the substrate was not. The clients' totality tests measure and
pin the crash:

- crusta: emission lives at 40,000 nodes and dies with SIGSEGV at
  45,000; STML projection lives at 500 deep, SIGSEGV at 100,000, and
  takes over 20 s at 10,000 (2,000 deep = 56 MB; 4,000 = 225 MB).
- html: emission dies at 50,000.
- toml/CLAUDE.md: "materia's own limits (emission and STML at
  100 000) are pinned RUIT_CUM, park ...FAD8 - not ours to fix."

The tracker item is 01M1FAD8 (named in crusta/CLAUDE.md). materia's
own suite has no depth test; the limit is known only through clients.

A related client-side instance of the same shape: crusta's constant
evaluator `crusta_arithmetica_aestimare` is recursive and dies between
130,000 and 160,000 nesting of `1+(` (pinned in the same crusta test).

## Where

- `materia/fontes/materia_scribere.c:363-394` `_nodum_scribere` loops
  `_valorem_scribere(st, nodus->loci[k]);`
- `materia/fontes/materia_scribere.c:417-418` `casus MATERIA_VALOR_NODUS:`
  `_nodum_scribere(st, valor.datum.nodus);`
- `crusta/probationes/probatio_crusta_totalitas.c:14-16`
  `emissio XL milia nodorum VIVIT, XLV milia SIGSEGV (materia_scribere_nodum recursivus, ut html)`
- `crusta/probationes/probatio_crusta_totalitas.c:845`, `:882`, `:905`
  `CREDO_RUIT_CUM (..., SIGSEGV);`
- `html/probationes/probatio_html_totalitas.c:17`
  `parsura + emissio XL milia VIVIT, L milia SIGSEGV`
- `html/probationes/probatio_html_totalitas.c:554`
  `CREDO_RUIT_CUM (_totum(fons, mensura), SIGSEGV);`
- `crusta/CLAUDE.md:123-124` `$( ×100,000 SIGSEGV (materia's recursive emitter, 01M1FAD8)`

## Why it matters

Any tool that writes back or projects a hostile or generated input
(a fuzzed file, a machine-made nested expression, a deep html
document) crashes the whole process rather than refusing. The crash
depth is set by the stack, so it differs between macOS, Linux,
Windows and threads; the pins that assert the crash are themselves
macOS-only (see `stack-crash-pins-unguarded-off-macos`).

## Suggested fix

Rewrite `_nodum_scribere`/`_valorem_scribere` as one loop over an
explicit stack (as `materia_diagnostica_derivare` was rewritten in
quaestio 01M2R9MKFQ, and as the parsers are), then the STML writer
and reader likewise; emit indentation without re-copying per level.
Add a depth test inside materia's own suite. Then promote the clients'
`RUIT_CUM SIGSEGV` pins to `NON_RUIT`, as their comments ask.

## How to verify

The crusta and html totality pins turn red (as designed) once the
writer survives; a materia-level test writing a 1,000,000-deep chain
should pass in linear time.
