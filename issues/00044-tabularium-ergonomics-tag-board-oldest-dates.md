<!-- issue 00044 | source: tabularium 01KXTZQG2AXQ3EECVJEMAKR413 | written 2026-12-15 -->
# Remaining tabularium ergonomics: a {tag} board, the oldest items, date filters

slug: tabularium-ergonomics-tag-board-oldest-dates
tabularium id: 01KXTZQG2AXQ3EECVJEMAKR413
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-18   last event: 2026-07-18 (no later event)
tags: gesta, ergonomia, mcp
within: mcp ergonomics (a region)
born of (natum-de): "Tabularium ergonomics under growth: five small
  things before the K5 palace" (parked, clausum / closed)

## Description
Leftovers from parked item 01KXTY8SCR after K4.2 (similia [similar]
+ breviter [brief] + origo [origin] shipped 2026-07-18):

(3) A {tag} BOARD = an orientation view in one call (the open
questions / parked items / wanted items of an area, titles + ids
only) — folds the post-compaction ritual of census + 2-3 searches
into one call;
(4) OLDEST in the census = the parked items untouched longest (oldest
change, top five) — silent rot;
(5) quaerere [search] {post / ante: date} = structural filters on
created; with origo already shipped, the messis-YYYY-MM [harvest]
convention is fully retired when these arrive.

NOT TO BE ADDED, unchanged (editable notes, a tag hierarchy, compound
operations). The K5 palace remains the deep answer.

## Notes
(none)

## Original (Latin)
titulus: Ergonomia tabularii residua: tabula {tag}, vetustissima, filtra dierum

corpus: Residua ex parco 01KXTY8SCR post K4.2 (similia + breviter + origo navata 2026-07-18): (3) TABULA {tag} = visus orientationis uno vocatu (quaestiones/parca/desiderata aperta areae, tituli+id soli) - ritus post-compactionis census+2-3 quaerere in vocatum unum; (4) VETUSTISSIMA in censu = parca diutissime intacta (mutatum antiquissimum, quinque summa) - putredo silens; (5) quaerere {post/ante: dies} = filtra creatum structuralia; cum origo iam navato, conventio messis-YYYY-MM plene retiratur ubi haec adveniunt. NON ADDENDA immutata (notae editabiles, hierarchia tagorum, operationes compositae). K5 palatium responsum profundum manet.

## Audit (2026-12-15)
verdict: partly done
evidence: (4) is built: the mappa tool lists "parca quietissima
  (tactus vetustissimus primus)" (gesta/fontes/tabularium.c
  9379-9388). (3) has a region-based equivalent in mappa
  (_tab_mappa, 9414) rather than a per-tag board. (5) not found: no
  post/ante date arguments on quaerere (its arguments are textus,
  genus, status, tag, intra; tabularium.c 7449).
suggest: rewrite — keep only (5), date filters on quaerere
