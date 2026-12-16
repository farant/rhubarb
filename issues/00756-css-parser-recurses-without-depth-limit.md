<!-- issue 00756 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# The css parser recurses on the C stack with no depth limit and crashes on deep nesting

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: css/fontes/css_arbor.c
platforms: all (depth at which it crashes depends on the stack size)
found by: inventory/out/D13.md, section css (state, Missing last item)
  and "Five most notable findings" item 5

## What is wrong

The css tree builder is recursive descent: a block consumer calls the
component-value consumer, which calls the block or function consumer
again for every nested `(`, `[` or `{`. There is no depth limit, so a
stylesheet nested deeply enough (about 20,000 levels per css/CLAUDE.md)
overflows the C stack and the process dies. css promises a "total"
parse (every input returns a tree); this input kills the caller
instead. The totality gate pins the crash as expected
(`CREDO_RUIT_CUM ... SIGSEGV`, debt 01M1FAD8).

The md parser caps depth at 64, and the html, xml and toml builders
are iterative, so css is the only one of the materia clients whose
parser itself recurses without a bound. (The shared materia writer's
recursion, and the pins being macOS-specific, are in
`stack-crash-pins-unguarded-off-macos`.)

## Where

- `css/fontes/css_arbor.c:180` `_saeptum_consumere (` calls
  `_valorem_componentem_consumere` at `:227`
- `css/fontes/css_arbor.c:248` `_functionem_consumere (` calls it at `:293`
- `css/fontes/css_arbor.c:311-321` `_valorem_componentem_consumere`
  returns `_functionem_consumere(p, token)` / `_saeptum_consumere(p, token)`
- `css/probationes/probatio_css_totalitas.c:447-457`
  `PINNA RUINAE NOTAE (01M1FAD8): L milia clausa -> SIGSEGV` ...
  `CREDO_RUIT_CUM (_totum(fons, mensura), SIGSEGV);`
- `css/CLAUDE.md:85-88` `KNOWN, UNFIXED: nesting beyond ~20k levels overflows the C stack (01M1FAD8 ...) the depth policy is a decision for all clients`

## Why it matters

`tools/diagnostica.c` runs this parser over any .css file it is given;
a hostile or broken stylesheet crashes it instead of producing a
diagnostic. Any future user (html was meant to be the second) inherits
the crash. On a thread with a small stack (Windows' default 1 MB main
stack, or a worker thread) the limit is far lower than 20,000.

## Suggested fix

Either make the builder iterative with an explicit stack, as html, xml
and toml do, or adopt md's policy: a fixed maximum depth beyond which
the bytes become a flat `declaratio-mala` / preserved-token run with a
diagnostic. CLAUDE.md says the depth policy is a decision for all
clients; that decision is the first step.

## How to verify

Turn the pin into `CREDO_NON_RUIT` at 50,000 and 1,000,000 levels; the
round trip still holds byte for byte.
