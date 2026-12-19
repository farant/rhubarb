<!-- issue 00499 | source: tabularium 01M5NJP9WJGEVYDB5NYN090SF5 | written 2026-12-15 -->
# scriba: rune cells (UTF-8 in the document) - characters >= 0x80 are now thrown away

slug: scriba-cells-drop-non-ascii-bytes
tabularium id: 01M5NJP9WJGEVYDB5NYN090SF5
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-23   last event: 2026-10-23
tags: scriba, unicode, glyphae, parcum-humile
anchors: include/tabula_characterum.h, lib/scriba_actiones.c,
  lib/glyphae_ductae.worklog.md
within: none
contains (tickets within this one): question "scriba: typed non-ASCII
  characters are dropped ("Tomás" -> "Toms")" (question, open)
blocked by / blocks / follows / relates to: none

## Description
scriba [the house text editor] stores one BYTE per cell
(TabulaCharacterum.cellulae is `character*`) and drops every input
byte >= 0x80 (lib/scriba_actiones.c, "octeti >= 0x80: v1 ignorati"
[bytes >= 0x80: ignored in v1]), so symbols like ✓ ✻ ⏺ or é cannot be
typed, pasted or stored in scriba documents. Drawing is solved since
a625afcb (fenestra_textus draws glyphae_ductae [drawn glyphs]; the
bitmap font covers Latin-1).

Fix = cells hold runes (s32) or a UTF-8-aware cell model; this ripples
through scriba_documentum + its saved history, the scriba_liber
readers (search, day notes, pensa [tasks]), and every page consumer -
needs its own spec. Fran 2026-10-23: park, low priority - the only way
such characters arrive today is his own copy/paste.

## Notes
(none)

## Original (Latin)
titulus: scriba: cellulae runarum (UTF-8 in documento) - characteres >= 0x80 nunc abiciuntur

corpus: scriba stores one BYTE per cell (TabulaCharacterum.cellulae is character*) and drops every input byte >= 0x80 (lib/scriba_actiones.c, "octeti >= 0x80: v1 ignorati"), so symbols like ✓ ✻ ⏺ or é cannot be typed, pasted or stored in scriba documents. Drawing is solved since a625afcb (fenestra_textus draws glyphae_ductae; the bitmap font covers Latin-1). Fix = cells hold runes (s32) or a UTF-8-aware cell model; ripples through scriba_documentum + its saved history, scriba_liber readers (search, day notes, pensa), and every page consumer - needs its own spec. Fran 2026-10-23: park, low priority - the only way such characters arrive today is his own copy/paste.

## Audit (2026-12-15)
verdict: still valid
evidence: include/tabula_characterum.h:59 still `character* cellulae;`
  (one byte per cell); lib/scriba_actiones.c:1495 still
  `perge;   /* octeti >= 0x80: v1 ignorati */`. The question within it
  ("Tomás" -> "Toms") is still open per the link.
suggest: keep
