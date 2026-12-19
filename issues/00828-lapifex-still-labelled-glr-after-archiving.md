<!-- issue 00828 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# lapifex_generare and lapifex_parsere still call themselves GLR after the GLR engine was archived

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/lapifex_generare.h, lib/lapifex_parsere.c, docs/bibliothecae/lapifex_generare.html
platforms: all (documentation)
found by: inventory/out/L10.md, lapifex_generare "### Notes", lapifex_parsere "state:" line; unit summary item 3

## What is wrong
lapifex's GLR runtime (lapifex_glr) and its C89 grammar were moved to
archivum/ on 2026-09-02 and 2026-10-19; the header's own boxed warning
says so. What remains in lib/ is a table generator (LR(1) and LALR(1))
and a deterministic LR parse engine that refuses any conflict, kept
alive only because lib/nuntium_schema.c compiles its schema with it.
Yet:

- the generator's header title still reads "Generator Grammaticae GLR",
  and the doc page subtitle repeats it;
- the conflict flag in the ACTION entry is still commented "VERUM si
  conflictus GLR" (true if a GLR conflict);
- the parse engine's refusal of a conflict is commented "GLR
  necessarius (Phase 5)" (GLR needed, phase 5), as if a GLR phase were
  still planned for it.

## Where
- `include/lapifex_generare.h:1` `/* lapifex_generare.h - Generator Grammaticae GLR`
- `include/lapifex_generare.h:11-15` the boxed note that lapifex_glr and lapifex_c89 are in archivum/
- `include/lapifex_generare.h:245` `b32 conflictus_intentus; /* VERUM si conflictus GLR */`
- `lib/lapifex_parsere.c:101-103` `si (num_actiones > I)` `/* Conflictus: GLR necessarius (Phase 5) */`
- `docs/bibliothecae/lapifex_generare.html:14` `Generator Grammaticae GLR` (generated from the ledger inventory, so the fix belongs there)

The doc pages lapifex_glr.html and lapifex_c89.html, for the archived
libraries, are covered by archivum-doc-pages-stale-and-silent-on-defects
(which already names the lapifex_c89 "stayed in lib/" sentence).

## Why it matters
A reader (or a Claude session) looking for a GLR parser finds one named
in lib/ and include/ and will try to use it; the live engine fails on
the first conflict. It also hides that the surviving code has one job:
nuntium_schema.

## Suggested fix
Retitle the header and the ledger entry "Generator tabularum LR(1) /
LALR(1)"; reword the two comments to say that conflicts are refused
because the GLR engine is archived (with the archivum path). No code
change.

## How to verify
`grep -n GLR include/lapifex_*.h lib/lapifex_*.c` returns only the
boxed historical note; the regenerated doc page subtitle no longer says
GLR.
