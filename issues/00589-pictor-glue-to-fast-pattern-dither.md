<!-- issue 00589 | source: tabularium 01M6WQ1XV104KJDEB8YZG6PWK0 | written 2026-12-15 -->
# pictor: point glue B at dithering_exemplaria_velox_colorum (once Fran approves the look of the fast version)

slug: pictor-glue-to-fast-pattern-dither
tabularium id: 01M6WQ1XV104KJDEB8YZG6PWK0
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-08   last event: 2026-11-08
tags: dithering, exemplaria-velox, pictor
within: -
blocked by / blocks / follows / relates to: -
other fields: signed Opus 5.5

## Description

Spec project-specs/exemplaria-velox.md VI/VIII:
PICTOR_GLUTINATIO_EXEMPLARIA in lib/pictor_documentum.c (~:2701)
calls dithering_exemplaria_colorum; the velox [fast] version has the
same signature (3.1-3.4x the classic, its output differs from the
classic in 2/14 px). A one-line change, after Fran has approved the
_par.png images (build/exemplaria_velox/). Not part of the velox
project (decision 7: the two-mode glue stays).

## Notes
(none)

## Original (Latin)
titulus: pictor: glutinatio B ad dithering_exemplaria_velox_colorum (cum Franus aspectum velocis probat)

corpus:
Spec project-specs/exemplaria-velox.md VI/VIII: PICTOR_GLUTINATIO_EXEMPLARIA in lib/pictor_documentum.c (~:2701) dithering_exemplaria_colorum vocat; velox eandem signaturam habet (3.1-3.4x classico, output a classico 2/14 px differt). Mutatio unius lineae, postquam Franus imagines _par.png (build/exemplaria_velox/) probavit. Non in proiecto velox (decretum 7: glutinatio bimodalis manet).

## Audit (2026-12-15)
verdict: still valid
evidence: lib/pictor_documentum.c:2940 still reads
  `df[PICTOR_GLUTINATIO_EXEMPLARIA] = dithering_exemplaria_colorum(`
  (the line has moved from ~2701); lib/dithering_exemplaria_velox.c
  exists. No record of Fran approving the _par.png images found.
suggest: keep (update the line number).
