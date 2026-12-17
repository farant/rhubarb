<!-- issue 00414 | source: tabularium 01M5AJNHRGG4AF2DM71YWVFQ4S | written 2026-12-15 -->
# pictor_applicatio: one medium finding (library audit of 2026-10-18)

slug: pictor-applicatio-stale-doc-pointer
tabularium id: 01M5AJNHRGG4AF2DM71YWVFQ4S
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, pictor_applicatio, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
pictor is the drawing (paint) application; pictor_applicatio is its
application shell.

MEDIUM (1):
- The PictorApplicatio.doc field is commented '= montatio.doc' [the
  mounted document], but it is set only once, in
  pictor_applicatio_aedificare [build]. After pictor_picturam_ponere
  [set the picture] or pictor_picturam_condere [create a picture] swaps
  the drawing, app.d[oc points at the old document] (cut off in the
  original). (include/pictor_applicatio.h:56 `PictorDocumentum* doc;
  /* = montatio.doc */`; lib/pictor_applicatio.c:385 `app->doc =
  app->montatio.doc;`)

Probes [sondae]: build/sonda/pictor_applicatio_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: pictor_applicatio: 1 media (audit 2026-10-18)

corpus: MEDIA (1):
- The PictorApplicatio.doc field is commented '= montatio.doc', but it is set only once, in pictor_applicatio_aedificare. After pictor_picturam_ponere or pictor_picturam_condere swaps the drawing, app.d (include/pictor_applicatio.h:56 'PictorDocumentum* doc;        /* = montatio.doc */'; lib/pictor_applicatio.c:385 'app->doc       = app->montatio.doc;')

Sondae: build/sonda/pictor_applicatio_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: partly done
evidence: lib/pictor_applicatio.c (10 commits since) now re-syncs
  `app->doc = app->montatio.doc;` at :645, inside
  pictor_picturam_restituere, with the comment "laqueus auditus:
  app->doc post picturam_ponere vetus esset" [audit trap: app->doc
  would be stale after picturam_ponere] (commit 756c78c24, 2026-10-26).
  pictor_picturam_ponere (:348) and pictor_picturam_condere (:405)
  themselves do not touch app; whether every other caller re-syncs was
  not traced. The header comment at include/pictor_applicatio.h:60 is
  unchanged. Not run.
suggest: rewrite (narrow to callers of ponere/condere other than
  restituere, after tracing them)
