<!-- issue 00859 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# silva keeps an uncalled canonical LR(1) builder and the dormant lustrum tool

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: silva/instrumenta (silva_generare.c, principalia/lustrum.c)
platforms: all
found by: inventory/out/D02.md (silva_generare and lustrum Notes;
  Unit summary item 4)

## What is wrong

1. `silva_gen_collectio_construere`, the canonical LR(1) collection
   builder in the grammar generator, has no caller: the generator
   program uses `silva_gen_collectio_lalr_construere`, and no test or
   tool names the LR(1) function (grep of the whole repository finds
   only its definition, its declaration and the header's usage
   example). It is still compiled and still shown as the way to use
   the module.
2. lustrum (the census tool over the solarium corpus, "Phase 7 Chunk
   C") still parses with the old skeleton grammar
   (`silva_tabulae_sceleti.h`, `GRAMMATICA_SCELETI`), which its own
   comment says "does not truly understand C89". percursus does the
   same census with the real C89 grammar. lustrum is kept only for
   its Prosser indicator.

## Where

- `silva/instrumenta/silva_generare.c:2446` `silva_gen_collectio_construere(`
- `silva/instrumenta/silva_generare.h:317` (declaration) and `:10`
  (usage example)
- `silva/instrumenta/principalia/generator.c:144`
  `collectio = silva_gen_collectio_lalr_construere(grammatica);`
- `silva/instrumenta/principalia/lustrum.c:6`
  ` * honesta - grammatica sceleti C89 verum non intellegit), textura`
  and `:25` `#include "silva_tabulae_sceleti.h"`; launcher
  `silva/lustrum.sh`

## Why it matters

Unused code is maintained without anything testing that it still
works; the LR(1) builder in particular is presented as the module's
entry point, so a reader starts from the path nobody runs. lustrum's
numbers come from a grammar that is no longer silva's, so a census run
with it reports errors the real parser would not.

## Suggested fix

Either retire the LR(1) builder or keep it as a stated reference
oracle with a test that compares its states to the LALR ones on a
small grammar. Retire lustrum (moving the Prosser indicator into
percursus if it is still wanted), or mark it dormant in its head
comment and in silva/CLAUDE.md.

## How to verify

`grep -rn silva_gen_collectio_construere` outside silva_generare.*
and the amalgam: nothing, or a test. lustrum: removed, or its head
comment says dormant and names its replacement.
