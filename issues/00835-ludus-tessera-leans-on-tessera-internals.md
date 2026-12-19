<!-- issue 00835 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# ludus_tessera restates tessera's width-policy mapping and compiles a source out of tessera/instrumenta

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: ludus_tessera/fontes/ludus_tessera_demissio.c, ludus_tessera/compile_probationes.sh, tessera/instrumenta/musivum
platforms: all
found by: inventory/out/D09.md, sections "ludus_tessera" (Notes) and "musivum" (Notes)

## What is wrong

ludus_tessera (the glue that runs ludus apps in a terminal) depends on
tessera in two ways that bypass tessera's public surface:

1. Duplicated rule. `ludus_tessera_politica_runarum` maps tessera's
   width policy (`TESSERA_POLITICA_SIMPLEX` / `_GRAPHEMATUM`) to the
   runae policy by hand, with a comment that it is "the same rule as
   tessera_graphema_ponere". tessera_opus.c has the same ternary
   inline. If tessera gains a third policy the two can drift silently,
   and cells would be lowered under a different width rule than they
   are drawn with.
2. Production code from a tools folder. ludus_tessera compiles
   `tessera/instrumenta/musivum/musivum_pictura.c` (the "pure part" of
   the musivum viewer tool) into itself. Its header says it sits
   outside `tessera/fontes` and the amalgam "on purpose", but it is now
   on the production path of four apps (pictor, scriba, terminale,
   vicus).

## Where

- `ludus_tessera/fontes/ludus_tessera_demissio.c:9-15`
  `/* eadem regula ac tessera_graphema_ponere (tessera_opus.c) */`
  `redde (opus && opus->politica == TESSERA_POLITICA_SIMPLEX) ? RUNAE_POLITICA_SIMPLEX : RUNAE_POLITICA_GRAPHEMATUM;`
- `tessera/fontes/tessera_opus.c:651-653`
  `(opus->politica == TESSERA_POLITICA_SIMPLEX) ? RUNAE_POLITICA_SIMPLEX : RUNAE_POLITICA_GRAPHEMATUM,`
- `ludus_tessera/fontes/ludus_tessera_demissio.c:6` `#include "musivum_pictura.h"`
- `ludus_tessera/compile_probationes.sh:394-395`
  `for src in "$RADIX_DIR"/tessera/fontes/*.c \`
  `"$RADIX_DIR/tessera/instrumenta/musivum/musivum_pictura.c"; do`
- `tessera/instrumenta/musivum/musivum_pictura.h:8-9`
  `Extra fontes/ et amalgama tesserae consulto (ut folium, effigies)`

## Why it matters

Small today, but both are silent-drift hazards: a change in tessera
that is correct by tessera's own tests can break ludus_tessera, and a
tidy-up of "dev tools" could delete a file four apps link.

## Suggested fix

Give tessera one public function that returns the runae policy for an
opus (and use it in both places). Decide where musivum_pictura lives:
move it into `tessera/fontes` (or a small lib unit beside
lib/tessellatio), or record in tessera/CLAUDE.md that
`instrumenta/musivum/musivum_pictura.c` is load-bearing.

## How to verify

`grep -rn "TESSERA_POLITICA_SIMPLEX" ludus_tessera` finds nothing; no
build list outside tessera names a path under `tessera/instrumenta/`.
