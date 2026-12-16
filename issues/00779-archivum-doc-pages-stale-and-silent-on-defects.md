<!-- issue 00779 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# Doc pages for the archived parser libraries are stale or silent on their stubs and known defects

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae (pages for arbor*, arbor2_*, lapifex_glr, lapifex_c89), and the ledger inventory "bibliothecae (include)" they are generated from
platforms: all
found by: inventory/out/D05.md, Notes of sections lapifex_c89, arbor2_glr, arbor_formator, arbor_typus, arbor_syntaxis, arbor_lexema, arbor2_conditio_evaluare; Five most notable, items 3 and 4

## What is wrong
The archived C parser generations (arbor v1, arbor2, lapifex as a C89
parser) now live in `archivum/`, frozen. Their pages in
`docs/bibliothecae/` lie outside the archive and are still edited (they
are generated from the ledger), but they mislead a reader in three
ways:

1. Stale facts. `lapifex_c89.html` says the grammar file "stayed in
   lib/ because it carries one of eight sites pinned by a ledger
   decree". It was moved to `archivum/lib/lapifex_c89_grammatica.c` on
   2026-10-19; the same page's own table links to the archive path, so
   the page contradicts itself. `arbor2_glr.html` says "Today only its
   own tests and tools/glr_debug use it"; glr_debug is archived too and
   nothing live uses it.
2. Promising what was never built. `arbor_formator.html` describes two
   modes, faithful and formatted (house style); formatted mode was
   never implemented (all three functions fall back to faithful
   output). `arbor_typus.html` promises "the type of an expression";
   the code types identifiers only.
3. Silent on known defects. `archivum/CLAUDE.md` has a section "Known
   defects at the time of archiving" (arbor_syntaxis recursion counter
   never reset and the infinite loop on `...`; arbor2_glr P17 shared Xar
   across forks; arbor_lexema_omnia stopping at the first ERROR; the
   arbor2_conditio_evaluare single-token macro limit). No doc page
   mentions any of them; most pages are one-paragraph stubs.

## Where
- `docs/bibliothecae/lapifex_c89.html:16` "... the grammar file itself
  stayed in lib/ because it carries one of eight sites pinned by a
  ledger decree, and moving it would silently drop the pin."
  and `:24` links `archivum/lib/lapifex_c89_grammatica.c`
- `archivum/CLAUDE.md:26` lists `lib/lapifex_c89_grammatica.c` as
  archived 2026-10-19
- `docs/bibliothecae/arbor2_glr.html:16` "Today only its own tests and
  tools/glr_debug use it"
- `docs/bibliothecae/arbor_formator.html:16` "with two modes: faithful
  ... and formatted (the house style ...)"
- `docs/bibliothecae/arbor_typus.html:16` "... and the type of an expression."
- `archivum/CLAUDE.md:74-` "## Known defects at the time of archiving (not fixed: frozen)"

## Why it matters
These pages are what a person or agent finds first when deciding
whether to restore or borrow from an archived generation. A stale
location sends them to the wrong file; an unbuilt mode or a hidden hang
(the arbor_syntaxis suite once reached 49 GB) is exactly what a
restorer needs to know.

## Suggested fix
In the ledger inventory the pages are generated from: correct the
lapifex_c89 location sentence; change "Today ... use it" on arbor2_glr
to past tense; on arbor_formator and arbor_typus say what was not
built; and give each archived page a line pointing to its entries in
archivum/CLAUDE.md "Known defects" (or copy them). Regenerate.

## How to verify
`grep -n 'stayed in lib/' docs/bibliothecae/lapifex_c89.html` finds
nothing; each archived library's page names its known defects or links
to them.
