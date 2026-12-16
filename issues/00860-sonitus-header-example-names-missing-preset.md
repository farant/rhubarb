<!-- issue 00860 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# sonitus.h usage example asks for preset "laser", which does not exist

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/sonitus.h (sfxr-style sound effects)
platforms: all
found by: inventory/out/L18.md, sonitus Notes and Unit summary finding 2

## What is wrong
The header's USUS (usage) example calls `sonitus_praeparatum("laser")`.
No preset is named "laser"; the laser-like preset is "radius" (lib/
sonitus.c's own comment says "laser radius"). `sonitus_praeparatum`
returns NIHIL (NULL) for an unknown name, and the example then passes
that pointer to `sonitus_longitudo`.

## Where
- `include/sonitus.h:24` ` *   constans SonitusParametra* p = sonitus_praeparatum("laser");`
- `lib/sonitus.c:83` `    { "radius",   { 0.0f, 0.0f,  0.04f,  0.3f, 0.18f, 1400.0f, -9.0f,`
- `lib/sonitus.c:253` `    redde NIHIL;` (unknown name)

## Why it matters
Code copied from the example gets NULL and, without a check, crashes
or plays nothing.

## Suggested fix
Change the example to `sonitus_praeparatum("radius")` and add a NIHIL
check line to it.

## How to verify
grep the header for preset names and check each is in PRAEPARATA.
