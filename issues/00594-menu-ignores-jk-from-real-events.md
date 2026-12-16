<!-- issue 00594 | source: tabularium 01M72W9FB43WEFHYSGBPCC23RN | written 2026-12-15 -->
# elenchus_clavem_agere: j / k from real events are not recognised (the logical key is uppercase)

slug: menu-ignores-jk-from-real-events
tabularium id: 01M72W9FB43WEFHYSGBPCC23RN
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-10   last event: 2026-11-10
tags: elenchus, claves, vicus
within: -
blocked by / blocks / follows / relates to: -
other fields: signed Fable 5.2

## Description

Found in statuae T9 (2026-11-10). lib/elenchus.c
elenchus_clavem_agere [menu: handle key] moves the highlight on
CLAVIS_DEORSUM / CLAVIS_SURSUM [key down / up] or when
ev->datum.clavis.clavis == 'j' / 'k' (lowercase). manus_ludus
(_clavem_implere, lib/manus_ludus.c), which fills key events 'as the
real source does', sets clavis to the UPPERCASE letter ('J') and
puts the typed letter in runa. So with events shaped like the window
layer's, j / k never match and only the arrow keys move the menu
highlight. Seen in vicus through the statuae dropdown (highlight did
not move on 'j'); membrum__delectus now maps j / k to the arrows
itself (lib/membrum__delectus.c, test with a real-shaped event). Not
checked: whether the real macOS fenestra [window layer] sends
uppercase clavis exactly as manus_ludus does, and whether calendarium
/ nomenclator / pictor menus (membrum__elenchi) are affected in use -
their suites build key events by hand or use the arrows. Fix would be
one comparison in elenchus_clavem_agere (compare runa, or both cases)
plus a test using manus_ludus.

## Notes
(none)

## Original (Latin)
titulus: elenchus_clavem_agere: j / k ex eventibus veris non agnoscuntur (clavis logica maiuscula)

corpus:
Found in statuae T9 (2026-11-10). lib/elenchus.c elenchus_clavem_agere moves the highlight on CLAVIS_DEORSUM / CLAVIS_SURSUM or when ev->datum.clavis.clavis == 'j' / 'k' (lowercase). manus_ludus (_clavem_implere, lib/manus_ludus.c), which fills key events 'as the real source does', sets clavis to the UPPERCASE letter ('J') and puts the typed letter in runa. So with events shaped like the window layer's, j / k never match and only the arrow keys move the menu highlight. Seen in vicus through the statuae dropdown (highlight did not move on 'j'); membrum__delectus now maps j / k to the arrows itself (lib/membrum__delectus.c, test with a real-shaped event). Not checked: whether the real macOS fenestra sends uppercase clavis exactly as manus_ludus does, and whether calendarium / nomenclator / pictor menus (membrum__elenchi) are affected in use - their suites build key events by hand or use the arrows. Fix would be one comparison in elenchus_clavem_agere (compare runa, or both cases) plus a test using manus_ludus.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/elenchus.c:343 and :348 still compare `clavis ==
  (clavis_t)'j'` / `'k'` (lowercase); lib/manus_ludus.c:336-366 still
  fills clavis with the uppercase letter "as the window does" and the
  lowercase in runa. elenchus.c last changed 5d4297802 (2026-10-14).
  Not checked: what the real macOS fenestra sends.
suggest: keep
