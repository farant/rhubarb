<!-- issue 00785 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# briar's doc page, CLAUDE.md and computus.sh say things that are no longer true

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae/briar.html, briar/CLAUDE.md, briar/computus.sh
platforms: all (documentation)
found by: inventory/out/D11.md, Notes of the directory section,
  briar_fabrica and briar_computus

## What is wrong

1. The doc page's `radices-clientium` row (shown three times, in the
   several views of the page) says the client roots are
   "materia/fontes, toml/fontes". The code has a third root,
   `xml/fontes/`.
2. briar/CLAUDE.md, "Fabrica limits (plan 2)", says probatio helpers
   "must be `interior`" (file-static) because of
   `-Wmissing-prototypes`. Since v4 briar generates prototypes for
   helpers in a `munus="probatio"` region, so they need not be static;
   MUTATIONES v4 and the doc page's `adiutores-probationis` row both
   say so.
3. `briar/computus.sh`'s banner names itself `md/computus.sh` and its
   usage line says `<plagula.md>`; it profiles .thistle files. A
   copy-paste remnant.

## Where

- `docs/bibliothecae/briar.html:191` (also `:267`, `:367`)
  `The materia client roots (materia/fontes, toml/fontes) are part of the corpus`
- `lib/silex.c:35-39` `"materia/fontes/", "toml/fontes/", "xml/fontes/",`
- `briar/CLAUDE.md:292-294` `Fabrica limits (plan 2): ... probatio helpers must be` / `` `interior` (`-Wmissing-prototypes`) ``
- `briar/MUTATIONES.md:548-551` `regio munus="probatio": prototypi adiutorum generantur ... adiutor sine staticus non iam frangit -Wmissing-prototypes`
- `docs/bibliothecae/briar.html:184` `adiutores-probationis ... Helpers in the probatio need not be static`
- `briar/computus.sh:2` `# md/computus.sh - imago memoriae et temporis parsatoris thistle`
- `briar/computus.sh:5` `# usus: ./briar/computus.sh <plagula.md> [-machina] [-iter N]`

## Why it matters

The page and CLAUDE.md are what script writers and agents read first;
item 2 makes them write needless `interior` helpers or doubt the v4
behaviour, item 1 hides that xml is usable from a thistle.

## Suggested fix

Add `xml/fontes` to the row (or generate the row from
`SILEX_RADICES_CLIENTIUM`); strike the `interior` clause from
CLAUDE.md's Fabrica limits; fix the two comment lines in computus.sh.
(Other stale lines in briar/CLAUDE.md are in
`briar-crusta-tessera-claude-md-stale`.)

## How to verify

Read the places above against `lib/silex.c` and MUTATIONES v4.
