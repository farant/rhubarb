<!-- issue 00248 | source: tabularium 01M3TECZMA6723ZR6WSZ38FET2 | written 2026-12-15 -->
# capsula_generare: same inputs give 22.4 MB today against 12.8 MB committed - a compression regression?

slug: capsule-generator-output-grew-compression-regression
tabularium id: 01M3TECZMA6723ZR6WSZ38FET2
kind: question
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-01   last event: 2026-10-01
tags: capsula, compressio, fabrica, generata
within: "Fabrica: the annotation should DECLARE the artifact + recipe,
  not the output path (silent staleness measured twice)" (01KZYN4VPZ,
  parked work, parcatum = parked)
blocked by / blocks / follows / relates to: (none)

## Description
Measured 2026-09-30. book_assets/capsula_libri.c (committed 31273290,
2025-12-29) packs 10 Gutenberg books plus librarium.stml (TOC order:
14286, 11339, 14484, 14322, 10096, 12333, 1171, 1170, 10717, 1174,
librarium.stml). Today's bin/capsula_generare [capsule generator], run
on exactly those inputs in that order with libri_compress = true,
produces 22,425,142 bytes against the committed 12,826,010. The header
is identical apart from line 1 (the GENERATUM marker); the data differs
from line 37 onward. So the committed capsule came from an OLDER
generator whose compression was better, or a setting changed. Open
question: is this a regression in the compressor (flatura?) or an
intended change?

Decided with Fran: capsula_libri stays an undeclared snapshot fixture.
Its inputs (book_assets/*.txt) are gitignored; tools/librarium_collector
writes libri.toml with the "*.txt" glob; ~3,300 books are local today.

## Notes
(none)

## Original (Latin)
titulus: capsula_generare: same inputs, 22.4 MB today vs 12.8 MB committed - compression regression?

corpus: Measured 2026-09-30. book_assets/capsula_libri.c (committed 31273290, 2025-12-29) packs 10 Gutenberg books plus librarium.stml (TOC order: 14286, 11339, 14484, 14322, 10096, 12333, 1171, 1170, 10717, 1174, librarium.stml). Today's bin/capsula_generare, run on exactly those inputs in that order with libri_compress = true, produces 22,425,142 bytes against the committed 12,826,010. The header is identical apart from line 1 (the GENERATUM marker); the data differs from line 37 onward. So the committed capsule came from an OLDER generator whose compression was better, or a setting changed. Open question: is this a regression in the compressor (flatura?) or an intended change?
Decided with Fran: capsula_libri stays an undeclared snapshot fixture. Its inputs (book_assets/*.txt) are gitignored; tools/librarium_collector writes libri.toml with the "*.txt" glob; ~3,300 books are local today.

## Audit (2026-12-15)
verdict: cannot tell
evidence: book_assets/capsula_libri.c is still 12,826,010 bytes; lib/flatura.c has changed since (5d25bec88, 09387b2f4, 6fd263bd1; worklog entries 2026-10-27, 2026-12-01) but nothing found about output size. Generator not run.
suggest: keep
