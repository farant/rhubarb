<!-- issue 00564 | source: tabularium 01M6A47SM66ERREKSR4A1VRN21 | written 2026-12-15 -->
# scriba: typed non-ASCII characters are dropped ("Tomás" becomes "Toms")

slug: scriba-drops-typed-non-ascii
tabularium id: 01M6A47SM66ERREKSR4A1VRN21
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-31   last event: 2026-10-31
tags: scriba, utf8, chronica
anchored to: lib/scriba_figurae.c, probationes/probatio_vicus_chronica.c
within: scriba: rune cells (UTF-8 in the document); characters >= 0x80
  are now thrown away (parcatum, parked)

## Description
Found 2026-10-31 (secunda worktree, chronica $people test): typing
"$people(Tomás de Aquino)" into a scriba (the text editor) page via
manus_ludus_scribere (the test's typing helper) stored "Toms de
Aquino" - the UTF-8 'á' bytes were dropped on insert. Also visibilis()
in scriba_figurae draws bytes outside 32..126 as blanks, so existing
non-ASCII text shows as spaces. Accented names written elsewhere (or
imported) read back byte-exact through chronica. Open: should scriba
accept and render UTF-8 (cells = runes?) - this affects Fran writing
accented names in notes. Test workaround: probatio_vicus_chronica uses
ASCII "Thomas Aquinas".

## Notes
(none)

## Original (Latin)
titulus: scriba: characteres non-ASCII inscripti omittuntur ("Tomás" -> "Toms")

corpus: Found 2026-10-31 (secunda, chronica $people test): typing "$people(Tomás de Aquino)" into a scriba page via manus_ludus_scribere stored "Toms de Aquino" - the UTF-8 'á' bytes were dropped on insert. Also visibilis() in scriba_figurae draws bytes outside 32..126 as blanks, so existing non-ASCII text shows as spaces. Accented names written elsewhere (or imported) read back byte-exact through chronica. Open: should scriba accept and render UTF-8 (cells = runes?) - affects Fran writing accented names in notes. Test workaround: probatio_vicus_chronica uses ASCII "Thomas Aquinas".

## Audit (2026-12-15)
verdict: still valid
evidence: lib/scriba_figurae.c:32-41, visibilis, still turns bytes
  outside 32..126 into a space; probationes/probatio_vicus_chronica.c:
  514-519 still uses ASCII "Thomas Aquinas". No recorded decision in
  decreta.json answers the question.
suggest: keep (question for Fran; parent ticket parked)
